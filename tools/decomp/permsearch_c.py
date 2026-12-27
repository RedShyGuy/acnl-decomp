"""Small C/C++ expression parser and equivalence-preserving rewrites for permsearch.py."""
import re

TOKEN = re.compile(r'\s*(?:(0[xX][0-9A-Fa-f]+[uUlL]*|\d+\.\d*[fF]?|\d+[uUlLfF]*)|([A-Za-z_]\w*(?:::[A-Za-z_~]\w*)*)|'
                   r"('(?:\\.|[^'\\])*'|\"(?:\\.|[^\"\\])*\")|(->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|[-+*/%<>=!~&|^?:,.()\[\]{};]))")

TYPE_WORDS = {'s8', 's16', 's32', 's64', 'u8', 'u16', 'u32', 'u64', 'int', 'char', 'short', 'long', 'unsigned', 'signed',
              'bool', 'void', 'const', 'f32', 'f64', 'float', 'double', 'size_t', 'uptr', 'wchar_t', 'char16'}


def tokenize(s):
    pos, out = 0, []
    s = s.rstrip()
    while pos < len(s):
        m = TOKEN.match(s, pos)
        if not m or m.end() == pos:
            return None
        out.append(m.group(m.lastindex))
        pos = m.end()
    return out


BIN = {'*': 13, '/': 13, '%': 13, '+': 12, '-': 12, '<<': 11, '>>': 11, '<': 10, '>': 10, '<=': 10, '>=': 10,
       '==': 9, '!=': 9, '&': 8, '^': 7, '|': 6, '&&': 5, '||': 4}
COMMUTATIVE = {'+', '*', '&', '|', '^', '==', '!='}
FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<='}
NEGATE = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}


class N(object):
    def __init__(self, kind, *a):
        self.kind = kind
        self.a = list(a)

    def copy(self):
        return N(self.kind, *[x.copy() if isinstance(x, N) else (list(y.copy() if isinstance(y, N) else y for y in x)
                                                                  if isinstance(x, list) else x) for x in self.a])


class P(object):
    def __init__(self, toks):
        self.t = toks
        self.i = 0

    def peek(self, k=0):
        return self.t[self.i + k] if self.i + k < len(self.t) else None

    def take(self, x=None):
        v = self.peek()
        if x is not None and v != x:
            raise ValueError(x)
        self.i += 1
        return v

    def expr(self):  # assignment / ternary (no comma operator)
        c = self.binary(0)
        if self.peek() == '?':
            self.take()
            a = self.expr()
            self.take(':')
            b = self.expr()
            return N('?', c, a, b)
        if self.peek() in ('=', '+=', '-=', '*=', '|=', '&=', '^=', '<<=', '>>=', '/=', '%='):
            op = self.take()
            return N('assign', op, c, self.expr())
        return c

    def binary(self, minp):
        left = self.unary()
        while True:
            op = self.peek()
            p = BIN.get(op)
            if p is None or p < minp or (op == '>' and self.in_template):
                return left
            self.take()
            right = self.binary(p + 1)
            left = N('bin', op, left, right)

    in_template = False

    def is_cast(self):
        # ( type-words [*&]* )
        j = self.i + 1
        seen = False
        while j < len(self.t) and (self.t[j] in TYPE_WORDS or re.match(r'^[A-Z]\w*$', self.t[j]) or
                                   (seen and self.t[j] in ('*', '&'))):
            seen = True
            j += 1
        return seen and j < len(self.t) and self.t[j] == ')' and j + 1 < len(self.t) and \
            self.t[j + 1] not in (')', ';', ',', ']', '+', '-', '*', '/', '|', '&', '^', '<', '>', '=', '?', ':', '==', '!=')

    def unary(self):
        v = self.peek()
        if v in ('-', '!', '~', '*', '&', '++', '--', '+'):
            self.take()
            return N('un', v, self.unary())
        if v == 'sizeof':
            self.take()
            self.take('(')
            depth, j = 1, self.i
            while depth:
                if self.t[j] == '(':
                    depth += 1
                elif self.t[j] == ')':
                    depth -= 1
                j += 1
            raw = ' '.join(self.t[self.i:j - 1])
            self.i = j
            return N('atom', 'sizeof(' + raw + ')')
        if v == '(' and self.is_cast():
            self.take()
            ty = []
            while self.peek() != ')':
                ty.append(self.take())
            self.take(')')
            return N('cast', '(' + ' '.join(ty).replace(' *', '*') + ')', self.unary())
        return self.postfix(self.primary())

    def primary(self):
        v = self.take()
        if v is None:
            raise ValueError('end')
        if v == '(':
            e = self.expr()
            self.take(')')
            return e
        if v in ('static_cast', 'reinterpret_cast', 'const_cast'):
            self.take('<')
            depth, ty = 1, []
            while True:
                x = self.take()
                if x == '<':
                    depth += 1
                elif x == '>':
                    depth -= 1
                    if depth == 0:
                        break
                elif x == '>>':
                    depth -= 2
                    if depth <= 0:
                        break
                ty.append(x)
            self.take('(')
            e = self.expr()
            self.take(')')
            return N('cast', '%s<%s>' % (v, ' '.join(ty).replace(' *', '*').replace(' ,', ',')), e)
        if re.match(r'^[A-Za-z_0-9\'"]', v):
            return N('atom', v)
        raise ValueError(v)

    def postfix(self, e):
        while True:
            v = self.peek()
            if v == '[':
                self.take()
                i = self.expr()
                self.take(']')
                e = N('index', e, i)
            elif v == '(':
                self.take()
                args = []
                if self.peek() != ')':
                    while True:
                        args.append(self.expr())
                        if self.peek() == ',':
                            self.take()
                            continue
                        break
                self.take(')')
                e = N('call', e, args)
            elif v in ('.', '->'):
                self.take()
                e = N('member', v, e, self.take())
            elif v in ('++', '--'):
                self.take()
                e = N('post', v, e)
            else:
                return e


def parse(s):
    toks = tokenize(s)
    if not toks:
        return None
    p = P(toks)
    try:
        e = p.expr()
    except (ValueError, IndexError):
        return None
    if p.i != len(toks):
        return None
    return e


PREC = {'?': 3, 'assign': 2}


def prec(n):
    if n.kind == 'bin':
        return BIN[n.a[0]]
    if n.kind in ('un', 'cast'):
        return 14
    if n.kind in ('?', 'assign'):
        return PREC[n.kind]
    return 16


def show(n, need=0):
    k = n.kind
    if k == 'atom':
        s = n.a[0]
    elif k == 'bin':
        p = BIN[n.a[0]]
        s = '%s %s %s' % (show(n.a[1], p), n.a[0], show(n.a[2], p + 1))
    elif k == 'un':
        s = n.a[0] + show(n.a[1], 14)
    elif k == 'cast':
        if n.a[0].startswith('('):
            s = n.a[0] + show(n.a[1], 14)
        else:
            s = '%s(%s)' % (n.a[0], show(n.a[1], 0))
    elif k == 'index':
        s = '%s[%s]' % (show(n.a[0], 16), show(n.a[1], 0))
    elif k == 'call':
        s = '%s(%s)' % (show(n.a[0], 16), ', '.join(show(x, 2) for x in n.a[1]))
    elif k == 'member':
        s = '%s%s%s' % (show(n.a[1], 16), n.a[0], n.a[2])
    elif k == 'post':
        s = show(n.a[1], 16) + n.a[0]
    elif k == '?':
        s = '%s ? %s : %s' % (show(n.a[0], 4), show(n.a[1], 3), show(n.a[2], 3))
    elif k == 'assign':
        s = '%s %s %s' % (show(n.a[1], 3), n.a[0], show(n.a[2], 2))
    else:
        raise ValueError(k)
    return '(' + s + ')' if prec(n) < need else s


def nodes(n, out=None, parent=None, slot=None):
    if out is None:
        out = []
    out.append((n, parent, slot))
    for i, x in enumerate(n.a):
        if isinstance(x, N):
            nodes(x, out, n, i)
        elif isinstance(x, list):
            for j, y in enumerate(x):
                if isinstance(y, N):
                    nodes(y, out, (n, i), j)
    return out


def has_call(n):
    return any(x.kind in ('call', 'assign', 'post') or (x.kind == 'un' and x.a[0] in ('++', '--')) for x, _, _ in nodes(n))


def is_pointerish(n):
    # a cast to a pointer type or a member/atom that we cannot type: assume it may be a pointer
    return n.kind == 'cast' and '*' in n.a[0]


def expr_mutations(root):
    """all single mutations of the tree, as new trees"""
    out = []
    allnodes = nodes(root)
    for idx, (n, parent, slot) in enumerate(allnodes):
        def rebuild(newnode):
            r = root.copy()
            target = nodes(r)[idx]
            _, par, sl = target
            if par is None:
                return newnode
            if isinstance(par, tuple):
                par[0].a[par[1]][sl] = newnode
            else:
                par.a[sl] = newnode
            return r
        if n.kind == 'bin':
            op, a, b = n.a
            # integer + and * are commutative; pointer + int also (p + i == i + p)
            if op in COMMUTATIVE and not has_call(a) and not has_call(b):
                out.append(('commute', rebuild(N('bin', op, b.copy(), a.copy()))))
            if op in FLIP and not has_call(a) and not has_call(b):
                out.append(('flip', rebuild(N('bin', FLIP[op], b.copy(), a.copy()))))
            # reassociate (a + b) + c -> a + (b + c) and (a + c) + b
            if op == '+' and a.kind == 'bin' and a.a[0] == '+':
                x, y, z = a.a[1], a.a[2], b
                out.append(('assoc', rebuild(N('bin', '+', x.copy(), N('bin', '+', y.copy(), z.copy())))))
                out.append(('assoc2', rebuild(N('bin', '+', N('bin', '+', x.copy(), z.copy()), y.copy()))))
            if op == '+' and b.kind == 'bin' and b.a[0] == '+':
                x, y, z = a, b.a[1], b.a[2]
                out.append(('assocl', rebuild(N('bin', '+', N('bin', '+', x.copy(), y.copy()), z.copy()))))
            # a + b * c with constant b: no change in value
        if n.kind == 'index':
            base, i = n.a
            out.append(('deref', rebuild(N('un', '*', N('bin', '+', base.copy(), i.copy())))))
        if n.kind == 'un' and n.a[0] == '&' and n.a[1].kind == 'index':
            base, i = n.a[1].a
            out.append(('addr', rebuild(N('bin', '+', base.copy(), i.copy()))))
        if n.kind == 'un' and n.a[0] == '*' and n.a[1].kind == 'bin' and n.a[1].a[0] == '+':
            out.append(('index', rebuild(N('index', n.a[1].a[1].copy(), n.a[1].a[2].copy()))))
        if n.kind == 'bin' and n.a[0] == '+' and n.a[2].kind == 'atom' and re.match(r'^\d', n.a[2].a[0]) \
                and n.a[1].kind != 'bin':
            pass
    return out


# ---------------------------------------------------------------- statements

def find_functions(text, names):
    res = {}
    for name in names:
        m = re.search(r'^[^\n;{}]*\b' + re.escape(name) + r'\s*\([^;{]*\)\s*(const\s*)?\{', text, re.M)
        if not m:
            continue
        start = m.end() - 1
        depth, j = 0, start
        while True:
            if text[j] == '{':
                depth += 1
            elif text[j] == '}':
                depth -= 1
                if depth == 0:
                    break
            j += 1
        res[name] = (start + 1, j)
    return res


STMT = re.compile(r'^([ \t]*)(return\s+(.+);|if \((.+)\)|while \((.+)\)|(?:(const\s+)?([A-Za-z_][\w:<>]*\**(?:\s+const)?)\s*(\*?\s*)'
                  r'([A-Za-z_]\w*)\s*=\s*(.+);)|(.+);)\s*(//.*)?$')


def lines_of(body):
    return body.split('\n')


def expr_slots(line):
    """(start, end) of the expressions in a source line that may be mutated"""
    out = []
    m = re.match(r'^(\s*)return\s+(.+);\s*(//.*)?$', line)
    if m:
        out.append((m.start(2), m.end(2)))
        return out
    m = re.match(r'^(\s*)(?:else\s+)?(?:if|while) \((.+)\)\s*(//.*)?$', line)
    if m:
        out.append((m.start(2), m.end(2)))
        return out
    m = re.match(r'^(\s*)(?:const\s+)?[A-Za-z_][\w:<>]*(?:\s*\*+\s*|\s+)(?:const\s+)?[A-Za-z_]\w*\s*=\s*(.+);\s*(//.*)?$', line)
    if m:
        out.append((m.start(2), m.end(2)))
        return out
    m = re.match(r'^(\s*)(.+[^{}]);\s*(//.*)?$', line)
    if m and not re.match(r'^\s*(for|do|else|case|default|break|continue)\b', line):
        out.append((m.start(2), m.end(2)))
    return out


DECL = re.compile(r'^(\s*)((?:const\s+)?[A-Za-z_][\w:<>]*(?:\s*\*+\s*|\s+)(?:const\s+)?)([A-Za-z_]\w*)\s*=\s*(.+);\s*(//.*)?$')


def idents(s):
    return set(re.findall(r'\b[A-Za-z_]\w*\b', s))


def stmt_mutations(body, rnd):
    ls = body.split('\n')
    out = []
    simple = [i for i, l in enumerate(ls) if l.rstrip().endswith(';') and '{' not in l and '}' not in l
              and not re.match(r'^\s*(return|break|continue)\b', l)]
    # swap two adjacent simple statements when they are independent
    for i in simple:
        j = i + 1
        if j in simple and ls[i][:len(ls[i]) - len(ls[i].lstrip())] == ls[j][:len(ls[j]) - len(ls[j].lstrip())]:
            mi, mj = DECL.match(ls[i]), DECL.match(ls[j])
            wi = {mi.group(3)} if mi else set(re.findall(r'^\s*([A-Za-z_][\w.\->\[\]]*)\s*[-+*/|&^]?=', ls[i]))
            wj = {mj.group(3)} if mj else set(re.findall(r'^\s*([A-Za-z_][\w.\->\[\]]*)\s*[-+*/|&^]?=', ls[j]))
            if not (wi & idents(ls[j])) and not (wj & idents(ls[i])) and '(' not in ls[i] + ls[j]:
                n = list(ls)
                n[i], n[j] = n[j], n[i]
                out.append(('swap', '\n'.join(n)))
    # inline a local that is used once, or name a subexpression
    for i, l in enumerate(ls):
        m = DECL.match(l)
        if not m or m.group(5):
            continue
        var, init = m.group(3), m.group(4)
        e = parse(init)
        if e is None or has_call(e):
            continue
        rest = '\n'.join(ls[i + 1:])
        uses = re.findall(r'\b' + re.escape(var) + r'\b', rest)
        if len(uses) == 1 and not re.search(r'\b' + re.escape(var) + r'\b\s*([-+*/|&^]?=[^=]|\+\+|--)', rest):
            # no write between: all names of init unchanged until the use (checked roughly: no assignment to them)
            used_line = next(k for k in range(i + 1, len(ls)) if re.search(r'\b' + re.escape(var) + r'\b', ls[k]))
            between = '\n'.join(ls[i + 1:used_line + 1])
            if any(re.search(r'\b' + re.escape(x) + r'\b\s*([-+*/|&^]?=[^=]|\+\+|--)', between) for x in idents(init)):
                continue
            if re.search(r'^\s*(while|for)\b', '\n'.join(ls[i + 1:used_line + 1]), re.M):
                continue
            n = list(ls)
            del n[i]
            k = used_line - 1
            n[k] = re.sub(r'\b' + re.escape(var) + r'\b', '(' + init + ')', n[k], count=1)
            out.append(('inline', '\n'.join(n)))
    # write a converted value at each use instead of keeping it in a local (T v = static_cast<T>(x);): ARMCC then
    # converts into the argument register and keeps the converted value in a callee-saved one, as the original does
    for i, l in enumerate(ls):
        m = DECL.match(l)
        if not m or m.group(5):
            continue
        var, init = m.group(3), m.group(4).strip()
        c = re.match(r'^static_cast<[^<>]+>\(\s*([A-Za-z_]\w*)\s*\)$', init)
        if not c:
            continue
        rest = '\n'.join(ls[i + 1:])
        if re.search(r'\b' + re.escape(var) + r'\b\s*([-+*/|&^]?=[^=]|\+\+|--)', rest):
            continue
        if re.search(r'\b' + re.escape(c.group(1)) + r'\b\s*([-+*/|&^]?=[^=]|\+\+|--)', rest):
            continue
        n = list(ls)
        del n[i]
        n[i:] = [re.sub(r'\b' + re.escape(var) + r'\b', init, x) for x in n[i:]]
        out.append(('castuse', '\n'.join(n)))
    # split "T v = a + b;" into "T v = a; v += b;"
    for i, l in enumerate(ls):
        m = DECL.match(l)
        if not m or m.group(5):
            continue
        e = parse(m.group(4))
        if e is not None and e.kind == 'bin' and e.a[0] in ('+', '|', '&', '^') and '*' not in m.group(2):
            n = list(ls)
            n[i] = '%s%s%s = %s;' % (m.group(1), m.group(2), m.group(3), show(e.a[1], 3))
            n.insert(i + 1, '%s%s %s= %s;' % (m.group(1), m.group(3), e.a[0], show(e.a[2], 2)))
            out.append(('split', '\n'.join(n)))
    # if (c) { return a; } return b;  <->  return c ? a : b;
    j = '\n'.join(ls)
    for m in re.finditer(r'\n([ \t]*)if \((.+)\)\n\1\{\n\1    return (.+);\n\1\}\n\1return (.+);', j):
        rep = '\n%sreturn %s ? %s : %s;' % (m.group(1), m.group(2), m.group(3), m.group(4))
        out.append(('ternary', j[:m.start()] + rep + j[m.end():]))
    # two early returns of the same value -> one condition with ||; an early return of false before the last return
    # -> return !cond && value (and of true -> cond || value)
    blk = (r'(?P<ind>[ \t]*)if \((?P<c>.+)\)(?P<br> \{|\n(?P=ind)\{)\n(?P=ind)    return (?P<v>[^;]+);\n(?P=ind)\}\n')
    for m in re.finditer(blk + r'(?P=ind)if \((?P<c2>.+)\)(?: \{|\n(?P=ind)\{)\n(?P=ind)    return (?P=v);\n(?P=ind)\}\n', j):
        rep = '%sif (%s || %s)%s\n%s    return %s;\n%s}\n' % (m.group('ind'), m.group('c'), m.group('c2'), m.group('br'),
                                                         m.group('ind'), m.group('v'), m.group('ind'))
        out.append(('or', j[:m.start()] + rep + j[m.end():]))
    for m in re.finditer(blk + r'(?P=ind)return (?P<e>[^;]+);', j):
        v, c = m.group('v').strip(), m.group('c')
        if v in ('false', 'NULL', '0'):
            e = parse(c)
            if e is not None and e.kind == 'bin' and e.a[0] in NEGATE:
                neg = show(N('bin', NEGATE[e.a[0]], e.a[1], e.a[2]), 6)
            else:
                neg = '!(%s)' % c
            rep = '%sreturn %s && %s;' % (m.group('ind'), neg, m.group('e'))
        elif v == 'true':
            rep = '%sreturn %s || %s;' % (m.group('ind'), c, m.group('e'))
        else:
            continue
        out.append(('andreturn', j[:m.start()] + rep + j[m.end():]))
    # add const to a local
    for i, l in enumerate(ls):
        m = DECL.match(l)
        if m and not m.group(2).lstrip().startswith('const') and '*' not in m.group(2):
            n = list(ls)
            n[i] = '%sconst %s%s = %s;%s' % (m.group(1), m.group(2).lstrip(), m.group(3), m.group(4),
                                            (' ' + m.group(5)) if m.group(5) else '')
            out.append(('const', '\n'.join(n)))
    return out


def mutate(text, names, rnd):
    funcs = find_functions(text, names)
    if not funcs:
        return None
    name = rnd.choice(sorted(funcs))
    a, b = funcs[name]
    body = text[a:b]
    crlf = '\r\n' in body
    body = body.replace('\r\n', '\n')
    fix = (lambda s: s.replace('\n', '\r\n')) if crlf else (lambda s: s)
    if rnd.random() < 0.6:
        ls = body.split('\n')
        cands = []
        for i, l in enumerate(ls):
            for s, e in expr_slots(l):
                tree = parse(l[s:e])
                if tree is None:
                    continue
                for kind, t in expr_mutations(tree):
                    cands.append((i, s, e, show(t)))
        # name a subexpression in a new local (typed with __typeof__ while searching; the real type is written by hand)
        names_ = []
        for i, l in enumerate(ls):
            if re.match(r'^\s*(while|for|\}|do)\b', l):
                continue
            for s, e in expr_slots(l):
                tree = parse(l[s:e])
                if tree is None:
                    continue
                bad = set()
                for n, par, sl in nodes(tree):
                    if n.kind == 'call':
                        bad.add(id(n.a[0]))  # the callee (a bound member function cannot be named)
                    if n.kind == 'assign':
                        bad.update(id(x) for x, _, _ in nodes(n.a[1]))
                    if (n.kind == 'un' and n.a[0] in ('&', '++', '--')) or n.kind == 'post':
                        bad.update(id(x) for x, _, _ in nodes(n.a[1]))
                    if n.kind == '?':
                        bad.update(id(x) for x, _, _ in nodes(n.a[1]))
                        bad.update(id(x) for x, _, _ in nodes(n.a[2]))
                    if n.kind == 'bin' and n.a[0] in ('&&', '||'):
                        bad.update(id(x) for x, _, _ in nodes(n.a[2]))
                for n, par, sl in nodes(tree)[1:]:
                    if id(n) in bad:
                        continue
                    if n.kind in ('member', 'index', 'bin', 'cast', 'un') and not has_call(n) and \
                            not (n.kind == 'un' and n.a[0] in ('&', '-', '!')):
                        names_.append((i, s, e, show(n)))
        if names_ and rnd.random() < 0.25:
            i, s, e, sub = rnd.choice(names_)
            k = 0
            while re.search(r'\bt%d\b' % k, body):
                k += 1
            seg = ls[i][s:e]
            if sub not in seg:
                return None
            indent = ls[i][:len(ls[i]) - len(ls[i].lstrip())]
            ls[i] = ls[i][:s] + seg.replace(sub, 't%d' % k, 1) + ls[i][e:]
            ls.insert(i, '%s__typeof__(%s) t%d = %s;' % (indent, sub, k, sub))
            return text[:a] + fix('\n'.join(ls)) + text[b:]
        if not cands:
            return None
        i, s, e, new = rnd.choice(cands)
        ls[i] = ls[i][:s] + new + ls[i][e:]
        nb = '\n'.join(ls)
    else:
        c = stmt_mutations(body, rnd)
        if not c:
            return None
        nb = rnd.choice(c)[1]
    return text[:a] + fix(nb) + text[b:]
