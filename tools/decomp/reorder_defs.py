"""python -I tools/decomp/reorder_defs.py <src> [apply]

Reorders the function definitions of a source file so that the first uses of the {fn, 0} constants of member function
pointers (Change(&X::State_Y), SetStep(&X::Step, ...)) come in the order of the original's constant block in .constdata.

ARMCC creates these constants in the order of their first use in the source text and emits the code in the order of
the declarations, so the order of the definitions in the original .cpp shows only in the constant block (see
docs/matching.md, "Order of the definitions"). The script reads our object (build/armcc) and the original code.elf,
checks that its model predicts our current order ("model ... OK"), and moves only functions that use the constants.
It stops ("stuck") when no order of whole functions gives the original order: then the order inside a function differs
(a branch that comes first in the original). Prints the plan; 'apply' writes the file (a backup goes to $DECOMP_BACKUP,
default build/reorder_backup)."""
import json, os, re, subprocess, sys, shutil
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'analysis'))
import elfmem
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FROMELF = os.environ.get('FROMELF', r'C:\Users\Luk20\1049\bin\fromelf.exe')
src = sys.argv[1]
apply = len(sys.argv) > 2 and sys.argv[2] == 'apply'
res = json.load(open(os.path.join(REPO, 'build', 'armcc', 'match', 'results.json')))['functions']
m2a = {r['mangled']: int(a, 16) for a, r in res.items() if a.startswith('0x') and r.get('mangled')}
a2n = {int(a, 16): r['name'] for a, r in res.items() if a.startswith('0x')}
mem = elfmem.Mem(os.path.join(REPO, 'orig', '0004000000086300', 'code.elf'))
unit = 'garden' if src.startswith('src') else 'lib_' + src.split('/')[1]
obj = os.path.join(REPO, 'build', 'armcc', 'CMakeFiles', unit + '.dir', src.rsplit('.', 1)[0].replace('/', '\\') + '.o')
out = subprocess.run([FROMELF, '--text', '-r', obj], capture_output=True, text=True, errors='replace').stdout
sec = out.split("'.rel.constdata'", 1)[1].split('** Section', 1)[0]
pool = []
for l in sec.splitlines():
    mm = re.search(r'(0x[0-9a-f]+)\s+2 R_ARM_ABS32\s+\d+ (\S+)', l)
    if mm:
        off, sym = int(mm.group(1), 16), mm.group(2)
        if off != 8 * len(pool) or sym not in m2a:
            break
        pool.append(m2a[sym])
P = set(pool)
lo, hi = 0x830000, 0x8D0000
orig = None
for a in range(lo, hi - 8 * len(pool), 4):
    if mem.u32(a) in P and mem.u32(a + 4) == 0:
        seq = []
        for i in range(len(pool)):
            x, z = mem.u32(a + 8 * i), mem.u32(a + 8 * i + 4)
            if x not in P or z != 0:
                break
            seq.append(x)
        if len(seq) == len(pool) and len(set(seq)) == len(seq):
            orig = seq; break
if orig is None:
    raise SystemExit('original block not found')
def key(addr):
    n = a2n[addr].split('(')[0]
    return n  # Class::member
names = [key(a) for a in pool]
target = [key(a) for a in orig]
print('ours  ', [n.split('::')[-1] for n in names])
print('target', [n.split('::')[-1] for n in target])
if names == target:
    raise SystemExit('already in order')
path = os.path.join(REPO, src)
raw = open(path, encoding='latin-1', newline='').read()
nl = '\r\n' if '\r\n' in raw else '\n'
u = raw.replace('\r\n', '\n')
# top-level items: split at depth-0 closing braces; an item is a function when its head has ')' before '{' and no '='
items = []
i, depth, start = 0, 0, 0
ns = []
n = len(u)
in_str = None
while i < n:
    c = u[i]
    if in_str:
        if c == '\\':
            i += 2; continue
        if c == in_str:
            in_str = None
    elif u.startswith('//', i):
        i = u.find('\n', i); i = n if i < 0 else i; continue
    elif u.startswith('/*', i):
        i = u.find('*/', i) + 2; continue
    elif c in '"\'':
        in_str = c
    elif c == '{':
        if depth == 0 and re.search(r'(\bnamespace\b[\s\w]*|extern\s+"C"\s*)$', u[start:i]):
            ns.append(depth)
            j = u.find('\n', i); j = n if j < 0 else j + 1
            items.append((start, j)); start = j
            i = j
            continue
        depth += 1
    elif c == '}' and depth == 0 and ns:
        ns.pop()
        j = u.find('\n', i); j = n if j < 0 else j + 1
        items.append((start, j)); start = j
        i = j
        continue
    elif c == '}':
        depth -= 1
        if depth == 0:
            j = u.find('\n', i)
            j = n if j < 0 else j + 1
            items.append((start, j)); start = j
    elif c == ';' and depth == 0:
        j = u.find('\n', i); j = n if j < 0 else j + 1
        items.append((start, j)); start = j
    elif c == '{' :
        pass
    i += 1
items.append((start, n))
def is_func(t):
    body = re.sub(r'//[^\n]*', '', t)
    h = body.split('{', 1)[0]
    return '{' in body and ')' in h and '=' not in h.replace('==', '').replace('operator=', '') and not re.search(r'\bnamespace\b|\bclass\b|\bstruct\b|\bextern\b', h)
# namespaces: depth-0 split above treats "namespace x {" ... "}" as one item; fine (it stays fixed)
funcs = [k for k, (a, b) in enumerate(items) if is_func(u[a:b])]
def refs(t):
    body = t.split('{', 1)[1] if '{' in t else ''
    out = []
    for mm in re.finditer(r'&([\w:]+)::(\w+)', body):
        out.append(mm.group(1).split('::')[-1] + '::' + mm.group(2))
    return out
def short(k):
    return k.split('::')[-2] + '::' + k.split('::')[-1] if k.count('::') >= 1 else k
tset = [short(x) for x in target]
tsetS = set(tset)
fr = {k: [r for r in refs(u[items[k][0]:items[k][1]]) if r in tsetS] for k in funcs}
# check the model on the current order
seen = []
for k in funcs:
    for r in fr[k]:
        if r not in seen:
            seen.append(r)
print('model ', [x.split('::')[-1] for x in seen], 'OK' if seen == [short(x) for x in names] else 'MODEL DIFFERS')
# greedy: take the earliest remaining function whose new references are the next ones of the target
funcs = [k for k in funcs if fr[k]]  # only functions that use the constants move
rem = list(funcs)
order, seen, t = [], set(), 0
while rem:
    pick = None
    for k in rem:
        new = []
        for r in fr[k]:
            if r not in seen and r not in new:
                new.append(r)
        if new == tset[t:t + len(new)]:
            pick = (k, new); break
    if pick is None:
        print('stuck at', tset[t:t + 3], 'remaining refs:', [(u[items[k][0]:items[k][1]].split('(')[0].split()[-1], [x.split('::')[-1] for x in fr[k] if x not in seen]) for k in rem if any(x not in seen for x in fr[k])][:6])
        raise SystemExit(1)
    k, new = pick
    order.append(k); rem.remove(k); seen.update(new); t += len(new)
moved = [k for a, k in zip(funcs, order) if a != k]
print('moves', len(moved))
for a, k in zip(funcs, order):
    if a != k:
        print('  slot of', re.search(r'(\w+::~?\w+)\s*\(', u[items[a][0]:items[a][1]]).group(1), '<-', re.search(r'(\w+::~?\w+)\s*\(', u[items[k][0]:items[k][1]]).group(1))
if apply:
    text = {k: u[items[k][0]:items[k][1]] for k in funcs}
    parts = []
    fi = iter(order)
    for k, (a, b) in enumerate(items):
        parts.append(text[next(fi)] if k in text else u[a:b])
    new = ''.join(parts)
    bak = os.environ.get('DECOMP_BACKUP') or os.path.join(REPO, 'build', 'reorder_backup')
    os.makedirs(bak, exist_ok=True)
    shutil.copy(path, os.path.join(bak, os.path.basename(path)))
    open(path, 'w', encoding='latin-1', newline='').write(new.replace('\n', nl))
    print('written')
