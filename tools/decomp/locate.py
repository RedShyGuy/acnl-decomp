#!/usr/bin/env python3
"""Find the original address of functions that have none yet (status 'unknown' of match.py).

    python tools/decomp/locate.py --unit lib_nn              print what is found
    python tools/decomp/locate.py --unit lib_nn --write      and add the certain ones to config/<version>/symbols.json

Meant for the instances of templates and for the copies of inline functions, which have no place in the sources for an
address comment. Three independent ways:
  bytes    the code is in code.elf exactly once (what the linker fills in is left out)
  callers  functions whose address is known call it at the same place; the original calls the address there
  order    armlink sorted the sections of the templates (t.<mangled name>) by their names, so an instance lies between its
           neighbours in the alphabet; this decides between instances with the same code
A function is certain if its bytes match at one address only, or at the address where its callers or its neighbours say.
"""
import argparse, bisect, collections, difflib, json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import addresses                                # noqa: E402
import match                                    # noqa: E402

TEMPLATES = 0x007D0000      # the sorted sections of the templates start behind this address
CONTEXT = 3         # equal instructions needed around a call of a function that does not match as a whole


def search(matcher, function):
    """the addresses in the text section where the code of the function is"""
    words = matcher.words(function)
    masks = {o & ~3 for o, _, _ in function.relocs} | {(o + 2) & ~3 for o, t, _ in function.relocs
                                                      if t == match.R_THM_CALL}
    runs, start = [], None
    for i in range(len(words) + 1):
        if i < len(words) and i * 4 not in masks:
            start = i if start is None else start
        elif start is not None:
            runs.append((i - start, start))
            start = None
    if not runs:
        return []
    length, start = max(runs)
    if length < 2 or len(words) < 4:
        return []
    mem = matcher.mem
    pattern = function.data[start * 4:(start + length) * 4]
    first, last = (x - mem.base for x in mem.text)
    found, at = [], mem.mem.find(pattern, first, last)
    while at >= 0:
        address = at + mem.base - start * 4
        if address % 4 == 0:
            ours, theirs = matcher.masked(function, address, len(words))
            if ours == theirs:
                found.append(address)
        at = mem.mem.find(pattern, at + 1, last)
    return found


class Order:
    """the place of a template instance between the known ones"""

    def __init__(self, known):
        known = sorted((s, a) for s, a in known.items() if a >= TEMPLATES)
        # the longest chain whose addresses increase (a wrong name in symbols.json must not disturb the others)
        best, tails = [], []
        for i, (_, address) in enumerate(known):
            at = bisect.bisect_left([known[t][1] for t in tails], address)
            best.append(tails[at - 1] if at else None)
            tails[at:at + 1] = [i]
        chain, i = [], tails[-1] if tails else None
        while i is not None:
            chain.append(known[i])
            i = best[i]
        self.chain = chain[::-1]

    def between(self, section, addresses_):
        at = bisect.bisect_left(self.chain, (section, 0))
        low = self.chain[at - 1][1] if at else TEMPLATES
        high = self.chain[at][1] if at < len(self.chain) else 1 << 32
        return [x for x in addresses_ if low < x < high]


def called(matcher, function, address):
    """[(symbol, original target)] of the calls that are at the same place in the original"""
    size = addresses.orig_size(matcher.names.starts, address, matcher.mem.text[1])
    calls = {o // 4: x for o, t, x in function.relocs if t in (match.R_CALL, match.R_JUMP24)}
    if not calls or function.thumb:
        return
    ours = matcher.words(function)
    theirs = [matcher.mem.u32(address + 4 * i) for i in range(size // 4)]

    def plain(word):
        return word & 0xFF000000 if word >> 25 & 7 == 5 else word
    blocks = difflib.SequenceMatcher(None, [plain(w) for w in ours], [plain(w) for w in theirs],
                                     autojunk=False).get_matching_blocks()
    for a, b, n in blocks:
        if n < CONTEXT and n < len(ours):
            continue
        for i in range(n):
            if a + i in calls:
                target = addresses.arm_branch_target(address + 4 * (b + i), theirs[b + i] & 0x0FFFFFFF | 0xE0000000)
                if target is not None:
                    yield function.obj.elf.symbols[calls[a + i]].name, target


def write(version, found):
    path = os.path.join(match.ROOT, 'config', version, 'symbols.json')
    text = open(path, encoding='utf-8', newline='').read()
    head = '"functions":['
    at = text.index(head) + len(head)
    entries = ''.join(json.dumps({'addr': address, 'name': name, 'prio': 0, 'tier': 'A', 'source': 'match:' + how,
                                  'note': f'located with locate.py ({how})', 'alternatives': []},
                                 separators=(',', ':')) + ',' for name, address, how in found)
    with open(path, 'w', encoding='utf-8', newline='') as fp:
        fp.write(text[:at] + entries + text[at:])


def main():
    sys.stdout.reconfigure(errors='backslashreplace')
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--build-dir', default=match.BUILD_DIR)
    ap.add_argument('--version', default='0004000000086300')
    ap.add_argument('--unit', help='only the objects whose path contains the text')
    ap.add_argument('--write', action='store_true', help='add the certain ones to symbols.json')
    a = ap.parse_args()
    matcher = match.Matcher(a.version, match.load_objects(a.build_dir, a.unit))
    names = matcher.names
    known = {}
    unknown, votes, seen = {}, collections.defaultdict(collections.Counter), set()
    for obj in matcher.objects:
        for f in obj.functions:
            if (f.symbol, f.data) in seen:
                continue
            seen.add((f.symbol, f.data))
            address, name, _ = names.function(f.symbol, obj.name)
            if address is None:
                if not name.startswith(('__sti__', '<')):
                    unknown.setdefault(name, []).append(f)
            elif matcher.mem.in_text(address):
                section = obj.elf.sections[f.section].name
                if section.startswith('t.') and matcher.compare(f, address)[0] in ('match', 'unverified'):
                    known[section] = address
                for symbol, target in called(matcher, f, address):
                    votes[names.function(symbol, obj.name)[1]][target] += 1
    starts, taken = set(names.starts), {f['addr'] & ~1 for f in names.db['functions']}
    certain = []
    order = Order(known)
    def section_of(item):
        return item[1][0].obj.elf.sections[item[1][0].section].name
    for name, functions in sorted(unknown.items(), key=section_of):
        section = section_of((name, functions))
        hits = sorted({x for f in functions for x in search(matcher, f)})
        targets = votes.get(name, {})
        both = [x for x in hits if x in targets]
        how = address = None
        if len(both) == 1:
            address, how = both[0], 'bytes and callers'
        elif section.startswith('t.') and len(order.between(section, hits)) == 1:
            address, how = order.between(section, hits)[0], 'bytes and order'
        elif len(hits) == 1 and hits[0] in starts and not targets and len(functions[0].data) >= 24:
            address, how = hits[0], 'bytes'
        elif len(order.between(section, targets)) == 1 and section.startswith('t.'):
            address, how = order.between(section, targets)[0], 'callers and order'
        elif len(targets) == 1 and max(targets.values()) >= 2 and not section.startswith('t.'):
            address, how = next(iter(targets)), 'callers'
        if address is not None and address in taken:
            how = None
        if how:
            if 'order' in how:                  # (the next one lies behind it)
                bisect.insort(order.chain, (section, address))
            certain.append((name.replace(' [deleting]', ''), address, how))
        print(f'{"" if how else "?"}{how or ""}', ' '.join(f'0x{x:08X}' for x in hits[:6]) or '-', '| called:',
              ' '.join(f'0x{x:08X}*{n}{"" if x in starts else " (no start)"}{" (named)" if x in taken else ""}'
                       for x, n in collections.Counter(targets).most_common(3)) or '-', '|', len(functions[0].data), name)
    print(len(unknown), 'unknown,', len(certain), 'certain')
    if a.write:
        write(a.version, certain)


if __name__ == '__main__':
    main()
