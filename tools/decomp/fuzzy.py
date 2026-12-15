"""Compiler independent comparison of two ARM functions (used by check.py).

The project builds with GCC, Nintendo used ARMCC 4.1, so a byte match is impossible. A correct
decompilation still has to agree with the original in everything the compiler cannot choose:

  calls     which functions are called, in which order (bl / b to other functions, svc)
  mem       member accesses: width, signedness, direction and offset from the base object
            (register + constant tracking, so "add r0,r0,#0x1000 ; ldr r1,[r0,#0x90]"
            and "ldr r1,[r4,#0x1090]" are the same access)
  consts    literal pool values, compare / move immediates, referenced strings and addresses
  flow      decisions (a compare and its first conditional use - branch or conditional
            execution, the compiler decides which), switch tables
  shape     rough instruction class sequence (informational only, mostly compiler style)

Each category gives a similarity in [0, 1] (sum of minimum / sum of maximum counts of the
feature multisets); the score is the weighted mean of calls / mem / consts / flow over the
categories present on either side (shape only when none of them is).
Only ARM state is decoded (the original has 134 Thumb functions out of 32 000).
"""
import difflib
import functools
from collections import Counter

# shape is reported, but not scored: it mostly shows the compiler's style
WEIGHTS = {'calls': 0.30, 'mem': 0.30, 'consts': 0.20, 'flow': 0.20}

# C library / runtime helpers that ARMCC and GCC pick differently for the same source
# (memset(p, 0, n) -> __rt_memclr, a / b -> __aeabi_idiv or __rt_sdiv, ...)
RUNTIME_FAMILIES = {
    'memclr': ('memset', 'memclr', 'bzero'),
    'memcpy': ('memcpy', 'memmove'),
    'sdiv': ('idiv', 'sdiv', 'idivmod'),
    'udiv': ('uidiv', 'udiv', 'uidivmod'),
    'ldiv': ('ldivmod', 'sdiv64', 'divdi3', 'll_sdiv'),
    'uldiv': ('uldivmod', 'udiv64', 'udivdi3', 'll_udiv'),
    # conversions between floats and 64 bit integers: ARMCC's fplib names and the run-time ABI names of GCC
    'l2f': ('l2f', 'll_sto_f'),
    'ul2f': ('ul2f', 'll_uto_f'),
    'f2ulz': ('f2ulz', 'll_ufrom_f'),
    'f2uiz': ('f2uiz', 'ffixu'),
    'strcmp': ('strcmp',),
    'strlen': ('strlen',),
    # ARMCC constructs an array of class objects with this helper (array, ctor, size, count);
    # GCC writes the loop or the stores itself (see extract)
    'vec_ctor': ('vec_ctor_nocookie_nodtor',),
    # ARMCC's ctype macros read the table of __rt_ctype_table, GCC (newlib) calls the functions
    'ctype': ('ctype_table', 'isalnum', 'isalpha', 'isdigit', 'isxdigit', 'islower', 'isupper',
              'isspace', 'ispunct', 'iscntrl', 'isprint', 'isgraph', 'tolower', 'toupper'),
    # ARMCC's libm functions for hard float are __hardfp_<name>, GCC calls <name>
    'fmodf': ('fmodf', 'hardfp_fmodf'),
    'fmod': ('fmod', 'hardfp_fmod'),
    'sqrtf': ('sqrtf', 'hardfp_sqrtf'),
    'sqrt': ('sqrt', 'hardfp_sqrt'),
    'sinf': ('sinf', 'hardfp_sinf'),
    'cosf': ('cosf', 'hardfp_cosf'),
    'atan2f': ('atan2f', 'hardfp_atan2f'),
    'powf': ('powf', 'hardfp_powf'),
    'acosf': ('acosf', 'hardfp_acosf'),
    'asinf': ('asinf', 'hardfp_asinf'),
    'tanf': ('tanf', 'hardfp_tanf'),
    'expf': ('expf', 'hardfp_expf'),
    'logf': ('logf', 'hardfp_logf'),
    'ceilf': ('ceilf', 'hardfp_ceilf'),
    'floorf': ('floorf', 'hardfp_floorf'),
}
# the plain names of the C library that are runtime helpers
_PLAIN_RUNTIME = {'memset', 'memcpy', 'memmove', 'strcmp', 'strlen', 'fmodf', 'fmod', 'sqrtf', 'sqrt',
                  'sinf', 'cosf', 'atan2f', 'powf', 'acosf', 'asinf', 'tanf', 'expf', 'logf', 'ceilf', 'floorf'}


def runtime_family(name):
    """'__rt_memclr_w' / '__aeabi_memclr4' / 'memset' -> 'memclr'; None for other names"""
    if not name:
        return None
    base = name.split('(')[0].strip()
    if base in ('nnnstdMemCpy', 'nnnstdMemMove'):
        return 'memcpy'                               # the library's wrappers that the code calls
    if '::' in base or ' ' in base:
        return None                                   # methods, never runtime helpers
    core = base
    for p in ('__aeabi_', '__rt_', '__', '_'):        # '_ll_sdiv': ARM's 64 bit division
        if core.startswith(p):
            core = core[len(p):]
            break
    if core.endswith('div0'):
        return None                                   # the division-by-zero handlers (__aeabi_idiv0)
    core = core.rstrip('0123456789').removesuffix('_w')
    if base == core and base not in _PLAIN_RUNTIME and base not in RUNTIME_FAMILIES['ctype']:
        return None                                   # plain names other than the C library ones
    for fam, members in RUNTIME_FAMILIES.items():
        if core in members:
            return fam
    return None


def _is_terminator(w):
    """an unconditional instruction that does not run on into the next word"""
    return w >> 28 == 0xE and ((w & 0x0F000000) == 0x0A000000             # b
                               or (w & 0x0FFFFFF0) == 0x012FFF10          # bx
                               or (w & 0x0E108000) == 0x08108000          # ldm/pop {.., pc}
                               or (w & 0x0FFFF000) == 0x049DF000          # ldr pc, [sp], #4
                               or (w & 0x0DEFF000) == 0x01A0F000)         # mov pc, ...


SP, LR, PC = 13, 14, 15
COND_AL = 0xE


def _ror(v, r):
    return ((v >> r) | (v << (32 - r))) & 0xFFFFFFFF if r else v


def _sext24(v):
    return v - (1 << 24) if v & 0x800000 else v


def _is_exit(w, external_branch):
    """unconditional return or tail call"""
    if w >> 28 != COND_AL:
        return False
    return (w == 0xE12FFF1E                                              # bx lr
            or (w & 0x0E108000) == 0x08108000                            # ldm ...{..., pc}
            or (w & 0xFFFF0FFF) == 0xE49D0004 and (w >> 12) & 0xF == PC  # ldr pc,[sp],#4
            or w == 0xE1A0F00E                                           # mov pc,lr
            or (w & 0x0F000000) == 0x0A000000 and external_branch)       # b <other function>


def function_end(words, pool, resolve_call, base=None):
    """number of words that belong to the function: ends after an exit that no internal branch
    jumps past, plus its literal pool (guards against a missing function start in the original)"""
    n = len(words)
    reach = -1
    for i, w in enumerate(words):
        if i in pool:
            continue
        external = False
        if w >> 28 != 0xF and (w >> 25) & 7 == 0b101 and not w & (1 << 24):
            if resolve_call(i, w) is None:
                reach = max(reach, i + 2 + _sext24(w & 0xFFFFFF))
            else:
                external = True
        elif (w & 0x0FFFFFF0) == 0x079FF100 and base is not None and i + 2 < n and i + 2 in pool:
            # "ldrcc pc, [pc, rX, lsl #2]": the cases are the table words behind it (in the pool)
            k = i + 2
            while k in pool:
                t = words[k]
                if base <= t < base + 4 * n and t % 4 == 0:
                    reach = max(reach, (t - base) // 4)
                k += 1
        elif (w & 0x0000F000) == 0x0000F000 and w >> 28 != COND_AL and ((w >> 25) & 7) in (0, 1, 2, 3) \
                and (w & 0x0FFFFFF0) != 0x012FFF10:
            # conditional pc write: jump table (not "bxeq lr", an early exit: its bits 12-15 are 1 as well)
            reach = n
        elif w >> 28 == COND_AL and (w & 0x0E00F010) == 0x0000F000 and (w >> 16) & 0xF == PC \
                and (w >> 21) & 0xF == 4:
            reach = n                                                     # GCC: add pc, pc, rX, lsl #2
        # bx rX: a tail call, or ARMCC's "ldr lr, =f2 ; bx rX" (returns to f2, not here); only
        # "mov lr, pc ; bx rX" comes back
        bx_reg = (w & 0xFFFFFFF0) == 0xE12FFF10 and not (i > 0 and words[i - 1] == 0xE1A0E00F)
        if (_is_exit(w, external) or bx_reg) and reach <= i:
            j = i + 1
            while j < n:
                if j in pool:
                    j += 1
                elif words[j] in (NOP, NOP_HINT) and any(k in pool for k in range(j + 1, min(n, j + 4))):
                    j += 1                                                # alignment before the pool
                else:
                    break
            return j
    return n


NOP = 0xE1A00000                                                         # mov r0, r0
NOP_HINT = 0xE320F000                                                    # nop {0}


def _arg_feature(words, pool, i, reg, resolve_word):
    """The constant that argument register reg holds at the call at index i, if one of the few
    instructions before set it ("mov / mvn rX, #imm" or "ldr rX, =literal"): its feature key as
    extract counts it, else None"""
    for j in range(i - 1, max(-1, i - 9), -1):
        if j in pool:
            continue
        w = words[j]
        if w >> 28 != COND_AL or (w >> 25) & 7 == 0b101:
            return None                                   # conditional code, branch or call
        rd = (w >> 12) & 0xF
        op3 = (w >> 25) & 7
        if op3 == 0b001 and rd == reg:                    # data processing, immediate
            opc = (w >> 21) & 0xF
            val = _ror(w & 0xFF, ((w >> 8) & 0xF) * 2)
            if opc == 13:
                return ('k', val) if val else None
            if opc == 15:
                return ('k', ~val & 0xFFFFFFFF)
            if 8 <= opc <= 11:
                continue                                  # tst / teq / cmp / cmn write no register
            return None
        if (w & 0x0F7F0000) == 0x051F0000 and w & (1 << 20) and rd == reg:     # ldr rX, [pc, #imm]
            off = (w & 0xFFF) * (1 if w & (1 << 23) else -1)
            k = j + 2 + off // 4
            return resolve_word(k, words[k]) if 0 <= k < len(words) else None
        if op3 == 0b100:
            if w & (1 << 20) and w & (1 << reg):          # ldm that loads reg
                return None
            continue
        if op3 in (0b000, 0b001) and rd == reg and not 8 <= (w >> 21) & 0xF <= 11:
            return None                                   # another write to reg
        if op3 in (0b010, 0b011) and w & (1 << 20) and rd == reg:
            return None                                   # a load into reg
    return None


def extract(words, base, resolve_call, resolve_word, returns_this=lambda key: False, structor=False,
            next_key=None, resolve_target=lambda value: ('?',), read_const=None, resolve_address=None,
            this_offset=0, read_word=None, fall_any=False):
    """Features of one ARM function.

    words           list of 32 bit words of the function (code + literal pool)
    base            address of words[0] (only used for pc relative arithmetic)
    resolve_call    (index, word) -> key of the call target; for bl None means unknown, for b
                    None means a branch inside the function (anything else is a tail call)
    resolve_word    (index, word) -> literal value as a feature tuple
    returns_this    key -> True if the callee returns its first argument (ctors / dtors)
    structor        the function is a ctor / dtor itself: a call with r0 = this + x is taken as a
                    member ctor / dtor, which returns this (ARMCC chains r0 through those calls)
    next_key        key of the function right after this one: armlink replaces a tail call to the
                    next function by a nop, so a nop as the last instruction is that tail call
    fall_any        any last instruction that runs on is that tail call, too (hand-written assembly
                    whose pieces armlink placed one after the other; not data or a noreturn call)
    resolve_target  address -> call key; for ARMCC's "ldr lr, =f2 ; bx r3" (call r3, then f2)
    read_const      address -> word, for literals that point to read-only data (resolve_word gives
                    ('rconst', address)): a word loaded from there is a constant (ARMCC does not
                    fold const objects of class type, e.g. a const nn::Handle)
    resolve_address address -> feature tuple or None, for "add rX, pc, #imm" (ARMCC puts short
                    strings into the code behind the function)
    this_offset     offset of r0 from the object at the start (a thunk into which ARMCC copied the
                    body of the function: r0 points to the secondary base)
    read_word       address -> word, for literals outside the (truncated) function: hand-written
                    assembly loads from the literal pool of the function before it, and the
                    assembler puts the pool of "ldr rX, =imm" at the end of the section
    """
    n = len(words)
    pool = set()
    # pass 1: literal pool words (targets of ldr rX,[pc,#imm])
    for i, w in enumerate(words):
        if w >> 28 == 0xF:
            continue
        if (w & 0x0F7F0000) == 0x051F0000 and w & (1 << 20):            # ldr rX,[pc,#+-imm]
            off = (w & 0xFFF) * (1 if w & (1 << 23) else -1)
            j = i + 2 + off // 4
            if 0 <= j < n and off % 4 == 0:
                pool.add(j)
        elif (w & 0x0F7F0090) == 0x015F0090 and (w >> 5) & 3:             # ldrh / ldrsh / ldrsb rX, [pc, #+-imm]
            off = (((w >> 8) & 0xF) << 4 | (w & 0xF)) * (1 if w & (1 << 23) else -1)
            j = i + 2 + (8 + off) // 4 - 2
            if 0 <= j < n:
                pool.add(j)
        elif (w & 0x0FFF0000) == 0x028F0000:                              # add rX, pc, #imm
            # the address of data in the code that the next instructions load from (GCC: a 64
            # bit constant read with ldrd); not "add rX, pc, #imm" as the current address
            rx = (w >> 12) & 0xF
            loads = any(((u & 0x0E1000F0) == 0x000000D0 or (u & 0x0C100000) == 0x04100000)
                        and (u >> 16) & 0xF == rx
                        for u in words[i + 1:i + 4])
            imm = _ror(w & 0xFF, ((w >> 8) & 0xF) * 2)
            if loads:
                j = i + 2 + imm // 4
                for k in (j, j + 1):
                    if i < k < n:
                        pool.add(k)
                indexed = any((u & 0x0E500010) == 0x06100000 and (u >> 16) & 0xF == rx    # ldr rY, [rX, rZ, ...]
                              for u in words[i + 1:i + 4])
                if indexed and i < j < n and _is_terminator(words[j - 1]):
                    # a table behind the last instruction (hand-written assembly, _ll_udiv): all data
                    pool.update(range(j, n))
            elif resolve_address is not None and imm % 4 == 0:
                # a string ARMCC put into the code (between the code or after it): its words are
                # data, not instructions
                key = resolve_address(base + (i + 2) * 4 + imm)
                if key is not None and key[0] == 'str':
                    j = i + 2 + imm // 4
                    size = len(key[1].encode('shift_jis'))       # bytes (Shift-JIS text: 2 per character)
                    for k in range(j, j + (size + 4) // 4):
                        if i < k < n:
                            pool.add(k)
        elif (w & 0x0FFFFFF0) == 0x079FF100:                              # ldrcc pc, [pc, rX, lsl #2]
            # a jump table: "b default", then one address per case (ARMCC and GCC); the number
            # of cases comes from the "cmp rX, #N" before (cc: N cases, ls: N + 1), without it
            # the words that point into the function
            rm = w & 0xF
            count = None
            for k in range(i - 1, max(-1, i - 4), -1):
                u = words[k]
                if (u & 0x0FF0F000) == 0x03500000 and (u >> 16) & 0xF == rm:
                    count = _ror(u & 0xFF, ((u >> 8) & 0xF) * 2) + (1 if w >> 28 == 0x9 else 0)
                    break
            k = i + 2
            while k < n and (k - i - 2 < count if count is not None
                             else base <= words[k] < base + 4 * n):
                pool.add(k)
                k += 1
        elif (w & 0x0E000000) == 0x0C000000 and (w >> 16) & 0xF == PC and w & (1 << 20) \
                and (w >> 8) & 0xE == 0xA:                                # vldr from pool
            off = (w & 0xFF) * 4 * (1 if w & (1 << 23) else -1)
            j = i + 2 + off // 4
            for k in (j, j + 1) if w & 0x100 else (j,):
                if 0 <= k < n:
                    pool.add(k)

    n = function_end(words, pool, resolve_call, base)
    words = words[:n]
    code = [i for i in range(n) if i not in pool]
    fallthrough = next_key is not None and code and words[code[-1]] == NOP and code[-1] == n - 1
    if fall_any and next_key is not None and code and code[-1] == n - 1 and not fallthrough:
        # hand-written assembly that runs on into the piece right behind it (armlink placed the pieces
        # of the ARM C library one after the other without a branch): the same as a nop
        # (a conditional instruction or a call at the end runs on, too)
        fallthrough = not _is_terminator(words[code[-1]])
    calls, mem, consts, flow, shape = [], [], Counter(), Counter(), []     # mem: (origin, L/S, width, offset)
    call_this = []                        # per call: offset of r0 from this (arg0), 'sp', or None
    lr_literal = None                     # value of a literal loaded into lr (return address trick)
    seen_rconst = set()                   # read-only words already counted (see _access)
    # register tracking: reg -> (origin, offset); origins are arg0..3, or a fresh id
    fresh = [0]
    call_returns = set()                  # fresh origins that are the return value of a call

    def new():
        fresh[0] += 1
        return ('v', fresh[0])

    regs = {r: (f'arg{r}', 0) for r in range(4)}
    regs[0] = ('arg0', this_offset)

    def get(r):
        if r not in regs:
            regs[r] = (new(), 0)
        return regs[r]

    def rconst_load(org, start, count):
        """words that ldm / ldrd / vldm read from read-only data (ARMCC loads a member function
        pointer, its function and the adjustment, from a table in .rodata where GCC puts the
        function address into the literal pool): constants like a single ldr from there"""
        for k in range(count):
            address = org[1] + start + 4 * k
            value = read_const(address)
            key = value if isinstance(value, tuple) else ('k', value)
            if key != ('k', 0) and address not in seen_rconst:
                consts[key] += 1
            seen_rconst.add(address)

    def is_rconst(r):
        org = get(r)[0]
        return read_const is not None and isinstance(org, tuple) and org[0] == 'r'

    def clobber_call(key):
        org0, off0 = regs.get(0, (None, 0))
        # r0 at the call: offset from this, 'sp' for a buffer on the stack, None if unknown
        call_this.append(off0 if org0 == 'arg0' else 'sp' if org0 == 'sp' else None)
        keep = None
        if key is not None and returns_this(key):
            keep = regs.get(0)
        elif structor and regs.get(0, (None,))[0] == 'arg0':
            keep = regs[0]
        for r in (0, 1, 2, 3, 12, LR):
            regs.pop(r, None)
        if keep:
            regs[0] = keep
        else:
            regs[0] = (new(), 0)
            call_returns.add(regs[0][0])

    dropped = Counter()                   # constants that were only arguments of the array helper
    offset_consts = {}                    # constants used as the offset of an access (see _access)
    ors = Counter()                       # immediates of orr (not compared, see _orr_consts)

    def call_key(i, w):
        key = resolve_call(i, w)
        if key == ('rt', 'vec_ctor'):
            # (array, ctor, element size, count): compared as a call of the element's ctor, the
            # size and the count are not compared (GCC writes the loop, or the stores, itself)
            args = [_arg_feature(words, pool, i, r, resolve_word) for r in (1, 2, 3)]
            for f in args:
                if f is not None:
                    dropped[f] += 1
            ctor = args[0]
            if ctor is not None and ctor[0] == 'k':
                key = resolve_target(ctor[1])
            elif ctor is not None and ctor[0] == 'fn':
                key = ctor
        return key

    flags_set = False                     # a compare / flag setting op waits for its first use
    seen_literals = set()
    # registers at forward branches: code after an unconditional exit is reached by a branch,
    # with the registers of that branch (not those left by the code just before)
    branch_regs = {}
    prev = None
    restore = None                        # registers before an instruction for the branch path only
    for i, w in enumerate(words):
        if i in pool:
            continue
        if restore is not None:
            regs.clear()
            regs.update(restore)
            restore = None
        if prev is not None and i in branch_regs and prev >> 28 == COND_AL and \
                (_is_exit(prev, False) or (prev >> 25) & 7 == 0b101 and not prev & (1 << 24) or
                 (prev & 0xFFFFFFF0) == 0xE12FFF10):
            regs.clear()
            regs.update(branch_regs[i])
        prev = w
        cond = w >> 28
        # "ldreq r5, =result ; beq exit": the register is set for the branch path only, the code
        # that falls through still has the old value
        if cond not in (COND_AL, 0xF):
            j = i + 1
            while j < n and j in pool:
                j += 1
            if j < n and words[j] >> 28 == cond and (words[j] & 0x0F000000) == 0x0A000000:
                restore = dict(regs)
        if cond not in (COND_AL, 0xF) and flags_set:
            # one decision, whether the compiler branches or uses conditional execution
            flow['decision'] += 1
            flags_set = False
        if cond == 0xF:
            if (w & 0xFE000000) == 0xFA000000:                            # blx imm
                key = call_key(i, w)
                calls.append(key if key is not None else ('?',))
                shape.append('bl')
                clobber_call(key)
            continue
        op3 = (w >> 25) & 7
        rd = (w >> 12) & 0xF
        rn = (w >> 16) & 0xF
        if op3 == 0b101:                                                  # b / bl
            off = _sext24(w & 0xFFFFFF) * 4 + 8
            target = i * 4 + off
            if w & (1 << 24):
                key = call_key(i, w)
                calls.append(key if key is not None else ('?',))
                shape.append('bl')
                clobber_call(key)
                continue
            key = resolve_call(i, w)                                      # None: branch inside
            if key is not None:                                           # tail call = call + return
                org0, off0 = regs.get(0, (None, 0))
                call_this.append(off0 if org0 == 'arg0' else None)
                calls.append(key)
                shape.append('bl')
                shape.append('ret')
                flow['return'] += 1
            else:
                shape.append('b')
                if target <= i * 4:
                    flow['loop'] += 1
                elif target // 4 < n:
                    branch_regs.setdefault(target // 4, dict(regs))
            continue
        if (w & 0x0FFFFFD0) == 0x012FFF10:                                # bx / blx reg
            if w & 0x20:
                calls.append(('indirect',))
                shape.append('bl')
                clobber_call(None)
            elif w & 0xF == LR:
                flow['return'] += 1
                shape.append('ret')
            elif lr_literal is not None:                                  # call rN, "return" into lr_literal
                call_this.extend([None, None])
                calls.append(('indirect',))
                calls.append(resolve_target(lr_literal))
                shape.append('bl')
                lr_literal = None
            else:
                # "bx rN": a tail call through a register (a virtual function); the other compiler
                # may call it and return
                call_this.append(None)
                calls.append(('indirect',))
                shape.append('bl')
                shape.append('ret')
                flow['return'] += 1
            continue
        if (w & 0x0F000000) == 0x0F000000:                                # svc
            call_this.append(None)
            calls.append(('svc', w & 0xFFFFFF))
            shape.append('svc')
            continue
        if op3 == 0b100:                                                  # ldm / stm
            reglist = w & 0xFFFF
            if w & (1 << 20) and reglist & (1 << PC):
                flow['return'] += 1
                shape.append('ret')
            elif rn != SP and get(rn)[0] != 'sp':
                shape.append('ldm' if w & (1 << 20) else 'stm')
                org, base_off = get(rn)
                count = bin(reglist).count('1')
                up, pre = bool(w & (1 << 23)), bool(w & (1 << 24))
                first = (4 if pre else 0) if up else (-4 * count if pre else -4 * count + 4)
                if w & (1 << 20) and is_rconst(rn):
                    rconst_load(org, base_off + first, count)
                else:
                    for k in range(count):
                        mem.append((org, 'L' if w & (1 << 20) else 'S', 'w', base_off + first + 4 * k))
                if w & (1 << 21) and not (w & (1 << 20) and reglist & (1 << rn)):
                    regs[rn] = (org, base_off + (4 * count if up else -4 * count))
            if w & (1 << 20) and not reglist & (1 << PC):         # after a return the next code is
                for r in range(16):                                   # reached from elsewhere: keep the
                    if reglist >> r & 1:                              # registers as they were there
                        regs.pop(r, None)
            continue
        if op3 in (0b010, 0b011) and not (op3 == 0b011 and w & 0x10):     # ldr/str(b)
            load = bool(w & (1 << 20))
            width = 'b' if w & (1 << 22) else 'w'
            if rn == PC and load and op3 == 0b010:
                off = (w & 0xFFF) * (1 if w & (1 << 23) else -1)
                j = i + 2 + off // 4
                if rd == PC:
                    flow['jump_table'] += 1
                elif rd == LR and 0 <= j < n and any(
                        (words[k] & 0xFFFFFFF0) == 0xE12FFF10 and words[k] & 0xF != LR
                        for k in range(i + 1, min(n, i + 5)) if k not in pool):
                    lr_literal = words[j]                                 # "ldr lr, =f2 ; bx rX"
                elif 0 <= j < n or read_word is not None:
                    key = resolve_word(j, words[j] if 0 <= j < n else read_word(base + 4 * j))
                    if key[0] == 'rconst' and read_const is not None:
                        regs[rd] = (('r', key[1]), 0)
                        shape.append('lit')
                        continue
                    if key[0] == 'gaddr':
                        # a global: accesses through rd are compared by absolute address; which
                        # address the literal holds (the variable or the start of the file's
                        # data, as ARMCC does) is the compiler's choice
                        if j not in seen_literals:
                            consts[('data', key[1])] += 1
                        seen_literals.add(j)
                        regs[rd] = (('g', key[1]), 0)
                        shape.append('lit')
                        continue
                    # "ldr r1, =0x04xxxxxx ; mov r0, #0 ; nop": a debug log call that armlink
                    # removed (the sources leave it out), its message id is no constant; the
                    # compiler may put an instruction in between ("sub sp, sp, #n", also between
                    # the mov and the nop: "push {r4, lr}")
                    nxt = [words[k] for k in range(i + 1, min(n, i + 8)) if k not in pool][:4]
                    removed_log = rd == 1 and key[0] == 'k' and 0x04000000 <= key[1] < 0x05000000 \
                        and any(nxt[k] == 0xE3A00000 and NOP in nxt[k + 1:k + 3] for k in range(min(2, len(nxt) - 1)))
                    if j not in seen_literals and not removed_log:   # reloading a literal is the compiler's choice
                        consts[key] += 1
                    seen_literals.add(j)
                    if key[0] == 'k' and not removed_log:
                        # the value stays known: as the offset of an access it is an offset
                        # (see _access); counted once like the literal
                        regs[rd] = (('c', key[1], ('lit', j)), 0)
                        shape.append('lit')
                        continue
                regs[rd] = (new(), 0)
                shape.append('lit')
                continue
            if rd == PC and load:
                if rn == SP:
                    flow['return'] += 1
                    shape.append('ret')
                else:
                    flow['jump_table'] += 1
                continue
            _access(w, op3 == 0b010, rn, rd, load, width, False, regs, get, new, mem, shape, read_const, consts,
                    seen_rconst, offset_consts)
            continue
        if op3 == 0b000 and (w & 0x90) == 0x90 and (w >> 5) & 3:          # ldrh / ldrsb / ldrd ...
            load = bool(w & (1 << 20))
            sh = (w >> 5) & 3
            if (w & 0x0F7F0090) == 0x015F0090:
                # ldrh / ldrsh / ldrsb rX, [pc, #+-imm]: a 16 (8) bit literal (GCC passes a small
                # struct like math::Angle16 this way, ARMCC loads the word and stores the half)
                off = 8 + (((w >> 8) & 0xF) << 4 | (w & 0xF)) * (1 if w & (1 << 23) else -1)
                j = i + off // 4
                lit = words[j] if 0 <= j < n else read_word(base + 4 * j) if read_word is not None else None
                if lit is not None:
                    shift = (off % 4) * 8
                    if sh == 2:                                           # ldrsb
                        v = (lit >> shift) & 0xFF
                        v = v - 0x100 if v & 0x80 else v
                    else:
                        v = (lit >> shift) & 0xFFFF
                        if sh == 3 and v & 0x8000:                        # ldrsh
                            v -= 0x10000
                    v &= 0xFFFFFFFF
                    if (j, shift) not in seen_literals:
                        consts[('k', v)] += 1
                    seen_literals.add((j, shift))
                    regs[rd] = (('c', v, ('lit', j)), 0)
                    shape.append('lit')
                    continue
            width = {(1, 1): 'h', (1, 2): 'sb', (1, 3): 'sh', (0, 1): 'h', (0, 2): 'd', (0, 3): 'd'}[(int(load), sh)]
            is_load = load or sh == 2                                     # ldrd has L=0, sh=2
            org = get(rn)[0]
            if (width == 'd' and is_load and w & (1 << 22) and w & (1 << 24) and not w & (1 << 21)
                    and isinstance(org, tuple) and org[0] == 'pcword'):
                imm = ((w >> 8) & 0xF) << 4 | (w & 0xF)
                j = org[1] + get(rn)[1] // 4 + (imm if w & (1 << 23) else -imm) // 4
                for k in (j, j + 1):
                    if 0 <= k < n and words[k]:
                        consts[('k', words[k])] += 1
                regs[rd] = (new(), 0)
                regs[rd + 1] = (new(), 0)
                shape.append('ld')
                continue
            if width == 'd' and is_load and w & (1 << 22) and w & (1 << 24) and not w & (1 << 21) and is_rconst(rn):
                imm = ((w >> 8) & 0xF) << 4 | (w & 0xF)
                rconst_load(get(rn)[0], get(rn)[1] + (imm if w & (1 << 23) else -imm), 2)
                regs[rd] = (new(), 0)
                regs[rd + 1] = (new(), 0)
                shape.append('ld')
                continue
            _access(w, bool(w & (1 << 22)), rn, rd, is_load, width, True, regs, get, new, mem, shape,
                    offset_consts=offset_consts)
            continue
        if (w & 0x0E000E00) == 0x0C000A00 and (w & 0x01200000) == 0x01000000:  # vldr / vstr
            load = bool(w & (1 << 20))
            if rn == PC:
                off = (w & 0xFF) * 4 * (1 if w & (1 << 23) else -1)
                j = i + 2 + off // 4
                lit = words[j] if 0 <= j < n else read_word(base + 4 * j) if read_word is not None else 0
                if load and not w & 0x100 and lit:                            # 0.0 is everywhere
                    consts[('k', lit)] += 1
                shape.append('lit')
                continue
            if rn != SP and get(rn)[0] != 'sp':
                org, base_off = get(rn)
                off = (w & 0xFF) * 4 * (1 if w & (1 << 23) else -1)
                if load and is_rconst(rn):
                    # a word of a table in .rodata moved with VFP (ARMCC copies the adjustment
                    # of a member function pointer with vldr / vstr)
                    rconst_load(org, base_off + off, 2 if w & 0x100 else 1)
                else:
                    mem.append((org, 'L' if load else 'S', 'v64' if w & 0x100 else 'v32', base_off + off))
            shape.append('ld' if load else 'st')
            continue
        if (w & 0x0E000E00) == 0x0C000A00 and (w >> 21) & 0xD in (0x4, 0x5, 0x9):  # vldm / vstm ia, db!
            load = bool(w & (1 << 20))
            count = w & 0xFF                                              # words
            up, wb = bool(w & (1 << 23)), bool(w & (1 << 21))
            if rn != SP and get(rn)[0] != 'sp':
                org, base_off = get(rn)
                first = base_off if up else base_off - 4 * count
                if load and is_rconst(rn):
                    rconst_load(org, first, count)
                else:
                    for k in range(count):
                        mem.append((org, 'L' if load else 'S', 'w', first + 4 * k))
                if wb:
                    regs[rn] = (org, base_off + (4 * count if up else -4 * count))
            shape.append('ldm' if load else 'stm')
            continue
        if (w & 0x0FFF0FF0) == 0x016F0F10 and any(
                (words[k] & 0x0FFF0FF0) == 0x01A002A0 and (words[k] >> 12) & 0xF == rd and words[k] & 0xF == rd
                for k in range(i + 1, min(n, i + 4))):
            # "clz rX, rY ; lsr rX, rX, #5" (other instructions may come between): GCC's (y == 0)
            # as a value, after "sub rY, rZ, #K" or "eor rY, rZ, #K" it is (z == K); ARMCC
            # compares and moves 0 / 1
            prev_w = words[i - 1] if i > 0 and i - 1 not in pool else 0
            k = 0
            if (prev_w & 0x0FE00000) in (0x02400000, 0x02200000) and (prev_w >> 12) & 0xF == w & 0xF:
                k = _ror(prev_w & 0xFF, ((prev_w >> 8) & 0xF) * 2)
            consts[('cmp', k)] += 1
            flow['decision'] += 1
            shape.append('cmp')
            regs[rd] = (new(), 0)
            continue
        if op3 in (0b000, 0b001) and not (op3 == 0b000 and (w & 0x90) == 0x90):  # data processing
            opc = (w >> 21) & 0xF
            imm = op3 == 0b001
            val = _ror(w & 0xFF, ((w >> 8) & 0xF) * 2) if imm else None
            rm = w & 0xF
            if not imm and opc == 13 and not w & 0x10 or imm and opc == 0 and val == 1:
                # a single bit tested or read by shifting: ARMCC "lsl rX, rY, #k ; lsr(s) rX, rX, #31" and GCC
                # "lsr/asr rX, rY, #b ; and(s) rX, rX, #1" are "tst rY, #1 << b"; with flags also a small mask
                # "ands rX, rY, #1 << b" (not a general one: GCC masks values that ARMCC compares otherwise, e.g.
                # the failure bit of a result)
                # the shift is the last instruction before that writes the source register (the compilers
                # schedule up to two other instructions in between)
                src = rn if imm else rm
                prev_w = 0
                prev_i = -1
                for j in (1, 2, 3):
                    if i - j < 0 or i - j in pool:
                        break
                    cand = words[i - j]
                    if (cand & 0x0E000000) in (0x0A000000, 0x08000000) or cand >> 28 not in (0xE, w >> 28):
                        break                                       # branch, block transfer, other condition
                                                                    # (GCC: "lsreq ; andeq" both conditional)
                    if (cand & 0x0C000000) == 0x0C000000:
                        continue                                    # coprocessor (VFP)
                    is_dp = (cand & 0x0C000000) == 0 and cand & 0x0E000090 != 0x00000090
                    if is_dp and ((cand >> 21) & 0xF) in (8, 9, 10, 11):
                        continue                                    # tst teq cmp cmn
                    if (cand >> 12) & 0xF == src:
                        prev_w = cand if is_dp else 0
                        prev_i = i - j
                        break
                prev_amount, prev_kind = (prev_w >> 7) & 0x1F, (prev_w >> 5) & 3
                prev_rd = (prev_w >> 12) & 0xF
                if (prev_w & 0x0FFF0010) == 0x01A00000 and prev_amount:
                    # (ARMCC's conditional form only on a value loaded just before, "ldrbne ; lslne ; lsrne #31":
                    # "lslhi ; lsrhi #31" on a computed value is arithmetic, e.g. in a vector's growth; GCC's
                    # "lsreq ; andeq #1" is a conditional bit read)
                    loaded = prev_w >> 28 == 0xE or any(
                        k >= 0 and k not in pool and (words[k] >> 12) & 0xF == (prev_w & 0xF)
                        and ((words[k] & 0x0C100000) == 0x04100000
                             or (words[k] & 0x0E100090) == 0x00100090 and words[k] & 0x60)
                        for k in (prev_i - 1, prev_i - 2))
                    if (not imm and (w >> 5) & 3 == 1 and (w >> 7) & 0x1F == 31 and prev_kind == 0
                            and prev_rd == rm and loaded):
                        consts[('cmp', 1 << (31 - prev_amount))] += 1
                    elif imm and prev_kind in (1, 2) and prev_rd == rn:
                        consts[('cmp', 1 << prev_amount)] += 1
            if (w >> 20) & 1 and imm and opc == 0 and 1 < val < 0x10000 and not val & (val - 1):
                consts[('cmp', val)] += 1
            elif (imm and opc == 0 and 1 < val < 0x80000000 and not val & (val - 1)
                    and val not in (0x80, 0x8000)):
                # ARMCC reads a bit as "and rX, rY, #1 << b ; lsr rX, rX, #b" (GCC: "lsr ; and #1", above; not the
                # top bit of a byte or a halfword, which GCC reads with the shift alone); ARMCC may schedule up to
                # four other instructions in between (three "and" first, then the three "lsr"); GCC also tests a
                # bit as "and rX, rY, #1 << b ; ... ; cmp rX, #0"
                rd = (w >> 12) & 0xF
                for j in (1, 2, 3, 4, 5):
                    if i + j >= n or i + j in pool:
                        break
                    next_w = words[i + j]
                    if (next_w & 0x0FEF0070) == 0x01A00020 and (next_w >> 12) & 0xF == rd and next_w & 0xF == rd:
                        if 1 << ((next_w >> 7) & 0x1F) == val:
                            consts[('cmp', val)] += 1
                        break
                    if (next_w & 0x0FFFFFFF) == (0x03500000 | rd << 16):
                        consts[('cmp', val)] += 1
                        break
                    # (a conditional instruction in between is fine unless it writes the register)
                    if ((next_w & 0x0E000000) in (0x0A000000, 0x08000000) or next_w >> 28 == 0xF
                            or (next_w & 0x0C000000) in (0, 0x04000000) and (next_w >> 12) & 0xF == rd):
                        break
            if (not imm and opc == 13 and (w >> 20) & 1 and not w & 0x10 and not (w >> 5) & 3 and (w >> 7) & 0x1F
                    and i + 1 < n and i + 1 not in pool and (words[i + 1] & 0x0F000000) == 0x0A000000
                    and words[i + 1] >> 28 in (4, 5)
                    and any(i - j >= 0 and i - j not in pool and ((words[i - j] & 0x0C100000) == 0x04100000
                                 or (words[i - j] & 0x0E100090) == 0x00100090 and words[i - j] & 0x60)
                            and (words[i - j] >> 12) & 0xF == rm for j in (1, 2, 3))):
                # "lsls rX, rY, #k ; bmi/bpl" on a value loaded just before: bit 31 - k (not on a computed value:
                # ARMCC's unrolled copy loops test the count like that)
                consts[('cmp', 1 << (31 - ((w >> 7) & 0x1F)))] += 1
            if opc in (8, 9, 10, 11):                                     # tst teq cmp cmn
                shape.append('cmp')
                flags_set = True
                if imm:
                    consts[('cmp', val if opc != 11 else (-val) & 0xFFFFFFFF)] += 1
                continue
            if (imm and rn == PC and opc == 4 and val % 4 == 0 and i + 2 + val // 4 in pool
                    and any((u & 0x0E1000F0) == 0x000000D0 and (u >> 16) & 0xF == rd
                            for u in words[i + 1:i + 4])):
                # add rX, pc, #imm to a 64 bit constant behind the code (GCC; ldrd reads it): the
                # register holds the pool index, the ldrd below counts the words as constants
                regs[rd] = (('pcword', i + 2 + val // 4), 0)
                shape.append('lit')
                continue
            if resolve_address is not None and imm and rn == PC and opc in (2, 4):   # sub / add rX, pc, #imm
                key = resolve_address(base + i * 4 + 8 + (val if opc == 4 else -val))
                if key is not None:
                    consts[key] += 1
                    regs[rd] = (new(), 0)
                    shape.append('lit')
                    continue
            shape.append('dp')
            if opc == 12 and imm:
                ors[val] += 1                                             # orr rd, rn, #imm (see _orr_consts)
            if w & (1 << 20):                                             # movs / subs ...
                flags_set = True
            if rd == PC:                                                  # addls pc,pc,r0,lsl #2 / mov pc,lr
                if opc == 13 and not imm and rm == LR:
                    flow['return'] += 1
                else:
                    flow['jump_table'] += 1
                continue
            if rd == SP:
                continue
            if rn == SP and opc in (2, 4):                                # add rX, sp, #n: a stack address
                regs[rd] = ('sp', 0)
                continue
            if opc == 13 and imm and val == 0 and cond != COND_AL and rd in regs:
                continue                                                  # moveq rX, #0: keep addne's pointer
            if opc == 13:                                                 # mov
                if imm:
                    if val:                                               # 0 is everywhere and compiler dependent
                        consts[('k', val)] += 1
                        regs[rd] = (('c', val, new()), 0)
                    else:
                        regs[rd] = (new(), 0)
                elif (w >> 4) & 0xFF == 0:
                    regs[rd] = ('sp', 0) if rm == SP else get(rm)
                else:
                    regs[rd] = (new(), 0)
            elif opc == 15 and imm:                                       # mvn
                consts[('k', ~val & 0xFFFFFFFF)] += 1
                regs[rd] = (new(), 0)
            elif opc in (4, 2) and imm:                                   # add / sub imm
                org, o = get(rn)
                if opc == 4 and is_rconst(rn):
                    # ARMCC addresses a string behind a table in .rodata from the table's literal
                    # (the step name behind the step table: "add r1, r2, #32")
                    key = resolve_word(None, org[1] + o + val)
                    if key[0] == 'str' and key[1]:
                        consts[key] += 1
                        regs[rd] = (new(), 0)
                        continue
                regs[rd] = (org, o + (val if opc == 4 else -val))
            elif opc in (2, 4) and not imm and not w & 0xFF0 and rn != rm and \
                    _used_as_base(words, i, n, pool, rd) and \
                    (cofs := _reg_const_offset(get, rn, rm, opc, call_returns)) is not None:
                # "ldr r1, =0xFFF1D0AC ; sub r2, r0, r1": ARMCC forms a large member offset (+0xE2F54)
                # in a register and adds or subtracts it, GCC adds it to the pointer (see _access)
                org_b, off_b, value, vorg = cofs
                offset_consts[vorg[2]] = ('k', vorg[1])
                regs[rd] = (org_b, off_b + value)
            elif opc == 4 and not imm and rn == rm:
                regs[rd] = (new(), 0)                                     # add r1, r1, r1, lsl #1: a multiplication
            elif opc == 4 and not imm and not w & 0xFF0 and PC in (rn, rm) and \
                    isinstance(get(rm if rn == PC else rn)[0], tuple) and get(rm if rn == PC else rn)[0][0] == 'g':
                # ARMCC's position independent addressing (the C library): "ldr rX, =offset; add rY, pc, rX",
                # the offset literal is already the address
                regs[rd] = get(rm if rn == PC else rn)
            elif opc == 4 and not imm and (w >> 4) & 0x9 != 0x9:            # add rd, rn, rm (lsl #n): &array[i]
                array = get(rn)
                # GCC adds a constant offset to the index before scaling it ((i + K) << 2, then
                # the base), ARMCC after it: K << 2 belongs to the offset. Small K are the next
                # elements of a loop that ARMCC unrolled (i + 1): that loop is seen at its first
                # element, like the rolled one
                idx_org, idx_off = get(rm)
                k = 0
                if idx_off > 3 and not w & 0x70 and isinstance(idx_org, tuple) and idx_org[0] == 'v':
                    k = idx_off << ((w >> 7) & 31)
                if isinstance(array[0], tuple) and array[0][0] == 'g' or \
                        isinstance(array[0], str) and array[0].startswith('arg'):
                    # an array of a global or behind an argument: compared like its first element
                    # (a loop with a pointer that moves on is seen at its first element, too)
                    regs[rd] = (array[0], array[1] + k)
                else:
                    # an array elsewhere: seen from a fresh base, with an offset added to the
                    # base before (ARMCC: "add r1, r0, #4; add r1, r1, r4, lsl #1; strh [r1, #36]")
                    base_off = array[1] if isinstance(array[0], tuple) and array[0][0] == 'v' else 0
                    regs[rd] = (('idx', fresh[0] + 1), base_off + k)
                    fresh[0] += 1
            else:
                regs[rd] = (new(), 0)
            continue
        if (w & 0x0FF00FFF) == 0x01900F9F or (w & 0x0FF00FF0) == 0x01800F90:   # ldrex / strex
            load = bool(w & (1 << 20))
            org, base_off = get(rn)
            mem.append((org, 'L' if load else 'S', 'x', base_off))
            regs[rd] = (new(), 0)                                         # loaded value / strex status
            shape.append('atomic')
            continue
        if (w & 0x0FB00FF0) == 0x01000090:                                # swp
            shape.append('atomic')
            continue
        if (w & 0x0FFFFFFF) == 0x0EF1FA10:                                # vmrs APSR_nzcv, fpscr
            shape.append('cmp')
            flags_set = True
            continue
        shape.append('other')
        if (w & 0x0F000010) == 0x0E000000:                                # vfp data processing
            continue
        if (w & 0x0FC000F0) == 0x00000090:                                # mul / mla: Rd in bits 16-19
            dst = (w >> 16) & 0xF                                         # (bits 12-15 are 0 or the addend)
            if w & (1 << 21):
                # mla rd, rn, rs, ra = &ra[rn * rs] (ARMCC indexes rows this way): like add rd, ra, rm
                array = get(rd)
                if isinstance(array[0], tuple) and array[0][0] == 'g' or \
                        isinstance(array[0], str) and array[0].startswith('arg'):
                    regs[dst] = (array[0], array[1])
                else:
                    base_off = array[1] if isinstance(array[0], tuple) and array[0][0] == 'v' else 0
                    regs[dst] = (('idx', fresh[0] + 1), base_off)
                    fresh[0] += 1
            else:
                regs.pop(dst, None)
            continue
        if (w & 0x0F8000F0) == 0x00800090:                                # umull / smull / umlal / smlal
            regs.pop((w >> 16) & 0xF, None)
            regs.pop(rd, None)
            continue
        if rd != PC:
            regs.pop(rd, None)

    if fallthrough:
        call_this.append(None)
        calls.append(next_key)
        flow['return'] += 1
    # returns, early or not, are the compiler's business (and noreturn calls have none); a
    # backward branch without condition is block placement (ARMCC puts rare paths at the end and
    # jumps back, GCC tests loops at the top): the condition of a loop is a decision anyway
    flow.pop('return', None)
    flow.pop('loop', None)
    # how often a constant is materialized, and compares with 0 (cmp / subs / tst / lsrs), too
    consts.subtract(dropped)
    consts.subtract(Counter(offset_consts.values()))
    consts = +consts
    for k in list(consts):
        if k == ('cmp', 0):
            consts[('cmp0',)] += consts.pop(k)
        elif k[0] == 'k':
            consts[k] = 1
    return {'calls': calls, 'call_this': call_this, 'mem': _mem_features(mem),
            'mem_this': _mem_features([m for m in mem if m[0] == 'arg0']),
            'consts': consts, 'flow': flow, 'shape': shape, 'orr': ors}


def _mem_features(raw):
    """(origin, L/S, width, offset) -> Counter of (L/S, width, offset). Offsets from the arguments
    (this) stay as they are. A pointer the function computed itself can be addressed from a
    different point by another compiler (GCC: "start = paramCopy - 24" and then [paramCopy, #-24]):
    if such an origin has negative offsets, they are shifted so that the lowest is 0."""
    lowest = {}
    for org, _, _, off in raw:
        if isinstance(off, int) and not (isinstance(org, str) and org.startswith('arg')) \
                and not (isinstance(org, tuple) and org[0] == 'g'):
            lowest[org] = min(lowest.get(org, 0), off)
    out = Counter()
    for org, sign, width, off in raw:
        if width in ('v32', 'v64'):
            width = 'w' if width == 'v32' else 'd'    # a float in s0 or in r0 is the compiler's choice
        if width == 'sb':
            width = 'b'                    # ARMCC loads bool with ldrsb, GCC with ldrb
        if isinstance(org, tuple) and org[0] == 'g' and isinstance(off, int):
            out[(sign, width, ('g', org[1] + off))] = 1     # a global, by its address
            continue
        if isinstance(off, int) and lowest.get(org, 0) < 0:
            off -= lowest[org]
        if isinstance(org, tuple) and org[0] == 'idx' and isinstance(off, int):
            off = 'reg' if off == 0 else f'reg+0x{off:X}'
        # a set: whether a store sits in one merged block or in both branches is the compiler's choice
        out[(sign, width, off)] = 1
    return out


def _used_as_base(words, i, n, pool, rd):
    """whether rd is the base register of a load or store among the next instructions (before it
    is written again or a branch comes)"""
    for k in range(i + 1, min(n, i + 6)):
        if k in pool:
            continue
        u = words[k]
        if (u & 0x0C000000) == 0x04000000 and (u >> 16) & 0xF == rd:                 # ldr / str
            return True
        if (u & 0x0E000090) == 0x00000090 and u & 0x60 and (u >> 16) & 0xF == rd:  # ldrh / strh / ldrsb ...
            return True
        if (u & 0x0F000000) == 0x0B000000 and u >> 28 == 0xE and 4 <= rd <= 11:
            continue                                                              # bl: r4..r11 survive it
        if (u & 0x0E000000) == 0x0A000000 or (u >> 12) & 0xF == rd:               # b / bl, or rd written
            return False
    return False


def _reg_const_offset(get, rn, rm, opc, call_returns=()):
    """add / sub rd, rn, rm with a known constant (a literal) in one register and a pointer in the
    other: (pointer origin, its offset, the constant offset, the constant's origin) if the result
    is a member of an object up to 1 MB, else None"""
    pairs = ((rm, rn),) if opc == 2 else ((rm, rn), (rn, rm))
    for value_reg, base_reg in pairs:
        vorg = get(value_reg)[0]
        borg, boff = get(base_reg)
        # (only a literal: a constant made by mov is a value; and only offsets that no immediate
        # offset of a load can hold)
        if not (isinstance(vorg, tuple) and vorg[0] == 'c' and isinstance(vorg[2], tuple) and vorg[2][0] == 'lit'):
            continue
        value = vorg[1] if opc == 4 else (-vorg[1]) & 0xFFFFFFFF
        # (only straight from an argument: the offsets of pointers the function moved itself are
        # not tracked well enough, e.g. NetGameMgr::NetGameMgr got worse)
        # (or the pointer a call returned, e.g. "GetGardenData() + 0x6214E")
        from_arg = isinstance(borg, str) and borg.startswith('arg')
        if not 0x1000 <= value < 0x100000 or boff != 0 or not (from_arg or borg in call_returns):
            continue
        return borg, boff, value, vorg
    return None


def _access(w, is_imm, rn, rd, load, width, misc, regs, get, new, mem, shape, read_const=None, consts=None,
            seen_consts=None, offset_consts=None):
    """record one ldr/str style access"""
    if misc:
        imm = ((w >> 8) & 0xF) << 4 | (w & 0xF) if is_imm else None
    else:
        imm = (w & 0xFFF) if is_imm else None
    if imm is not None and not w & (1 << 23):
        imm = -imm
    if imm is None and offset_consts is not None and (misc or (w >> 4) & 0xFF == 0) and w & (1 << 24) \
            and not w & (1 << 21):
        # "ldr rX, =0x1210 ; ldr r0, [rX, r4]": ARMCC puts a large member offset into a register,
        # GCC adds it to the pointer; an offset like the immediate one (either register may hold it)
        rm = w & 0xF
        for value_reg, base_reg in ((rm, rn), (rn, rm)):
            vorg = get(value_reg)[0]
            borg = get(base_reg)[0]
            # (objects up to 1 MB, e.g. TalkInsert +0x11CD0; addresses of the binary start at 0x100000)
            if isinstance(vorg, tuple) and vorg[0] == 'c' and vorg[1] < 0x100000 and \
                    not (isinstance(borg, tuple) and borg[0] == 'c') and borg != 'sp' and base_reg != 15:
                value = vorg[1] if w & (1 << 23) or value_reg == rn else -vorg[1]
                offset_consts[vorg[2]] = ('k', vorg[1])
                rn = base_reg
                imm = value
                break
    pre = bool(w & (1 << 24))
    wb = bool(w & (1 << 21)) or not pre
    sign = 'S' if not load else 'L'
    if rn == SP or get(rn)[0] == 'sp':
        shape.append('ld' if load else 'st')
        if load:
            regs.pop(rd, None)
        return
    org, base_off = get(rn)
    if isinstance(org, tuple) and org[0] == 'r' and load and imm is not None and width == 'w' and pre:
        address = org[1] + base_off + imm
        value = read_const(address)
        # a feature tuple (e.g. a pointer to a string), or the plain word; like a literal, a
        # word loaded again from the same place counts once
        key = value if isinstance(value, tuple) else ('k', value)
        if key != ('k', 0) and (seen_consts is None or address not in seen_consts):
            consts[key] += 1
        if seen_consts is not None:
            seen_consts.add(address)
        regs[rd] = (new(), 0)
        shape.append('ld')
        return
    if imm is None:
        k = 0
        if not misc and pre and (w >> 7) & 31 and not w & 0x60:
            # "add r1, r1, #80; str r0, [r3, r1, lsl #2]": GCC adds a constant to the index before
            # scaling it (see the add rd, rn, rm case), ARMCC to the base: (K << n) belongs to the offset
            idx_org, idx_off = get(w & 0xF)
            if idx_off > 3 and (isinstance(idx_org, tuple) and idx_org[0] == 'v' or
                                isinstance(idx_org, str) and idx_org.startswith('arg')):
                k = idx_off << ((w >> 7) & 31)
        if isinstance(org, tuple) and org[0] == 'g' or isinstance(org, str) and org.startswith('arg'):
            # array[i] of a global or behind an argument: like its first element (as a pointer
            # that moves through the array is seen)
            mem.append((org, sign, width, base_off + k))
        else:
            mem.append((org, sign, width, 'reg'))
    else:
        mem.append((org, sign, width, base_off + (imm if pre else 0)))
        if wb:
            regs[rn] = (org, base_off + imm)
    if load:
        regs[rd] = (new(), 0)
        if width == 'd':
            regs[rd + 1] = (new(), 0)
    shape.append('ld' if load else 'st')


def _multiset(a, b):
    a, b = Counter(a), Counter(b)
    if not a and not b:
        return None
    keys = set(a) | set(b)
    return sum(min(a[k], b[k]) for k in keys) / sum(max(a[k], b[k]) for k in keys)


def _s32(v):
    return v - (1 << 32) if v & 0x80000000 else v


def _near(a, b):
    """compare constants a compiler may rewrite into each other: x > 1 <-> x >= 2 <-> -x < -1"""
    a, b = _s32(a), _s32(b)
    return abs(abs(a) - abs(b)) <= 1


def _near_cmp(a, b):
    """pairs of leftover compare constants of both sides that are near each other; a compare
    with 0 (kept apart as ('cmp0',), see extract) can stand for 1 or -1 (x + 1 == 1, i < 1)"""
    a, b = Counter(a), Counter(b)
    left_a = [f for f, k in (a - b).items() for _ in range(k) if f[0] == 'cmp']
    left_b = [f for f, k in (b - a).items() for _ in range(k) if f[0] == 'cmp']
    zeros_a, zeros_b = a[('cmp0',)], b[('cmp0',)]
    pairs = []
    for fa in list(left_a):
        fb = next((x for x in left_b if _near(fa[1], x[1])), None)
        if fb is not None:
            pairs.append((fa, fb))
            left_a.remove(fa)
            left_b.remove(fb)
    # literal constants a little apart: the compiler folded an addition into the constant
    left_ka = [f for f, k in (a - b).items() for _ in range(k) if f[0] == 'k']
    left_kb = [f for f, k in (b - a).items() for _ in range(k) if f[0] == 'k']
    for fa in left_ka:
        fb = next((x for x in left_kb if 0 < abs(_s32(fa[1]) - _s32(x[1])) <= 0x100), None)
        if fb is not None:
            pairs.append((fa, fb))
            left_kb.remove(fb)
    for fa in left_a:
        if zeros_b and abs(_s32(fa[1])) <= 1:
            zeros_b -= 1
            pairs.append((fa, ('cmp0',)))
    for fb in left_b:
        if zeros_a and abs(_s32(fb[1])) <= 1:
            zeros_a -= 1
            pairs.append((('cmp0',), fb))
    return pairs


def ignore_dtor_vptr(mine, theirs):
    """A destructor of GCC stores the vptr of its class before the base destructors run; ARMCC
    leaves that out when nothing virtual is called. Such a store (+0 with a vtable address) is
    dropped when only one side has it. The same for the store of a base class's vptr when the
    base destructor is inlined (GCC keeps it after the body, ARMCC leaves it out): when both
    sides store the same vptr and one side has another vtable as well, that one is dropped.
    With virtual bases GCC stores several vptrs (+0, +4, ...) taken from the VTT (the VTT and
    construction vtables count as vtables, see check.py): the stores of the first words that
    only one side has are dropped, at most one per vtable literal."""
    def is_vtable(k):
        return k[0] == 'addr' or k[0] == 'name' and k[1].endswith('::vtable')

    for x, y in ((mine, theirs), (theirs, mine)):
        vptrs = [k for k in x['consts'] if is_vtable(k) and not y['consts'][k]]
        if not vptrs:
            continue
        stores = sorted((k for k in x['mem'] if k[0] == 'S' and k[1] == 'w' and isinstance(k[2], int)
                         and 0 <= k[2] < 0x10 and k[2] % 4 == 0 and not y['mem'][k]), key=lambda k: k[2])
        if ('S', 'w', 0) in stores:
            for k in stores[:sum(x['consts'][k] for k in vptrs)]:
                del x['mem'][k]
            for k in vptrs:
                del x['consts'][k]
        elif x['mem'][('S', 'w', 0)] and any(is_vtable(k) and x['consts'][k] for k in y['consts']):
            for k in stores[:sum(x['consts'][k] for k in vptrs)]:
                del x['mem'][k]
            for k in vptrs:
                del x['consts'][k]


def _data_literals(a, b):
    """('data', w): a literal in the data range. If the other side has the constant w instead, it
    was a constant after all (IPC descriptors like 0x00A00002 fall into .bss); else only the fact
    that a global is addressed counts, not which address the literal holds"""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in [f for f in x if f[0] == 'data' and len(f) == 2]:
            n = x.pop(f)
            k = min(n, y[('k', f[1])])
            if k:
                x[('k', f[1])] += k
            if n - k:
                x[('data',)] += n - k
    # how many literals address globals is the compiler's choice (ARMCC: one base for the
    # variables of a file, GCC: one per variable); the accesses are compared by address in mem
    for x in (a, b):
        if x[('data',)] > 1:
            x[('data',)] = 1
    return a, b


def _fn_literals(a, b):
    """('fn', w) on one side and the constant w on the other: a constant that happens to be the
    address of a function (the heap size 0x1A3200 of HeapInit), when the other side does not
    address that function"""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in [f for f in x if f[0] == 'fn' and len(f) == 2 and isinstance(f[1], int)]:
            k = min(x[f] - y[f], y[('k', f[1])] - x[('k', f[1])])
            if k > 0:
                x[f] -= k
                x[('k', f[1])] += k
    return +a, +b


def _cmp_literal(a, b):
    """'cmp K' on one side and a literal K on the other are the same constant: whether it fits
    into the compare depends on the compiler (ARMCC compares a float with 1.0f as an integer)"""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in list(x):
            if f[0] == 'cmp' and x[f] > y[f] and y[('k', f[1])] > x[('k', f[1])]:
                x[f] -= 1
                x[('k', f[1])] += 1
    return +a, +b


def _range_checks(a, b):
    """x < lo || x > hi is compiled as one compare (x - lo) > (hi - lo) by GCC: a 'cmp v' on one
    side and 'cmp lo' + 'cmp hi' on the other with hi - lo = v (+-1 for < / <=) are the same
    check"""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in [f for f in x if f[0] == 'cmp']:
            if x[f] <= y[f]:
                continue
            v = f[1]
            left = [g[1] for g in y if g[0] == 'cmp' and y[g] > x[g]]
            pair = next(((lo, hi) for lo in left for hi in left
                         if hi > lo and abs((hi - lo) - v) <= 1), None)
            if pair:
                lo, hi = pair
                y[('cmp', lo)] -= 1
                y[('cmp', hi)] -= 1
                y[f] += 1
    return +a, +b


def _result_checks(a, b):
    """Checks of an nn::Result's module and description (bits 10-17 and 0-9): ARMCC extracts and
    compares them one by one ('cmp 17', 'cmp 111'), GCC masks the value and compares it with the
    module and description in place, the failure bit included (literal 0x8000446F or 0x446F), or
    the module alone (cmp 0x4400). Such a constant counts as the separate compares."""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in list(x - y):
            if f[0] not in ('k', 'cmp') or not isinstance(f[1], int):
                continue
            v = f[1]
            if f[0] == 'cmp' and v and not v & ~0x07E00000:
                # the summary (bits 21-26) compared in place
                want = ('cmp', v >> 21)
                if (y - x)[want] > 0:
                    x[f] -= 1
                    x[want] += 1
                continue
            if v & 0x7FFC0000:
                continue
            module, desc = (v >> 10) & 0xFF, v & 0x3FF
            if not module:
                continue
            want = [('cmp', module)] + ([('cmp', desc)] if desc else [])
            have = y - x
            if all(have[w] > 0 for w in want) and (desc or f[0] == 'cmp'):
                for _ in range(x[f] - y[f]):
                    if not all((y - x)[w] > 0 for w in want):
                        break
                    x[f] -= 1
                    for w in want:
                        x[w] += 1
    return +a, +b


@functools.lru_cache(maxsize=None)
def _division_kind(v):
    """the divisor d (3 to 255) whose constant division v belongs to, and what it is:
    'magic' (rounded up 2^(32+s) / d, the multiply-high of x / d), 'inverse' (d * v = 1 modulo
    2^32, GCC's test of x % d == 0), 'limit' (0xFFFFFFFF / d, the bound of that test), 'neg'
    (-d, ARMCC's x - (x / d) * d with mla); None for other values"""
    out = []
    for d in range(3, 256):
        if d & (d - 1) == 0:
            continue                                  # powers of two are shifts
        if d & 1 and (d * v) & 0xFFFFFFFF == 1:
            out.append((d, 'inverse'))
        if v == 0xFFFFFFFF // d:
            out.append((d, 'limit'))
        if v == (-d) & 0xFFFFFFFF:
            out.append((d, 'neg'))
        for sh in range(0, 9):
            # rounded up, or rounded down with "umlal" adding the multiplier once more (with a
            # shift: without, that is the bound 0xFFFFFFFF / d)
            if (v == -(-(1 << (32 + sh)) // d) or sh and v == (1 << (32 + sh)) // d) and v < (1 << 32):
                out.append((d, 'magic'))
                break
    return tuple(out)


def _division_consts(a, b):
    """A division or remainder by a constant: ARMCC multiplies with the rounded reciprocal (and
    -d for the remainder), GCC tests x % d == 0 with the modular inverse and the bound
    0xFFFFFFFF / d (for some d the inverse and the reciprocal are the same value). The helper
    constants (-d, the bound) of a divisor that the side divides by are dropped; a reciprocal or
    inverse left over on one side counts as the same as one of the same divisor on the other."""
    a, b = Counter(a), Counter(b)

    def mains(x):
        out = set()
        for f in x:
            if f[0] == 'k':
                out.update(d for d, kind in _division_kind(f[1]) if kind in ('magic', 'inverse'))
        return out

    ma, mb = mains(a), mains(b)
    for x, y, mx in ((a, b, ma), (b, a, mb)):
        for f in list(x - y):
            if f[0] == 'k' and any(kind in ('limit', 'neg') and d in mx for d, kind in _division_kind(f[1])):
                x[f] -= x[f] - y[f]
    # GCC may build the inverse with shifts and adds: then only its bound 0xFFFFFFFF / d is left
    left_a = {f: [d for d, kind in _division_kind(f[1]) if kind in ('magic', 'inverse', 'limit')]
              for f in a - b if f[0] == 'k'}
    left_b = {f: [d for d, kind in _division_kind(f[1]) if kind in ('magic', 'inverse', 'limit')]
              for f in b - a if f[0] == 'k'}
    for fa, das in left_a.items():
        for fb, dbs in list(left_b.items()):
            common = set(das) & set(dbs)
            if common:
                d = min(common)
                a[fa] -= 1
                b[fb] -= 1
                a[('div', d)] += 1
                b[('div', d)] += 1
                del left_b[fb]
                break
    return +a, +b


def _halfword_consts(a, b):
    """A value for a 16 bit store only needs its low half: GCC makes 0x7FFF as mvn #0x8000
    (0xFFFF7FFF) where ARMCC loads 0x7FFF. Such a pair counts as the same constant."""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in list(x - y):
            if f[0] == 'k' and f[1] >= 0xFFFF0000:
                low = ('k', f[1] & 0xFFFF)
                if (y - x)[low] > 0:
                    x[f] -= 1
                    x[low] += 1
    return +a, +b


def _product_consts(a, b):
    """A product of two constants: ARMCC multiplies 64 bit values at run time (e.g. a TimeSpan of
    10 ms: 10 and 1000000 with umull), GCC folds the product into one literal (10000000). Two
    constants on one side whose product is a constant only the other side has count as that one."""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        only_x = [f[1] for f in x - y if f[0] == 'k']
        only_y = {f[1] for f in y - x if f[0] == 'k'}
        done = False
        for p in sorted(only_y):
            for i, u in enumerate(only_x):
                for v in only_x[i + 1:]:
                    if u > 1 and v > 1 and u * v == p and x[('k', u)] and x[('k', v)]:
                        x[('k', u)] -= 1
                        x[('k', v)] -= 1
                        x[('k', p)] += 1
                        done = True
                        break
                if done:
                    break
            if done:
                break
    return +a, +b


def _scaled_consts(a, b):
    """An element size: ARMCC multiplies an index by the size in words (mul #219) and shifts the
    product into the address (lsl #2), GCC multiplies by the size in bytes (#876). A constant left
    over on one side that is 2, 4 or 8 times one left over on the other side counts as that one
    (only sizes that are no power of two and at least 16, so that masks and counts do not pair)."""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in list(x - y):
            if f[0] != 'k' or not isinstance(f[1], int):
                continue
            u = f[1]
            if u < 16 or u & (u - 1) == 0 or x[f] <= y[f]:
                continue
            for shift in (2, 1, 3):
                g = ('k', u << shift)
                if y[g] > x[g]:
                    y[g] -= 1
                    y[f] += 1
                    break
    return +a, +b


def _orr_consts(a, b, ors_a, ors_b):
    """How a compiler makes a constant it ORs in (IPC descriptors like (size << 14) | 0x402):
    ARMCC loads 0xC with mov and ORs the register, GCC ORs the immediate; ARMCC loads 0x400 and
    ORs #2, GCC loads 0x402. A constant left over on one side counts as the same if the other side
    ORs it as an immediate, or has a constant that with one of its orr immediates makes it."""
    a, b = Counter(a), Counter(b)
    for x, y, ors_y in ((a, b, ors_b), (b, a, ors_a)):
        for f in list(x - y):
            if f[0] != 'k':
                continue
            if ors_y[f[1]]:
                y[f] += 1
                continue
            for g in list(y - x):
                if g[0] == 'k' and any(g[1] | o == f[1] and not g[1] & o for o in ors_y):
                    y[g] -= 1
                    y[f] += 1
                    break
    return +a, +b


def _consts(a, b, ors_a=None, ors_b=None):
    if ors_a is not None and ors_b is not None:
        a, b = _orr_consts(a, b, ors_a, ors_b)
    a, b = _range_checks(*_result_checks(*_cmp_literal(*_fn_literals(*_data_literals(*_division_consts(*_halfword_consts(a, b)))))))
    a, b = _product_consts(a, b)
    a, b = _scaled_consts(a, b)
    pairs = _near_cmp(a, b)
    # compares with 0 only count when they stand in for another compare
    a.pop(('cmp0',), None)
    b.pop(('cmp0',), None)
    zero_pairs = sum(1 for fa, fb in pairs if ('cmp0',) in (fa, fb))
    if not a and not b:
        return None
    keys = set(a) | set(b)
    same = sum(min(a[k], b[k]) for k in keys)
    total = sum(max(a[k], b[k]) for k in keys)
    near = len(pairs) - zero_pairs
    # a near pair counts half and occupies one slot instead of two; a pair with a compare with 0
    # counts half of its one slot
    return (same + 0.5 * near + 0.5 * zero_pairs) / (total - near)


# one wide access = these narrow ones (strh = 2 x strb, str = 2 x strh or 4 x strb,
# strd / ldrd = 2 x str)
_PARTS = {'h': [('b', 2, 1)], 'w': [('h', 2, 2), ('b', 4, 1)], 'd': [('w', 2, 4)]}


def _split_wide(a, b):
    """Compilers merge or split neighbouring accesses (GCC: two strb of constants -> one strh;
    ARMCC: two str -> strd). Where one side has a wide access and the other side has exactly
    the narrow ones instead, count the wide one as those."""
    a, b = Counter(a), Counter(b)
    for _ in range(3):                                   # d -> w -> h -> b
        changed = False
        for x, y in ((a, b), (b, a)):
            for f in list(x):
                sign, width, off = f
                is_global = isinstance(off, tuple) and off[0] == 'g'
                if width not in _PARTS or not (isinstance(off, int) or is_global) or x[f] <= y[f] or x[f] == 0:
                    continue
                for part, count, size in _PARTS[width]:
                    if is_global:
                        pieces = [(sign, part, ('g', off[1] + k * size)) for k in range(count)]
                    else:
                        pieces = [(sign, part, off + k * size) for k in range(count)]
                    if all(y[p] for p in pieces):
                        x[f] -= 1
                        for p in pieces:
                            x[p] = max(x[p], 1)
                        changed = True
                        break
            x += Counter()                               # drop zero counts
        if not changed:
            break
    a, b = _tiled(+a, +b)
    return _bitfields(*_forwarded(a, b))


def _tiled(a, b):
    """A wide access on one side, narrower ones of mixed widths on the other side that cover all
    of its bytes (ARMCC: one str for a bool, a u8 and a u16 next to each other; GCC: strb, strb,
    strh): the narrow ones count as the wide one."""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in list(x):
            if x[f] <= y[f] or not _span(f):
                continue
            base, start, end = _span(f)
            # parts the other side has as well may help to cover (the byte of a field that both
            # store once more afterwards), only the unmatched ones are taken
            parts = [g for g in y if g[0] == f[0] and y[g] > 0 and _span(g) and _span(g)[0] == base
                     and start <= _span(g)[1] and _span(g)[2] <= end and _WIDTH[g[1]] < _WIDTH[f[1]]]
            covered = set()
            for g in parts:
                covered.update(range(_span(g)[1], _span(g)[2]))
            unmatched = [g for g in parts if y[g] > x[g]]
            if len(parts) > 1 and unmatched and covered == set(range(start, end)):
                for g in unmatched:
                    y[g] -= 1
                y[f] += 1
    return +a, +b


def _bitfields(a, b):
    """A bit field updated in place (load, mask, store at the same place): ARMCC accesses the
    whole container (ldrh / strh), GCC only the byte that holds the field. Where one side loads
    and stores the container and the other side loads and stores a narrower part of it instead,
    they count as the same."""
    a, b = Counter(a), Counter(b)
    for x, y in ((a, b), (b, a)):
        for f in list(x):
            sign, width, off = f
            load = ('L', width, off)
            if sign != 'S' or not _span(f) or x[f] <= y[f] or x[load] <= y[load]:
                continue
            base, start, end = _span(f)
            for g in list(y):
                gsign, gwidth, goff = g
                gload = ('L', gwidth, goff)
                if gsign != 'S' or not _span(g) or y[g] <= x[g] or y[gload] <= x[gload]:
                    continue
                gbase, gstart, gend = _span(g)
                if gbase == base and start <= gstart and gend <= end and _WIDTH[gwidth] < _WIDTH[width]:
                    y[g] -= 1
                    y[gload] -= 1
                    y[f] += 1
                    y[load] += 1
                    break
    return +a, +b


_WIDTH = {'b': 1, 'h': 2, 'sh': 2, 'w': 4, 'd': 8}


def _span(f):
    """(base, first byte, end) of an access with a known offset, else None"""
    sign, width, off = f
    if width not in _WIDTH:
        return None
    if isinstance(off, int):
        return None, off, off + _WIDTH[width]
    if isinstance(off, tuple) and off[0] == 'g':
        return 'g', off[1], off[1] + _WIDTH[width]
    return None


def _forwarded(a, b):
    """Accesses on one side only whose bytes a store of both sides covers: a load there takes
    the stored value (ARMCC reloads a member after a store to another one, GCC forwards it), a
    narrower store there was merged into the wider one by the other compiler (ARMCC: memcpy, then
    XOR of the halfwords in memory; GCC: XOR in registers, one store). They are left out."""
    a, b = Counter(a), Counter(b)
    common = [f for f in a if f[0] == 'S' and b[f] and _span(f)]
    for x, y in ((a, b), (b, a)):
        for f in list(x):
            if y[f] or not _span(f):
                continue
            base, start, end = _span(f)
            for g in common:
                gbase, gstart, gend = _span(g)
                if g != f and gbase == base and gstart <= start and end <= gend and \
                        (f[0] == 'L' or _WIDTH[g[1]] > _WIDTH[f[1]]):
                    del x[f]
                    break
    return a, b


def _merge_repeated_calls(a, b):
    """runs of the same call (a call per return path) count once when the two sides call it a
    different number of times"""
    ca, cb = Counter(a), Counter(b)
    differ = {k for k in ca if cb[k] and ca[k] != cb[k]}

    def merge(calls):
        out = []
        for k in calls:
            if out and k == out[-1] and k in differ:
                continue
            out.append(k)
        return out
    return merge(a), merge(b)


def compare_calls(mine, theirs):
    """the similarity of the calls alone (None if neither side calls anything)"""
    if not mine['calls'] and not theirs['calls']:
        return None
    # order matters: sequence ratio, but never better than the multiset overlap
    calls_a, calls_b = _merge_repeated_calls(mine['calls'], theirs['calls'])
    seq = difflib.SequenceMatcher(None, calls_a, calls_b, autojunk=False).ratio()
    return min(seq, _multiset(calls_a, calls_b))


def compare(mine, theirs):
    """-> (score, {category: similarity or None})"""
    cats = {}
    cats['calls'] = compare_calls(mine, theirs)
    cats['mem'] = _multiset(*_split_wide(mine['mem'], theirs['mem']))
    cats['consts'] = _consts(mine['consts'], theirs['consts'], mine.get('orr'), theirs.get('orr'))
    cats['flow'] = _multiset(mine['flow'], theirs['flow'])
    if mine['shape'] or theirs['shape']:
        cats['shape'] = difflib.SequenceMatcher(None, mine['shape'], theirs['shape'], autojunk=False).ratio()
    else:
        cats['shape'] = None
    scored = {k: v for k, v in cats.items() if k in WEIGHTS and v is not None}
    total = sum(WEIGHTS[k] for k in scored)
    if total:
        score = sum(WEIGHTS[k] * v for k, v in scored.items()) / total
    else:
        # nothing but the instruction shape (an empty function: "bx lr" against the ARMCC
        # padding or a nop): no calls, accesses, constants or branches on either side
        score = 1.0
    return score, cats


def grade(score):
    return 'equivalent' if score >= 0.97 else 'close' if score >= 0.85 else 'far'


def fmt_feature(f):
    if isinstance(f, tuple) and len(f) == 3 and f[0] in ('L', 'S'):
        off = f[2]
        if isinstance(off, tuple):
            where = f'global 0x{off[1]:08X}'
        else:
            where = off if isinstance(off, str) else (f'+0x{off:X}' if off >= 0 else f'-0x{-off:X}')
        return f'{"load" if f[0] == "L" else "store"} {f[1]} {where}'
    if isinstance(f, tuple) and len(f) == 2 and isinstance(f[1], int):
        return f'{f[0]} 0x{f[1]:X}'
    if isinstance(f, tuple) and len(f) == 2:
        return f'{f[0]} {f[1]!r}' if f[0] == 'str' else f'{f[0]} {f[1]}'
    return str(f)


def explain(mine, theirs):
    """lines describing what differs, per category"""
    lines = []
    for name in mine.get('inlined', []):
        lines.append(f'  inlined in the original (compared with its body): {name}')
    for name in theirs.get('inlined_by_you', []):
        lines.append(f'  inlined in yours, called in the original (compared with its body): {name}')
    for cat in ('calls', 'mem', 'consts', 'flow'):
        a, b = Counter(mine[cat]), Counter(theirs[cat])
        if cat == 'mem':
            a, b = _split_wide(a, b)
        missing = b - a
        extra = a - b
        if cat == 'consts':
            # the same steps as _consts
            a, b = _orr_consts(a, b, mine.get('orr') or Counter(), theirs.get('orr') or Counter())
            a, b = _range_checks(*_result_checks(*_cmp_literal(*_fn_literals(*_data_literals(*_division_consts(*_halfword_consts(a, b)))))))
            missing, extra = b - a, a - b
            for fa, fb in _near_cmp(a, b):
                extra[fa] -= 1
                missing[fb] -= 1
                lines.append(f'  consts: near  yours {fmt_feature(fa)} ~ original {fmt_feature(fb)}'
                             ' (often the same value rewritten by the compiler, check it)')
            extra.pop(('cmp0',), None)
            missing.pop(('cmp0',), None)
            missing, extra = +missing, +extra
        if not missing and not extra:
            if cat == 'calls' and mine['calls'] != theirs['calls']:
                lines.append('  calls: same targets, different order')
                lines.append('    original: ' + ', '.join(fmt_feature(c) for c in theirs['calls']))
                lines.append('    yours:    ' + ', '.join(fmt_feature(c) for c in mine['calls']))
            continue
        lines.append(f'  {cat}:')
        for f, k in sorted(missing.items(), key=lambda x: str(x[0])):
            lines.append(f'    missing  {fmt_feature(f)}' + (f'  x{k}' if k > 1 else ''))
        for f, k in sorted(extra.items(), key=lambda x: str(x[0])):
            lines.append(f'    extra    {fmt_feature(f)}' + (f'  x{k}' if k > 1 else ''))
    return lines
