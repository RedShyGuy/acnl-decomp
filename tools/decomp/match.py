#!/usr/bin/env python3
"""Compare the compiled functions byte for byte with the original code.elf.

    python tools/decomp/match.py                            every object of the build directory
    python tools/decomp/match.py --unit lib_nn              only the objects whose path contains the text
    python tools/decomp/match.py --function "nn::os::CriticalSection::Enter()"     side by side diff
    python tools/decomp/match.py --diff nn::os::Thread      diffs of all functions with the text that do not match
    python tools/decomp/match.py --list differs --unit nn   the functions with a status

The original address of a function comes from the comments in the sources or from symbols.json (addresses.py).

Status:
  match       every byte is the same, and so is the target of every relocation (calls, addresses in literal pools)
  unverified  every byte is the same, but the address of some relocation target is not known yet, so it could not be
              compared (counts as not matched)
  reloc       the code is the same, but a call or an address goes somewhere else
  differs     same size, different code
  size        different size
  prefix      the same as far as ours goes, but the original continues (a function start is probably missing in
              symbols.json)
  stub        the body in the source is still empty, the original's is not
  unknown     no address for the name

Results go to <build dir>/match/results.json. A run over everything prints what changed since the last one: a function
that no longer matches is listed as LOST.
"""
import argparse, bisect, collections, difflib, glob, json, os, re, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'analysis'))
import addresses                                # noqa: E402
import elf32                                    # noqa: E402
import elfmem                                   # noqa: E402

BUILD_DIR = os.path.join(ROOT, 'build', 'armcc')
NOPS = (0xE320F000, 0xE1A00000)
THUMB_NOPS = {0xBF00, 0x46C0}          # nop, mov r8, r8
BX_LR = 0xE12FFF1E
R_ABS32, R_THM_CALL, R_CALL, R_JUMP24, R_REL32 = 2, 10, 28, 29, 3
SHN_ABS = 0xFFF1
# symbols armlink defines: __dso_handle is the start of the image (the static initializers pass it to __aeabi_atexit)
LINKER_SYMBOLS = {
    '__dso_handle': 0x00100000,
    # the empty table of the static initializers at the end of the rodata (the linker's start == end)
    '__init_array_start': 0x00945D2C,
    '__init_array_end': 0x00945D2C,
}
# entries of ARM's C library that are the same function as another one (the division returns the remainder in
# r1 / r2-r3 anyway; ARMCC calls the C89 variant of vsnprintf, which the library implements with vsnprintf)
RUNTIME_ALIASES = {
    '__aeabi_idivmod': '__aeabi_idiv',
    '__aeabi_uidivmod': '__aeabi_uidiv',
    '__aeabi_ldivmod': '_ll_sdiv',
    '__aeabi_uldivmod': '_ll_udiv',
    '__c89vsnprintf': 'vsnprintf',
    '__c89vsprintf': 'vsprintf',
    '__c89vswprintf': 'vswprintf',
    '__2sprintf': 'sprintf',
    '__2snprintf': 'snprintf',
    '__2printf': 'printf',
    '__2swprintf': 'swprintf',
}


class Function:
    """a function of one of our objects"""
    __slots__ = ('obj', 'symbol', 'section', 'data', 'relocs', 'thumb')

    def __init__(self, obj, symbol, section, data, relocs, thumb):
        self.obj, self.symbol, self.section = obj, symbol, section
        self.data, self.relocs, self.thumb = data, relocs, thumb


class Object:
    """one of our object files; relocations are (offset, type, symbol index)"""

    def __init__(self, path, name):
        self.name = name
        self.elf = elf32.Elf(path)
        self.bases = {}                         # section index -> original address of the section (None: unknown)
        self.static_bases = {}                  # (section index, function) -> base from its statics (match.static_base)
        self.functions = []
        by_section = collections.defaultdict(list)
        for s in self.elf.symbols:
            # (ARMCC marks the jump table of a switch with a local function symbol __switch$$; it belongs
            # to the function around it)
            if s.type == elf32.STT_FUNC and 0 < s.shndx < len(self.elf.sections) and s.name != '__switch$$':
                # (a label of hand-written assembly that code in another AREA branches to becomes a local symbol
                # without a size; it is a place inside the function around it)
                if s.bind == 0 and s.size == 0:
                    continue
                by_section[s.shndx].append(s)
        for index, symbols in by_section.items():
            section = self.elf.sections[index]
            relocs = self.elf.relocations(section)
            starts = sorted({s.value & ~1 for s in symbols})
            for s in symbols:
                start = s.value & ~1
                # (the literal pool behind a function belongs to it)
                following = bisect.bisect_right(starts, start)
                end = starts[following] if following < len(starts) else len(section.data)
                self.functions.append(Function(self, s.name, index, section.data[start:end],
                                               [(o - start, t, x) for o, t, x in relocs if start <= o < end],
                                               bool(s.value & 1)))


class Names:
    """the original address of a symbol of our objects"""

    def __init__(self, version, symbols):
        self.by_name, self.starts, self.db = addresses.load_targets(version)
        self.start_set = set(self.starts)
        self.demangled = addresses.demangle(sorted(symbols))
        self.by_source, self.empty_bodies, self.deleting = addresses.source_addresses()
        self.variables = addresses.source_variables()
        self.cache = {}
        self.classes = {addresses.norm(c['name']): c for c in self.db.get('classes', [])}

    def class_data(self, name, mem, vptr_offset=8):
        """the original addresses of a vtable (every copy ARMCC made; vptr_offset is the place of the primary vptr in
        our vtable: with virtual bases their offsets come before offset_to_top), of a typeinfo object or of a typeinfo
        name of a class of symbols.json (empty if the name is none of these)"""
        m = re.match(r'(vtable|typeinfo name|typeinfo) for (.+)$', name)
        cls = self.classes.get(addresses.norm(m.group(2))) if m else None
        if cls is None:
            return set()
        if m.group(1) == 'vtable':
            return {int(str(vt['vptr']), 0) - vptr_offset for vt in cls.get('vtables', [])
                    if int(str(vt.get('offset_to_top', 0)), 0) == 0}
        typeinfo = int(str(cls['typeinfo']), 0)
        return {typeinfo} if m.group(1) == 'typeinfo' else {mem.u32(typeinfo + 4)}

    def demangle(self, symbol):
        return self.demangled.get(symbol, symbol)

    def function(self, symbol, obj_name=''):
        """(address or None, name, key of the source definition)"""
        # (a C name can be a static function of several files)
        ck = symbol if symbol.startswith('_Z') else (symbol, obj_name)
        cached = self.cache.get(ck)
        if cached is None or symbol.startswith('__sti__'):
            cached = self._function(symbol, obj_name)
            self.cache[ck] = cached
        return cached

    def _function(self, symbol, obj_name):
        if symbol in RUNTIME_ALIASES:
            return self.function(RUNTIME_ALIASES[symbol], obj_name)[0], symbol, None
        name = self.demangle(symbol)
        if symbol.startswith('__sti__'):
            source = re.sub(r'\.(?:o|obj)$', '', obj_name.replace(os.sep, '/'))
            for path, address in addresses.STATIC_INITS.items():
                if source.endswith('/' + path) or source.endswith('/' + os.path.splitext(path)[0]):
                    return address, name, None
            # a --multifile group (cmake/multifile_groups.txt) is one object named after its last file; ARMCC names
            # the initializer after the first one: __sti___<length>_<file name with "." as "_">
            m = re.match(r'__sti___(\d+)_(.+)$', symbol)
            if m:
                file = m.group(2)
                hits = [(path, address) for path, address in addresses.STATIC_INITS.items()
                        if os.path.basename(path).replace('.', '_') == file]
                folder = os.path.dirname(source)
                near = [h for h in hits if folder.endswith('/' + os.path.dirname(h[0]))]
                for found in (near, hits):
                    if len(found) == 1:
                        return found[0][1], name, None
            return None, name, None
        thunk = re.match(r'_ZThn(\d+)_', symbol)
        if thunk:
            name = re.sub(r'^non-virtual thunk to ', '', name)
        parsed = addresses.split_signature(name)
        key = addresses.sig_key(*parsed) if parsed else None
        deleting = re.search(r'D0E', symbol) is not None and '::~' in name
        if not thunk and re.search(r'D2E', symbol) and '::~' in name and key in addresses.VTT_BODIES:
            return addresses.VTT_BODIES[key], name + ' [vtt body]', key
        if thunk:
            offset = int(thunk.group(1))
            address = None
            function = addresses.source_by_types(parsed, name) if parsed and not deleting else None
            for o in (offset, None):
                if address is None and function is not None:
                    address = addresses.THUNKS_BY_FUNC.get((function, False, o))
                if address is None:
                    address = addresses.THUNKS.get((key, deleting, o))
            return address, name + (' [deleting thunk]' if deleting else ' [thunk]'), key
        if deleting:
            address = self.deleting.get(key)
            candidates = addresses.DELETING_CANDIDATES.get(key, ())
            if len({x for _, x in candidates}) > 1:
                qualified = addresses.scoped_names(name)
                hits = {x for pairs, x in candidates if pairs <= qualified}
                address = hits.pop() if len(hits) == 1 else None
            return address, name + ' [deleting]', key
        address = None
        if parsed:
            address = self.by_source.get(key)
            if address is None:
                address = addresses.source_by_types(parsed, name)
            if address is None:
                address = addresses.INSTANCES_FULL.get(re.sub(r'\s+', '', parsed[0]))
            if address is None:
                address = addresses.INSTANCES.get(key[0])
        else:
            compact = re.sub(r'\s+', '', name)
            address = next((a for k, a in self.by_source.items() if k[0] == compact), None)
        if address is None and obj_name:
            # a name that several files define (static functions): the definition in the file of the object
            source = re.sub(r'\.(?:o|obj)$', '', obj_name.replace(os.sep, '/'))
            source = source.split('.dir/', 1)[-1]
            if key is not None:
                address = addresses.BY_FILE.get((source, key))
            else:
                compact = re.sub(r'\s+', '', name)
                address = next((a for (f, k), a in addresses.BY_FILE.items() if f == source and k[0] == compact), None)
        if address is None:
            address = self.by_name.get(addresses.norm(name))
        return address, name, key

    def scoped_variable(self, name, context):
        """the address of the static name of the function context (its demangled name), from the longest scope"""
        guard = name.startswith('_ZGV')
        if guard:
            name = name[len('_ZGV'):]
        # (from the function itself: statics of several functions of a file can have one name)
        scopes = addresses.norm(context.split('(')[0]).split('::')
        for n in range(len(scopes), 0, -1):
            short = '::'.join(scopes[:n] + [name])
            address = self.variables.get('guard variable for ' + short if guard else short)
            if address is not None:
                return address
        return None

    def variable(self, symbol, obj_name=None):
        name = addresses.norm(self.demangle(symbol))
        address = self.variables.get(name)
        if name in addresses.VARIABLES_AMBIGUOUS and obj_name:
            # a name of several files (static data): the definition in the file of the object
            source = re.sub(r'\.(?:o|obj)$', '', obj_name.replace(os.sep, '/')).split('.dir/', 1)[-1]
            address = addresses.VARIABLES_BY_FILE.get((source, name), address)
        m = re.match(r'(guardvariablefor)?(.*?)::[\w~]+\([^()]*\)(?:const)?::(\w+)$', name) if address is None else None
        if m:
            # the static of a function: the sources name it after the enclosing class (an inline function of a
            # header, "a::B::f()::s_x" as "a::B::s_x") or after the namespaces (a .cpp, "a::s_x"); the
            # longest name that is known
            guard, scopes = m.group(1), m.group(2).split('::')
            for n in range(len(scopes), -1, -1):
                short = '::'.join(scopes[:n] + [m.group(3)])
                address = self.variables.get('guard variable for ' + short if guard else short)
                if address is not None:
                    break
        return address


class Matcher:
    def __init__(self, version, objects):
        self.mem = elfmem.Mem(os.path.join(ROOT, 'orig', version, 'code.elf'))
        self.objects = objects
        self.bodies = {}
        symbols = set()
        for o in objects:
            symbols.update(s.name for s in o.elf.symbols if s.name)
            for f in o.functions:
                self.bodies.setdefault(f.symbol, f)
        self.names = Names(version, symbols)
        self.vptrs = None
        self.version = version
        self.static_imports = None
        self.module_vtables = {}

    def words(self, function):
        return struct.unpack_from(f'<{len(function.data) // 4}I', function.data)

    def item_starts(self, obj, index):
        """the places in section index that our object refers to (literals of its functions and data): a constant
        without a name ends where the next one starts"""
        key = ('items', index)
        if key not in obj.bases:
            starts = set()
            for section in obj.elf.sections:
                if not section.data:
                    continue
                for o, t, x in obj.elf.relocations(section):
                    s = obj.elf.symbols[x]
                    if s.shndx == index and t in (R_ABS32, R_REL32) and o + 4 <= len(section.data):
                        starts.add(s.value + struct.unpack_from('<i', section.data, o)[0])
            obj.bases[key] = sorted(starts)
        return obj.bases[key]

    def data_matches(self, obj, index, start, actual, depth=0):
        """(True / False / None) whether the constant of ours at start of section index is the original's at actual:
        its bytes, and for each word that our object relocates, the target"""
        section = obj.elf.sections[index]
        starts = self.item_starts(obj, index)
        following = bisect.bisect_right(starts, start)
        end = starts[following] if following < len(starts) else len(section.data)
        if not self.mem.valid(actual) or not self.mem.valid(actual + end - start - 1):
            return None
        theirs = self.original(actual, end - start)
        relocs = {o: (t, x) for o, t, x in obj.elf.relocations(section) if start <= o < end}
        unknown = False
        o = start
        while o < end:
            if o in relocs:
                t, x = relocs[o]
                if t not in (R_ABS32,) or o + 4 > end or depth > 2:
                    return None
                symbol = obj.elf.symbols[x]
                addend = struct.unpack_from('<i', section.data, o)[0]
                word = struct.unpack_from('<I', theirs, o - start)[0]
                target = self.symbol_address(obj, symbol)
                if (target is None and 0 < symbol.shndx < len(obj.elf.sections)
                        and obj.elf.sections[symbol.shndx].name.startswith('.const')
                        and (symbol.type == elf32.STT_SECTION or symbol.bind == 0)):
                    # a constant of ours without an address: a table, a construction vtable of a VTT
                    ok = self.data_matches(obj, symbol.shndx, symbol.value + addend, word, depth + 1)
                elif target is None and symbol.name.startswith(('_ZTV', '_ZTI')):
                    candidates = self.names.class_data(self.names.demangle(symbol.name), self.mem,
                                                       self.vptr_offset(symbol.name))
                    ok = any((c + addend) & 0xFFFFFFFF == word for c in candidates) if candidates else None
                elif target is None:
                    ok = None
                elif symbol.name.startswith('_ZTv'):
                    # a virtual thunk: the original's word is a thunk that adjusts this and branches to the function
                    ok = (self.virtual_thunk_to(word & ~1) in self.branch_chain(target & ~1)
                          or self.is_thunk_copy(word & ~1, target & ~1) or None)
                elif symbol.type == elf32.STT_FUNC or self.mem.in_text(target):
                    ok = (target + addend) & ~1 == word & ~1
                else:
                    ok = (target + addend) & 0xFFFFFFFF == word
                if ok is False:
                    return False
                unknown |= ok is None
                o += 4
                continue
            if section.data[o] != theirs[o - start]:
                return False
            o += 1
        return None if unknown else True

    def virtual_thunk_to(self, address):
        """the function that ARMCC's virtual thunk at address branches to (ldr rX, [r0]; ldr rX, [rX, #-n];
        add r0, r0, rX; b f), None if it is no such thunk"""
        if not self.mem.in_text(address):
            return None
        w = [self.mem.u32(address + 4 * i) for i in range(4)]
        r = w[0] >> 12 & 0xF
        if (w[0] & 0xFFFF0FFF != 0xE5900000 or w[1] & 0xFFF0F000 != 0xE5100000 | r << 12
                or w[1] >> 16 & 0xF != r or w[2] != 0xE0800000 | r or w[3] >> 24 != 0xEA):
            return None
        return addresses.arm_branch_target(address + 12, w[3])

    def _is_thunk_copy_basic(self, address, function):
        """whether the code at address is a copy of the short function at function behind the this-adjustment of
        a virtual thunk (ARMCC copies small bodies into the thunk: push; ldr; ldr; add; bl f; pop; b g)"""
        if not (self.mem.in_text(address) and self.mem.in_text(function)):
            return False
        ours = [self.mem.u32(address + 4 * i) for i in range(24)]
        for i in range(len(ours) - 3):
            r = ours[i] >> 12 & 0xF
            if (ours[i] & 0xFFFF0FFF == 0xE5900000 and ours[i + 1] & 0xFFF0F000 == 0xE5100000 | r << 12
                    and ours[i + 2] == 0xE0800000 | r):
                break
        else:
            return False
        body = [(address + 4 * j, ours[j]) for j in range(len(ours)) if not i <= j < i + 3]
        places = [function + 4 * k for k in range(len(body))]
        first, second = self.mem.u32(function), self.mem.u32(function + 4)
        if first & 0xFF7F0000 == 0xE51F0000 and second >> 16 == 0xE92D:
            places[0], places[1] = places[1], places[0]     # the function loads a literal before its push
        for k, (place, w) in enumerate(body):
            theirs = self.mem.u32(places[k])
            mine = addresses.arm_branch_target(place, w)
            if mine is not None:
                other = addresses.arm_branch_target(places[k], theirs)
                if other is None or w >> 24 != theirs >> 24 or mine not in self.branch_chain(other):
                    return False
                if w >> 24 == 0xEA:
                    return True                 # the tail call ends both
            elif w & 0xFF7F0000 == 0xE51F0000 and (w ^ theirs) & 0xFF7FF000 == 0:
                # a literal load: its own pool, the same value
                def literal(at, word):
                    return self.mem.u32(at + 8 + (word & 0xFFF if word & 0x800000 else -(word & 0xFFF)))
                if literal(place, w) != literal(places[k], theirs):
                    return False
            elif w != theirs:
                return False
            elif w & 0x0FFFFFFF == 0x012FFF1E or w & 0xFFFF8000 == 0xE8BD8000:
                return True                     # bx lr / pop {..., pc}
        return False

    def is_thunk_copy(self, address, function):
        if self._is_thunk_copy_basic(address, function):
            return True
        # (a virtual thunk that adjusts this into another register or whose body is not only a mov r0
        # adjustment: push; ldr rT, [r0]; ldr rT, [rT, #-n]; add rD, rT, r0; body; pop)
        if not (self.mem.in_text(address) and self.mem.in_text(function)):
            return False
        ours = [self.mem.u32(address + 4 * i) for i in range(24)]
        for i in range(len(ours) - 3):
            r = ours[i] >> 12 & 0xF
            adjust = ours[i + 2]
            rn, dest, rm = adjust >> 16 & 0xF, adjust >> 12 & 0xF, adjust & 0xF
            if (ours[i] & 0xFFFF0FFF == 0xE5900000 and ours[i + 1] >> 16 & 0xF == r
                    and ours[i + 1] >> 12 & 0xF == r
                    and ours[i + 1] & 0xFFF0F000 == 0xE5100000 | r << 12
                    and adjust & 0x0FE00FF0 == 0x00800000
                    and ((rn == r and rm == 0) or (rn == 0 and rm == r))):
                break
        else:
            return False
        body = [(address + 4 * j, ours[j]) for j in range(len(ours)) if not i <= j < i + 3]
        # (the destination of the adjusted this is r0, or another register instead of mov rX, r0)
        fwords = [(function + 4 * j, self.mem.u32(function + 4 * j)) for j in range(24)]
        alias = {}
        if dest != 0:
            want = 0xE1A00000 | dest << 12
            hits = [j for j, (_, w) in enumerate(fwords) if w == want]
            if hits:
                fwords.pop(hits[0])
                alias[0] = dest

        def prologue(seq):
            # (the function may set an argument before its push where the thunk pushes first)
            if len(seq) > 1:
                a, b = seq[0][1], seq[1][1]
                if (a & 0xFF7F0000 == 0xE51F0000 or a & 0x0FE00000 == 0x03A00000) and b >> 16 == 0xE92D:
                    seq[0], seq[1] = seq[1], seq[0]

        def read_write(w):
            kind = w >> 26 & 3
            if kind == 1:                       # ldr/str (immediate or register offset)
                rn, rd = w >> 16 & 0xF, w >> 12 & 0xF
                load, reg = w >> 20 & 1, (w >> 25 & 1) and w & 0xFF0 == 0
                reads = {rn} | ({w & 0xF} if reg else set())
                return reads, ({rd} if load else set())
            if kind == 0:                       # data processing
                op, imm, rn, rd, rm = w >> 21 & 0xF, w >> 25 & 1, w >> 16 & 0xF, w >> 12 & 0xF, w & 0xF
                if op in (0xD, 0xF):            # mov/mvn
                    return ({rm} if not imm else set()), {rd}
                if op in (0x8, 0x9, 0xA, 0xB):  # tst/teq/cmp/cmn
                    return {rn, rm}, set()
                return {rn} | ({rm} if not imm else set()), {rd}
            if w & 0x0FFFFFF0 == 0x012FFF30:    # bx/blx
                return {w & 0xF}, set()
            return set(), set()

        def rename(w, old, new):
            kind = w >> 26 & 3
            if kind == 1:
                rn, rd, load, reg = w >> 16 & 0xF, w >> 12 & 0xF, w >> 20 & 1, (w >> 25 & 1) and w & 0xFF0 == 0
                if rn == old:
                    w = (w & ~(0xF << 16)) | (new << 16)
                if not load and rd == old:
                    w = (w & ~(0xF << 12)) | (new << 12)
                if reg and (w & 0xF) == old:
                    w = (w & ~0xF) | new
                return w
            if kind == 0:
                op, imm, rn, rm = w >> 21 & 0xF, w >> 25 & 1, w >> 16 & 0xF, w & 0xF
                if op in (0xD, 0xF):
                    return (w & ~0xF) | new if not imm and rm == old else w
                if op in (0x8, 0x9, 0xA, 0xB):
                    if rn == old:
                        w = (w & ~(0xF << 16)) | (new << 16)
                    if rm == old:
                        w = (w & ~0xF) | new
                    return w
                if rn == old:
                    w = (w & ~(0xF << 16)) | (new << 16)
                if not imm and rm == old:
                    w = (w & ~0xF) | new
                return w
            if w & 0x0FFFFFF0 == 0x012FFF30 and (w & 0xF) == old:
                return (w & ~0xF) | new
            return w

        prologue(body)
        prologue(fwords)
        for k, (place, w) in enumerate(body):
            tplace, theirs = fwords[k]
            raw = theirs
            for old, new in list(alias.items()):
                if old in read_write(raw)[0]:
                    theirs = rename(theirs, old, new)
            mine = addresses.arm_branch_target(place, w)
            if mine is not None:
                other = addresses.arm_branch_target(tplace, theirs)
                if other is None or w >> 24 != theirs >> 24 or mine not in self.branch_chain(other):
                    return False
                if w >> 24 == 0xEA:
                    return True                 # the tail call ends both
            elif w & 0xFF7F0000 == 0xE51F0000 and (w ^ theirs) & 0xFF7FF000 == 0:
                # a literal load: its own pool, the same value
                def literal(at, word):
                    return self.mem.u32(at + 8 + (word & 0xFFF if word & 0x800000 else -(word & 0xFFF)))
                if literal(place, w) != literal(tplace, theirs):
                    return False
            elif w != theirs:
                return False
            elif w & 0x0FFFFFFF == 0x012FFF1E or w & 0xFFFF8000 == 0xE8BD8000:
                return True                     # bx lr / pop {..., pc}
            for old in list(alias):
                if old in read_write(raw)[1] and old != dest:
                    del alias[old]
        return False

    def branch_chain(self, address):
        """address and the functions it only branches to (a function that is just \"b f\": ARMCC's thunks go to f
        directly)"""
        out = [address]
        while len(out) < 4 and self.mem.in_text(out[-1]) and self.mem.u32(out[-1]) >> 24 == 0xEA:
            out.append(addresses.arm_branch_target(out[-1], self.mem.u32(out[-1])))
        return out

    def pmf_matches(self, obj, index, start, actual):
        """whether ours at start of section index is a member function pointer {function, 0} and the original's at
        actual is the same"""
        section = obj.elf.sections[index]
        if start < 0 or start + 8 > len(section.data) or not self.mem.valid(actual) or not self.mem.valid(actual + 7):
            return False
        relocs = {o: (t, x) for o, t, x in obj.elf.relocations(section) if start <= o < start + 8}
        if set(relocs) != {start} or relocs[start][0] != R_ABS32:
            return False
        symbol = obj.elf.symbols[relocs[start][1]]
        target = self.symbol_address(obj, symbol)
        if symbol.type != elf32.STT_FUNC or target is None:
            return False
        addend, adjustment = struct.unpack_from('<iI', section.data, start)
        word, theirs = struct.unpack_from('<II', self.original(actual, 8))
        return adjustment == 0 and theirs == 0 and (target + addend) & ~1 == word & ~1

    def imports(self):
        """the places of code.bin that the module loader patches (addresses.static_imports)"""
        if self.static_imports is None:
            self.static_imports = addresses.static_imports(self.version)
            self.module_vtables = addresses.module_vtables(self.version)
        return self.static_imports

    def vptr_offset(self, symbol):
        """the place of the primary vptr in our vtable symbol: behind its first typeinfo word (8 without virtual bases)"""
        if self.vptrs is None:
            self.vptrs = {}
            for o in self.objects:
                for s in o.elf.symbols:
                    if not (s.name.startswith('_ZTV') and s.shndx and s.size) or s.name in self.vptrs:
                        continue
                    section = o.elf.sections[s.shndx]
                    typeinfo = [off - s.value for off, _, x in o.elf.relocations(section)
                                if s.value <= off < s.value + s.size and o.elf.symbols[x].name.startswith('_ZTI')]
                    if typeinfo:
                        self.vptrs[s.name] = min(typeinfo) + 4
        return self.vptrs.get(symbol, 8)

    def section_base(self, obj, index):
        """the original address of a section, from the variables in it whose address is known (or, for code, from
        its functions)"""
        if index not in obj.bases:
            base = None
            for s in obj.elf.symbols:
                if s.shndx == index and s.type == elf32.STT_OBJECT:
                    address = self.names.variable(s.name, obj.name)
                    if address is not None:
                        base = address - s.value
                        break
            if base is None:
                for s in obj.elf.symbols:
                    if s.shndx == index and s.type == elf32.STT_FUNC and s.size:
                        address = self.names.function(s.name, obj.name)[0]
                        if address is not None:
                            base = address - (s.value & ~1)
                            break
            obj.bases[index] = base
        return obj.bases[index]

    def static_base(self, obj, index, context):
        """the original address of a section whose function statics share their names (several functions of a file
        with a static "s_Id"): ARMCC names them without their function, so the statics of the function context fix
        the base where every one of them agrees with a place of that name"""
        key = (index, context)
        if key in obj.static_bases:
            return obj.static_bases[key]
        places = collections.defaultdict(list)
        for s in obj.elf.symbols:
            if s.shndx == index and s.type == elf32.STT_OBJECT and s.size and s.bind == 0 and '::' not in s.name:
                places[s.name].append(s.value)
        bases = None
        if any(len(v) > 1 for v in places.values()):
            for name, values in places.items():
                address = self.names.scoped_variable(name, context)
                if address is None:
                    continue
                these = {address - v for v in values}
                bases = these if bases is None else bases & these
        result = next(iter(bases)) if bases and len(bases) == 1 else None
        obj.static_bases[key] = result
        return result

    def variable_at(self, obj, index, value, context=None):
        """the original address of the place value in section index: the start of a variable of ours or a place in
        it (a member of a global object; None if no variable with a known address holds it)"""
        inside = None
        base = self.static_base(obj, index, context) if context else None
        if base is not None:
            return base + value
        for s in obj.elf.symbols:
            if s.shndx == index and s.type == elf32.STT_OBJECT and s.size and s.value <= value < s.value + s.size:
                address = None
                if s.bind == 0 and context and '::' not in s.name and (s.name.startswith('_ZGV') or not s.name.startswith('_Z')):
                    # ARMCC names the static of a function of a .cpp without its scopes ("s_Identity", the guard
                    # "_ZGVs_Identity"): looked up in the scopes of the function that uses it
                    address = self.names.scoped_variable(s.name, context)
                if address is None:
                    address = self.names.variable(s.name, obj.name)
                if address is not None:
                    if s.value == value:
                        return address
                    inside = address + (value - s.value)
        return inside

    def symbol_address(self, obj, symbol):
        """the original address of what a relocation refers to (None if it is not known)"""
        if symbol.shndx == SHN_ABS:
            return symbol.value
        if symbol.type == elf32.STT_FUNC:
            address = self.names.function(symbol.name, obj.name)[0]
            if address is None and symbol.bind == 0 and symbol.size == 0 and 0 < symbol.shndx < len(obj.elf.sections):
                # a label of hand-written assembly in another AREA: from the functions of its section
                base = self.section_base(obj, symbol.shndx)
                if base is not None:
                    return base + symbol.value
            return address
        if symbol.name in LINKER_SYMBOLS:
            return LINKER_SYMBOLS[symbol.name]
        if symbol.name:
            address = self.names.variable(symbol.name, obj.name)
            if address is None and symbol.type != elf32.STT_OBJECT:
                address = self.names.function(symbol.name, obj.name)[0]
            if address is not None:
                return address
        if 0 < symbol.shndx < len(obj.elf.sections):
            base = self.section_base(obj, symbol.shndx)
            if base is not None:
                return base + symbol.value
        return None

    def check_reloc(self, function, offset, rtype, index, address, depth=0):
        """(True / False / None if it cannot be told, description) for the relocation of our word at offset"""
        obj = function.obj
        symbol = obj.elf.symbols[index]
        name = self.names.demangle(symbol.name) if symbol.name else obj.elf.sections[symbol.shndx].name
        place = address + offset
        if rtype in (R_CALL, R_JUMP24):
            word = self.mem.u32(place)
            target = self.symbol_address(obj, symbol)
            actual = addresses.arm_branch_target(place, (word & 0x0FFFFFFF) | 0xE0000000)
            if actual is not None and word >> 28 == 0xF:
                actual += word >> 23 & 2        # blx to Thumb code
            if actual is None:
                # armlink puts the only instruction of a tiny function in the place of the call, a nop for an empty
                # one and for a branch to the function right behind it
                if word in NOPS and target == place + 4:
                    return True, name
                # (also when an ARM to Thumb veneer of the target follows: armlink put the tail-calling section in
                # front of it)
                if (word in NOPS and target is not None and self.mem.in_text(place + 4)
                        and addresses.veneer_target(self.mem, place + 4) == target & ~1 != place + 4):
                    return True, name
                callee = self.bodies.get(symbol.name)
                if callee is not None and callee.thumb and callee.data[:2] == b'\x70\x47':
                    # our own empty Thumb function ("bx lr", __cxa_guard_release of clib)
                    return word in NOPS, name
                body = list(self.words(callee)) if callee is not None else None
                if body is None and target is not None and self.mem.in_text(target):
                    # the callee is in another unit (__cxa_guard_release of clib): the original's body tells
                    first, second = self.mem.u32(target & ~1), self.mem.u32((target & ~1) + 4)
                    if first & 0xFFFF == 0x4770 and (target & 1 or first != BX_LR):
                        return word in NOPS, name       # Thumb "bx lr"
                    if first == BX_LR:
                        return word in NOPS, name
                    if second == BX_LR:
                        return word == first, name
                if body is None:
                    return None, name
                if body in ([word, BX_LR], [BX_LR]) and (word in NOPS or len(body) == 2):
                    return True, name
                if (len(body) == 2 and body[1] == BX_LR and body[0] >> 28 == 0xE
                        and word == (body[0] & 0x0FFFFFFF) | (word & 0xF0000000)):
                    return True, name
                return False, name
            if target is None:
                return self.body_at(symbol.name, actual, depth), name
            # (the original may call another copy of the same function, "// 0x... (copy)")
            # (or a nop in front of it: the original's callee begins with a call that armlink removed, e.g. the
            # entry 0x0012624C of FileData::Load)
            entry = actual
            while entry < target and self.mem.in_text(entry) and self.mem.u32(entry) in NOPS:
                entry += 4
            # (or our callee begins with a nop that falls into the original's target: the original calls the place
            # behind it, e.g. 0x004D8738 behind the entry 0x004D8734 of nw::lyt::Drawer::~Drawer)
            behind = target
            while behind < actual and self.mem.in_text(behind) and self.mem.u32(behind) in NOPS:
                behind += 4
            return target in (actual, entry, addresses.veneer_target(self.mem, actual), addresses.COPY_OF.get(actual)) \
                or behind == actual, name
        if rtype == R_THM_CALL:
            target = self.symbol_address(obj, symbol)
            hi, lo = struct.unpack_from('<HH', self.mem.mem, place - self.mem.base)
            if hi in THUMB_NOPS and lo in THUMB_NOPS:
                # armlink put two nops in the place of the call of an empty function (__cxa_guard_release)
                return self.is_empty_callee(obj, symbol, target), name
            delta = (hi & 0x7FF) << 12 | (lo & 0x7FF) << 1
            delta -= (delta & 0x400000) << 1
            actual = place + 4 + delta
            if not lo & 0x1000:
                actual &= ~3                    # blx
            # (a blx out of Thumb range goes to an island "b f" of armlink)
            return (None if target is None else target in (
                actual, addresses.veneer_target(self.mem, actual, plain_branch=not lo & 0x1000))), name
        if rtype in (R_ABS32, R_REL32):
            addend = struct.unpack_from('<i', function.data, offset)[0]
            actual = self.mem.u32(place)
            if rtype == R_REL32:
                actual = (actual + place) & 0xFFFFFFFF
            target = self.symbol_address(obj, symbol)
            if symbol.type == elf32.STT_SECTION:
                # the literal of a variable: the original has a gap in the section where ours has none (a
                # variable used only by functions armlink removed), so the base of the section does not tell
                variable = self.variable_at(obj, symbol.shndx, symbol.value + addend,
                                            self.names.demangle(function.symbol))
                if variable is not None:
                    return variable == actual, name
                section = obj.elf.sections[symbol.shndx]
                start = symbol.value + addend
                data = section.data
                # a constant of ours without an address (a local table): its bytes
                if section.name.startswith('.constdata') and data and self.mem.valid(actual):
                    for s in obj.elf.symbols:
                        if (s.shndx == symbol.shndx and s.type == elf32.STT_OBJECT and s.value == start and s.size
                                and s.value + s.size <= len(data)
                                and not any(start <= o < start + s.size for o, _, _ in obj.elf.relocations(section))):
                            return self.original(actual, s.size) == data[start:start + s.size], name
                # a wide string literal (ARMCC puts them in .constdata without a name): compared up to its end
                # (also L"", which ARMCC and the original put in front of different strings)
                if (section.name.startswith('.constdata') and data and 0 <= start < len(data) - 1 and not start & 1
                        and not data[start + 1] and self.mem.valid(actual)
                        and not any(s.shndx == symbol.shndx and s.type == elf32.STT_OBJECT and s.value <= start < s.value + s.size
                                    for s in obj.elf.symbols)):
                    end = next((o + 2 for o in range(start, len(data) - 1, 2) if data[o] == 0 and data[o + 1] == 0), None)
                    if end is not None and not any(start <= o < end for o, _, _ in obj.elf.relocations(section)):
                        return self.original(actual, end - start) == data[start:end], name
            if (symbol.type == elf32.STT_SECTION and 0 < symbol.shndx < len(obj.elf.sections)
                    and obj.elf.sections[symbol.shndx].name.startswith('.constdata')
                    and obj.elf.sections[symbol.shndx].data
                    and any(True for _ in obj.elf.relocations(obj.elf.sections[symbol.shndx]))):
                # a constant of ours without a name that holds addresses (a table of member function pointers):
                # the same bytes and targets as at the original's literal (it ends where our object refers to the next
                # place of the section, which can take in more than the constant: then the place decides, below)
                if self.data_matches(obj, symbol.shndx, symbol.value + addend, actual):
                    return True, name
                # a member function pointer {function, adjustment 0}: ARMCC orders such constants by their first use,
                # so the one at the literal is compared on its own
                if self.pmf_matches(obj, symbol.shndx, symbol.value + addend, actual):
                    return True, name
            if (target is None and symbol.name.startswith('_ZTT') and 0 < symbol.shndx < len(obj.elf.sections)
                    and obj.elf.sections[symbol.shndx].data):
                # a VTT of ours: its vtable and construction vtables at the original's literal
                ok = self.data_matches(obj, symbol.shndx, symbol.value + addend, actual)
                if ok is not None:
                    return ok, name
            if target is None and symbol.name and name.startswith('vtable for ') and place in self.imports():
                # the vtable of a class of a module: the original's word is a place that the module loader patches
                module, offset = self.imports()[place]
                point = offset - (addend - self.vptr_offset(symbol.name))
                return self.module_vtables.get((module, point)) == addresses.norm(name[len('vtable for '):]), name
            if target is None and symbol.name:
                candidates = self.names.class_data(name, self.mem, self.vptr_offset(symbol.name))
                if candidates:
                    return any((c + addend) & 0xFFFFFFFF == actual for c in candidates), name
            if target is None and symbol.type == elf32.STT_FUNC and not addend & ~1:
                ok = self.body_at(symbol.name, actual, depth)
                if ok is not None:
                    return ok, name
            if target is not None:
                if symbol.type == elf32.STT_FUNC or self.mem.in_text(target):
                    actual &= ~1                # (bit 0: Thumb code)
                    addend &= ~1
                    # (the original may take the address of another copy of the function, "// 0x... (copy)",
                    # or of ARMCC's helper "b f", e.g. the element destructor of __aeabi_vec_dtor)
                    if not addend and target in (addresses.COPY_OF.get(actual),
                                                 addresses.veneer_target(self.mem, actual, True)):
                        return True, name
                return (target + addend) & 0xFFFFFFFF == actual, name
            if 0 < symbol.shndx < len(obj.elf.sections):
                # constants without a name: strings, tables
                section = obj.elf.sections[symbol.shndx]
                start = symbol.value + addend
                if section.data and 0 <= start < len(section.data) and self.mem.valid(actual):
                    if section.name.startswith('.conststring'):
                        end = section.data.index(b'\0', start) + 1
                        return self.original(actual, end - start) == section.data[start:end], name
                    if symbol.type != elf32.STT_OBJECT and section.name.startswith('.constdata'):
                        end = len(section.data)
                        # (a block of only C strings: ARMCC packs the short strings of a file together, the original's
                        # linker kept them apart, so the string at the literal is compared up to its end)
                        parts = section.data.split(b'\0')
                        if (section.data.endswith(b'\0') and b'\0' in section.data[start:]
                                and all(addresses.decode_text(x) is not None for x in parts[:-1] if x)):
                            end = section.data.index(b'\0', start) + 1
                        if not any(start <= o < end for o, _, _ in obj.elf.relocations(section)):
                            return self.original(actual, end - start) == section.data[start:end], name
            return None, name
        return None, name

    def original(self, address, size):
        return bytes(self.mem.mem[address - self.mem.base:address - self.mem.base + size])

    def masked(self, function, address, count):
        """our words and the original's without what the linker fills in"""
        masks = {o: elf32.reloc_mask(t) for o, t, _ in function.relocs}
        # (a Thumb call of ARM code: our bl is a blx in the original, bit 12 of its second halfword; check_reloc
        # verifies the target)
        thumb_calls = {o for o, t, _ in function.relocs if t == R_THM_CALL}
        for o in thumb_calls:
            if o % 4 == 0:
                masks[o] = masks[o] | 0x10000000
        ours, theirs = [], []
        for i, w in enumerate(self.words(function)[:count]):
            keep = ~masks.get(i * 4, 0) & 0xFFFFFFFF
            if i * 4 + 2 in masks:              # a Thumb call in the middle of the word
                keep &= 0xF800FFFF
            if i and i * 4 - 2 in masks:
                keep &= 0xFFFFE800 if i * 4 - 2 in thumb_calls else 0xFFFFF800
            ours.append(w & keep)
            o = self.mem.u32(address + i * 4)
            if o >> 25 == 0x7D and w >> 24 == 0xEB and i * 4 in masks:
                o = 0xEB000000              # armlink turned the bl to Thumb code into a blx
            theirs.append(o & keep)
        return ours, theirs

    def body_at(self, symbol_name, actual, depth=0):
        """True when our function without an address (an inline or implicit function, e.g. the element constructor
        of a vec_ctor) has the same code as the original at actual, its relocation targets included"""
        callee = self.bodies.get(symbol_name)
        if callee is None or depth > 2 or not self.mem.in_text(actual & ~1) or callee.thumb != bool(actual & 1):
            return None
        address = actual & ~1
        size = len(callee.data)
        original = addresses.orig_size(self.names.starts, address, self.mem.text[1])
        # (the whole function of the original: its start is known and it ends where ours ends, or armlink's fill)
        if (size % 4 or address not in self.names.start_set or original < size
                or (original > size and set(self.original(address + size, original - size)) != {0xFF})):
            return None
        ours, theirs = self.masked(callee, address, size // 4)
        if ours != theirs:
            return False
        for o, t, x in callee.relocs:
            if t == 0:
                continue
            ok, _ = self.check_reloc(callee, o, t, x, address, depth + 1)
            if not ok:
                return ok
        return True

    def is_empty_callee(self, obj, symbol, target):
        """True when the called function is only a return (ours, or the original's for another unit)"""
        callee = self.bodies.get(symbol.name)
        if callee is not None:
            if callee.thumb:
                return callee.data[:2] == b'\x70\x47'
            return list(self.words(callee)) == [BX_LR]
        if target is not None and self.mem.in_text(target & ~1):
            first = self.mem.u32(target & ~1)
            return first == BX_LR or (target & 1 and first & 0xFFFF == 0x4770)
        return None

    def linked_thumb_nops(self, function, address):
        """offsets of the Thumb calls that armlink replaced by two nops (an empty callee)"""
        out = set()
        for o, t, x in function.relocs:
            if t != R_THM_CALL:
                continue
            hi, lo = struct.unpack_from('<HH', self.mem.mem, address + o - self.mem.base)
            if hi in THUMB_NOPS and lo in THUMB_NOPS and self.check_reloc(function, o, t, x, address)[0]:
                out.add(o)
        return out

    def linked_calls(self, function, address):
        """offsets of the calls that armlink replaced by the instruction of the called function"""
        return {o for o, t, x in function.relocs if t in (R_CALL, R_JUMP24)
                and (self.mem.u32(address + o) & 0x0E000000) != 0x0A000000
                and self.check_reloc(function, o, t, x, address)[0]}

    def compare(self, function, address):
        """(status, fraction of equal instructions, bad or unknown relocation targets)"""
        size = len(function.data)
        original = addresses.orig_size(self.names.starts, address, self.mem.text[1])
        if not self.mem.in_text(address):
            return 'unknown', 0.0, []
        ours, theirs = self.masked(function, address, size // 4)
        for o in self.linked_calls(function, address):
            theirs[o // 4] = ours[o // 4]
        for o in self.linked_thumb_nops(function, address):
            if o % 4 == 0:
                theirs[o // 4] = ours[o // 4]
            else:
                i = o // 4
                theirs[i] = (theirs[i] & 0xFFFF) | (ours[i] & 0xFFFF0000)
                if i + 1 < len(theirs):
                    theirs[i + 1] = (theirs[i + 1] & 0xFFFF0000) | (ours[i + 1] & 0xFFFF)
        if size % 4:
            # (the last halfword of Thumb code)
            ours.append(bytes(function.data[size & ~3:size]))
            theirs.append(self.original(address + (size & ~3), size % 4))
        if size >= original or ours != theirs:
            end = original // 4
            whole = [self.mem.u32(address + 4 * i) for i in range(end)]
            whole[:min(end, len(theirs))] = theirs[:end]
        if ours == theirs:
            # (armlink fills the gap to the next aligned section with 0xFF: not part of the function)
            if size < original and not (original - size < 8 and set(self.original(address + size, original - size)) == {0xFF}):
                return 'prefix', size / original, []
            bad, open_ = [], []
            for o, t, x in function.relocs:
                if t == 0:
                    continue                    # R_ARM_NONE: ARMCC asks the linker for parts of printf
                ok, name = self.check_reloc(function, o, t, x, address)
                if not ok:
                    (open_ if ok is None else bad).append(f'+0x{o:X} {name}')
            if bad:
                return 'reloc', 1.0, bad
            return ('unverified', 1.0, open_) if open_ else ('match', 1.0, [])
        ratio = difflib.SequenceMatcher(None, ours, whole, autojunk=False).ratio()
        # (never 1.0: the function does not match)
        return 'differs' if size == original else 'size', min(round(ratio, 4), 0.9999), []


def load_objects(build_dir, unit):
    objects = []
    paths = []
    for pattern in ('*.o', '*.obj'):
        paths += glob.glob(os.path.join(build_dir, '**', pattern), recursive=True)
    for path in sorted(paths):
        name = os.path.relpath(path, build_dir)
        if unit and unit not in name.replace(os.sep, '/'):
            continue
        objects.append(Object(path, name))
    return objects


def disassemble(function, address, matcher, size, own):
    """[(comparable text, printed text)] of our function or of the original at address (devkitARM's objdump)"""
    data = function.data if own else matcher.original(address, size)
    path = os.path.join(BUILD_DIR, 'match', 'ours.bin' if own else 'original.bin')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(data)
    text = subprocess.run([addresses.tool('objdump'), '-D', '-b', 'binary', '-m', 'armv6k']
                          + (['-M', 'force-thumb'] if function.thumb else [])
                          + [f'--adjust-vma=0x{address:X}', path], capture_output=True, text=True).stdout
    relocs = {o: x for o, _, x in function.relocs} if own else {}
    lines = []
    for m in re.finditer(r'^\s*([0-9a-f]+):\t([0-9a-f ]+?)\s*\t(.*)$', text, re.M):
        offset = int(m.group(1), 16) - address
        code = re.sub(r'\s*[;@].*$', '', m.group(3)).replace('\t', ' ')
        note = ''
        if offset in relocs:
            symbol = function.obj.elf.symbols[relocs[offset]]
            note = matcher.names.demangle(symbol.name) or function.obj.elf.sections[symbol.shndx].name
            code = code.split(' ')[0]
        # branches inside the function by their distance
        code = re.sub(r'0x([0-9a-f]+)$', lambda b: f'+0x{int(b.group(1), 16) - address:X}'
                      if address <= int(b.group(1), 16) < address + size else b.group(0), code)
        lines.append((code, f'{offset:4X}  {code} {note}'.rstrip()))
    return lines


def print_diff(function, address, matcher, status, problems):
    size = addresses.orig_size(matcher.names.starts, address, matcher.mem.text[1])
    name = matcher.names.function(function.symbol, function.obj.name)[1]
    print(f'\n{name} @ 0x{address:08X}: {status} (ours {len(function.data)} bytes, original {size})  {function.obj.name}')
    for p in problems:
        print('   ', 'other target:' if status == 'reloc' else 'unknown target:', p)
    if status in ('match', 'unverified'):
        return
    ours = disassemble(function, address, matcher, len(function.data), True)
    theirs = disassemble(function, address, matcher, size, False)
    codes = [[re.sub(r'^(bl?x?\w*) .*0x[0-9a-f]+$', r'\1', c) for c, _ in side] for side in (ours, theirs)]
    for op, a0, a1, b0, b1 in difflib.SequenceMatcher(None, codes[0], codes[1], autojunk=False).get_opcodes():
        for i in range(max(a1 - a0, b1 - b0)):
            left = ours[a0 + i][1] if a0 + i < a1 else ''
            right = theirs[b0 + i][1] if b0 + i < b1 else ''
            print(f'{" " if op == "equal" else "|"} {left[:62]:62s}  {right[:62]}')


def main():
    sys.stdout.reconfigure(errors='backslashreplace')
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--build-dir', default=BUILD_DIR)
    ap.add_argument('--version', default='0004000000086300')
    ap.add_argument('--unit', help='only the objects whose path contains the text')
    ap.add_argument('--function', action='append', default=[], help='diff of a function (demangled name)')
    ap.add_argument('--diff', metavar='TEXT', help='diffs of all functions with the text that do not match')
    ap.add_argument('--list', metavar='STATUS', help='list the functions with the status')
    a = ap.parse_args()

    objects = load_objects(a.build_dir, a.unit)
    if not objects:
        raise SystemExit(f'no objects in {a.build_dir} - build first')
    matcher = Matcher(a.version, objects)
    names = matcher.names
    wanted = {addresses.norm(f) for f in a.function}
    order = ('match', 'unverified', 'reloc', 'prefix', 'differs', 'size', 'stub', 'unknown')
    results, chosen, seen = {}, {}, set()
    for obj in objects:
        for f in obj.functions:
            address, name, key = names.function(f.symbol, obj.name)
            if key in addresses.FOLDED or (f.symbol, f.data) in seen:
                continue                        # (an inline function is in many objects)
            seen.add((f.symbol, f.data))
            if wanted and addresses.norm(name) not in wanted or a.diff and a.diff not in name:
                continue
            if address is None:
                results.setdefault(f'?{f.symbol}', {'name': name, 'mangled': f.symbol, 'status': 'unknown',
                                                    'size': len(f.data), 'object': obj.name})
                continue
            for x in [address] + (addresses.COPIES.get(key, []) if not name.endswith(']') else []):
                status, ratio, problems = matcher.compare(f, x)
                size = addresses.orig_size(names.starts, x, matcher.mem.text[1])
                if key in names.empty_bodies and status not in ('match', 'unverified') and len(f.data) <= 4:
                    status, ratio = 'stub', 0.0
                k = f'0x{x:08X}'
                old = results.get(k)
                if old is None or order.index(status) < order.index(old['status']):
                    results[k] = {'name': name, 'mangled': f.symbol, 'status': status, 'ratio': ratio,
                                  'size': len(f.data), 'orig_size': size, 'object': obj.name}
                    if problems:
                        results[k]['targets'] = problems
                    chosen[k] = (f, x, status, problems)

    if wanted or a.diff:
        for k in sorted(chosen):
            f, x, status, problems = chosen[k]
            if wanted or status != 'match':
                print_diff(f, x, matcher, status, problems)
        if wanted and not chosen:
            print('not found (is the object built, does the function have an address?)')
        return
    counts = collections.Counter(r['status'] for r in results.values())
    sizes = collections.Counter()
    for r in results.values():
        sizes[r['status']] += r.get('orig_size') or 0
    print(f'{len(objects)} objects, {len(results)} functions: '
          + ', '.join(f'{s} {counts[s]} ({sizes[s]} bytes)' for s in order if counts[s]))
    if a.list:
        for k in sorted(results):
            if results[k]['status'] == a.list:
                r = results[k]
                print(k, f"{r.get('ratio', 0):.2f}", r['name'], '; '.join(r.get('targets', [])))
    if a.unit:
        return
    path = os.path.join(a.build_dir, 'match', 'results.json')
    if os.path.exists(path):
        before = json.load(open(path, encoding='utf-8'))['functions']
        had = {k for k, r in before.items() if r['status'] == 'match'}
        have = {k for k, r in results.items() if r['status'] == 'match'}
        print(f'since the last run: {len(have - had)} new matches, {len(had - have)} lost')
        for k in sorted(had - have):
            print('LOST', k, before[k]['name'], '->', results.get(k, {}).get('status', 'not built'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as fp:
        json.dump({'version': a.version, 'functions': results}, fp, indent=1)


if __name__ == '__main__':
    main()
