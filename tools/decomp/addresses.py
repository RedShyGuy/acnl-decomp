"""The addresses of our functions and variables in the original code.elf.

A definition in the sources names its address in the comment above it ("// 0x0047E788 ..."), a declaration in a
header in the comment behind it. Functions without one are looked up by their name in
config/<version>/symbols.json. Used by match.py, report_data.py and export_ghidra.py.
"""
import bisect, glob, json, os, re, struct, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))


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
    sig = re.sub(r'\s*\bthrow\s*\([^()]*\)', '', sig)   # an exception specification (not in the mangled name)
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
# address of such a copy -> address of the function (a call of the copy in the original is a call of the function)
COPY_OF = {}
# name of a function template instance (without parameters) -> address, for instances that a file creates by
# taking their address in a table ("{&Process::Create<BsRoot>, ...}, // 0x007F2F3C (instance)")
INSTANCES = {}
# the same with the template arguments as written (scopes kept): two instances whose arguments differ only in
# their scope (Create<demo::Proc>, Create<fgobj::Proc>) share a key of INSTANCES
INSTANCES_FULL = {}
# repository-relative source path -> address of ARMCC's static initializer of the file
# ("// 0x... (static initializer)" on a line of its own)
STATIC_INITS = {}


def source_addresses():
    """(name, parameter count, const) -> address, from the '// 0x...' comments in the sources.
    Also returns the keys whose body is still empty (generated stubs), and for destructors the
    address of the deleting variant (a second comment line that says 'deleting')."""
    out, dup, empty, deleting = {}, set(), set(), {}
    for d in ('src', 'lib', 'modules'):
        for path in (glob.glob(os.path.join(ROOT, d, '**', '*.cpp'), recursive=True) + glob.glob(os.path.join(ROOT, d, '**', '*.c'), recursive=True)):
            ns, pending, sig, body_of, pending_del = [], None, None, None, None
            pending_vtt = None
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
                # a function template instantiated through its address in a table of this file:
                # "{&Process::Create<BsRoot>, &Process::Destroy}, // 0x007F2F3C (instance)"
                mi = re.search(r'&\s*((?:\w+::)*\w+\s*<.*?>)\s*[,})].*//\s*0x([0-9A-Fa-f]{6,8})\s*\(instance\)', line)
                if mi:
                    instance_address = int(mi.group(2), 16) & ~1
                    INSTANCES_FULL[re.sub(r'\s+', '', mi.group(1))] = instance_address
                    INSTANCES[re.sub(r'\s+', '', template_args_norm(mi.group(1)))] = instance_address
                    continue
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
                        # several objects); compared with the same function
                        pending_copies.append(int(m.group(1), 16) & ~1)
                        if pending is None:
                            pending, sig = -1, ''
                    elif re.search(r'\(vtt body\)', st):
                        # the body of a destructor of a class with a virtual base that takes the VTT argument
                        # (D2, ARMCC's base-object variant); the complete destructor falls into it or calls it
                        pending_vtt = int(m.group(1), 16) & ~1
                        if pending is None:
                            pending, sig = -1, ''
                    elif 'deleting' in st:
                        # the deleting destructor (D0); the line of the complete destructor may come before or after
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
                    vtt_addr, pending_vtt = pending_vtt, None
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
                    if vtt_addr is not None:
                        VTT_BODIES[key] = vtt_addr
                    if del_addr is not None:
                        deleting[key] = del_addr
                        DELETING_CANDIDATES.setdefault(key, []).append((scoped_names(full), del_addr))
                    if copy_addrs:
                        COPIES.setdefault(key, []).extend(copy_addrs)
                        if pending_addr >= 0:
                            for c in copy_addrs:
                                COPY_OF[c] = pending_addr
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
                        fkey = (os.path.splitext(os.path.relpath(path, ROOT))[0].replace(os.sep, '/'), key)
                        # (None: overloads of the file share the key)
                        BY_FILE[fkey] = pending_addr if BY_FILE.get(fkey, pending_addr) == pending_addr else None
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
    # hand-written assembly (*.s, armasm): "; 0x0012F3F0 | ..." and then the signature as a comment
    # ("; u64 _ll_udiv(u64 dividend, u64 divisor)") before the EXPORT of the function
    for d in ('src', 'lib', 'modules'):
        for path in glob.glob(os.path.join(ROOT, d, '**', '*.s'), recursive=True):
            pending = None
            for line in open(path, encoding='utf-8', errors='replace').read().splitlines():
                st = line.strip()
                m = re.match(r';\s*0x([0-9A-Fa-f]{6,8})(?![0-9A-Fa-f])', st)
                if m:
                    pending = int(m.group(1), 16) & ~1
                    continue
                if pending is None or not st.startswith(';'):
                    if st and not st.startswith(';'):
                        pending = None
                    continue
                parsed = split_signature(st[1:].strip())
                if not parsed:
                    continue
                name, params, const = parsed
                key = sig_key(name, params, const)
                if key in out and out[key] != pending:
                    dup.add(key)
                out[key] = pending
                ADDR_SCOPES[pending] = scoped_names(name + '(' + ','.join(params) + ')')
                SOURCE_BY_TYPES[typed_key(name, params, const)] = pending
                pending = None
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
    for key, candidates in HEADER_DELETING.items():
        deleting.setdefault(key, candidates[0][1])
        DELETING_CANDIDATES.setdefault(key, []).extend(candidates)
    for key, copies in HEADER_COPIES.items():
        COPIES.setdefault(key, []).extend(c for c in copies if c not in COPIES.get(key, []))
    return out, empty, deleting


# (source file without extension, key) -> address of the definitions (for names that several files define, the
# static functions of the two zlib copies)
BY_FILE = {}
# key -> the body with the VTT argument of a destructor ("// 0x... (vtt body)" over the definition)
VTT_BODIES = {}
# key -> further copies of inline functions of the headers ("// 0x... (copy)" in the line before the
# declaration, filled by header_addresses)
HEADER_COPIES = {}
# the same for the deleting destructor ("(deleting dtor)" lines or "0x... slot 0x04 (deleting)" behind
# the declaration) and for thunks ("(thunk)", "(deleting thunk 8)" lines)
HEADER_DELETING = {}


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
            pending_address, pending_del, pending_thunks = None, None, []
            pending_folded = False
            for line in open(path, encoding='utf-8', errors='replace'):
                # a member function that the compiler declares itself (C++03 has no "= default"), written as a
                # comment: "// (implicit) ~X(); // 0x00255AA4"
                mi = re.match(r'(\s*)//\s*\(implicit\)\s*([^/]*;)\s*(//.*)$', line)
                if mi:
                    line = mi.group(1) + mi.group(2) + ' ' + mi.group(3) + '\n'
                code, _, comment = line.partition('//')
                st = code.strip()
                if not line.strip():
                    pending_address, pending_del, pending_thunks = None, None, []
                    pending_folded = False
                # "// 0x... (folded)" above an inline definition: the code is the same as the one of another
                # function at this address (the address resolves calls and literals, the body is compared there)
                mc = re.match(r'\s*0x([0-9A-Fa-f]{8})\s*\(folded\)\s*$', comment) if not st else None
                if mc:
                    pending_address, pending_folded = int(mc.group(1), 16) & ~1, True
                    continue
                mc = re.match(r'\s*0x([0-9A-Fa-f]{8})(?![0-9A-Fa-f])(?!.*\((?:copy|guard|folded|import thunk))(.*)', comment) if not st else None
                if mc:
                    mt = re.search(r'\((deleting )?thunk(?: (\d+))?\)', mc.group(2))
                    if mt:
                        pending_thunks.append((mt.group(1) is not None, int(mc.group(1), 16) & ~1, int(mt.group(2)) if mt.group(2) else None))
                    elif '(deleting' in mc.group(2):
                        pending_del = int(mc.group(1), 16) & ~1
                    else:
                        pending_address = int(mc.group(1), 16) & ~1
                    continue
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
                sig_line = re.search(r'\)\s*(?:const\s*)?(?:throw\s*\([^()]*\)\s*)?(?:(?:override|final)\s*)*$', st) and \
                    (pending_address is not None or re.match(r'\s*0x[0-9A-Fa-f]{8}', comment))
                if st.endswith(';') or st.endswith(':') or one_line or sig_line:
                    decl, stmt = (one_line or stmt.strip().rstrip(';')), ''
                    address, del_addr, thunk_addrs = pending_address, pending_del, pending_thunks
                    folded = pending_folded
                    pending_address, pending_del, pending_thunks = None, None, []
                    pending_folded = False
                    m = re.match(r'\s*0x([0-9A-Fa-f]{8})(?![0-9A-Fa-f])', comment)
                    if m:
                        address = int(m.group(1), 16) & ~1
                    # a function of a CRO module that code.bin calls through its static.crs import thunk:
                    # "X(); // ModuleShop.cro +0x0070E8 (import thunk 0x001508F8)" (the calls go to the thunk)
                    m = re.search(r'\(import thunk 0x([0-9A-Fa-f]{8})\)', comment)
                    if m and address is None:
                        address = int(m.group(1), 16) & ~1
                        folded = True           # (the body is module code: not compared with the thunk)
                    if address is None or '(' not in decl or decl.startswith(('typedef', 'using', 'return')):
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
                    if key in out and out[key] != address:
                        dup.add(key)
                    out[key] = address
                    if folded:
                        FOLDED.add(key)
                    ms = re.search(r'0x([0-9A-Fa-f]{8}) slot 0x[0-9A-Fa-f]+ \(deleting\)', comment)
                    if ms:
                        del_addr = int(ms.group(1), 16) & ~1
                    if del_addr is not None and '~' in name:
                        HEADER_DELETING.setdefault(key, []).append((scoped_names(name), del_addr))
                    for is_del, t_addr, t_off in thunk_addrs:
                        THUNKS.setdefault((key, is_del, t_off), t_addr)
                        THUNKS_BY_FUNC.setdefault((address, is_del, t_off), t_addr)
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
# template arguments nested up to three levels ("X<A<B>, C<D<E> > >")
_TARGS = r'<[^<>;=]*(?:<[^<>;=]*(?:<[^<>;=]*>[^<>;=]*)*>[^<>;=]*)*>'
VARIABLE_RE = re.compile(r'([A-Za-z_]\w*(?:' + _TARGS + r')?(?:::[A-Za-z_]\w*(?:' + _TARGS + r')?)*)\s*(?:\[[^\]]*\]\s*)*\s*(?:\)\s*\(.*\))?\s*(?:=.*)?;\s*(?://.*)?$')
# a variable with constructor arguments ("Heap s_Heap(16, buffer, size);"), tried when VARIABLE_RE
# does not match (a function pointer declarator would match this, too)
VARIABLE_INIT_RE = re.compile(r'([A-Za-z_]\w*(?:<[^<>;=()]*>)?(?:::[A-Za-z_]\w*(?:<[^<>;=()]*>)?)*)\s*\(.*\);\s*(?://.*)?$')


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


# (source path without extension, normalized name) -> address, and the names several files define
VARIABLES_BY_FILE = {}
VARIABLES_AMBIGUOUS = set()


def source_variables():
    """normalized qualified name -> address of the global variables defined in the sources under a
    '// 0x...' comment (e.g. "// 0x00975F84" above "AutoStackManager* Thread::s_pAutoStackManager;")"""
    out = header_statics()
    paths = []
    for d in ('src', 'lib', 'modules'):
        paths += (glob.glob(os.path.join(ROOT, d, '**', '*.cpp'), recursive=True) + glob.glob(os.path.join(ROOT, d, '**', '*.c'), recursive=True))
    # the private headers of a library's sources may define data (zlib's trees.h)
    paths += glob.glob(os.path.join(ROOT, 'lib', '*', 'src', '**', '*.h'), recursive=True)
    for path in paths:
            ns, pending, guard, decl, symbol, function = [], None, None, '', None, None
            for line in open(path, encoding='utf-8', errors='replace'):
                st = line.strip()
                # the function a static belongs to: the last definition that starts in the first column
                if line[:1] not in ('', ' ', '\t', '/', '#', '{', '}', '\r', '\n') and '(' in st and not st.endswith(';'):
                    f = re.search(r'([A-Za-z_~][\w:~<>, ]*?)\s*\(', st.split('=')[0])
                    function = f.group(1).split()[-1] if f and f.group(1).split() else None
                indented = line[:1] in (' ', '\t')
                m = re.match(r'namespace\s*(\w*)\s*\{', st)
                if m:
                    ns.append(m.group(1) or '@anon')
                    continue
                if re.match(r'\}\s*//\s*namespace', st) and ns:
                    ns.pop()
                    continue
                # "[symbol X]": the name of the object file, where a macro renames the variable (zlib prefixes)
                m = re.match(r'//\s*0x([0-9A-Fa-f]{6,8})\s*(\(.*\))?\s*(?:\[symbol\s+(\w+)\])?\s*$', st)
                if m and 'static initializer' in st:
                    continue                      # a function (STATIC_INITS), no variable
                if m:
                    pending, decl, symbol = int(m.group(1), 16), '', m.group(3)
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
                # C data whose initializer starts on the next line ("local static_tree_desc d =",
                # "local const int t[N] /* ... */" + "= {...};")
                bare = re.sub(r'\s*(//.*|/\*.*?\*/)\s*$', '', decl)
                if not bare.endswith(';') and (bare.endswith('=') or (bare.endswith(']') and '(' not in bare and '{' not in bare)):
                    continue
                st, decl = re.sub(r'/\*.*?\*/', ' ', decl), ''
                address, pending = pending, None
                st = re.sub(r'^template\s*<\s*>\s*', '', st)
                if re.match(r'template\s+[^<(]', st) and '(' not in st:
                    # the explicit instantiation of a static data member of a class template
                    # ("template const TypeInfo X<A>::s_TypeInfo;")
                    st = re.sub(r'^template\s+', '', st)
                if st.startswith('template'):
                    continue                      # an explicit instantiation (a function)
                # a brace before "=" is a function body, after it an initializer list
                # (a C function; "extern "C" u8 s[];" is data: a symbol of the linker)
                if '{' in st.split('=')[0] or (st.startswith('extern "C"') and '(' in st):
                    continue
                if st.startswith('extern "C" '):
                    st = st[len('extern "C" '):]
                # "extern const u8 s_Blob[];": data that is not in the source (e.g. a firmware
                # image in .rodata); the declaration names the address
                if st.startswith('extern '):
                    st = st[len('extern '):]
                # "u8 s_Stacks[2][0x1000] DECOMP_ALIGN(8);" - the attribute is no name
                st = re.sub(r'\s*(DECOMP_ALIGN\s*\([^)]*\)|__attribute__\s*\(\(.*?\)\))', '', st)
                m = VARIABLE_RE.search(st) or VARIABLE_INIT_RE.search(st)
                # (a pointer declarator before the name: "T (*s_p)(...)", "void (X::*const X::s_Funcs[N])()")
                # (template arguments of the type may hold parentheses: "LinkList<T, offsetof(T, m_Node)>")
                prefix = st.split(m.group(1))[0] if m else ''
                while re.search(r'<[^<>]*>', prefix):
                    prefix = re.sub(r'<[^<>]*>', '', prefix)
                if not m or '(' in re.sub(r'\(\s*(?:[A-Za-z_][\w:]*::)?\*', '', prefix):
                    continue
                name = m.group(1)
                full = name if not ns or name.startswith(ns[0] + '::') else '::'.join(ns + [name])
                if symbol:
                    full, symbol = symbol, None
                key = norm(full)
                if key in out and out[key] != address:
                    VARIABLES_AMBIGUOUS.add(key)
                out[key] = address
                if indented and function and '::' not in name:
                    # the static of a function (several functions of a file can name theirs alike): also under the
                    # scopes of the function, "a::f::s_x"
                    qualified = function if not ns or function.startswith(ns[0] + '::') else '::'.join(ns + [function])
                    fkey = norm(qualified + '::' + name)
                    out[fkey] = address
                    if guard is not None:
                        out['guard variable for ' + fkey] = guard
                # (a name that several files define, e.g. the static data of both zlib copies: per file)
                fkey = (os.path.splitext(os.path.relpath(path, ROOT))[0].replace(os.sep, '/'), key)
                VARIABLES_BY_FILE[fkey] = address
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
    # armlib gives its memory functions several names: ARMCC calls the __aeabi_* names, the
    # original names the same code __rt_* (or memcpy)
    for alias, target in RUNTIME_ALIASES.items():
        if norm(alias) not in by_name and norm(target) in by_name:
            by_name[norm(alias)] = by_name[norm(target)]
    starts = sorted(set(a & ~1 for a in db['function_starts']))
    return by_name, starts, db


RUNTIME_ALIASES = {
    '__aeabi_memcpy': 'memcpy', '__rt_memcpy': 'memcpy',
    '__aeabi_memcpy4': '__rt_memcpy_w', '__aeabi_memcpy8': '__rt_memcpy_w',
    '__aeabi_memclr': '__rt_memclr', '__aeabi_memclr4': '__rt_memclr_w', '__aeabi_memclr8': '__rt_memclr_w',
    '__aeabi_memmove': '__rt_memmove', '__aeabi_memmove4': '__rt_memmove_w', '__aeabi_memmove8': '__rt_memmove_w',
    '__aeabi_memset4': '_memset_w', '__aeabi_memset8': '_memset_w',
}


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


def _sext24(word):
    value = word & 0xFFFFFF
    return value - 0x1000000 if value & 0x800000 else value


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
            t = target + 8 + _sext24(w) * 4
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


def static_imports(version):
    """the places of code.bin that the module loader patches ({place: (module, offset in the .cro file)}): static.crs
    has an import table like a CRO; until a module is loaded the words point to the "unresolved import" stub"""
    romfs = os.path.join(ROOT, 'orig', version, 'romfs')
    path = os.path.join(romfs, 'static.crs')
    if not os.path.exists(path):
        return {}
    d = open(path, 'rb').read()
    u = lambda b, o: struct.unpack_from('<I', b, o)[0]
    cstr = lambda b, o: b[o:b.find(b'\0', o)].decode()
    static_segments = [0x00100000, 0x0083A000, 0x00946000, 0x00946000]
    out = {}
    table, count = u(d, 0xF0), u(d, 0xF4)
    for i in range(count):
        name_offset, indexed, indexed_num, anonymous, anonymous_num = struct.unpack_from('<5I', d, table + i * 20)
        module = cstr(d, name_offset)
        cro = os.path.join(romfs, module + '.cro')
        mb = open(cro, 'rb').read() if os.path.exists(cro) else None
        if mb is None:
            continue
        # both kinds name the module's place as "segment index | offset << 4"
        encoded_places = [(u(mb, u(mb, 0xD8) + index * 4), patches)
                          for index, patches in (struct.unpack_from('<2I', d, indexed + k * 8) for k in range(indexed_num))]
        encoded_places += [struct.unpack_from('<2I', d, anonymous + k * 8) for k in range(anonymous_num)]
        for encoded, patches in encoded_places:
            source = struct.unpack_from('<I', mb, u(mb, 0xC8) + (encoded & 0xF) * 12)[0] + (encoded >> 4)
            while True:
                t, _, last, _, _, addend = struct.unpack_from('<IBBBBI', d, patches)
                out[static_segments[t & 0xF] + (t >> 4)] = (module, source + addend)
                if last:
                    break
                patches += 12
    return out


def module_vtables(version):
    """{(module, offset of the vtable's address point in the .cro file): class name} of the classes of the modules
    (config/<version>/modules/<Module>.json gives the start of the vtable, the address point is behind offset_to_top
    and the typeinfo; only the primary vtables, offset_to_top 0)"""
    out = {}
    for path in glob.glob(os.path.join(ROOT, 'config', version, 'modules', '*.json')):
        j = json.load(open(path, encoding='utf-8'))
        for c in j.get('classes', []):
            for vt in c.get('vtables', []):
                if int(str(vt.get('offset_to_top', 0)), 0) == 0:
                    out[(j['module'], vt['offset'] + 8)] = norm(c['name'])
    return out
