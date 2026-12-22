#!/usr/bin/env python3
"""Try equivalent ways to write the functions that do not match yet.

    python tools/decomp/permute.py lib/nn/src/nn/snd/CTR/snd_Voice.cpp ...     prints what helps
    python tools/decomp/permute.py --apply FILE...                             also writes the matches into the sources
    python tools/decomp/permute.py --rounds 60 --only 0x466FAC FILE            more tries, only some functions

Only rewrites that keep the code readable are tried: the order of operands, of independent statements and of
declarations, a result in a variable or not, if/else the other way round, member initializer lists, ... A rewrite is
taken over only if the function then is the same as the original byte for byte, which also proves that it is correct.
Every compilation tries one rewrite of every function of the file.
"""
import argparse, collections, concurrent.futures, glob, itertools, os, re, subprocess, sys, threading

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import addresses                                # noqa: E402
import match                                    # noqa: E402

ROOT, BUILD_DIR = match.ROOT, match.BUILD_DIR
OK = ('match', 'unverified')
PRECEDENCE = {'*': 9, '/': 9, '%': 9, '+': 8, '-': 8, '<<': 7, '>>': 7, '<': 6, '>': 6, '<=': 6, '>=': 6, '==': 5, '!=': 5,
              '&': 4, '^': 3, '|': 2, '&&': 1, '||': 0}
MIRROR = {'<': '>', '>': '<', '<=': '>=', '>=': '<='}
NEGATED = {'==': '!=', '!=': '==', '<': '>=', '>': '<=', '<=': '>', '>=': '<'}
OPERATOR = re.compile(r' (\*|/|%|\+|-|<<|>>|<=|>=|<|>|==|!=|&&|&|\^|\|\||\|) ')
LEAVE = r'return\b|continue;|break;'
RESULT_OTHER = {'Failure': 'Success', 'Success': 'Failure'}


def operand(text, pos, step, level):
    """the end of the operand that starts at pos and goes in the direction step (tighter operators belong to it)"""
    depth, i = 0, pos
    opening, closing = ('([{', ')]}') if step > 0 else (')]}', '([{')
    while 0 <= i < len(text):
        c = text[i]
        if c in opening:
            depth += 1
        elif c in closing:
            if depth == 0:
                break
            depth -= 1
        elif depth == 0:
            if c in ',;?!' and not (c == '!' and step > 0):
                break
            if c == ' ':
                m = re.match(r' (\S+) ', text[i:]) if step > 0 else re.search(r' (\S+) $', text[:i + 1])
                if m and m.group(1) in PRECEDENCE:
                    if PRECEDENCE[m.group(1)] <= level:
                        break
                    i += step * (len(m.group(1)) + 1)
                    continue
                if m and re.fullmatch(r'[-+*/|&^%]?=|<<=|>>=|\?|:', m.group(1)):
                    break
                if step < 0 and re.search(r'(^|\W)(return|case|else|delete|new)$', text[:i]):
                    break
        i += step
    return i


def negate(condition):
    condition = condition.strip()
    simple = r'[\w:.>\-]+(?:\([^()]*\))?'
    m = re.fullmatch(rf'!({simple})', condition)
    if m:
        return m.group(1)
    if not re.search(r'&&|\|\|', condition):
        ops = [m for m in OPERATOR.finditer(condition) if m.group(1) in NEGATED]
        if len(ops) == 1 and condition[:ops[0].start()].count('(') == condition[:ops[0].start()].count(')'):
            o = ops[0]
            return condition[:o.start()] + f' {NEGATED[o.group(1)]} ' + condition[o.end():]
    if re.fullmatch(simple, condition):
        return '!' + condition
    return f'!({condition})'


def indent_of(line):
    return re.match(r' *', line).group()


def block_end(lines, i):
    """the line of the brace that closes the block opened at the end of line i"""
    for j in range(i + 1, len(lines)):
        if lines[j].startswith(indent_of(lines[i]) + '}'):
            return j
    return None


def text_of(lines):
    return '\n'.join(lines)


def deeper(lines):
    return ['    ' + x if x else x for x in lines]


def balanced(text):
    return text.count('(') == text.count(')')


class Types:
    """return types of functions and types of members by their bare name, from the headers (as long as they are few)"""

    def __init__(self):
        returns, members = collections.defaultdict(set), collections.defaultdict(set)
        for path in glob.glob(os.path.join(ROOT, '**', 'include', '**', '*.h'), recursive=True):
            for line in open(path, encoding='utf-8', errors='replace'):
                m = re.match(r'\s*(?:static |virtual |inline |extern |DECOMP_\w+ )*((?:const )?[\w:]+(?:<[\w:<>, ]+>)?[ *&]+)(\w+)(\(|;)', line)
                if m and not re.match(r'(return|typedef|using|struct|class|enum|else|namespace|friend|delete|goto|void)\b', m.group(1)):
                    (returns if m.group(3) == '(' else members)[m.group(2)].add(m.group(1).strip())
        self.returns = {k: sorted(v) for k, v in returns.items() if len(v) <= 3}
        self.members = {k: v.pop() for k, v in members.items() if len(v) == 1}


TYPES = None


def variable_name(name):
    name = re.sub(r'^(m_|m(?=[A-Z])|Get|Calc|calc|get)', '', name) or name
    return name[0].lower() + name[1:]


def declare(t, name):
    return f'{t}{name}' if t.endswith(('*', '&')) else f'{t} {name}'


def rewrites_of_variables(lines, i, body):
    """a call or a member that is read into a variable first"""
    code = lines[i].split('//')[0].rstrip()
    indent = indent_of(lines[i])
    if re.match(r' *(case|default|else|for|while|do|\})', code) or re.fullmatch(r' *[\w:<>*& ]+[ *&]\w+ = [^;]*;', code):
        return
    for m in re.finditer(r'(?:(?:\w+(?:::|\.|->))*)(\w+)\(', code):
        types = TYPES.returns.get(m.group(1), [])
        end = operand(code, m.end(), 1, -1)
        while end < len(code) and code[end] == ',':
            end = operand(code, end + 1, 1, -1)
        if not types or end >= len(code) or code[end] != ')' or code[:m.start()].strip() == '' or '&&' in code[:m.start()] \
                or '||' in code[:m.start()]:
            continue
        name = variable_name(m.group(1))
        if re.search(rf'\b{name}\b', body) or name == m.group(1):
            name = 'value'
        if not re.search(rf'\b{name}\b', body):
            for t in types:
                yield 'call', text_of(lines[:i] + [f'{indent}{declare(t, name)} = {code[m.start():end + 1]};',
                                                   code[:m.start()] + name + code[end + 1:]] + lines[i + 1:])
    for name in sorted(set(re.findall(r'(?<![\w.>])m_?[A-Z]\w*\b(?!\()', code))):
        t = TYPES.members.get(name)
        rest = text_of(lines[i:])
        if t is None or len(re.findall(rf'(?<![\w.>]){name}\b', rest)) < 2 or re.search(rf'(?<![\w.>]){name}\b', text_of(lines[:i])) \
                or re.search(rf'(?<![\w.>]){name}(\[[^\]]*\])* ([-+|&^*]?=|<<=|>>=) |{name}(\+\+|--)|(\+\+|--|&){name}', rest):
            continue
        local = variable_name(name)
        if len(indent) == 4 and not re.search(rf'\b{local}\b', body):
            yield 'member', text_of(lines[:i] + [f'{indent}{declare(t, local)} = {name};']
                                    + re.sub(rf'(?<![\w.>]){name}\b', local, rest).split('\n'))


def rewrites_of_line(lines, i, start, signature, body):
    line = lines[i]
    code = line.split('//')[0].rstrip()
    indent = indent_of(line)

    def put(*new):
        return text_of(lines[:i] + list(new) + lines[i + 1:])

    # operands
    for m in OPERATOR.finditer(code):
        op = m.group(1)
        if op in ('-', '/', '%', '<<', '>>') or op in '*&' and not re.search(r'[\w>)\]]$', code[:m.start()]):
            continue
        level = PRECEDENCE[op]
        a, b = operand(code, m.start() - 1, -1, level) + 1, operand(code, m.end(), 1, level)
        left, right = code[a:m.start()], code[m.end():b]
        if left.strip() and right.strip():
            yield 'operands', put(code[:a] + indent_of(left) + right + f' {MIRROR.get(op, op)} ' + left.strip() + code[b:])
    # tests of results
    for m in re.finditer(r'(!?)((?:[\w:]|->|\.)+(?:\((?:[^()]|\([^()]*\))*\))?)\.Is(Failure|Success)\(\)', code):
        no, value, kind = m.groups()
        other, flip = RESULT_OTHER[kind], '' if no else '!'
        for new in (f'{no}Is{kind}({value})', f'{flip}{value}.Is{other}()', f'{flip}Is{other}({value})'):
            yield 'result test', put(code[:m.start()] + new + code[m.end():])
    for m in re.finditer(r'(!?)(?<![\w.>:])Is(Failure|Success)\((\w+)\)', code):
        no, kind, value = m.groups()
        other, flip = RESULT_OTHER[kind], '' if no else '!'
        for new in (f'{no}{value}.Is{kind}()', f'{flip}{value}.Is{other}()', f'{flip}Is{other}({value})'):
            yield 'result test', put(code[:m.start()] + new + code[m.end():])
    # x = x | y, x |= y
    m = re.fullmatch(r' *([\w.\->\[\]]+) ([-+|&^*])= (.*);', code)
    if m:
        value = m.group(3) if re.fullmatch(r'[~\w:.\->()\[\]]+', m.group(3)) else f'({m.group(3)})'
        yield 'compound', put(f'{indent}{m.group(1)} = {m.group(1)} {m.group(2)} {value};')
    m = re.fullmatch(r' *([\w.\->\[\]]+) = \1 ([-+|&^*]) (.*);', code)
    if m:
        yield 'compound', put(f'{indent}{m.group(1)} {m.group(2)}= {m.group(3)};')
    # loops
    m = re.match(r'( *for \()(u32|s32|int|size_t)( \w+ = .*)$', code)
    if m:
        for t in ('u32', 's32'):
            if t != m.group(2):
                yield 'loop type', put(m.group(1) + t + m.group(3))
    m = re.match(r'( *for \([^;]*; \w+) (<|!=) ([^;]*;.*)$', code)
    if m:
        yield 'loop test', put(f'{m.group(1)} {"!=" if m.group(2) == "<" else "<"} {m.group(3)}')

    # neighbouring statements
    def statement(j):
        return (j < len(lines) - 1 and lines[j].startswith(indent) and lines[j][len(indent):len(indent) + 1].strip()
                and lines[j].rstrip().endswith(';') and not re.match(r' *(return|break|continue|goto)\b', lines[j]))
    if statement(i) and statement(i + 1):
        yield 'order', text_of(lines[:i] + [lines[i + 1], line] + lines[i + 2:])
        if statement(i + 2):
            yield 'order', text_of(lines[:i] + [lines[i + 1], lines[i + 2], line] + lines[i + 3:])
            yield 'order', text_of(lines[:i] + [lines[i + 2], line, lines[i + 1]] + lines[i + 3:])

    # return values
    m = re.fullmatch(r' *return (.+);', code)
    if m:
        value = m.group(1)
        t = re.match(r'(?:inline |static |DECOMP_\w+ )*((?:const )?[\w:]+(?:<[^()]*>)?[ *&]+)', signature)
        t = t.group(1).strip() if t else None
        if t and t != 'void' and not re.fullmatch(r'\w+', value):
            name = 'value' if re.search(r'\bresult\b', body) else 'result'
            yield 'return variable', put(f'{indent}{t} {name} = {value};', f'{indent}return {name};')
        c = re.fullmatch(r'(.+) \? (.+) : (.+)', value)
        if c and '?' not in c.group(2) + c.group(3):
            condition, a, b = c.groups()
            yield 'if', put(f'{indent}if ({condition}) {{', f'{indent}    return {a};', f'{indent}}}', f'{indent}return {b};')
            yield 'if', put(f'{indent}if ({negate(condition)}) {{', f'{indent}    return {b};', f'{indent}}}',
                            f'{indent}return {a};')
            yield 'conditional', put(f'{indent}return {negate(condition)} ? {b} : {a};')
        before = re.fullmatch(r' *(?:const )?[\w:<>*& ]+?[ *&](\w+) = (.+);', lines[i - 1])
        if before and before.group(1) == value:
            yield 'return value', text_of(lines[:i - 1] + [f'{indent}return {before.group(2)};'] + lines[i + 1:])
        if t == 'bool' and re.fullmatch(r'(.+?) (==|!=|<|>|<=|>=|&&|\|\|) (.+)', value):
            yield 'if', put(f'{indent}if ({value}) {{', f'{indent}    return true;', f'{indent}}}', f'{indent}return false;')
            yield 'if', put(f'{indent}if ({negate(value)}) {{', f'{indent}    return false;', f'{indent}}}',
                            f'{indent}return true;')

    # x = c ? a : b
    m = re.fullmatch(r' *([\w.\->\[\]]+) = (.+) \? (.+) : (.+);', code)
    if m and '?' not in m.group(3) + m.group(4):
        yield 'if', put(f'{indent}if ({m.group(2)}) {{', f'{indent}    {m.group(1)} = {m.group(3)};', f'{indent}}} else {{',
                        f'{indent}    {m.group(1)} = {m.group(4)};', f'{indent}}}')

    # variables
    m = re.fullmatch(r'( *)((?:const )?[\w:<>*& ]+?[ *&])(\w+) = (.+);', code)
    if m and not re.match(r' *(return|case)\b', code):
        _, t, name, value = m.groups()
        uses = [j for j in range(i + 1, len(lines)) for _ in re.finditer(rf'\b{name}\b', lines[j])]
        if len(uses) == 1:
            inlined = value if re.fullmatch(r'[\w:.\->]+(\(.*\))?(\[\w+\])?', value) else f'({value})'
            new = list(lines)
            new[uses[0]] = re.sub(rf'\b{name}\b', lambda _: inlined, new[uses[0]])
            yield 'variable', text_of(new[:i] + new[i + 1:])
        elif uses and re.fullmatch(r'(?:m_?[A-Z]\w*|\w+(?:->|\.)\w+)', value) \
                and not re.search(rf'\b{name} ?([-+|&^*]?=|\+\+|--)[^=]|(\+\+|--|&){name}\b', text_of(lines[i + 1:])):
            yield 'variable', text_of(lines[:i] + re.sub(rf'\b{name}\b', value, text_of(lines[i + 1:])).split('\n'))
        if t.strip() in ('u8', 'u16', 's16', 's32', 'u32', 'int', 'size_t'):
            for other in ('u32', 's32'):
                if other != t.strip():
                    yield 'variable type', put(f'{indent}{other} {name} = {value};')
        if not t.startswith('const') and '&' not in t:
            yield 'declaration', text_of(lines[:start + 1] + [f'    {t}{name};'] + lines[start + 1:i]
                                         + [f'{indent}{name} = {value};'] + lines[i + 1:])


def rewrites_of_if(lines, i, signature):
    m = re.fullmatch(r' *if \((.+)\) \{', lines[i].split('//')[0].rstrip())
    end = block_end(lines, i) if m else None
    if end is None:
        return
    condition, indent, inner = m.group(1), indent_of(lines[i]), lines[i + 1:end]
    if lines[end].strip() == '}':
        last = inner[-1].strip() if inner else ''
        rest_end = next((j for j in range(end + 1, len(lines)) if lines[j] and len(indent_of(lines[j])) < len(indent)), len(lines))
        rest = lines[end + 1:rest_end]
        if re.match(LEAVE, last) and rest:
            yield 'else', text_of(lines[:i + 1] + inner + [indent + '} else {'] + deeper(rest) + [indent + '}'] + lines[rest_end:])
            if last.startswith('return') and re.match(r' *return\b', rest[-1]):
                yield 'if', text_of(lines[:i] + [f'{indent}if ({negate(condition)}) {{'] + deeper(rest) + [indent + '}']
                                    + [x[4:] for x in inner] + lines[rest_end:])
        if not rest and len(indent) == 4 and re.match(r'(\w+ )*void ', signature):
            yield 'if', text_of(lines[:i] + [f'{indent}if ({negate(condition)}) {{', f'{indent}    return;', indent + '}']
                                + [x[4:] for x in inner] + lines[end + 1:])
        parts = condition.split(' && ')
        if len(parts) == 2 and '||' not in condition and all(map(balanced, parts)):
            yield 'nested if', text_of(lines[:i] + [f'{indent}if ({parts[0]}) {{', f'{indent}    if ({parts[1]}) {{'] + deeper(inner)
                                       + [indent + '    }', indent + '}'] + lines[end + 1:])
        parts = condition.split(' || ')
        if len(parts) > 1 and '&&' not in condition and all(map(balanced, parts)) and re.match(LEAVE, last):
            yield 'ifs', text_of(lines[:i] + sum([[f'{indent}if ({p}) {{'] + inner + [indent + '}'] for p in parts], [])
                                 + lines[end + 1:])
    elif lines[end].strip() == '} else {':
        end2 = block_end(lines, end)
        if end2 is None:
            return
        other = lines[end + 1:end2]
        yield 'if', text_of(lines[:i] + [f'{indent}if ({negate(condition)}) {{'] + other + [indent + '} else {'] + inner + lines[end2:])
        if len(inner) == len(other) == 1:
            x, y = (re.fullmatch(r' *([\w.\->\[\]]+) = (.*);', z[0]) for z in (inner, other))
            if x and y and x.group(1) == y.group(1):
                yield 'conditional', text_of(lines[:i] + [f'{indent}{x.group(1)} = {condition} ? {x.group(2)} : {y.group(2)};']
                                             + lines[end2 + 1:])


def rewrites_of_initializers(lines, start, signature):
    item = r'[\w:<>]+\((?:[^()]|\([^()]*\))*\)'
    m = re.search(rf'\)\s*:\s*({item}(?:,\s*{item})*)$', signature)
    if m:
        items = [x.group() for x in re.finditer(item, m.group(1))]
        for k in range(len(items) - 1, -1, -1):
            for count in {1, len(items) - k}:
                moved = items[k:k + count]
                if all(re.match(r'm_?[A-Z]', x) for x in moved):
                    rest = items[:k] + items[k + count:]
                    head = signature[:m.start() + 1] + (' : ' + ', '.join(rest) if rest else '')
                    new = ['    ' + re.sub(r'^(\w+)\((.*)\)$', lambda x: f'{x.group(1)} = {x.group(2) or 0};', x) for x in moved]
                    yield 'initializers', text_of([head] + lines[start:start + 1] + new + lines[start + 1:])
    name = re.search(r'(\w+)::(\w+)\(', signature)
    if name and name.group(1) == name.group(2):
        new = []
        for line in lines[start + 1:-1]:
            a = re.fullmatch(r'    (m_?[A-Z]\w*) = (.+);', line.split('//')[0].rstrip())
            if not a:
                break
            new.append(f'{a.group(1)}({a.group(2)})')
        for count in {1, len(new)} - {0} if new else ():
            head = signature + (', ' if m else ' : ') + ', '.join(new[:count])
            yield 'initializers', text_of([head] + lines[start:start + 1] + lines[start + 1 + count:])


def rewrites(body):
    """all rewrites of a function (the text from its signature to the closing brace), as (name, text)"""
    lines = body.split('\n')
    start = lines.index('{')
    signature = text_of(lines[:start])
    for i in range(start + 1, len(lines) - 1):
        yield from rewrites_of_line(lines, i, start, signature, body)
        yield from rewrites_of_if(lines, i, signature)
        yield from rewrites_of_variables(lines, i, body)
    yield from rewrites_of_initializers(lines, start, signature)


def mixed(body):
    """the rewrites of a function, the kinds in turn"""
    kinds = collections.OrderedDict()
    for kind, text in rewrites(body):
        kinds.setdefault(kind, []).append((kind, text))
    return [x for row in itertools.zip_longest(*kinds.values()) for x in row if x]


class Source:
    """a source file split into the functions with an address and the text between them"""

    def __init__(self, path):
        raw = open(path, newline='', encoding='utf-8').read()
        self.newline = '\r\n' if '\r\n' in raw else '\n'
        text = raw.replace('\r\n', '\n')
        self.parts, self.functions, end = [], {}, 0
        for m in re.finditer(r'^// 0x([0-9A-Fa-f]{8})[^\n]*\n((?:[^\n]*[^;\n]\n){1,4}?)\{\n', text, re.M):
            close = text.find('\n}\n', m.end() - 1)
            address = int(m.group(1), 16)
            if m.start() < end or close < 0 or '\n// 0x' in '\n' + m.group(2) or 'asm' in m.group(2) or address in self.functions:
                continue
            begin = m.start(2)
            self.parts += [text[end:begin], address]
            self.functions[address] = text[begin:close + 2]
            end = close + 2
        self.parts.append(text[end:])

    def pieces(self, chosen):
        for p in self.parts:
            yield (p, chosen.get(p, self.functions[p])) if isinstance(p, int) else (None, p)

    def text(self, chosen):
        return ''.join(t for _, t in self.pieces(chosen))

    def owner(self, chosen, line):
        """the function that contains the line"""
        at = 1
        for address, piece in self.pieces(chosen):
            at += piece.count('\n')
            if line <= at:
                return address
        return None


def commands():
    cache = open(os.path.join(BUILD_DIR, 'CMakeCache.txt')).read()
    ninja = re.search(r'CMAKE_MAKE_PROGRAM:\w+=(.*)', cache).group(1)
    text = subprocess.run([ninja, '-C', BUILD_DIR, '-t', 'commands'], capture_output=True, text=True).stdout
    result = {}
    for line in text.splitlines():
        m = re.search(r' -c (\S+)\s*$', line)
        if m:
            result[os.path.normcase(os.path.abspath(m.group(1)))] = line
    return result


class Search:
    lock = threading.Lock()                     # for the names, which all files share

    def __init__(self, path, command, matcher):
        self.path, self.source = path, Source(path)
        work = os.path.join(BUILD_DIR, 'permute')
        os.makedirs(work, exist_ok=True)
        self.stem = os.path.join(work, re.sub(r'\W', '_', os.path.relpath(path, ROOT))).replace('\\', '/')
        command = re.sub(r' --depend=\S+ --depend_single_line --no_depend_system_headers', '', command)
        folder = os.path.dirname(os.path.abspath(path))
        self.command = re.sub(r' -o \S+ -c \S+\s*$', lambda _: f' -I"{folder}" -o "{self.stem}.o" -c "{self.stem}.cpp"', command)
        self.matcher, self.symbols, self.message = matcher, {}, ''

    def compile(self, chosen):
        """{address: (status, score)}; None for the functions whose rewrite does not compile"""
        bad = {}
        for _ in range(8):
            open(self.stem + '.cpp', 'w', encoding='utf-8', newline='\n').write(self.source.text(chosen))
            r = subprocess.run(self.command, cwd=BUILD_DIR, capture_output=True, text=True, errors='replace',
                               env=dict(os.environ, MSYS2_ARG_CONV_EXCL='--apcs'))
            if r.returncode == 0:
                break
            self.message = r.stderr
            errors = [int(n) for n in re.findall(r'line (\d+): Error', r.stderr)]
            hit = {self.source.owner(chosen, n) for n in errors} & set(chosen) or set(chosen)
            if not hit:
                return None
            bad.update(dict.fromkeys(hit))
            chosen = {k: v for k, v in chosen.items() if k not in hit}
        else:
            return bad
        obj = match.Object(self.stem + '.o', os.path.relpath(self.path, ROOT))
        with self.lock:
            return self.evaluate(obj, bad)

    def evaluate(self, obj, bad):
        names = self.matcher.names
        self.matcher.bodies = {f.symbol: f for f in obj.functions}
        new = [s.name for s in obj.elf.symbols if s.name and s.name not in names.demangled]
        if new:
            names.demangled.update(addresses.demangle(new))
        result = {}
        for f in obj.functions:
            if f.symbol not in self.symbols:
                self.symbols[f.symbol] = names.function(f.symbol, obj.name)[0]
            a = self.symbols[f.symbol]
            if a in self.source.functions:
                status, ratio, _ = self.matcher.compare(f, a)
                score = 3.0 if status in OK else 2.0 if status == 'reloc' else ratio * (1 if status == 'differs' else .97)
                if a not in result or score > result[a][1]:
                    result[a] = (status, score)
        result.update(bad)
        return result

    def run(self, rounds, only, apply):
        name = os.path.relpath(self.path, ROOT)
        base = self.compile({})
        if base is None:
            return f'{name}: does not compile\n{self.message[-600:]}'
        functions = self.source.functions
        todo, best, tried, solved, count = {}, {}, {}, {}, 0
        for a, value in base.items():
            if value and value[0] in ('differs', 'size', 'prefix', 'reloc') and (not only or a in only):
                todo[a], tried[a] = mixed(functions[a]), {functions[a]}
                best[a] = (value[1], None, '')
        while todo and count < rounds:
            chosen, kinds = {}, {}
            for a in list(todo):
                while todo[a]:
                    kind, new = todo[a].pop(0)
                    if new not in tried[a]:
                        tried[a].add(new)
                        chosen[a], kinds[a] = new, kind
                        break
                else:
                    del todo[a]
            if not chosen:
                break
            count += 1
            result = self.compile(chosen) or {}
            for a, new in chosen.items():
                value = result.get(a)
                if not value or value[1] <= best[a][0] + 1e-6:
                    continue
                best[a] = (value[1], new, (best[a][2] + ' + ' + kinds[a]).strip(' +'))
                if value[0] in OK:
                    solved[a] = new
                    todo.pop(a, None)
                elif a in todo:
                    todo[a] = mixed(new) + todo[a]     # go on from the better text first
                else:
                    todo[a] = mixed(new)
        kept = self.keep(base, solved) if solved else {}
        if apply and kept:
            text = self.source.text(kept).replace('\n', self.source.newline)
            open(self.path, 'w', encoding='utf-8', newline='').write(text)
        report = [f'{name}: {len(best)} functions, {count} compilations, {len(kept)} solved']
        report += [f'  0x{a:X} match: {best[a][2]}' for a in kept]
        for a, (score, new, how) in best.items():
            if new and a not in kept:
                report.append(f'  0x{a:X} {base[a][1]:.2f} -> {score:.2f}: {how}')
                open(f'{self.stem}_{a:X}.txt', 'w', encoding='utf-8').write(new)
        for suffix in ('.cpp', '.o'):
            if os.path.exists(self.stem + suffix):
                os.remove(self.stem + suffix)
        return '\n'.join(report)

    def keep(self, base, solved):
        """the solved functions that also match together (inlining connects the functions of a file)"""
        chosen = dict(solved)
        while chosen:
            final = self.compile(chosen) or {}
            lost = {a for a in chosen if not final.get(a) or final[a][0] not in OK}
            broken = any(v and v[0] in OK and (final.get(a) or ('',))[0] not in OK for a, v in base.items())
            if not lost and not broken:
                break
            for a in lost or {next(iter(chosen))}:
                del chosen[a]
        return chosen


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+')
    ap.add_argument('--rounds', type=int, default=40, help='the most compilations of a file')
    ap.add_argument('--only', action='append', type=lambda x: int(x, 16), default=[], help='address of a function')
    ap.add_argument('--apply', action='store_true', help='write the matching functions into the sources')
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--version', default='0004000000086300')
    a = ap.parse_args()
    global TYPES
    TYPES = Types()
    known = commands()
    matcher = match.Matcher(a.version, [])
    addresses.source_by_types(("", [], False), "")
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        jobs = {}
        for f in a.files:
            command = known.get(os.path.normcase(os.path.abspath(f)))
            if command is None:
                print(f'{f}: not compiled on its own')
            else:
                jobs[pool.submit(Search(f, command, matcher).run, a.rounds, set(a.only), a.apply)] = f
        for j in concurrent.futures.as_completed(jobs):
            try:
                print(j.result(), flush=True)
            except Exception as e:                                          # noqa: BLE001
                print(f'{jobs[j]}: {type(e).__name__} {e}', flush=True)


if __name__ == '__main__':
    main()
