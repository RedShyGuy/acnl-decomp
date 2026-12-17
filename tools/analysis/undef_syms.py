"""Symbols our objects call (nm "U") that no object defines. Usage: python tools/analysis/undef_syms.py [substring]

Run from the project root after a build; most hits are declared functions not decompiled yet or module functions."""
import subprocess, glob, collections, sys
NM = 'C:/devkitPro/devkitARM/bin/arm-none-eabi-nm.exe'
objs = glob.glob('build/gcc/CMakeFiles/**/*.obj', recursive=True)
defined = set()
undef = collections.defaultdict(set)
for i in range(0, len(objs), 200):
    chunk = objs[i:i + 200]
    out = subprocess.run([NM, '-C', '-A'] + chunk, capture_output=True, text=True, errors='replace').stdout
    for line in out.splitlines():
        # path:addr T name  or  path:         U name
        try:
            path, rest = line.rsplit('.obj:', 1)
        except ValueError:
            continue
        parts = rest.split(None, 2) if not rest.startswith(' ') else ['', ] + rest.split(None, 1)
        rest = rest.strip()
        if rest.startswith('U '):
            undef[rest[2:]].add(path.split('CMakeFiles')[-1])
        else:
            p = rest.split(None, 2)
            if len(p) == 3 and p[1] in 'TtWwVvDdBbRr':
                defined.add(p[2])
missing = {k: v for k, v in undef.items() if k not in defined}
print('undefined, never defined:', len(missing))
pat = sys.argv[1] if len(sys.argv) > 1 else None
for k in sorted(missing):
    if pat is None or pat in k:
        print(k, '<-', len(missing[k]), sorted(missing[k])[:2])
