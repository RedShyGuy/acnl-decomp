#!/usr/bin/env python3
"""Compare compiled functions with the original code.elf.

    python tools/decomp/check.py [--build-dir build/gcc] [--version 0004000000086300] [--show N]
    python tools/decomp/check.py --function "SvFgName::IsEmpty() const"   (can be repeated)
    python tools/decomp/check.py --explain nn::uds   (differences of every not equivalent function
                                                      whose name contains the text)
    python tools/decomp/check.py --all --show 2000   (list the equivalent ones, too)

Every function symbol of every object in the build directory gets its original address from
the "// 0x<address>" comment above its definition in the sources (so renaming vf_0x40 to a
real name keeps working; a "// 0x..." behind a declaration in a header counts, too), or else
by its (demangled) name in config/<version>/symbols.json. The bytes are compared with the
original at that address; words the linker fills in (relocations: calls, literal pool
addresses) are masked on both sides.

Status per function (bytes; GCC's code differs from the original ARMCC code, so only functions
written in assembly reach "match" - what counts is the grade below):
  match     same size, same bytes
  differs   same size, different bytes        (shows the first differing offset)
  size      different size
  prefix    identical, but the original seems to continue (a function start is probably
            missing in symbols.json - check in Ghidra; not counted as matched)
  stub      the body in the source is still empty
  unknown   no address for the name (new name, typo, or not in symbols.json)

Results go to <build dir>/check/results.json (read by progress.py).

Grade: every implemented function gets a compiler independent similarity score
(tools/decomp/fuzzy.py: calls, member offsets, constants, control flow), graded
equivalent >= 0.97, close >= 0.85, else far. With --function the differences are listed
feature by feature. A function is done when it is equivalent.
"""
import argparse, bisect, copy, glob, hashlib, json, multiprocessing, os, pickle, re, subprocess, sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'analysis'))
import elf32                                    # noqa: E402
import elfmem                                   # noqa: E402
import fuzzy                                    # noqa: E402
import thumb                                    # noqa: E402

# the largest callee (bytes) that inline_expand treats as inlined by ARMCC
INLINE_SIZE_MAX = 1024
STUB_WORDS = {(0xE12FFF1E,), (0xE7F000F0,)}     # bx lr, GCC's trap for a missing return


def _const_template_after(n):
    """'const X<...>&' -> 'X<...> const&' (the template arguments may nest)"""
    out, i = [], 0
    for m in re.finditer(r'\bconst ([\w:]+<)', n):
        if m.start() < i:
            continue
        j, depth = m.end(), 1
        while j < len(n) and depth:
            depth += {'<': 1, '>': -1}.get(n[j], 0)
            j += 1
        k = j
        while k < len(n) and n[k] == ' ':
            k += 1
        # also a template argument: 'pair<const X<...>, V>' == 'pair<X<...> const, V>'
        before = n[:m.start()].rstrip()
        is_argument = k < len(n) and n[k] in ',>' and before.endswith(('<', ','))
        if depth == 0 and k < len(n) and (n[k] in '&*' or is_argument):
            out.append(n[i:m.start()])
            out.append(n[m.start() + len('const '):j] + ' const')
            i = j
    out.append(n[i:])
    return ''.join(out)


def norm(name):
    """compare names independent of spelling details of the demanglers"""
    n = name.replace('(anonymous namespace)', '@anon')
    n = re.sub(r'\bunsigned int\b', 'unsigned', n)
    n = re.sub(r'\bsigned char\b', 'schar', n)
    n = re.sub(r'\blong long\b', 'longlong', n)
    # the other two-word types as one word, so that 'const unsigned short' moves like 'const T'
    n = re.sub(r'\bunsigned (char|short|long)\b', r'unsigned_\1', n)
    n = n.replace('(void)', '()')
    n = re.sub(r'\bconst ([\w:]+)(?=[*&])', r'\1 const', n)    # 'const T*' == 'T const*'
    # a template argument: 'pair<const K, V>' (symbols.json) == 'pair<K const, V>' (GCC)
    n = re.sub(r'(?<=[<,])\s*const ([\w:]+)(?=\s*[,>])', r'\1 const', n)
    n = _const_template_after(n)
    return re.sub(r'\s+', '', n)


_SPLIT_CACHE = {}


def split_signature(sig):
    """'void A::B::f(int, X<a, b>) const' -> ('A::B::f', ['int', 'X<a, b>'], True)"""
    r = _SPLIT_CACHE.get(sig)
    if r is None:
        r = _SPLIT_CACHE[sig] = _split_signature(sig)
    return tuple(list(x) if isinstance(x, list) else x for x in r) if isinstance(r, tuple) else r


def _split_signature(sig):
    sig = sig.strip().replace('(anonymous namespace)', '@anon')
    sig = re.sub(r'^extern\s+"C"\s+', '', sig)        # a C function defined with its linkage
    sig = re.sub(r'(?<=>)\s+(?=>)', '', sig)          # "X<Y<Z> >" (demangler) == "X<Y<Z>>"
    sig = re.sub(r'\s*\bnoexcept$', '', sig)            # a definition with noexcept (not in the mangled name)
    sig = re.sub(r'\s*\b(?:override|final)\b', '', sig)  # an inline override in a header ("f() const override { }")
    const =sig.endswith(' const') or sig.endswith(')const')
    if const:
        sig = sig[:sig.rindex('const')].rstrip()
    # a function that returns a reference to an array: "char16 (&A::f(int))[11]" -> "A::f(int)"
    ma = re.match(r'^[^()<>]*\(\s*&\s*', sig)
    if ma and re.search(r'\)\s*\[\s*\w*\s*\]$', sig):
        depth, j = 0, ma.start() + sig[ma.start():].index('(')
        for k in range(j, len(sig)):
            depth += {'(': 1, ')': -1}.get(sig[k], 0)
            if depth == 0:
                return split_signature(sig[ma.end():k])
    if not sig.endswith(')'):
        return None
    # a function that returns a function pointer, as the demangler writes it:
    # "void (*A::f<T>(int, bool))(X&)" -> "A::f<T>(int, bool)" (the return type does not count)
    mp = re.match(r'^[^()<>]*\(\*', sig)
    if mp:
        depth, j = 0, mp.end() - 2
        for k in range(j, len(sig)):
            depth += {'(': 1, ')': -1}.get(sig[k], 0)
            if depth == 0:
                return split_signature(sig[mp.end():k])
    depth = 0
    for i in range(len(sig) - 1, -1, -1):
        depth += {')': 1, '(': -1}.get(sig[i], 0)
        if depth == 0:
            break
    head, inner = sig[:i], sig[i + 1:-1]
    # a template call operator ("F::operator()<T>(...)"): the template arguments stay with the name
    targs = ''
    mo = re.search(r'operator\s*\(\)\s*(?=<)', head)
    if mo and head.rstrip().endswith('>'):
        head, targs = head[:mo.start()] + 'operator()', head[mo.end():].rstrip()
    m = re.search(r'([\w:~@<>]+|operator\s*\S+)\s*$', head)
    if not m:
        return None
    if m.group(1).startswith('operator'):
        # an operator keeps its scope ("A::operator delete", not just "operator delete"); the
        # scope may have template arguments with blanks
        scope = head[:m.start(1)]
        if scope.endswith('::'):
            j, depth = len(scope), 0
            while j > 0:
                ch = scope[j - 1]
                if ch == '>':
                    depth += 1
                elif ch == '<':
                    depth -= 1
                elif depth == 0 and not (ch.isalnum() or ch in '_:~@'):
                    break
                j -= 1
            m = re.match(r'(.*)', scope[j:] + m.group(1))
    else:
        # the name may have template arguments with spaces and commas ("X<a, b>::f"): take
        # everything back to the first blank outside of <>
        head = head.rstrip()
        j, depth = len(head), 0
        while j > 0:
            ch = head[j - 1]
            if ch == '>':
                depth += 1
            elif ch == '<':
                depth -= 1
            elif depth == 0 and not (ch.isalnum() or ch in '_:~@'):
                break
            j -= 1
        if depth == 0 and j < len(head):
            m = re.match(r'(.*)', head[j:])
    params, depth, cur = [], 0, ''
    for ch in inner:
        if ch in '<(':
            depth += 1
        elif ch in '>)':
            depth -= 1
        if ch == ',' and depth == 0:
            params.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip() and cur.strip() != 'void':
        params.append(cur.strip())
    return m.group(1) + targs, params, const


def strip_init_list(sig):
    """'X::X(int a) : m_A(a), m_B(0)' -> 'X::X(int a)': the parameter list is the first top-level
    parenthesis group after the name, not the last one"""
    depth = 0
    for i, ch in enumerate(sig):
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
            if depth == 0:
                rest = sig[i + 1:]
                if re.match(r'\s*:(?!:)', rest):
                    return sig[:i + 1]
                return sig
    return sig


def template_args_norm(qualname):
    """'qMap<u16, u32>::qMap' (source) == 'nn::nex::qMap<unsigned short, unsigned int>::qMap'
    (demangled): inside the template arguments typedefs are spelled out, scopes dropped and
    'const T' == 'T const'; the scopes outside the arguments stay"""
    if '<' not in qualname:
        return qualname
    out, buf, depth = [], [], 0
    for ch in qualname:
        if ch == '<':
            depth += 1
            if depth == 1:
                out.append(ch)
                continue
        elif ch == '>':
            depth -= 1
            if depth == 0:
                args = re.sub(r'\b\w+\b', lambda w: TYPEDEFS.get(w.group(0), w.group(0)), ''.join(buf))
                args = re.sub(r'@?\w+::', '', norm(args))
                out.append(args)
                out.append(ch)
                buf = []
                continue
        (buf if depth > 0 else out).append(ch)
    return ''.join(out) + ''.join(buf)


def sig_key(qualname, params, const):
    return (re.sub(r'\s+', '', template_args_norm(qualname)), len(params), const)


TYPEDEFS = {'u8': 'unsigned char', 'u16': 'unsigned short', 'u32': 'unsigned int', 'bit32': 'unsigned int',
            'u64': 'unsigned long long', 's8': 'signed char', 's16': 'short', 's32': 'int',
            's64': 'long long', 'f32': 'float', 'f64': 'double', 'char16': 'char16_t',
            # the GL types of nn/gx/gx_Types.h
            'GLenum': 'unsigned int', 'GLuint': 'unsigned int', 'GLbitfield': 'unsigned int', 'GLint': 'int',
            'GLsizei': 'int', 'GLfloat': 'float', 'GLboolean': 'unsigned char', 'GLubyte': 'unsigned char',
            'GLushort': 'unsigned short', 'GLshort': 'short', 'GLbyte': 'signed char', 'GLchar': 'char',
            'GLclampf': 'float', 'GLintptr': 'int', 'GLsizeiptr': 'int'}
TYPE_WORDS = {'int', 'char', 'short', 'long', 'unsigned', 'signed', 'float', 'double', 'bool', 'void', 'const'}


def param_type(p):
    """'const StationId& stationId' and 'nn::pia::StationId const&' -> 'StationIdconst&': the type
    of a parameter without its name, default value, scopes and typedefs"""
    p = p.split('=')[0].strip()
    p = re.sub(r'\(\s*\*\s*[A-Za-z_]\w*\s*\)', '(*)', p)    # 'void (*func)(T)' -> 'void (*)(T)'
    p = re.sub(r'\(\s*&\s*[A-Za-z_]\w*\s*\)', '(&)', p)     # 'char16 (&buffer)[9]' -> 'char16 (&)[9]'
    p = re.sub(r'\[\s*(\d+)u\s*\]', r'[\1]', p)             # an array bound of the demangler ('[9u]')
    m = re.match(r'^(.*[\s*&])([A-Za-z_]\w*)$', p)
    if m and m.group(1).strip() and m.group(2) not in TYPE_WORDS and m.group(2) not in TYPEDEFS:
        p = m.group(1).strip()
    p = re.sub(r'\b\w+\b', lambda w: TYPEDEFS.get(w.group(0), w.group(0)), p)
    p = re.sub(r'\b\w+::', '', p)
    m = re.match(r'^const\s+(.+?)\s*([*&]+)$', p)          # 'const X<T>&' == 'X<T> const&'
    if m:
        p = f'{m.group(1)} const{m.group(2)}'
    return norm(p)


def typed_key(qualname, params, const):
    """the key of an overload with the same number of parameters as another one"""
    return (re.sub(r'\s+', '', template_args_norm(qualname)), tuple(param_type(p) for p in params), const)


# typed_key -> address of the definitions in the sources (filled by source_addresses)
SOURCE_BY_TYPES = {}
# typed_key -> [(qualified names, address)] for keys that several definitions share: the scopes
# inside template arguments are dropped ("list<JobDetectNATType::Request>" and
# "list<JobNATCheckBase::Request>" give the same key), so these are told apart by the class-qualified
# names the source spells out
DUP_CANDIDATES = {}
# address -> the 'A::B' pairs of the signature of its definition in the sources
ADDR_SCOPES = {}
# key -> [(qualified names, address)] of the deleting destructors named in the sources
DELETING_CANDIDATES = {}


def scoped_names(text):
    """the 'A::B' pairs of a signature (without blanks)"""
    return set(re.findall(r'\w+::~?\w+', re.sub(r'\s+', '', text)))


def resolve_dup(key, demangled):
    """the address of the definition of an ambiguous key whose qualified names all occur in the
    demangled name (None if not exactly one)"""
    names = scoped_names(demangled)
    hits = {a for pairs, a in DUP_CANDIDATES.get(key, ()) if pairs <= names}
    return hits.pop() if len(hits) == 1 else None


def scope_conflict(tkey, addr, demangled):
    """the scopes of the types are dropped in the keys: "operator new(unsigned, pead::Heap*, int)" must
    not take the definition with "sead::Heap*" (a scope pair of the source that the demangled name
    spells with another scope)"""
    if not tkey[0].startswith('operator'):
        return False                # (only the global operators of pead and sead share their names)
    names = scoped_names(demangled)
    tails = {pair.split('::')[-1] for pair in names}
    pairs = ADDR_SCOPES.get(addr, ())
    return any(p not in names and p.split('::')[-1] in tails for p in pairs)


def source_by_types(parsed, demangled):
    """the address of the definition with the same parameter types"""
    tkey = typed_key(*parsed)
    if tkey in DUP_CANDIDATES:
        addr = resolve_dup(tkey, demangled)
        if addr is not None:
            return addr
    addr = SOURCE_BY_TYPES.get(tkey)
    if addr is not None:
        return None if scope_conflict(tkey, addr, demangled) else addr
    # a parameter type the source spells with a typedef of a class ("AnimationList*" for
    # "LinkList<AnimationLink,0l>*"): the overload that agrees in the most other parameters, if
    # exactly one does
    best, best_n = set(), 0
    for key, a in _types_index().get((tkey[0], tkey[2], len(tkey[1])), ()):
        n = sum(x == y for x, y in zip(key[1], tkey[1]))
        if key in DUP_CANDIDATES:
            # (an instance of a template for several argument types: the one whose scopes match)
            a = resolve_dup(key, demangled)
            if a is None:
                continue
        if n > best_n:
            best, best_n = {a}, n
        elif n == best_n:
            best.add(a)
    if len(best) == 1 and best_n >= len(tkey[1]) - 1:
        addr = best.pop()
        return None if scope_conflict(tkey, addr, demangled) else addr
    return None


_TYPES_INDEX = [None, None]


def _types_index():
    """SOURCE_BY_TYPES by (name, const, number of parameters), in its order (rebuilt when it changed)"""
    state = (len(SOURCE_BY_TYPES), id(SOURCE_BY_TYPES))
    if _TYPES_INDEX[0] != state:
        index = {}
        for key, a in SOURCE_BY_TYPES.items():
            index.setdefault((key[0], key[2], len(key[1])), []).append((key, a))
        _TYPES_INDEX[:] = [state, index]
    return _TYPES_INDEX[1]


# (key, deleting) -> address of the this-adjusting thunk named in the sources ("(thunk)" lines)
THUNKS = {}
# (address of the function, deleting, this-adjustment) -> address of its thunk (for overloads)
THUNKS_BY_FUNC = {}
# keys of functions that armlink folded with another function ("// 0x... (folded)"): the address only
# resolves their calls, the body is compared with the other function
FOLDED = set()
# key -> addresses of further identical copies of the function ("// 0x... (copy)" lines)
COPIES = {}
# symbol -> (data, size, syminfo) of GCC's "f.part.N" clones in the object being compared (ipa-split:
# GCC moved a part of f there and calls it from f): counted as part of the body of f
PART_CLONES = {}
# repository-relative source path -> address of ARMCC's static initializer of the file
# ("// 0x... (static initializer)" on a line of its own; compared with GCC's _GLOBAL__sub_I_)
STATIC_INITS = {}


def source_addresses():
    """(name, parameter count, const) -> address, from the '// 0x...' comments in the sources.
    Also returns the keys whose body is still empty (generated stubs), and for destructors the
    address of the deleting variant (a second comment line that says 'deleting')."""
    out, dup, empty, deleting = {}, set(), set(), {}
    for d in ('src', 'lib', 'modules'):
        for path in (glob.glob(os.path.join(ROOT, d, '**', '*.cpp'), recursive=True) + glob.glob(os.path.join(ROOT, d, '**', '*.c'), recursive=True)):
            ns, pending, sig, body_of, pending_del = [], None, None, None, None
            pending_local = None
            pending_symbol = None
            pending_thunks = []
            pending_copies = []
            pending_folded = False
            text = open(path, encoding='utf-8', errors='replace').read()
            # explicit instantiations ("template class X<arg>;"): a member defined as X<T>::f under
            # "template <typename T>" is compared as X<arg>::f
            instances = [(m.group(1).split('::')[-1], m.group(2).strip())
                         for m in re.finditer(r'template\s+class\s+([\w:]+?)\s*<(.*)>\s*;', text)]
            for line in text.splitlines():
                st = line.strip()
                if body_of is not None and st:
                    if st == '}':
                        empty.add(body_of)
                    body_of = None
                m = re.match(r'namespace\s*(\w*)\s*\{', st)
                if m:
                    ns.append(m.group(1) or '@anon')
                    continue
                if re.match(r'\}\s*//\s*namespace', st) and ns:
                    ns.pop()
                    continue
                m = re.match(r'//\s*0x([0-9A-Fa-f]{6,8})(?![0-9A-Fa-f])', st)
                if m and 'static initializer' in st:
                    rel = os.path.relpath(path, ROOT).replace(os.sep, '/')
                    STATIC_INITS[rel] = int(m.group(1), 16) & ~1
                    continue
                if m:
                    if re.search(r'\((?:folded|import thunk)\)', st):
                        # armlink folded the code with another function at this address: the address is
                        # used for the calls of the function, its body is compared only once (there);
                        # "(import thunk)": a function of a CRO module that code.bin calls through its
                        # static.crs import thunk at this address (the body is module code, not compared)
                        pending, sig = int(m.group(1), 16) & ~1, ''
                        pending_folded = True
                    elif 'thunk' in st:
                        # the this-adjusting thunk of a secondary base ("(thunk)", for a destructor
                        # also "(deleting thunk)"); like the deleting destructor, before or after
                        # with two secondary bases the line names the this-adjustment ("(thunk 92)")
                        mo = re.search(r'thunk\s+(\d+)', st)
                        pending_thunks.append(('deleting' in st, int(m.group(1), 16) & ~1, int(mo.group(1)) if mo else None))
                        if pending is None:
                            pending, sig = -1, ''
                    elif re.search(r'\(copy\)', st):
                        # another copy of the same function in the original (ARMCC emitted it in
                        # several objects); compared with the same GCC function
                        pending_copies.append(int(m.group(1), 16) & ~1)
                        if pending is None:
                            pending, sig = -1, ''
                    elif 'deleting' in st:
                        # GCC's D0 variant; the line of the complete destructor may come before or after
                        pending_del, sig = int(m.group(1), 16) & ~1, ''
                        if pending is None:
                            pending = -1
                    else:
                        pending, sig = int(m.group(1), 16) & ~1, ''
                    # a member of a class inside a function ("[local class f(int)::C]"): demangled
                    # "ns::f(int)::C::g()", which split_signature keys as "::C::g"
                    lm = re.search(r'\[local class [^\]]*?(\w+)\]', st)
                    pending_local = '::' + lm.group(1) if lm else None
                    # the symbol of a C function that a macro renames ("[symbol nexZlib_deflate]")
                    sm = re.search(r'\[symbol (\w+)\]', st)
                    pending_symbol = sm.group(1) if sm else None
                    continue
                if re.match(r'//\s*ctor (candidate|address unknown)', st):
                    pending, sig = -1, ''                 # no verified address: only track empty bodies
                    continue
                if pending is None or not st or st.startswith('//'):
                    continue
                # a C definition in the old style ("f(a, b) int a; char* b; {", the zlib sources):
                # the parameter declarations between ')' and '{' are not the end of a declaration
                if path.endswith('.c'):
                    st = re.sub(r'/\*.*?\*/', '', st).strip()
                knr = path.endswith('.c') and st.endswith(';') and '{' not in st and re.search(r'\)\s*(?:[^;(){}]*;\s*)*$', sig.strip()) \
                    and re.match(r'^[\w\s*\[\]]+;$', re.sub(r'\s*/\*.*?\*/\s*$', '', st))
                sig += ' ' + st
                if knr:
                    continue
                if '{' in st or st.endswith(';'):
                    head = sig.split('{')[0].rstrip()
                    # a variable whose initializer calls a function ("static T* s_p = f(4);" under the
                    # address of the variable): no definition of f
                    if '=' in head.split('(')[0] and 'operator' not in head.split('(')[0]:
                        pending, sig, pending_del, pending_thunks, pending_copies = None, None, None, [], []
                        continue
                    if path.endswith('.c'):
                        head = re.sub(r'\)(?:\s*[^;(){}]+;)+\s*$', ')', head)
                    parsed = split_signature(strip_init_list(head.rstrip(';')))   # also declarations
                    sig_text = sig
                    pending_addr, pending, sig = pending, None, None
                    del_addr, pending_del = pending_del, None
                    thunk_addrs, pending_thunks = pending_thunks, []
                    copy_addrs, pending_copies = pending_copies, []
                    if not parsed:
                        continue
                    name, params, const = parsed
                    if pending_symbol:
                        name, pending_symbol = pending_symbol, None
                    # definitions inside "namespace a {" may or may not repeat "a::"
                    full = name if not ns or name.startswith(ns[0] + '::') else '::'.join(ns + [name])
                    if pending_local:
                        full, pending_local = pending_local + '::' + name, None
                    m = re.match(r'\s*template\s*<([^>]*)>', sig_text)
                    if m:
                        for p in re.findall(r'(?:typename|class)\s+(\w+)', m.group(1)):
                            for short, arg in instances:
                                full = full.replace(f'{short}<{p}>', f'{short}<{arg}>')
                    key = sig_key(full, params, const)
                    if del_addr is not None:
                        deleting[key] = del_addr
                        DELETING_CANDIDATES.setdefault(key, []).append((scoped_names(full), del_addr))
                    if copy_addrs:
                        COPIES.setdefault(key, []).extend(copy_addrs)
                    if pending_folded:
                        FOLDED.add(key)
                        pending_folded = False
                    for is_del, t_addr, t_off in thunk_addrs:
                        THUNKS[(key, is_del, t_off)] = t_addr
                        if pending_addr >= 0:
                            # (overloads with the same number of parameters share the key above)
                            THUNKS_BY_FUNC[(pending_addr, is_del, t_off)] = t_addr
                    if pending_addr >= 0:
                        if key in out and out[key] != pending_addr:
                            dup.add(key)
                        out[key] = pending_addr
                        tkey = typed_key(full, params, const)
                        DUP_CANDIDATES.setdefault(tkey, []).append((scoped_names(full + '(' + ','.join(params) + ')'), pending_addr))
                        ADDR_SCOPES[pending_addr] = scoped_names(full + '(' + ','.join(params) + ')')
                        SOURCE_BY_TYPES[tkey] = pending_addr
                    # a constructor with an initializer list does something even with an empty body
                    has_init_list = re.search(r'\)\s*:(?!:)', sig_text.split('{')[0]) is not None
                    if has_init_list:
                        pass
                    elif re.search(r'\{\s*\}', st):
                        empty.add(key)
                    elif st.endswith('{'):
                        body_of = key
    for k in list(DUP_CANDIDATES):
        if len({a for _, a in DUP_CANDIDATES[k]}) < 2:
            del DUP_CANDIDATES[k]
    for k in dup:
        out.pop(k, None)                          # ambiguous overloads: fall back to symbols.json
    # declarations in headers with the address behind them ("void f(int); // 0x00123456"):
    # used where no definition in a .cpp has the address (inline or not yet written functions,
    # and names that correct symbols.json)
    for key, address in header_addresses().items():
        out.setdefault(key, address)
    for key, copies in HEADER_COPIES.items():
        COPIES.setdefault(key, []).extend(c for c in copies if c not in COPIES.get(key, []))
    return out, empty, deleting


# key -> further copies of inline functions of the headers ("// 0x... (copy)" in the line before the
# declaration, filled by header_addresses)
HEADER_COPIES = {}


def header_addresses():
    """(name, parameter count, const) -> address of the declarations in the headers that end
    with a '// 0x...' comment; names are qualified by the enclosing namespaces and classes"""
    out, dup = {}, set()
    by_types = {}                                 # typed_key -> addresses
    for d in ('src', 'lib', 'modules', 'include'):
        for path in glob.glob(os.path.join(ROOT, d, '**', '*.h'), recursive=True):
            scopes = []                           # (name or None, brace depth inside it)
            depth = 0
            pending_scope = None
            stmt = ''
            pending_copies = []
            for line in open(path, encoding='utf-8', errors='replace'):
                code, _, comment = line.partition('//')
                st = code.strip()
                mc = re.match(r'\s*0x([0-9A-Fa-f]{8})\s*\(copy\)\s*$', comment) if not st else None
                if mc:
                    pending_copies.append(int(mc.group(1), 16) & ~1)
                    continue
                # (a class defined with its qualified name: "class sead::HostIOMgr::Parameter")
                m = re.match(r'(?:namespace|class|struct)\s+((?:\w+::)*\w*)', st)
                if m and not st.endswith(';'):
                    pending_scope = m.group(1) or '@anon'
                if st and not st.startswith('#'):
                    stmt += ' ' + st
                # an inline function defined on one line: "int f() const { return x; } // 0x..."
                one_line = stmt.split('{')[0].strip() if '{' in st and st.endswith('}') and \
                    code.count('{') == code.count('}') else None
                for ch in code:
                    if ch == '{':
                        depth += 1
                        scopes.append((pending_scope, depth))
                        pending_scope = None
                        stmt = ''
                    elif ch == '}':
                        if scopes and scopes[-1][1] == depth:
                            scopes.pop()
                        depth -= 1
                        stmt = ''
                # the signature line of an inline function over several lines:
                # "virtual int f(int x) const // 0x..." (the body follows; also "f() override // 0x...")
                sig_line = re.search(r'\)\s*(?:const\s*)?(?:(?:override|final)\s*)*$', st) and \
                    re.match(r'\s*0x[0-9A-Fa-f]{8}', comment)
                if st.endswith(';') or st.endswith(':') or one_line or sig_line:
                    decl, stmt = (one_line or stmt.strip().rstrip(';')), ''
                    m = re.match(r'\s*0x([0-9A-Fa-f]{8})(?![0-9A-Fa-f])', comment)
                    if not m or '(' not in decl or decl.startswith(('typedef', 'using', 'return')):
                        continue
                    decl = re.sub(r'^(?:(?:static|virtual|inline|explicit|extern\s+"C"|DECOMP_[A-Z_]+)\s+)+', '', decl)
                    # a defaulted special member ("X() = default;"): the declaration ends with the parameter list
                    decl = re.sub(r'\)\s*=\s*default\s*$', ')', decl)
                    # a constructor with a member initializer list ("X() : a(1), b(2) {}"): the
                    # declaration ends with the parameter list, not with the last initializer
                    mi = re.search(r'\)\s*:\s*[A-Za-z_]', decl)
                    if mi:
                        decl = decl[:mi.start() + 1]
                    parsed = split_signature(decl)
                    if not parsed:
                        continue
                    name, params, const = parsed
                    prefix = [n for n, _ in scopes if n]
                    if prefix and not name.startswith('::'.join(prefix) + '::'):
                        name = '::'.join(prefix + [name.split('::')[-1]]) if '::' not in name else name
                    key = sig_key(name, params, const)
                    address = int(m.group(1), 16) & ~1
                    if key in out and out[key] != address:
                        dup.add(key)
                    out[key] = address
                    by_types.setdefault(typed_key(name, params, const), set()).add(address)
                    if pending_copies:
                        HEADER_COPIES.setdefault(key, []).extend(pending_copies)
                        pending_copies = []
    for k in dup:
        out.pop(k, None)
    # overloads with the same number of parameters that only the headers declare (functions not yet
    # written): told apart by their parameter types; definitions in the sources come first
    for tkey, addrs in by_types.items():
        if len(addrs) == 1:
            SOURCE_BY_TYPES.setdefault(tkey, next(iter(addrs)))
    return out


# (the qualified name may have template arguments: a static member of a specialization)
VARIABLE_RE = re.compile(r'([A-Za-z_]\w*(?:<[^<>;=]*(?:<[^<>;=]*>[^<>;=]*)*>)?(?:::[A-Za-z_]\w*(?:<[^<>;=]*(?:<[^<>;=]*>[^<>;=]*)*>)?)*)\s*(?:\[[^\]]*\]\s*)*\s*(?:\)\s*\(.*\))?\s*(?:=.*)?;\s*(?://.*)?$')
# a variable with constructor arguments ("Heap s_Heap(16, buffer, size);"), tried when VARIABLE_RE
# does not match (a function pointer declarator would match this, too)
VARIABLE_INIT_RE = re.compile(r'([A-Za-z_]\w*(?:<[^<>;=()]*>)?(?:::[A-Za-z_]\w*(?:<[^<>;=()]*>)?)*)\s*\(.*\);\s*(?://.*)?$')


# GCC's vtable address points by vtable symbol (filled by main)
VTABLE_ADDRESS_POINTS = {}


def header_statics():
    """the statics of inline functions in the headers: "// 0x... (guard 0x...)" above a line
    "static ...;" inside a function body. Namespaces and classes are followed by their braces, so
    the name is the one of the class ("a::B::s_x", see variable_address)"""
    out = {}
    paths = []
    for d in ('lib', 'src', 'modules', 'include'):
        paths += glob.glob(os.path.join(ROOT, d, '**', '*.h'), recursive=True)
    for path in paths:
        scopes, pending_scope, pending = [], None, []
        for line in open(path, encoding='utf-8', errors='replace'):
            st = line.split('//')[0].strip() if not line.strip().startswith('//') else ''
            raw = line.strip()
            # the static of a class template: one line per instance, "// 0x... (guard 0x...) [<args>]"
            m = re.match(r'//\s*0x([0-9A-Fa-f]{6,8})\s*(\(.*?\))?\s*(?:\[(<.*>)\])?\s*$', raw)
            if m:
                g = re.search(r'guard\s+0x([0-9A-Fa-f]{6,8})', m.group(2) or '')
                pending.append((int(m.group(1), 16), int(g.group(1), 16) if g else None, m.group(3)))
                continue
            if pending and st:
                if st.startswith('static ') and st.endswith(';'):
                    vm = VARIABLE_RE.search(st) or VARIABLE_INIT_RE.search(st)
                    if vm:
                        for address, guard, targs in pending:
                            names = [s[1] for s in scopes if s[0] in ('ns', 'cls')]
                            if targs and names:
                                names[-1] += targs
                            full = '::'.join(names + [vm.group(1)])
                            out[norm(full)] = address
                            if guard is not None:
                                out['guard variable for ' + norm(full)] = guard
                pending = []
            if not st:
                continue
            m = re.match(r'(?:namespace\s*(\w*)|(?:class|struct)\s+(\w+)[^;]*)$', st.split('{')[0].strip())
            if m and not st.endswith(';'):
                pending_scope = ('ns', m.group(1) or '@anon') if st.startswith('namespace') else ('cls', m.group(2))
            for c in st:
                if c == '{':
                    scopes.append(pending_scope or ('blk', None))
                    pending_scope = None
                elif c == '}' and scopes:
                    scopes.pop()
    return out


# address -> size in bytes of the arrays of simple types among the source variables ("f32 s_X[3]"; filled by
# source_variables, for the loads of their elements)
VARIABLE_EXTENTS = {}
SIMPLE_TYPE_SIZES = {'f32': 4, 'float': 4, 's32': 4, 'u32': 4, 'int': 4, 'unsigned int': 4, 's16': 2, 'u16': 2,
                     'short': 2, 'u8': 1, 's8': 1, 'bool': 1, 'char': 1}


def source_variables():
    """normalized qualified name -> address of the global variables defined in the sources under a
    '// 0x...' comment (e.g. "// 0x00975F84" above "AutoStackManager* Thread::s_pAutoStackManager;")"""
    out = header_statics()
    paths = []
    for d in ('src', 'lib', 'modules'):
        paths += (glob.glob(os.path.join(ROOT, d, '**', '*.cpp'), recursive=True) + glob.glob(os.path.join(ROOT, d, '**', '*.c'), recursive=True))
    for path in paths:
            ns, pending, guard, decl = [], None, None, ''
            for line in open(path, encoding='utf-8', errors='replace'):
                st = line.strip()
                m = re.match(r'namespace\s*(\w*)\s*\{', st)
                if m:
                    ns.append(m.group(1) or '@anon')
                    continue
                if re.match(r'\}\s*//\s*namespace', st) and ns:
                    ns.pop()
                    continue
                m = re.match(r'//\s*0x([0-9A-Fa-f]{6,8})\s*(\(.*\))?\s*$', st)
                if m and 'static initializer' in st:
                    continue                      # a function (STATIC_INITS), no variable
                if m:
                    pending, decl = int(m.group(1), 16), ''
                    # a function's static whose guard ARMCC put elsewhere: "(guard 0x...)"
                    g = re.search(r'guard\s+0x([0-9A-Fa-f]{6,8})', m.group(2) or '')
                    guard = int(g.group(1), 16) if g else None
                    continue
                if pending is None or not st or st.startswith('//'):
                    continue
                if re.match(r'template\s*<\s*>$', st):
                    continue                      # an explicit specialization: the definition follows
                # a declaration over several lines (constructor arguments)
                decl = (decl + ' ' + st).strip()
                if not decl.endswith(';') and '{' not in decl and decl.count('(') > decl.count(')'):
                    continue
                # an initializer list over several lines ("T s_Table[] = {" ... "};")
                if not decl.endswith(';') and '=' in decl and decl.count('{') > decl.count('}'):
                    continue
                st, decl = decl, ''
                address, pending = pending, None
                st = re.sub(r'^template\s*<\s*>\s*', '', st)
                if st.startswith('template'):
                    continue                      # an explicit instantiation (a function)
                # a brace before "=" is a function body, after it an initializer list
                if '{' in st.split('=')[0] or st.startswith('extern "C"'):
                    continue
                # "extern const u8 s_Blob[];": data that is not in the source (e.g. a firmware
                # image in .rodata); the declaration names the address
                if st.startswith('extern '):
                    st = st[len('extern '):]
                # "u8 s_Stacks[2][0x1000] DECOMP_ALIGN(8);" - the attribute is no name
                st = re.sub(r'\s*(DECOMP_ALIGN\s*\([^)]*\)|__attribute__\s*\(\(.*?\)\))', '', st)
                m = VARIABLE_RE.search(st) or VARIABLE_INIT_RE.search(st)
                if not m or '(' in st.split(m.group(1))[0].replace('(*', ''):
                    continue
                name = m.group(1)
                full = name if not ns or name.startswith(ns[0] + '::') else '::'.join(ns + [name])
                out[norm(full)] = address
                if guard is not None:
                    out['guard variable for ' + norm(full)] = guard
                e = re.match(r'(?:static\s+)?(?:const\s+)?([a-z][\w ]*?)\s+[\w:]+\[(\d+)\]\s*(?:=|;)', st)
                if e and e.group(1) in SIMPLE_TYPE_SIZES:
                    VARIABLE_EXTENTS[address] = SIMPLE_TYPE_SIZES[e.group(1)] * int(e.group(2))
    return out


def tool(name):
    for c in (os.environ.get('DEVKITARM', ''), r'C:\devkitPro\devkitARM', '/opt/devkitpro/devkitARM'):
        p = os.path.join(c, 'bin', 'arm-none-eabi-' + name + ('.exe' if os.name == 'nt' else ''))
        if c and os.path.exists(p):
            return p
    return 'arm-none-eabi-' + name


# the demangled names of earlier runs (c++filt is slow to start; the result of a name never changes)
DEMANGLE_CACHE = os.path.join(ROOT, 'build', 'demangle_cache.json')
_DEMANGLED = None


def _demangle_cache():
    global _DEMANGLED
    if _DEMANGLED is None:
        try:
            with open(DEMANGLE_CACHE, encoding='utf-8') as fp:
                _DEMANGLED = json.load(fp)
        except (OSError, ValueError):
            _DEMANGLED = {}
    return _DEMANGLED


def demangle(names):
    if not names:
        return {}
    cache = _demangle_cache()
    missing = sorted({n for n in names if n not in cache})
    if missing:
        p = subprocess.run([tool('c++filt')], input='\n'.join(missing), capture_output=True, text=True)
        cache.update(zip(missing, p.stdout.splitlines()))
        os.makedirs(os.path.dirname(DEMANGLE_CACHE), exist_ok=True)
        tmp = DEMANGLE_CACHE + '.tmp'
        with open(tmp, 'w', encoding='utf-8') as fp:
            json.dump(cache, fp)
        os.replace(tmp, DEMANGLE_CACHE)
    return {n: cache.get(n, n) for n in names}


def masked_words(data, relocs, size):
    words = []
    rmask = {off: elf32.reloc_mask(t) for off, t, _ in relocs}
    for o in range(0, size - size % 4, 4):
        w = int.from_bytes(data[o:o + 4], 'little')
        words.append(w & ~rmask.get(o, 0) & 0xFFFFFFFF)
    return words


def load_targets(version):
    db = json.load(open(os.path.join(ROOT, 'config', version, 'symbols.json'), encoding='utf-8'))
    by_name = {}
    # the same name can come from several sources: the better tier wins (A before B before C)
    for f in sorted(db['functions'], key=lambda f: (f.get('tier') or 'Z', f['addr'])):
        by_name.setdefault(norm(f['name']), f['addr'] & ~1)
    for c in db['classes']:
        for vt in c['vtables']:
            for e in vt['entries']:
                if e.get('label') and e.get('owner') == c['name']:
                    by_name.setdefault(norm(e['label']), e['addr'] & ~1)
    starts = sorted(set(a & ~1 for a in db['function_starts']))
    return by_name, starts, db


def is_ctor_dtor(name):
    """ARM C++ ABI: constructors and destructors return 'this'"""
    m = re.match(r'(?:.*::)?([~\w]+)::(~?)(\w+)\(', name or '')
    return bool(m) and (m.group(2) == '~' or m.group(1) == m.group(3))


def is_structor_name(name):
    """whether the demangled name is that of a constructor or destructor (also of a class template:
    "nn::nex::qVector<unsigned char>::~qVector()")"""
    prefix = name.split('(')[0]
    while True:
        stripped = re.sub(r'<[^<>]*>', '', prefix)
        if stripped == prefix:
            break
        prefix = stripped
    parts = prefix.split('::')
    return len(parts) >= 2 and parts[-1].lstrip('~') == parts[-2] and parts[-1] != ''


def arm_branch_target(addr, word):
    """target of the B/BL instruction word at addr (None if it is none)"""
    if (word & 0x0E000000) != 0x0A000000 or (word >> 28) != 0xE:
        return None
    off = word & 0xFFFFFF
    if off & 0x800000:
        off -= 0x1000000
    return addr + 8 + (off << 2)


def armcc_call_thunk(mem, addr, first_word, target):
    """ARMCC's this-adjusting thunk that calls the function instead of branching to it:
    "sub r0, r0, #n; push {r4, lr}; bl f; pop {r4, pc}" (GCC: "sub r0, r0, #n; b f"); for a deleting
    destructor "...; bl complete dtor; pop {r4, lr}; b operator delete", and GCC branches to the
    deleting destructor, which does the same"""
    if target is None or mem.u32(addr) != first_word or mem.u32(addr + 4) != 0xE92D4010:
        return False
    called = arm_branch_target(addr + 8, mem.u32(addr + 8))
    if called is None or (mem.u32(addr + 8) & 0x01000000) == 0:
        return False
    if mem.u32(addr + 12) == 0xE8BD8010:
        return called == target
    if mem.u32(addr + 12) != 0xE8BD4010:
        return False
    deleter = arm_branch_target(addr + 16, mem.u32(addr + 16))
    # the deleting destructor of the original: "push {r4, lr}; bl complete dtor; pop {r4, lr}; b delete"
    return (deleter is not None and mem.u32(target) == 0xE92D4010
            and arm_branch_target(target + 4, mem.u32(target + 4)) == called
            and mem.u32(target + 8) == 0xE8BD4010
            and arm_branch_target(target + 12, mem.u32(target + 12)) == deleter)


def orig_size(starts, addr, limit):
    i = bisect.bisect_right(starts, addr)
    nxt = starts[i] if i < len(starts) else limit
    return nxt - addr


def decode_text(b, controls=True):
    """the bytes of a C string as text: printable ASCII (with tab / line breaks unless not
    controls), or Shift-JIS with Japanese characters (the error messages of mw::qre); None for
    other data"""
    if not b or any(c < 0x20 and not (controls and c in (9, 10, 13)) for c in b) or 0x7F in b:
        return None
    if all(c < 0x80 for c in b):
        return b.decode('ascii')
    try:
        s = b.decode('shift_jis')
    except UnicodeDecodeError:
        return None
    return s if any(ord(c) >= 0x3000 for c in s) else None


def mem_cstr(mem, a, maxlen=512):
    """the C string at a in the original (see decode_text)"""
    if not mem.valid(a):
        return None
    o = a - mem.base
    e = mem.mem.find(b'\0', o, o + maxlen)
    # no control characters: data of the original that only looks like text ("CWAT" + 0x0A is a
    # char[4] magic followed by other data)
    return decode_text(bytes(mem.mem[o:e]), controls=False) if e >= 0 else None


_BL_COUNTS = {}


def orig_call_count(mem, addr):
    """how many bl instructions of the original call addr (the text is scanned once)"""
    if not _BL_COUNTS:
        counts = Counter()
        lo, hi = mem.text
        for a in range(lo, hi - 3, 4):
            w = mem.u32(a)
            if (w & 0x0F000000) == 0x0B000000 and (w >> 28) != 0xF:
                off = w & 0xFFFFFF
                if off & 0x800000:
                    off -= 0x1000000
                counts[a + 8 + off * 4] += 1
        _BL_COUNTS['counts'] = counts
    return _BL_COUNTS['counts'][addr]


def veneer_target(mem, target, plain_branch=False):
    """the function behind armlink's veneers: ARM to Thumb ("add ip, pc, #1 ; bx ip", or #n to a function
    further on), long ones ("ldr pc, [pc, #-4]; .word f"), and a plain "b" to such a veneer; plain_branch: also a
    "b f" to any function (a branch island between other functions; for call targets, the same on both sides)"""
    for _ in range(3):
        if not mem.in_text(target):
            break
        w = mem.u32(target)
        if (w & 0xFFFFFF01) == 0xE28FC001 and mem.u32(target + 4) == 0xE12FFF1C:
            target = (target + 8 + (w & 0xFE)) & ~1
        elif w == 0xE51FF004 and mem.in_text(mem.u32(target + 4) & ~1):
            target = mem.u32(target + 4) & ~1
        elif w in (0xE320F000, 0xE1A00000) and (mem.u32(target + 4) & 0xFFFFFF01) == 0xE28FC001:
            target += 4                                     # a nop that falls into a veneer
        elif (w & 0xFF000000) == 0xEA000000:
            t = target + 8 + fuzzy._sext24(w & 0xFFFFFF) * 4
            tw = mem.u32(t) if mem.in_text(t) else 0
            if tw == 0xE51FF004 or ((tw & 0xFFFFFF01) == 0xE28FC001 and mem.u32(t + 4) == 0xE12FFF1C) or (
                    (tw & 0xFF000000) == 0xEA000000 and veneer_target(mem, t) != t) or (
                    plain_branch and mem.in_text(t)):
                # (a branch to a veneer, or to another branch that ends in one)
                target = t
            else:
                break
        else:
            break
    return target


def make_fuzzy_pair(mem, db, starts, names, by_source, by_name, variables=None):
    """-> f(data, size, syminfo, addr, orig_size) = (features of the object function,
    features of the original), both with call targets / literals in the same terms:
    ('fn', address) ('addr', vptr) ('str', text) ('k', value) ('data',) ('rodata',) ('name', n)"""
    start_set = set(starts)
    thumb_starts = {s & ~1 for s in db['function_starts'] if s & 1}
    # functions the sources name by address (e.g. Thumb veneers like nnosDefaultUnexpectedHandler)
    source_set = {a for a in by_source.values() if a >= 0}
    addr_name = {}
    for f in sorted(db['functions'], key=lambda f: (f.get('tier') or 'Z', f['addr'])):
        addr_name.setdefault(f['addr'] & ~1, f['name'])
    vptrs = {}
    for c in db['classes']:
        for vt in c['vtables']:
            if vt.get('offset_to_top', 0) == 0:
                vptrs.setdefault(c['name'], vt['addr'])
    vptr_set = {vt['vptr'] for c in db['classes'] for vt in c['vtables']}
    data_end = db['binary']['data'][1]
    # system calls that ARMCC inlines (__svc) but GCC calls as tiny wrapper functions
    inline_svc = {}
    c_functions = {}                     # the first address of each name of by_source (C functions)
    svc_h = os.path.join(ROOT, 'lib', 'nn', 'include', 'nn', 'svc', 'svc_Api.h')
    if os.path.exists(svc_h):
        for m in re.finditer(r'NN_SVC_INLINE\((0x[0-9A-Fa-f]+)\)[^;(]*?(\w+)\(', open(svc_h, encoding='utf-8').read()):
            inline_svc[f'nn::svc::{m.group(2)}'] = int(m.group(1), 16)

    def svc_stub(target):
        """number of the system call if the function at target is just 'svc N; bx lr'"""
        if not mem.in_text(target):
            return None
        w0, w1 = mem.u32(target), mem.u32(target + 4)
        return w0 & 0xFFFFFF if (w0 & 0xFF000000) == 0xEF000000 and w1 == 0xE12FFF1E else None

    def mine_key(info, is_call=False):
        name, typ = info[0], info[1]
        if not name or typ == 3:
            return None
        dn = names.get(name, name)
        if dn.split('(')[0] in inline_svc:
            return ('svc', inline_svc[dn.split('(')[0]])
        parsed = split_signature(dn)
        addr = by_source.get(sig_key(*parsed)) if parsed else None
        if addr is not None and scope_conflict(typed_key(*parsed), addr, dn):
            addr = None
        if addr is None and parsed:
            addr = source_by_types(parsed, dn)       # overloads with as many parameters
        if addr is None and not parsed:
            # a C function (no parameter list in the name): by its name alone
            if not c_functions:
                for k, a in by_source.items():
                    c_functions.setdefault(k[0], a)
            addr = c_functions.get(re.sub(r'\s+', '', dn))
        if addr is None:
            addr = by_name.get(norm(dn))
        if addr is None and parsed:
            # a function template: the demangled name starts with the return type
            addr = by_name.get(norm(f"{parsed[0]}({', '.join(parsed[1])})" + (' const' if parsed[2] else '')))
        if addr is None and '(' in dn:
            addr = by_name.get(norm(dn.split('(')[0]))     # symbols.json name without parameters
        fam = fuzzy.runtime_family(dn) or (fuzzy.runtime_family(addr_name.get(addr & ~1)) if addr is not None else None)
        if fam:
            return ('rt', fam)
        if addr is not None:
            return orig_fn(addr & ~1)
        if '(' not in dn and not is_call and typ != 2:
            return ('data',)                       # global variable defined in another object
        return ('name', norm(dn))

    copy_to_primary = {}

    def orig_fn(target):
        # (only unnamed branch islands: a named function made of one "b" stays itself, and a Thumb function read
        # as ARM words may look like a "b")
        target = veneer_target(mem, target, plain_branch=target not in thumb_starts and target not in addr_name)
        # a call of another copy of a function ("// 0x... (copy)") is a call of the function: our code calls
        # the one function
        if not copy_to_primary:
            for k, cs in COPIES.items():
                if by_source.get(k, -1) >= 0:
                    for c in cs:
                        copy_to_primary[c] = by_source[k] & ~1
            copy_to_primary[-1] = -1
        target = copy_to_primary.get(target, target)
        fam = fuzzy.runtime_family(addr_name.get(target))
        if fam:
            return ('rt', fam)
        n = svc_stub(target)
        return ('svc', n) if n is not None else ('fn', target)

    variables = variables or {}
    variable_addresses = set(variables.values())
    sorted_variables = sorted(variable_addresses)
    section_names = {}

    def global_address(name, typ, secname, value, addend):
        """address of a global variable of the sources a data relocation points into, or None"""
        if typ == 2 or name.startswith('_Z') and names.get(name, name).startswith(('vtable for', 'typeinfo')):
            return None
        if name and typ != 3:
            return variable_address(names.get(name, name), addend)
        # static variable: relocation against its section (.bss.<mangled name> with -fdata-sections)
        parts = secname.split('.', 2)
        if len(parts) == 3 and parts[1] in ('bss', 'data', 'rodata') and parts[2].startswith('_Z'):
            if parts[2] not in section_names:
                section_names[parts[2]] = names.get(parts[2]) or demangle([parts[2]]).get(parts[2], parts[2])
            return variable_address(section_names[parts[2]], value + addend)
        return None

    def strip_local_scope(dn):
        """(is a function's static, dn without the function): "a::f(int (*)(int))::s_x" -> "a::s_x"""
        i = 0
        while True:
            j = dn.find('(', i)
            if j < 0:
                return False, dn
            depth = 0
            k = j
            while k < len(dn):
                if dn[k] == '(':
                    depth += 1
                elif dn[k] == ')':
                    depth -= 1
                    if depth == 0:
                        break
                k += 1
            end = k + 1
            if dn.startswith(' const', end):
                end += len(' const')
            start = dn.rfind('::', 0, j)
            if k < len(dn) and dn.startswith('::', end) and start >= 0 and ':' not in dn[start + 2:j]:
                return True, dn[:start] + dn[end:]
            i = j + 1

    def variable_address(dn, addend):
        """address of the source variable dn (+ addend), or None"""
        guard = dn.startswith('guard variable for ')
        if guard:
            dn = dn[len('guard variable for '):]
        # "(anonymous namespace)" is not a parameter list
        dn = dn.replace('(anonymous namespace)', '@anon')
        # a function's static: "a::f()::s_x" -> "a::s_x" (the comment is inside the function; the parameters can
        # hold parentheses themselves: function pointers)
        local, dn = strip_local_scope(dn)
        if '(' in dn:
            return None
        candidates = [dn]
        if local:
            # the static of a member function defined inside the namespace: without the classes
            parts = dn.split('::')
            # (down to the bare name: a member function of a class in the global namespace)
            for k in range(len(parts) - 2, -1, -1):
                candidates.append('::'.join(parts[:k] + parts[-1:]))
        for c in candidates:
            if guard and variables.get('guard variable for ' + norm(c)) is not None:
                return (variables['guard variable for ' + norm(c)] + addend) & 0xFFFFFFFF
            a = variables.get(norm(c))
            if a is not None:
                # (a negative addend comes as a 32-bit value)
                return (a + addend + (4 if guard else 0)) & 0xFFFFFFFF  # ARMCC puts the guard after the static
        return None

    def returns_this(key):
        n = addr_name.get(key[1]) if key[0] == 'fn' else key[1] if key[0] == 'name' else None
        return is_ctor_dtor(n)

    def pair(data, size, syminfo, addr, osize, name=None, this_offset=0, is_thumb=False):
        structor = is_ctor_dtor(name)
        f_mine = mine_features(data, size, syminfo, structor, is_thumb=is_thumb)
        pmf_base_state['allow'], pmf_base_state['used'] = True, False
        f_orig = orig_features(addr, osize, structor, this_offset, f_mine['calls'])
        if pmf_base_state['used']:
            pmf_base_state['allow'] = False
            f_other = orig_features(addr, osize, structor, this_offset, f_mine['calls'])
            pmf_base_state['allow'] = True
            if fuzzy.compare(f_mine, f_other)[0] > fuzzy.compare(f_mine, f_orig)[0]:
                f_orig = f_other
        inline_expand(f_mine, f_orig)
        if name and '::~' in name:
            fuzzy.ignore_dtor_vptr(f_mine, f_orig)
        ignore_static_init(f_mine, f_orig)
        reconcile_pmf_consts(f_mine, f_orig)
        return f_mine, f_orig

    def mine_features(data, size, syminfo, structor=False, depth=0, is_thumb=False):
        """the features of a function of our object (and of the parts GCC split off it)"""
        n_mine = size // 4
        mine_words = [int.from_bytes(data[o:o + 4], 'little') for o in range(0, n_mine * 4, 4)]
        tr = None
        if is_thumb:
            # Thumb code (the C library): compared as its ARM translation; relocated branches are calls
            tr = thumb.translate(lambda o: int.from_bytes(data[o:o + 2], 'little') if o + 2 <= len(data) else 0,
                                 0, size, calls_at=set(syminfo),
                                 read_word=lambda o: int.from_bytes(data[o:o + 4], 'little') if 0 <= o <= len(data) - 4 else 0)
            mine_words = tr.words

        def word_info(j):
            if tr is None:
                return syminfo.get(j * 4)
            off = tr.literals.get(j)
            return syminfo.get(off) if off is not None else None

        def mine_call(i, w):
            if tr is not None:
                call = tr.calls.get(i)
                info = syminfo.get(call[0]) if call else None
                return mine_key(info, is_call=True) if info else None
            info = syminfo.get(i * 4)
            if not info:
                return None
            name, typ, secname, _, value = info
            if name.startswith('.LTHUNK') and secname.startswith('.text.'):
                # GCC's local alias of the target of a thunk (`sub r0, r0, #N; b .LTHUNKn`): the function of
                # its section
                base = by_name.get(norm(names.get(secname[6:], secname[6:])))
                if base is not None:
                    return orig_fn((base & ~1) + value)
            if secname.startswith('.text.') and (typ == 3 or typ == 0 and value):
                # hand-written assembly branching into the middle of another function (a local label
                # there or its section symbol): that function's address plus the offset
                fn = names.get(secname[6:], secname[6:])
                base = by_name.get(norm(fn))
                if base is not None:
                    off = (value if typ != 3 else 0) + fuzzy._sext24(w & 0xFFFFFF) * 4 + 8
                    return orig_fn((base & ~1) + off)
            return mine_key(info, is_call=True)

        def mine_word(j, w):
            if j is None:
                # an address in the original's read-only data reached through a constant table of the sources (see the
                # 'rconst' case below): a string there, as for the original
                text = mem_cstr(mem, w) if mem.ro[0] <= w < mem.ro[1] else None
                return ('str', text) if text else ('k', w)
            info = word_info(j)
            if not info:
                return ('k', w)
            name, typ, secname, secdata, value = info
            if name == '__dso_handle':
                return ('k', 0x100000)                     # armlink: the start of the image
            g = global_address(name, typ, secname, value, w)
            if g is not None:
                # a constant table of the sources at its address in the original's read-only data that starts with a
                # pointer into the read-only data (a name): the words loaded from it count like the original's, as
                # constants (see orig_word and fuzzy.rconst_load)
                if mem.ro[0] <= g < mem.ro[1] - 3 and g % 4 == 0 and mem.ro[0] <= mem.u32(g) < mem.ro[1]:
                    return ('rconst', g)
                return ('gaddr', g)
            if typ == 3 and secname.startswith('.rodata._ZTV'):
                name = secname[len('.rodata.'):]            # section symbol of a local vtable
            if typ == 3 and secname.startswith(('.rodata._ZTT', '.rodata._ZTC')):
                name = secname[len('.rodata.'):]
            if name.startswith(('_ZTT', '_ZTC')):
                # a VTT or construction vtable (virtual bases): GCC passes it to the base
                # destructors, ARMCC inlined them; it counts as a vtable of the class
                cls = names.get(name, name).replace('VTT for ', '').split('construction vtable for ')[-1]
                if name.startswith('_ZTT') and vptrs.get(cls) is not None:
                    return ('addr', vptrs[cls] + 8)     # ARMCC loads the vptr from VTT[0]
                return ('name', norm(cls) + '::vtable')
            if name.startswith('_ZTV'):
                cls = names.get(name, name).replace('vtable for ', '')
                vt = vptrs.get(cls)
                ap = VTABLE_ADDRESS_POINTS.get(name, 8)
                return ('addr', vt + 8 + w - ap) if vt is not None else ('name', norm(cls) + '::vtable')
            if typ == 2:
                return mine_key(info) or ('rodata',)
            if secname.startswith('.rodata'):
                off = (value if typ != 3 else 0) + w
                end = secdata.find(b'\0', off)
                text = secdata[off:end] if end >= 0 else b''
                if end == off:
                    return ('str', '')                     # "" (a string literal of its own)
                text = decode_text(bytes(text))
                if text:
                    return ('str', text)
                return ('rodata',)
            if secname.startswith(('.data', '.bss')) or typ == 1:
                return ('data',)
            if (typ == 3 and secname.startswith('.text') and 0 <= value + w < size
                    and bytes(secdata[:len(data)]) == bytes(data)):
                return ('self',)                           # data in the function (hand-written assembly)
            return mine_key(info) or ('data',)

        if tr is not None:
            def read_mine(a):
                return tr.words[a // 4] if 0 <= a // 4 < len(tr.words) else 0
        else:
            def read_mine(a):
                return int.from_bytes(data[a:a + 4], 'little') if 0 <= a <= len(data) - 4 else 0
        def read_const_mine(a):
            # the words of the original's constant table (see mine_word): function pointers as functions
            if not mem.ro[0] <= a < mem.ro[1] - 3:
                return 0
            w = mem.u32(a)
            if mem.in_text(w & ~1) and ((w & ~1) in start_set or (w & ~1) in addr_name):
                return orig_fn(w & ~1)
            return w
        f_mine = fuzzy.extract(mine_words, 0, mine_call, mine_word, returns_this, structor, read_word=read_mine,
                               read_const=read_const_mine)
        if depth < 4:
            merge_part_clones(f_mine, syminfo, depth)
        return f_mine

    def merge_part_clones(f, syminfo, depth):
        """GCC split a part of the function off into "f.part.N" (ipa-split) and calls it: the
        part is counted as the body of the function (see PART_CLONES)"""
        for o, info in sorted(syminfo.items()):
            clone = PART_CLONES.get(info[0])
            if clone is None:
                continue
            key = mine_key(info, is_call=True)
            if key not in f['calls']:
                continue
            i = f['calls'].index(key)
            del f['calls'][i]
            if f.get('call_this'):
                del f['call_this'][i]
            sub = mine_features(*clone, depth=depth + 1)
            f['calls'].extend(sub['calls'])
            if f.get('call_this') is not None:
                f['call_this'].extend(sub.get('call_this') or [None] * len(sub['calls']))
            for k in sub['mem']:
                f['mem'][k] = 1
            for k in sub['mem_this']:
                f['mem_this'][k] = 1
            for cat in ('consts', 'flow', 'orr'):
                f[cat].update(sub[cat])
            f['shape'].extend(sub['shape'])

    def ignore_static_init(f_mine, f_orig):
        """a function's static object: armlink replaced the calls of __cxa_guard_release and
        __aeabi_atexit by nops (their arguments stay: the destructor and __dso_handle), GCC calls
        them (atexit with a __tcf_ helper). Such calls that only GCC has are dropped."""
        removable = ('__cxa_guard_release', 'atexit', '__aeabi_atexit', '__cxa_atexit')
        def is_removable(k):
            # by name, or by address once the C library defines it (__aeabi_atexit 0x2FE980)
            return k[0] == 'name' and k[1] in removable or k[0] == 'fn' and addr_name.get(k[1]) in removable
        extra = Counter(k for k in f_mine['calls'] if is_removable(k)) - \
            Counter(k for k in f_orig['calls'] if is_removable(k))
        if not extra:
            return
        atexits = sum(n for k, n in extra.items()
                      if (k[1] if k[0] == 'name' else addr_name.get(k[1])) != '__cxa_guard_release')
        calls, call_this = [], []
        for key, this_off in zip(f_mine['calls'], f_mine.get('call_this') or [None] * len(f_mine['calls'])):
            if extra[key] > 0:
                extra[key] -= 1
                continue
            calls.append(key)
            call_this.append(this_off)
        f_mine['calls'], f_mine['call_this'] = calls, call_this
        if atexits:
            for k in [k for k in f_mine['consts'] if k[0] == 'name' and k[1].startswith('__tcf_')]:
                del f_mine['consts'][k]
            if f_orig['consts'][('k', 0x100000)] and not f_mine['consts'][('k', 0x100000)]:
                del f_orig['consts'][('k', 0x100000)]          # __dso_handle
            dtors = [k for k in f_orig['consts'] if k[0] == 'fn' and not f_mine['consts'][k]
                     and k not in f_orig['calls']]
            for k in dtors[:atexits]:
                del f_orig['consts'][k]

    # whether orig_word may read a base literal that starts with 0 as a constant base (see pmf_block): a wide ""
    # in front of other data looks the same, so pair() tries both readings when it happened
    pmf_base_state = {'allow': True, 'used': False}

    def pmf_block(w):
        """whether member function pointers {function, 0} follow the word at w within 32 bytes"""
        for a in range(w, min(w + 32, mem.ro[1] - 7), 4):
            f = mem.u32(a)
            if mem.u32(a + 4) == 0 and mem.in_text(f) and (f in start_set or f in addr_name):
                return True
        return False

    def reconcile_pmf_consts(f_mine, f_orig):
        """ARMCC loads the member function pointers of Change() & co. through the shared base literal of
        its file (ldm from base + offset); when that base is a variable of the sources, the two words
        count as a global load. GCC loads the function from its literal pool. A load of the words
        {function, 0} from .rodata in the original is that constant, if our function has it as one
        (only then: a real table of member function pointers is loaded by both)."""
        mem_o = f_orig['mem']
        for key in [k for k in mem_o if k[0] == 'L' and k[1] == 'w' and isinstance(k[2], tuple)
                    and k[2][0] == 'g']:
            a = key[2][1]
            if a % 4 or not mem.ro[0] <= a < mem.ro[1] - 7 or key not in mem_o:
                continue
            f = mem.u32(a)
            if mem.u32(a + 4) != 0 or not mem.in_text(f) or not (f in start_set or f in addr_name):
                continue
            fk = orig_fn(f)
            if f_mine['consts'][fk] <= f_orig['consts'][fk] or key in f_mine['mem']:
                continue
            del mem_o[key]
            mem_o.pop(('L', 'w', ('g', a + 4)), None)
            f_orig['consts'][fk] += 1

    def pc_relative_literals(addr, n_orig):
        """literal index -> pc of the add that turns it into an address: ARMCC's position independent
        addressing ldr rX, =offset; add rY, pc, rX (the C library)"""
        out = {}
        loaded = {}
        for i in range(n_orig):
            ins = mem.u32(addr + i * 4)
            if ins >> 28 != 0xE:
                continue
            if (ins & 0x0F7F0000) == 0x051F0000:
                imm = ins & 0xFFF
                lit = addr + i * 4 + 8 + (imm if ins & (1 << 23) else -imm)
                if addr <= lit < addr + n_orig * 4:
                    loaded[(ins >> 12) & 0xF] = (lit - addr) // 4
                continue
            if (ins & 0x0FE00FF0) == 0x00800000:
                rn, rm = (ins >> 16) & 0xF, ins & 0xF
                other = rm if rn == 15 else rn if rm == 15 else None
                if other is not None and other in loaded:
                    out[loaded.pop(other)] = addr + i * 4 + 8
                    continue
            if (ins & 0x0C000000) == 0x0C000000 and (ins & 0x0F100F10) != 0x0E100A10:
                continue                                     # VFP / coprocessor (but vmov rX, sN): no core register
            loaded.pop((ins >> 12) & 0xF, None)
        return out

    def orig_features(addr, osize, structor=False, this_offset=0, mine_calls=()):
        n_orig = osize // 4
        tr = None
        if addr in thumb_starts:
            # Thumb code: compared as its ARM translation (thumb.py)
            tr = thumb.translate(lambda o: (mem.u32((addr + o) & ~3) >> (16 * (((addr + o) >> 1) & 1))) & 0xFFFF,
                                 addr, osize, read_word=lambda o: mem.u32(addr + o))
            n_orig = len(tr.words)
            pcrel = tr.pcrel
        else:
            pcrel = pc_relative_literals(addr, n_orig)

        def orig_call(i, w):
            if tr is not None:
                call = tr.calls.get(i)
                if call is None or call[1] is None or not mem.in_text(call[1] & ~1):
                    return None
                return orig_fn(call[1] & ~1)
            target = addr + i * 4 + 8 + fuzzy._sext24(w & 0xFFFFFF) * 4
            if w >> 28 == 0xF:
                target |= (w >> 23) & 2                     # blx: H bit
            elif not w & (1 << 24) and addr <= target < addr + n_orig * 4:
                return None                                  # branch inside the function
            if not mem.in_text(target & ~1):
                # a data word inside hand-written assembly that decodes as bl/blx: our copy is a
                # .word without relocation (unresolved too)
                return None
            return orig_fn(target & ~1)

        def orig_word(j, w):
            if tr is not None and j in tr.adrs:
                # "adr rX, label" in Thumb code: data in the code (a short string)
                return orig_text_string(tr.adrs[j]) or ('k', w)
            if addr <= w < addr + n_orig * 4 and w % 4 == 0 and j is not None:
                return ('self',)                           # data in the function (hand-written assembly)
            if j is not None and j in pcrel:
                # an offset to the pc: the address of a variable (or a part of one) of the sources
                a = (w + pcrel[j]) & 0xFFFFFFFF
                k = bisect.bisect_right(sorted_variables, a) - 1
                if k >= 0 and a - sorted_variables[k] < 0x1000:
                    return ('gaddr', a)
                return orig_word(None, a)
            # a known function, or code that starts like one (push {..., lr}); other values in the
            # code range are constants (IPC headers like 0x001C0040 are)
            if mem.in_text(w & ~1) and ((w & ~1) in start_set or (w & ~1) in addr_name or (w & ~1) in source_set or
                                        (w & 3 == 0 and (mem.u32(w) & 0xFFFF4000) == 0xE92D4000)):
                return orig_fn(w & ~1)
            if w in vptr_set:
                return ('addr', w)
            if (mem.ro[0] <= w < mem.ro[1] and w in variable_addresses
                    and not mem.ro[0] <= mem.u32(w) < mem.ro[1]):
                # a constant object of the sources (not a constant pointer to a string: GCC puts
                # the string itself where ARMCC loads the pointer)
                return ('gaddr', w)
            if mem.ro[0] <= w < mem.ro[1] and w % 4 == 0 and not mem.ro[0] <= mem.u32(w) < mem.ro[1]:
                # an element of such an array (NpcAction::ARRIVE_DISTANCES[1]): GCC loads it through the symbol
                # plus the offset, a global as the whole array (only inside its size: VARIABLE_EXTENTS)
                k = bisect.bisect_right(sorted_variables, w) - 1
                if k >= 0 and 0 < w - sorted_variables[k] < VARIABLE_EXTENTS.get(sorted_variables[k], 0):
                    return ('gaddr', w)
            if mem.ro[0] <= w < mem.ro[1]:
                p = mem.u32(w) & ~1 if w % 4 == 0 else None
                if p is not None and mem.in_text(p) and (p in start_set or p in addr_name):
                    # a table of function pointers (the step tables of the StepSequenceJobs):
                    # "2C 30 44 00" is not the string ",0D"
                    return ('rconst', w)
                if w % 4 == 0 and w in variable_addresses and mem.ro[0] <= mem.u32(w) < mem.ro[1]:
                    # a table of the sources that starts with a pointer (a name), not a string (its low byte can be 0)
                    return ('rconst', w)
                s = mem_cstr(mem, w)
                if not s and mem.mem[w - mem.base] == 0:
                    if (pmf_base_state['allow'] and w % 4 == 0 and w not in variable_addresses
                            and pmf_block(w)):
                        pmf_base_state['used'] = True
                        # the shared base literal of a file whose first word is 0 (a float, a null member
                        # function pointer), with the member function pointers of Change() behind it
                        return ('rconst', w)
                    return ('str', '')                     # ""
                if s:
                    return ('str', s)
                # a pointer into a constant object of the sources that no word is loaded from (not aligned:
                # an element of a byte table)
                k = bisect.bisect_right(sorted_variables, w) - 1
                if w % 4 != 0 and k >= 0 and w - sorted_variables[k] < 0x100:
                    return ('gaddr', w)
                return ('rconst', w)
            if mem.data[0] <= w < data_end + 0x100000:
                return ('gaddr', w)
            return ('k', w)

        orig_words = tr.words if tr is not None else [mem.u32(addr + k * 4) for k in range(n_orig)]
        next_key = orig_fn(addr + osize)
        return fuzzy.extract(orig_words, addr, orig_call, orig_word, returns_this, structor,
                             next_key=next_key if tr is None else None,
                             # (hand-written assembly running on into the next piece: our copy branches there)
                             fall_any=next_key in mine_calls,
                             resolve_target=lambda v: orig_fn(v & ~1),
                             read_const=lambda a: orig_word(None, mem.u32(a)) if mem.ro[0] <= a < mem.ro[1] - 3 else 0,
                             resolve_address=orig_text_string, this_offset=this_offset,
                             read_word=(lambda a: mem.u32(a) if mem.in_text(a) else 0) if tr is None else
                             (lambda a: tr.words[(a - addr) // 4] if 0 <= (a - addr) // 4 < len(tr.words) else 0))

    def orig_text_string(a):
        """a string ARMCC put into the code (addressed with add rX, pc, #imm)"""
        if not mem.in_text(a):
            return None
        if a % 4 == 0 and mem.u32(a) == 0:
            return ('str', '')                             # "" (ARMCC: a word of zeros)
        s = mem_cstr(mem, a)
        return ('str', s) if s else None

    def expand(f, surplus, label):
        """replace calls in f (as many as surplus says) by the original body of the callee; its
        accesses through its this are moved to where r0 pointed at the call (member objects)"""
        calls, call_this = [], []
        for key, this_off in zip(f['calls'], f.get('call_this') or [None] * len(f['calls'])):
            if key[0] == 'fn' and surplus[key] > 0 and mem.in_text(key[1]):
                surplus[key] -= 1
                callee = orig_features(key[1], orig_size(starts, key[1], mem.text[1]))
                calls.extend(callee['calls'])
                call_this.extend([None] * len(callee['calls']))
                moved = callee['mem']
                if this_off == 'sp':
                    # r0 pointed to a buffer on the stack (ignored like all stack accesses): only
                    # the callee's accesses of globals count
                    moved = Counter({k: n for k, n in moved.items() if isinstance(k[2], tuple)})
                elif this_off:
                    moved = moved - callee['mem_this']
                    for (sign, width, off), n in callee['mem_this'].items():
                        moved[(sign, width, off + this_off if isinstance(off, int) else off)] += n
                # mem is a set (see fuzzy._mem_features): an access the callee repeats is no new one
                for k in moved:
                    f['mem'][k] = 1
                for cat in ('consts', 'flow'):
                    f[cat].update(callee[cat])
                f.setdefault(label, []).append(addr_name.get(key[1], f'0x{key[1]:X}'))
            else:
                calls.append(key)
                call_this.append(this_off)
        f['calls'], f['call_this'] = calls, call_this

    def call_similarity(f_mine, f_orig):
        sim = fuzzy.compare_calls(f_mine, f_orig)
        return 1.0 if sim is None else sim        # no calls on either side

    def call_overlap(f_mine, f_orig):
        if not f_mine['calls'] and not f_orig['calls']:
            return 1.0
        return fuzzy._multiset(*fuzzy._merge_repeated_calls(f_mine['calls'], f_orig['calls']))

    def inline_expand(f_mine, f_orig):
        """Inlining differs between the compilers (ARMCC inlined across files, GCC within a file):
        a call that only one side has is replaced by the original body of the callee (one level),
        as long as that makes the calls of both sides more alike"""
        for _ in range(8):
            best = None
            for side, other, label in ((f_mine, f_orig, 'inlined'), (f_orig, f_mine, 'inlined_by_you')):
                # (not for big callees that the original calls from several places: ARMCC keeps
                # such a function out of line, e.g. the result table
                # nn::boss::detail::ChangeBossRetCodeToResult; a big function with one caller
                # it does inline, e.g. NatTraversalTimeList::Add in sendProbes)
                surplus = Counter({k: n for k, n in (Counter(side['calls']) - Counter(other['calls'])).items()
                                   if k[0] == 'fn' and mem.in_text(k[1])
                                   and (orig_size(starts, k[1], mem.text[1]) <= INLINE_SIZE_MAX
                                        or orig_call_count(mem, k[1]) <= 1)})
                # one call at a time, or all of them at once (several callees that only
                # together make the calls alike, e.g. two empty base destructors)
                trials = [Counter({key: 1}) for key in surplus]
                # (also one callee inlined several times, e.g. SinCosFIdx for x, y and z)
                if sum(surplus.values()) > 1:
                    trials.append(surplus)
                for todo in trials:
                    trial = copy.deepcopy(side)
                    expand(trial, Counter(todo), label)
                    pair_ = (trial, other) if side is f_mine else (other, trial)
                    sim = call_similarity(*pair_)
                    if sum(todo.values()) > 1 and sim < 1.0:
                        continue                        # all at once only when that makes them equal
                    # the similarity of the calls first; when only their order limits it, the
                    # overlap of the call multisets (a forwarder whose callee the other side calls)
                    gain = (sim - call_similarity(f_mine, f_orig),
                            call_overlap(*pair_) - call_overlap(f_mine, f_orig))
                    if gain[0] < -1e-9 or (gain[0] <= 1e-9 and gain[1] <= 1e-9):
                        continue
                    if best is None or gain > best[0]:
                        best = (gain, side, trial)
            if best is None:
                break
            best[1].clear()
            best[1].update(best[2])
        # where the callee was inlined, the test of its result ("if (TryX())") went into the
        # callee's own branches: the side that calls it has one decision more per such call
        for side, other, label in ((f_mine, f_orig, 'inlined'), (f_orig, f_mine, 'inlined_by_you')):
            extra = side['flow']['decision'] - other['flow']['decision']
            n = min(extra, len(side.get(label, [])))
            if n > 0:
                side['flow']['decision'] -= n
                if not side['flow']['decision']:
                    del side['flow']['decision']

    return pair


# ---- the fuzzy comparisons: in parallel processes and with a cache per object file ----

# every source of the comparison: a change of one of them makes the whole cache invalid
FINGERPRINT_FILES = [os.path.abspath(m.__file__) for m in (sys.modules[__name__], elf32, elfmem, fuzzy, thumb)]
_WORKER = {}


def run_fingerprint(a, by_source, empty_bodies, by_source_deleting, variables, thumb_symbols):
    """a hash of everything a comparison depends on besides its own object file: the tools, the
    configuration, the original and all tables read from the sources"""
    h = hashlib.sha256()
    for p in FINGERPRINT_FILES:
        h.update(open(p, 'rb').read())
    for p in sorted(glob.glob(os.path.join(ROOT, 'config', a.version, '**', '*'), recursive=True)):
        if os.path.isfile(p):
            h.update(p.encode())
            h.update(open(p, 'rb').read())
    elf = os.path.join(ROOT, 'orig', a.version, 'code.elf')
    h.update(repr((os.path.getsize(elf), os.path.getmtime(elf))).encode())
    tables = (by_source, empty_bodies, by_source_deleting, variables, thumb_symbols, THUNKS,
              THUNKS_BY_FUNC, FOLDED, COPIES, STATIC_INITS, HEADER_COPIES, SOURCE_BY_TYPES, DUP_CANDIDATES,
              ADDR_SCOPES, DELETING_CANDIDATES, VTABLE_ADDRESS_POINTS)
    for t in tables:
        h.update(_canonical(t).encode())
    return h.hexdigest()


def _canonical(x):
    """a text of x that does not depend on the order of sets and dicts (string hashes differ per process)"""
    if isinstance(x, dict):
        return '{' + ','.join(sorted(_canonical(k) + ':' + _canonical(v) for k, v in x.items())) + '}'
    if isinstance(x, (set, frozenset)):
        return 'set(' + ','.join(sorted(_canonical(v) for v in x)) + ')'
    if isinstance(x, (list, tuple)):
        return '(' + ','.join(_canonical(v) for v in x) + ')'
    return repr(x)


def _compare(fuzzy_pair, job, part):
    PART_CLONES.clear()
    PART_CLONES.update(part)
    fz = fuzzy_pair(*job[:7], is_thumb=job[7])
    return fuzzy.compare(*fz)


def run_jobs_serial(jobs, fuzzy_pair):
    return {jid: _compare(fuzzy_pair, job, part) for jid, obj, job, part, cacheable, entry in jobs}


def _lower_priority():
    """the pool runs for minutes on every core: below normal priority keeps the machine usable
    (USB, input and the desktop starved with normal priority on a 4-core laptop)"""
    try:
        if os.name == 'nt':
            import ctypes
            BELOW_NORMAL_PRIORITY_CLASS = 0x4000
            ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(),
                                                    BELOW_NORMAL_PRIORITY_CLASS)
        else:
            os.nice(10)
    except Exception:
        pass


def _free_memory_mb():
    """available physical memory in MB (None if unknown)"""
    try:
        if os.name == 'nt':
            import ctypes

            class MEMORYSTATUSEX(ctypes.Structure):
                _fields_ = [('dwLength', ctypes.c_ulong), ('dwMemoryLoad', ctypes.c_ulong),
                            ('ullTotalPhys', ctypes.c_ulonglong), ('ullAvailPhys', ctypes.c_ulonglong),
                            ('ullTotalPageFile', ctypes.c_ulonglong), ('ullAvailPageFile', ctypes.c_ulonglong),
                            ('ullTotalVirtual', ctypes.c_ulonglong), ('ullAvailVirtual', ctypes.c_ulonglong),
                            ('ullAvailExtendedVirtual', ctypes.c_ulonglong)]
            st = MEMORYSTATUSEX()
            st.dwLength = ctypes.sizeof(MEMORYSTATUSEX)
            if ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(st)):
                return st.ullAvailPhys // (1024 * 1024)
            return None
        return os.sysconf('SC_AVPHYS_PAGES') * os.sysconf('SC_PAGE_SIZE') // (1024 * 1024)
    except Exception:
        return None


# measured 2026-12-12: a worker holds about 250-300 MB after loading code.elf, the targets and the sources;
# the main process grows to about 800 MB at the end of a full run
WORKER_MEMORY_MB = 350
MAIN_MEMORY_RESERVE_MB = 1000


def default_jobs():
    """processes of the pool: one less than the physical cores (hyper-threads do not help this pure-Python work),
    and no more than the free memory holds (all logical cores starved the machine and ran out of RAM)"""
    logical = os.cpu_count() or 1
    jobs = max(1, logical // 2 - 1)
    free = _free_memory_mb()
    if free is not None:
        jobs = min(jobs, max(1, (free - MAIN_MEMORY_RESERVE_MB) // WORKER_MEMORY_MB))
    return jobs


def _worker_init(version, vtable_points):
    """a process of the pool: the same tables as the main process (read again from the sources)"""
    _lower_priority()
    sys.stdout.reconfigure(errors='backslashreplace')
    VTABLE_ADDRESS_POINTS.update(vtable_points)
    mem = elfmem.Mem(os.path.join(ROOT, 'orig', version, 'code.elf'))
    by_name, starts, db = load_targets(version)
    names = {k: re.sub(r' \[clone [^\]]*\]', '', v) for k, v in _demangle_cache().items()}
    by_source, _, _ = source_addresses()
    _WORKER['pair'] = make_fuzzy_pair(mem, db, starts, names, by_source, by_name, source_variables())


def _worker_run(batch):
    return [(key, _compare(_WORKER['pair'], job, part)) for key, job, part in batch]


def run_jobs(jobs, fuzzy_pair, fingerprint, a):
    """job id -> (score, categories) of every job; the results of unchanged object files come from the cache
    when the fingerprint is the same (a job of an object file is known by its place among the jobs of that file)"""
    cache_path = os.path.join(a.build_dir, 'check', 'fuzzy_cache.pickle')
    cache = None
    if not a.no_cache:
        try:
            with open(cache_path, 'rb') as fp:
                cache = pickle.load(fp)
        except (OSError, pickle.PickleError, EOFError, ValueError):
            cache = None
    if cache is None or cache.get('fingerprint') != fingerprint:
        cache = {'fingerprint': fingerprint, 'objects': {}}
    obj_hash = {}
    for obj in {j[1] for j in jobs}:
        with open(os.path.join(a.build_dir, obj), 'rb') as fp:
            obj_hash[obj] = hashlib.sha256(fp.read()).hexdigest()
    ordinal, counter = {}, Counter()
    for j in jobs:
        ordinal[j[0]] = counter[j[1]]
        counter[j[1]] += 1
    out, todo = {}, []
    for j in jobs:
        jid, obj, job, part, cacheable, _ = j
        entry = cache['objects'].get(obj)
        if (cacheable and entry is not None and entry['hash'] == obj_hash[obj] and entry['count'] == counter[obj]
                and ordinal[jid] in entry['results']):
            out[jid] = entry['results'][ordinal[jid]]
        else:
            todo.append(j)
    print(f'fuzzy: {len(jobs) - len(todo)} comparisons from the cache, {len(todo)} to do', flush=True)
    if len(todo) < 3000 or a.jobs <= 1:
        done = run_jobs_serial(todo, fuzzy_pair)
    else:
        # the large functions first; batches small enough to balance the processes
        todo_sorted = sorted(todo, key=lambda j: -(j[2][1] or 0))
        n_batches = a.jobs * 16
        batches = [[(t[0], t[2], t[3]) for t in todo_sorted[i::n_batches]] for i in range(n_batches)]
        ctx = multiprocessing.get_context('spawn')
        with ctx.Pool(a.jobs, initializer=_worker_init, initargs=(a.version, dict(VTABLE_ADDRESS_POINTS))) as pool:
            done = {}
            for part in pool.imap_unordered(_worker_run, [b for b in batches if b]):
                done.update(part)
    out.update(done)
    # the cache: the results of every object file of this run
    objects = {}
    for jid, obj, job, part, cacheable, _ in jobs:
        if cacheable:
            entry = objects.setdefault(obj, {'hash': obj_hash[obj], 'count': counter[obj], 'results': {}})
            entry['results'][ordinal[jid]] = out[jid]
    cache = {'fingerprint': fingerprint, 'objects': objects}
    os.makedirs(os.path.dirname(cache_path), exist_ok=True)
    tmp = cache_path + '.tmp'
    with open(tmp, 'wb') as fp:
        pickle.dump(cache, fp, protocol=pickle.HIGHEST_PROTOCOL)
    os.replace(tmp, cache_path)
    return out


def main():
    # strings of the binary can be Shift-JIS text: never fail on a console without those characters
    sys.stdout.reconfigure(errors='backslashreplace')
    ap = argparse.ArgumentParser()
    ap.add_argument('--build-dir', default=os.path.join(ROOT, 'build', 'gcc'))
    ap.add_argument('--version', default='0004000000086300')
    ap.add_argument('--show', type=int, default=20)
    ap.add_argument('--all', action='store_true', help='list the equivalent functions, too')
    ap.add_argument('--function', action='append', default=[],
                    help='print the differences of a function (demangled name); can be given several times')
    ap.add_argument('--explain', metavar='TEXT',
                    help='print the differences of every implemented, not equivalent function whose name contains TEXT')
    ap.add_argument('--fuzzy', action='store_true', help=argparse.SUPPRESS)   # always on; kept for old commands
    ap.add_argument('--jobs', type=int, default=None,
                    help='processes for the fuzzy comparisons (default: physical cores - 1, limited by the free memory)')
    ap.add_argument('--no-cache', action='store_true',
                    help='compare every function again (the cache is renewed)')
    a = ap.parse_args()
    if a.jobs is None:
        a.jobs = default_jobs()

    # data blobs (extern declarations) must be listed for the link (tools/decomp/extract_data.py)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import extract_data
    for error in extract_data.check(extract_data.load_blobs(a.version)):
        print('warning:', error)

    mem = elfmem.Mem(os.path.join(ROOT, 'orig', a.version, 'code.elf'))
    by_name, starts, db = load_targets(a.version)
    objs = [p for p in glob.glob(os.path.join(a.build_dir, '**', '*.o*'), recursive=True)
            if p.endswith(('.o', '.obj'))]
    if not objs:
        raise SystemExit(f'no objects in {a.build_dir} - build first')

    funcs = []                                    # (obj, mangled, section, value, size, relocs)
    thumb_symbols = set()                         # our functions in Thumb code
    # inline functions (weak copies) can be in ARM and Thumb objects: the ARM copy counts, a function
    # is Thumb only when all its copies are Thumb
    thumb_defs, arm_defs, func_is_thumb = set(), set(), []
    # GCC's address point of each vtable (offset of the first function pointer): behind the
    # typeinfo pointer; with virtual bases there are more entries before it than ARMCC's 8 bytes
    VTABLE_ADDRESS_POINTS.clear()
    for path in objs:
        try:
            e = elf32.Elf(path)
        except ValueError:
            continue
        for sec in e.sections:
            if sec.name.startswith('.rodata._ZTV'):
                ti = [o for o, t, x in e.relocations(sec)
                      if x < len(e.symbols) and e.symbols[x].name.startswith('_ZTI')]
                if ti:
                    VTABLE_ADDRESS_POINTS[sec.name[len('.rodata.'):]] = min(ti) + 4
        rel_path = os.path.relpath(path, a.build_dir)
        per_section = {}
        for s in e.symbols:
            if s.type == elf32.STT_FUNC and 0 < s.shndx < len(e.sections):
                per_section.setdefault(s.shndx, []).append(s)
                (thumb_defs if s.value & 1 else arm_defs).add(s.name)
        for shndx, syms in per_section.items():
            sec = e.sections[shndx]
            relocs = e.relocations(sec)
            for s in syms:
                start = s.value & ~1
                # one function per section (split sections): the literal pool belongs to it
                size = sec.size - start if len(syms) == 1 else s.size
                data = sec.data[start:start + size]
                rel = [(o - start, t, x) for o, t, x in relocs if start <= o < start + size]
                syminfo = {}
                for o, t, x in rel:
                    if x < len(e.symbols):
                        rs = e.symbols[x]
                        sec2 = e.sections[rs.shndx] if 0 < rs.shndx < len(e.sections) else None
                        syminfo[o] = (rs.name, rs.type, sec2.name if sec2 else '',
                                      sec2.data if sec2 else b'', rs.value)
                funcs.append((rel_path, s.name, data, size, rel, syminfo))
                func_is_thumb.append(bool(s.value & 1))

    thumb_symbols = thumb_defs - arm_defs
    funcs = [f for f, t in zip(funcs, func_is_thumb) if not (t and f[1] in arm_defs)]

    # vtables of classes in an unnamed namespace are local: GCC refers to them through the section
    # symbol of '.rodata._ZTV...', so demangle the section names, too
    vtable_sections = {i[2][len('.rodata.'):] for f in funcs for i in f[5].values() if i[2].startswith('.rodata._ZTV')}
    # (and the sections of static variables: fuzzy_pair looks them up by name)
    static_sections = {i[2].split('.', 2)[2] for f in funcs for i in f[5].values()
                       if i[2].startswith(('.bss._Z', '.data._Z', '.rodata._Z'))}
    names = demangle(sorted({f[1] for f in funcs} | {i[0] for f in funcs for i in f[5].values()} | vtable_sections
                            | static_sections))
    # GCC's clones of a function (".constprop.0", ".isra.0", ".part.0") stand for the function
    names = {k: re.sub(r' \[clone [^\]]*\]', '', v) for k, v in names.items()}
    by_source, empty_bodies, by_source_deleting = source_addresses()
    # the names of the static initializers in symbols.json ("__sti___10_fs_Api_cpp")
    static_init_names = {v: k for k, v in by_name.items() if v in set(STATIC_INITS.values())}
    thumb = {s & ~1 for s in db['function_starts'] if s & 1}
    variables = source_variables()
    fuzzy_pair = make_fuzzy_pair(mem, db, starts, names, by_source, by_name, variables)
    focused = bool(a.function or a.explain)
    jobs = []                                     # fuzzy comparisons: (key, obj, args, part clones, cacheable)
    results, counts = {}, {}
    details = []
    # the functions by symbol (a thunk that ARMCC filled with a copy of the body is compared with the
    # body of the function that GCC's thunk branches to)
    funcs_by_symbol = {f[1]: f for f in funcs}
    part_clones = {}
    for f in funcs:
        if re.search(r'\.part\.\d+$', f[1]):
            part_clones.setdefault(f[0], {})[f[1]] = (f[2], f[3], f[5])
    # GCC may put the body of a static initializer into __static_initialization_and_destruction_0 and let
    # _GLOBAL__sub_I_ only branch there: that body is the initializer
    static_bodies = {f[0]: f for f in funcs if 'static_initialization_and_destruction' in f[1]}
    # the functions, plus one more round for each "(copy)" address of a function
    work = [(f, None) for f in funcs]
    if focused:
        # only the functions asked for (and the static initializers, whose names are not demangled ones)
        wanted_names = {norm(f) for f in a.function}
        wanted_heads = [f.split('(')[0].split('::')[-1].strip() for f in a.function]
        work = [w for w in work if any(h in names.get(w[0][1], w[0][1]) for h in wanted_heads)
                and norm(names.get(w[0][1], w[0][1])) in wanted_names
                or (a.explain and a.explain in names.get(w[0][1], w[0][1]))]
    copies_added = set()
    wi = 0
    while wi < len(work):
        (obj, mangled, data, size, rel, syminfo), copy_addr = work[wi]
        wi += 1
        if re.search(r'\.part\.\d+$', mangled):
            continue                              # counted with the function it was split off
        PART_CLONES.clear()
        PART_CLONES.update(part_clones.get(obj, {}))
        variant = re.search(r'[CD][0-3]E', mangled)
        if variant and variant.group(0) in ('C2E', 'D2E') and is_structor_name(names.get(mangled, mangled)):
            # GCC's base-object variants (only of constructors and destructors: "...4VEC2E" in
            # the parameters of any function is no variant)
            continue
        is_thunk = mangled.startswith('_ZThn')
        if mangled.startswith(('_ZTv', '_ZTc')):
            continue                              # virtual / covariant thunks: not compared
        name = names.get(mangled, mangled)
        # (only a destructor: "D0E" can also end a name in the mangled form, SvFishingConvention::Func3039D0)
        is_deleting = re.search(r'D0E', mangled) is not None and '::~' in name
        if is_thunk:
            name = re.sub(r'^non-virtual thunk to ', '', name)
        parsed = split_signature(name)
        skey = sig_key(*parsed) if parsed else None
        if is_thunk:
            # only compared where the source names the address of the thunk
            mo = re.match(r'_ZThn(\d+)_', mangled)
            t_off = int(mo.group(1)) if mo else None
            addr = None
            func_addr = source_by_types(parsed, name) if parsed and not is_deleting else None
            if func_addr is not None:
                # the overload by its parameter types
                addr = THUNKS_BY_FUNC.get((func_addr, False, t_off))
                if addr is None:
                    addr = THUNKS_BY_FUNC.get((func_addr, False, None))
            if addr is None:
                addr = THUNKS.get((skey, is_deleting, t_off))
            if addr is None:
                addr = THUNKS.get((skey, is_deleting, None))
            if addr is None:
                continue
            name += ' [deleting thunk]' if is_deleting else ' [thunk]'
        elif is_deleting:
            # only compared where the source names the address of the deleting destructor
            addr = by_source_deleting.get(skey)
            cands = {x for _, x in DELETING_CANDIDATES.get(skey, ())}
            if len(cands) > 1:
                # instances whose template arguments differ only in their scopes (nn::snd::CTR::FxDelay
                # and nw::snd::FxDelay): the one whose qualified names all occur in the demangled name
                names_d = scoped_names(name)
                hits = {x for pairs, x in DELETING_CANDIDATES[skey] if pairs <= names_d}
                addr = hits.pop() if len(hits) == 1 else None
            if addr is None:
                continue
            name += ' [deleting]'
        elif mangled.startswith('_GLOBAL__sub_I_'):
            # the static initializer of the file (the object is named after the source path)
            obj_path = obj.replace(os.sep, '/')
            addr = next((v for k, v in STATIC_INITS.items() if obj_path.endswith('/' + k + '.obj')
                         or obj_path.endswith('/' + k + '.o')), None)
            if addr is None:
                continue
            name = static_init_names.get(addr, name)
            body = static_bodies.get(obj)
            if body is not None and size <= 8:
                data, size, rel, syminfo = body[2], body[3], body[4], body[5]
        else:
            if parsed and skey in FOLDED:
                continue                          # compared with the function it was folded with
            addr = by_source.get(skey) if parsed else None
            if addr is None and parsed:
                addr = source_by_types(parsed, name)       # overloads with as many parameters
            if addr is None and not parsed:
                # a C function (no parameter list in the name): by its name alone
                cname = re.sub(r'\s+', '', name)
                addr = next((a for k, a in by_source.items() if k[0] == cname), None)
        if addr is None:
            addr = by_name.get(norm(name))
        if copy_addr is not None:
            addr = copy_addr
        elif addr is not None and not is_thunk and not is_deleting and (skey if skey in COPIES else name) not in copies_added and (
                skey in COPIES or any(k[0] == name for k in COPIES)):
            # (a C function: its object name has no parameter list, the key of the sources has)
            copies_added.add(skey if skey in COPIES else name)
            keys = [skey] if skey in COPIES else [k for k in COPIES if k[0] == name]
            work.extend(((obj, mangled, data, size, rel, syminfo), c) for k in keys for c in COPIES[k])
        mine = masked_words(data, rel, size)
        if addr is None:
            status, osize = 'unknown', None
        else:
            osize = orig_size(starts, addr, mem.text[1])
            # an empty body in the source is a (generated) stub; "bx lr" from a body that says it is
            # empty on purpose is only a stub if the original is more than that
            # (armlink replaced calls of empty functions by nops: "nop; bx lr" is an empty body, too)
            if skey in empty_bodies or (tuple(mine) in STUB_WORDS and not (
                    osize is not None and [w for w in (mem.u32(addr + o) for o in range(0, osize, 4))
                                           if w not in (0xE320F000, 0xE1A00000)] == mine)):
                status = 'stub'
            elif osize != size:
                status = 'size'
                if size < osize:
                    # identical as far as it goes: probably a function start missing in symbols.json
                    rmask = {off: elf32.reloc_mask(t) for off, t, _ in rel}
                    theirs = [mem.u32(addr + o) & ~rmask.get(o, 0) & 0xFFFFFFFF for o in range(0, size - size % 4, 4)]
                    if theirs == mine:
                        status = 'prefix'
            else:
                theirs = [mem.u32(addr + o) for o in range(0, size, 4)]
                # mask the same words in the original
                rmask = {off: elf32.reloc_mask(t) for off, t, _ in rel}
                theirs = [w & ~rmask.get(i * 4, 0) & 0xFFFFFFFF for i, w in enumerate(theirs)]
                diff = next((i for i, (x, y) in enumerate(zip(mine, theirs)) if x != y), None)
                status = 'match' if diff is None else 'differs'
                # ARMCC's thunk falls through (nop) into the function right behind it, GCC's
                # branches to it: the same code
                if (is_thunk and status == 'differs' and size == 8 and mine[0] == theirs[0]
                        and mem.u32(addr + 4) in (0xE320F000, 0xE1A00000) and by_source.get(skey) == addr + 8):
                    status = 'match'
        if is_thunk and status in ('differs', 'size') and size == 8 and armcc_call_thunk(mem, addr, mine[0], by_source.get(skey)):
            status = 'match'
        counts[status] = counts.get(status, 0) + 1
        key = f'0x{addr:08X}' if addr is not None else f'?{mangled}'
        # two functions on one address (e.g. a stub that symbols.json maps there by its name): the
        # implemented one stays
        if key in results and status == 'stub' and results[key]['status'] != 'stub':
            counts[status] -= 1
            continue
        results[key] = {'name': name, 'mangled': mangled, 'status': status, 'size': size,
                        'orig_size': osize, 'object': obj}
        if status == 'differs':
            results[key]['first_difference'] = diff * 4
        fz = None
        if status in ('differs', 'size', 'prefix', 'match'):
            if addr in thumb and mangled not in thumb_symbols:
                results[key]['grade'] = 'thumb'             # the original is Thumb, ours is ARM
            elif is_thunk and status == 'match' and (osize != size or mine != theirs):
                # the fall-through thunk (see above): nothing left to compare
                results[key].update(score=1.0, grade='equivalent', categories={})
            else:
                fdata, fsize, fsyminfo = data, size, syminfo
                this_offset = 0
                cacheable = True
                if is_thunk and size == 8 and osize is not None and osize > 16:
                    # GCC: "sub r0, r0, #n; b f"; ARMCC copied the body of f into the thunk (where
                    # r0 points to the secondary base, n bytes into the object)
                    target = funcs_by_symbol.get(re.sub(r'^_ZThn\d+_', '_Z', mangled))
                    if target is not None:
                        fdata, fsize, fsyminfo = target[2], target[3], target[5]
                        mo = re.match(r'_ZThn(\d+)_', mangled)
                        this_offset = int(mo.group(1)) if mo else 0
                        cacheable = False             # (the body of another object)
                # prefix: the original range runs into the next (unknown) function
                fz = (fdata, fsize, fsyminfo, addr, size if status == 'prefix' else osize, name, this_offset,
                      mangled in thumb_symbols)
                # (the result goes into this entry: a later function at the same address replaces it, as before)
                jobs.append((len(jobs), obj, fz, part_clones.get(obj, {}), cacheable, results[key]))
        wanted = any(norm(f) == norm(name) for f in a.function)
        explained = bool(a.explain and a.explain in name and fz is not None)
        if wanted or explained:
            details.append((name, addr, mine, size, fz, part_clones.get(obj, {}), key, explained))

    if focused:
        # only the functions asked for (results.json stays as it is)
        keys = {d[6] for d in details}
        jobs = [j for j in jobs if any(j[5] is results.get(k) for k in keys)]
        scores = run_jobs_serial(jobs, fuzzy_pair)
    else:
        fingerprint = run_fingerprint(a, by_source, empty_bodies, by_source_deleting, variables, thumb_symbols)
        scores = run_jobs(jobs, fuzzy_pair, fingerprint, a)
    for jid, obj, job, part, cacheable, entry in jobs:        # (in the order of the loop)
        score, cats = scores[jid]
        entry.update(score=round(score, 3), grade=fuzzy.grade(score),
                     categories={k: (round(v, 3) if v is not None else None) for k, v in cats.items()})
    fuzzy_details = []
    # (an inline function is compiled in many objects: only its last copy, the one the result is of)
    last = {d[6]: i for i, d in enumerate(details)}
    details = [d for i, d in enumerate(details) if last[d[6]] == i]
    for name, addr, mine, size, job, part, key, explained in details:
        if explained and not any(norm(f) == norm(name) for f in a.function) and (
                results.get(key, {}).get('grade') in ('equivalent', None)):
            continue
        fz = None
        if job is not None:
            PART_CLONES.clear()
            PART_CLONES.update(part)
            fz = fuzzy_pair(*job[:7], is_thumb=job[7])
        fuzzy_details.append((name, addr, mine, size, fz))
    details = fuzzy_details

    # armlink's veneers (ARM to Thumb, long ones, a "b" to them) have no source: they share the result of the
    # Thumb function behind them
    for s in starts:
        t = veneer_target(mem, s)
        if t != s and f'0x{s:08X}' not in results:
            target = results.get(f'0x{t:08X}')
            if target is not None and target.get('status') != 'stub':
                results[f'0x{s:08X}'] = dict(target, name=target['name'] + ' [veneer]', size=8, orig_size=8)

    if not focused:
        out_dir = os.path.join(a.build_dir, 'check')
        os.makedirs(out_dir, exist_ok=True)
        with open(os.path.join(out_dir, 'results.json'), 'w', encoding='utf-8') as fp:
            json.dump({'version': a.version, 'functions': results}, fp, indent=1)

    total = sum(counts.values())
    print(f'{total} compiled functions: ' + ', '.join(f'{k} {v}' for k, v in sorted(counts.items())))
    scored = [(k, r) for k, r in results.items() if 'score' in r]
    grades = Counter(r['grade'] for r in results.values() if 'grade' in r)
    if focused:
        pass                                      # (the details below are the output)
    elif scored:
        mean = sum(r['score'] for _, r in scored) / len(scored)
        print(f'fuzzy: {len(scored)} implemented functions, mean score {mean:.3f}: '
              + ', '.join(f'{g} {grades[g]}' for g in ('equivalent', 'close', 'far', 'thumb') if grades[g]))
        for k, r in sorted(scored, key=lambda kr: kr[1]['score'])[:a.show]:
            if r['grade'] == 'equivalent' and not a.all:
                break
            cats = ' '.join(f'{c}={v:.2f}' for c, v in r['categories'].items() if v is not None)
            print(f'  {r["score"]:.3f} {r["grade"]:10s} {k}  {r["name"]}   [{cats}]')
    else:
        print('fuzzy: no implemented functions with a known address')
    for name, addr, mine, size, fz in details:
        print(f'\n{name} @ 0x{addr:08X}' if addr is not None else f'\n{name}: no address')
        if fz is not None:
            score, cats = fuzzy.compare(*fz)
            print(f'fuzzy score {score:.3f} ({fuzzy.grade(score)}): '
                  + ' '.join(f'{c}={v:.2f}' for c, v in cats.items() if v is not None))
            lines = fuzzy.explain(*fz)
            print('\n'.join(lines) if lines else '  no differences in calls, member accesses, constants or control flow')
        elif addr is not None:
            for i, w in enumerate(mine):
                o = mem.u32(addr + i * 4)
                print(f'  +0x{i * 4:03X}  {w:08X}  {o:08X}  {"" if w == o else "<--"}')


if __name__ == '__main__':
    main()
