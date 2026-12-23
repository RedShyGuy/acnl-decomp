#!/usr/bin/env python3
"""Add function starts to (or remove them from) config/<version>/symbols.json.

    python tools/analysis/add_start.py 0x0034C070 [0x... ...] [--remove]

Only the list "function_starts" changes; the rest of the file stays byte for byte as it is. Thumb functions have an odd
address.
"""
import argparse, bisect, json, os, re

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('address', nargs='+', type=lambda x: int(x, 16))
    ap.add_argument('--remove', action='store_true')
    ap.add_argument('--version', default='0004000000086300')
    a = ap.parse_args()
    path = os.path.join(ROOT, 'config', a.version, 'symbols.json')
    text = open(path, encoding='utf-8', newline='').read()
    m = re.search(r'"function_starts":\s*(\[[^\]]*\])', text)
    starts = json.loads(m.group(1))
    separator = re.search(r'\d(,\s*)\d', m.group(1)).group(1)
    for address in a.address:
        if a.remove:
            starts.remove(address)
        elif address & ~1 in {s & ~1 for s in starts}:
            print(f'0x{address:08X} is a start already')
        else:
            bisect.insort(starts, address)
    body = m.group(1)
    head = re.match(r'\[\s*', body).group(0)
    tail = re.search(r'\s*\]$', body).group(0)
    new = head + separator.join(str(s) for s in starts) + tail
    with open(path, 'w', encoding='utf-8', newline='') as fp:
        fp.write(text[:m.start(1)] + new + text[m.end(1):])
    print(len(starts), 'function starts')


if __name__ == '__main__':
    main()
