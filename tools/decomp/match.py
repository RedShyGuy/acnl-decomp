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
BX_LR = 0xE12FFF1E
R_ABS32, R_THM_CALL, R_CALL, R_JUMP24, R_REL32 = 2, 10, 28, 29, 3
SHN_ABS = 0xFFF1
# symbols armlink defines: __dso_handle is the start of the image (the static initializers pass it to __aeabi_atexit)
LINKER_SYMBOLS = {'__dso_handle': 0x00100000}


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
        cached = self.cache.get(symbol)
        if cached is None or symbol.startswith('__sti__'):
            cached = self._function(symbol, obj_name)
            self.cache[symbol] = cached
        return cached

    def _function(self, symbol, obj_name):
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
        if address is None:
            address = self.by_name.get(addresses.norm(name))
        return address, name, key

    def variable(self, symbol):
        return self.variables.get(addresses.norm(self.demangle(symbol)))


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
                if symbol.type == elf32.STT_SECTION and target is None and obj.elf.sections[symbol.shndx].name.startswith('.const'):
                    ok = self.data_matches(obj, symbol.shndx, symbol.value + addend, word, depth + 1)
                elif target is None:
                    ok = None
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
                    address = self.names.variable(s.name)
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

    def variable_at(self, obj, index, value):
        """the original address of the variable of ours that starts at value in section index (None if none)"""
        for s in obj.elf.symbols:
            if s.shndx == index and s.type == elf32.STT_OBJECT and s.value == value and s.size:
                address = self.names.variable(s.name)
                if address is not None:
                    return address
        return None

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
            address = self.names.variable(symbol.name)
            if address is None and symbol.type != elf32.STT_OBJECT:
                address = self.names.function(symbol.name, obj.name)[0]
            if address is not None:
                return address
        if 0 < symbol.shndx < len(obj.elf.sections):
            base = self.section_base(obj, symbol.shndx)
            if base is not None:
                return base + symbol.value
        return None

    def check_reloc(self, function, offset, rtype, index, address):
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
                callee = self.bodies.get(symbol.name)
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
                return (body in ([word, BX_LR], [BX_LR]) and (word in NOPS or len(body) == 2) if body else None), name
            if target is None:
                return None, name
            return target in (actual, addresses.veneer_target(self.mem, actual)), name
        if rtype == R_THM_CALL:
            target = self.symbol_address(obj, symbol)
            hi, lo = struct.unpack_from('<HH', self.mem.mem, place - self.mem.base)
            delta = (hi & 0x7FF) << 12 | (lo & 0x7FF) << 1
            delta -= (delta & 0x400000) << 1
            actual = place + 4 + delta
            if not lo & 0x1000:
                actual &= ~3                    # blx
            return (None if target is None else target in (actual, addresses.veneer_target(self.mem, actual))), name
        if rtype in (R_ABS32, R_REL32):
            addend = struct.unpack_from('<i', function.data, offset)[0]
            actual = self.mem.u32(place)
            if rtype == R_REL32:
                actual = (actual + place) & 0xFFFFFFFF
            target = self.symbol_address(obj, symbol)
            if symbol.type == elf32.STT_SECTION:
                # the literal of a variable: the original has a gap in the section where ours has none (a
                # variable used only by functions armlink removed), so the base of the section does not tell
                variable = self.variable_at(obj, symbol.shndx, symbol.value + addend)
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
            if target is None and symbol.name and name.startswith('vtable for ') and place in self.imports():
                # the vtable of a class of a module: the original's word is a place that the module loader patches
                module, offset = self.imports()[place]
                point = offset - (addend - self.vptr_offset(symbol.name))
                return self.module_vtables.get((module, point)) == addresses.norm(name[len('vtable for '):]), name
            if target is None and symbol.name:
                candidates = self.names.class_data(name, self.mem, self.vptr_offset(symbol.name))
                if candidates:
                    return any((c + addend) & 0xFFFFFFFF == actual for c in candidates), name
            if target is not None:
                if symbol.type == elf32.STT_FUNC or self.mem.in_text(target):
                    actual &= ~1                # (bit 0: Thumb code)
                    addend &= ~1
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
                        if not any(start <= o < end for o, _, _ in obj.elf.relocations(section)):
                            return self.original(actual, end - start) == section.data[start:end], name
            return None, name
        return None, name

    def original(self, address, size):
        return bytes(self.mem.mem[address - self.mem.base:address - self.mem.base + size])

    def masked(self, function, address, count):
        """our words and the original's without what the linker fills in"""
        masks = {o: elf32.reloc_mask(t) for o, t, _ in function.relocs}
        ours, theirs = [], []
        for i, w in enumerate(self.words(function)[:count]):
            keep = ~masks.get(i * 4, 0) & 0xFFFFFFFF
            if i * 4 + 2 in masks:              # a Thumb call in the middle of the word
                keep &= 0xF800FFFF
            if i and i * 4 - 2 in masks:
                keep &= 0xFFFFF800
            ours.append(w & keep)
            o = self.mem.u32(address + i * 4)
            if o >> 25 == 0x7D and w >> 24 == 0xEB and i * 4 in masks:
                o = 0xEB000000              # armlink turned the bl to Thumb code into a blx
            theirs.append(o & keep)
        return ours, theirs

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
        if size >= original or ours != theirs:
            end = original // 4
            whole = [self.mem.u32(address + 4 * i) for i in range(end)]
            whole[:min(end, len(theirs))] = theirs[:end]
        if ours == theirs:
            if size < original:
                return 'prefix', size / original, []
            bad, open_ = [], []
            for o, t, x in function.relocs:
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
    for path in sorted(glob.glob(os.path.join(build_dir, '**', '*.o'), recursive=True)):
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
