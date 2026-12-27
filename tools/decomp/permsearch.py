"""Search for an equivalent way to write one function so that ARMCC generates the original code.

    python -I tools/decomp/permsearch.py <source relative to the repository> <function> [iterations] [seed]

Unlike permute.py (fixed rewrites, taken over only when they match), this is a scored random search: it compiles the
file with the project's flags for it, extracts the function from the object and scores it against the original
(instructions that differ only in registers cost less). Then it keeps applying small, semantically equivalent
rewrites to the body (operand order, re-association, a[i] <-> *(a + i), swapping independent statements, inlining or
naming a subexpression, a ternary) and prints every variant that scores better than all before. Variants that name a
subexpression use __typeof__ (GNU mode) so that no type has to be guessed: such a variant shows *which* value the
original kept in a variable; the real type and a clean name are then written by hand, and the clean form is checked
again (tools/decomp/permsearch.py with PERM_FILE). Nothing in the repository is written; the variants go to
build/permsearch/<function>/ (outside build/armcc, which match.py reads).

Compiles the source file with the project's flags for that file, extracts the function from the object and compares
it with the original. Then it repeatedly applies small, semantically equivalent source transformations to the body of
the function (and keeps one or more of them), and prints every variant that scores better than all before.
env: PERM_TARGET ninja target (default: from the path), PERM_ADDR original address (default: results.json),
PERM_EXTRA extra function names whose bodies may also be mutated (comma separated, e.g. a function the target
inlines), PERM_FILE a different source text to start from (compiled with the flags of the given source),
PERM_CC another compiler root instead of the build's (e.g. C:\\path\\to\\armcc-4.1-b631).
"""
import difflib, json, os, random, re, subprocess, sys, shutil

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import permsearch_c as cexpr

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
BUILD_DIR = os.path.join(REPO, 'build', 'armcc')
S = os.environ.get('TMP') or os.environ.get('TEMP') or BUILD_DIR
NINJA = re.search(r'CMAKE_MAKE_PROGRAM:\w+=(.*)', open(os.path.join(BUILD_DIR, 'CMakeCache.txt')).read()).group(1).strip()
ORIG_ELF = os.path.join(REPO, 'orig', '0004000000086300', 'code.elf')

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection


def compile_command(src):
    obj = src.replace('/', '\\')
    target = os.environ.get('PERM_TARGET') or ('lib_' + src.split('/')[1] if src.startswith('lib/') else 'garden')
    out = subprocess.run([NINJA, '-C', os.path.join(REPO, 'build', 'armcc'), '-t', 'commands', target],
                         capture_output=True, text=True, errors='replace').stdout
    for line in out.splitlines():
        if line.rstrip().endswith(obj) and 'armcc' in line:
            toks, keep, skip = line.split(' '), [], False
            for t in toks:
                if skip:
                    skip = False
                    continue
                if t == '-o':
                    skip = True
                    continue
                if t.startswith('--depend') or t == '-c' or t == '--no_depend_system_headers' or t.endswith('.cpp') or t.endswith('.c'):
                    continue
                keep.append(t.replace('"', ''))
            cc = os.environ.get('PERM_CC')
            if cc:
                root = os.path.dirname(os.path.dirname(keep[0]))
                keep = [x.replace(root, cc).replace(root.replace('\\', '/'), cc.replace('\\', '/')) for x in keep]
            return keep
    raise SystemExit('no compile command for ' + src)


def original(name):
    want = os.environ.get('PERM_ADDR')
    res = json.load(open(os.path.join(REPO, 'build', 'armcc', 'match', 'results.json')))['functions']
    for key, r in res.items():
        if not key.startswith('0x'):
            continue
        if (r.get('name') == name or r.get('mangled') == name or r.get('name', '').split('(')[0] == name) and \
                (want is None or int(want, 16) == int(key, 16)):
            a, size, mangled = int(key, 16), r.get('orig_size') or r.get('size'), r['mangled']
            break
    else:
        raise SystemExit('not in results.json: ' + name)
    with open(ORIG_ELF, 'rb') as f:
        elf = ELFFile(f)
        for sec in elf.iter_sections():
            if sec['sh_type'] == 'SHT_PROGBITS' and sec['sh_addr'] <= a < sec['sh_addr'] + sec['sh_size']:
                d = sec.data()
                return a, d[a - sec['sh_addr']:a - sec['sh_addr'] + size], mangled
    raise SystemExit('no original')


def extract(obj, name):
    with open(obj, 'rb') as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name('.symtab')
        sym = None
        for s in symtab.iter_symbols():
            if s.name == name and s['st_info']['type'] == 'STT_FUNC':
                sym = s
        if sym is None:
            return None, None
        sec = elf.get_section(sym['st_shndx'])
        data = sec.data()
        start = sym['st_value']
        size = sym['st_size'] or len(data) - start
        # the literal pool behind the code belongs to the section
        end = len(data) if sec.name.startswith('i.') or sec.name.endswith(name) else start + size
        relocs = set()
        for rs in elf.iter_sections():
            if isinstance(rs, RelocationSection) and rs['sh_info'] == sym['st_shndx']:
                for r in rs.iter_relocations():
                    relocs.add(r['r_offset'] - start)
        return data[start:end], relocs


def words(b):
    return [int.from_bytes(b[i:i + 4], 'little') for i in range(0, len(b) - 3, 4)]


def masked(w, reloc):
    if reloc:
        if (w >> 24) & 0x0F in (0x0A, 0x0B):  # b/bl: the target
            return w & 0xFF000000
        return 0  # a relocated literal
    return w


def score(ours, relocs, orig):
    a = [masked(w, (i * 4) in relocs) for i, w in enumerate(words(ours))]
    b = words(orig)
    # an original word that matches the masked form of a relocated word counts as equal
    ra = [(i * 4) in relocs for i in range(len(a))]
    bb = []
    for j, w in enumerate(b):
        if j < len(a) and ra[j]:
            bb.append(masked(w, True))
        else:
            bb.append(w)
    sm = difflib.SequenceMatcher(None, a, bb, autojunk=False)
    cost = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            continue
        if tag == 'replace':
            n = max(i2 - i1, j2 - j1)
            # same length: a register-only difference costs less than a different instruction
            for k in range(min(i2 - i1, j2 - j1)):
                x, y = a[i1 + k], bb[j1 + k]
                cost += 1 if (x & 0x0FF00000) == (y & 0x0FF00000) else 2
            cost += 2 * (n - min(i2 - i1, j2 - j1))
        else:
            cost += 2 * max(i2 - i1, j2 - j1)
    return cost


def run_compile(flags, text, srcdir, work, idx):
    p = os.path.join(work, 'v%d.cpp' % idx)
    o = os.path.join(work, 'v%d.o' % idx)
    open(p, 'w', encoding='latin-1', newline='').write(text)
    if os.path.exists(o):
        os.remove(o)
    env = dict(os.environ, TMP=S, TEMP=S)
    r = subprocess.run(flags + ['-I' + srcdir, '-c', p, '-o', o], env=env, capture_output=True, text=True,
                       errors='replace', cwd=os.path.join(REPO, 'build', 'armcc'))
    if r.returncode or not os.path.exists(o):
        global FAILS
        FAILS += 1
        if FAILS <= 2:
            errs = [l for l in (r.stdout + r.stderr).splitlines() if ': Error' in l or 'Fatal' in l]
            print('compile failed:', '\n'.join(errs[:3]) or (r.stdout + r.stderr)[-400:])
        return None
    return o


FAILS = 0


def main():
    src = sys.argv[1].replace('\\', '/')
    name = sys.argv[2]
    iters = int(sys.argv[3]) if len(sys.argv) > 3 else 300
    seed = int(sys.argv[4]) if len(sys.argv) > 4 else 1
    rnd = random.Random(seed)
    text = open(os.environ.get('PERM_FILE') or os.path.join(REPO, src), encoding='latin-1', newline='').read()
    flags = compile_command(src)
    addr, orig, mangled = original(name)
    work = os.path.join(REPO, 'build', 'permsearch', re.sub(r'\W', '_', name))
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work, exist_ok=True)
    srcdir = os.path.dirname(os.path.join(REPO, src))
    # the definition in the source: the qualified name without the parameters (C++) or the plain name (C)
    names = [name.split(' [')[0].split('(')[0]] + [x for x in os.environ.get('PERM_EXTRA', '').split(',') if x]
    o = run_compile(flags, text, srcdir, work, 0)
    if o is None:
        raise SystemExit('the original source does not compile')
    ours, relocs = extract(o, mangled)
    if ours is None:
        raise SystemExit('%s is not in the object (inline in a header?)' % mangled)
    best = score(ours, relocs, orig)
    print('base score %d (ours %d bytes, original %d)' % (best, len(ours), len(orig)), flush=True)
    if best == 0:
        return
    funcs = cexpr.find_functions(text, names)
    current = text
    seen = {text}
    for it in range(1, iters + 1):
        cand = current
        for _ in range(rnd.choice((1, 1, 1, 2, 2, 3))):
            nxt = cexpr.mutate(cand, names, rnd)
            if nxt:
                cand = nxt
        if cand in seen:
            continue
        seen.add(cand)
        o = run_compile(flags, cand, srcdir, work, 1)
        if o is None:
            continue
        ours, relocs = extract(o, mangled)
        if ours is None:
            print('no symbol in variant')
            continue
        s = score(ours, relocs, orig)
        if s < best or (s == best and rnd.random() < 0.15):
            if s < best:
                best = s
                p = os.path.join(work, 'best_%04d_%d.cpp' % (it, s))
                open(p, 'w', encoding='latin-1', newline='').write(cand)
                print('iter %d: score %d -> %s' % (it, s, p), flush=True)
            current = cand
            if best == 0:
                print('MATCH', flush=True)
                return
    print('done, best %d' % best)


if __name__ == '__main__':
    main()
