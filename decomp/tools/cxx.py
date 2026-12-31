"""What clang knows about a unit: class layouts, signatures, virtual tables, enum values, global variables."""
import functools
import json
import os
import re
import subprocess

from shapes import SHAPES, template

SCALARS = {
    'bool': 1, '_Bool': 1, 'char': 1, 'signed char': 1, 'unsigned char': 1, 'uchar': 1, 'char8_t': 1,
    'short': 2, 'unsigned short': 2, 'ushort': 2, 'char16_t': 2, 'int': 4, 'unsigned int': 4, 'uint': 4,
    'wchar_t': 4, 'char32_t': 4, 'long': 8, 'unsigned long': 8, 'ulong': 8, 'long long': 8, 'unsigned long long': 8,
    'size_t': 8, 'float': 4, 'double': 8,
}


@functools.lru_cache(None)
def strip_cv(t):
    t = re.sub(r'\b(const|volatile|struct|class|union|enum|__restrict|restrict)\b', ' ', t)
    t = re.sub(r'\s+', ' ', t).strip()
    return re.sub(r'\s*([*&>,])', r'\1', re.sub(r'([<(])\s+', r'\1', t))


LONG = {'uchar': 'unsigned char', 'ushort': 'unsigned short', 'uint': 'unsigned int', 'ulong': 'unsigned long'}
BASE = ('base)', 'base) (empty)')       # how the layouts mark a base class


def split_args(t):
    """A template's arguments."""
    out, depth = [''], 0
    for ch in t[t.find('<') + 1:t.rfind('>')] if '<' in t else '':
        depth += (ch in '<(') - (ch in '>)')
        if ch == ',' and depth == 0:
            out.append('')
        else:
            out[-1] += ch
    return [x.strip() for x in out if x.strip()]


@functools.lru_cache(None)
def split_scope(t):
    """'a::b<c::d>::e' as ('a', 'b<c::d>', 'e')."""
    out, depth = [''], 0
    for part in re.split(r'(::|[<>])', t):
        depth += (part == '<') - (part == '>')
        if part == '::' and not depth:
            out.append('')
        else:
            out[-1] += part
    return tuple(out)


def numbered(t):
    """A template's name with 0 and 1 for false and true: clang writes them both ways, sometimes in one name."""
    return re.sub(r'\b(false|true)\b', lambda m: '01'[m[0] == 'true'], t)


def kept(fn):
    """Remember a question's answer: the runs ask the same few millions of times."""
    @functools.wraps(fn)
    def ask(self, *args):
        key = (fn.__name__, *args)
        if key not in self.memo:
            self.memo[key] = fn(self, *args)
        return self.memo[key]
    return ask


def first_value(node):
    """The number an enumerator is given; a cast may be around the constant."""
    for x in node.get('inner', []):
        v = x.get('value') or first_value(x)
        if v is not None:
            return v
    return None


class Cxx:
    def __init__(self, clang, flags, src, bodies=False):
        """With bodies, the lambdas inside functions are read as well; that takes three times as long."""
        self.bodies, self.asked = bodies, (clang, tuple(flags), src)
        base = [clang, *flags, '-DMPR_AST', '-fsyntax-only', '-w', '-ferror-limit=0', '-Xclang']
        a = subprocess.Popen([*base, '-ast-dump=json', *([] if bodies else ['-Xclang', '-skip-function-bodies']), src],
                             stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        b = subprocess.Popen([*base, '-fdump-record-layouts-complete', src],
                             stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        self.records, self.sizes, self.memo, self.inside, self.members = {}, {}, {}, {}, {}
        self._layouts(b.stdout.read().decode('utf-8', 'replace'))
        self.fns, self.enums, self.vars, self.classes, self.typedefs, self.defaults = {}, {}, {}, {}, {}, {}
        self.known, self.spaces, self.functions, self.unnamed, self.valued = {}, {''}, {}, {}, {}
        self._walk(json.loads(a.stdout.read()), '')
        self.memo = {}
        a.wait()
        b.wait()
        # the layouts leave default template arguments out and the declarations spell them: agree on one way
        for kept_ in ('records', 'sizes', 'inside', 'members', 'enums', 'classes', 'typedefs'):
            setattr(self, kept_, {self.canon(k): v for k, v in getattr(self, kept_).items()})
        for leaves in self.records.values():
            for x in leaves:
                x[5] = self.canon(x[5])
        self.inside = {k: [(off, self.canon(typ), field) for off, typ, field in v] for k, v in self.inside.items()}
        for f in self.fns.values():
            f['cls'] = self.canon(f['cls'])
        for name, v in list(self.classes.items()):      # clang spells out a last argument that is a bool's default; layouts leave it out
            short = re.sub(r', -?[01]>$', '>', name)
            if short != name and short in self.sizes:
                self.classes.setdefault(short, v)
        self._names = {}
        for n in list(self.sizes) + list(self.enums):
            self._names.setdefault(split_scope(n)[-1], []).append(n)

    # -- layouts
    def _layouts(self, text):
        for block in text.split('*** Dumping AST Record Layout')[1:]:
            lines = block.strip('\n').splitlines()
            head = re.match(r'\s*0 \| (?:class|struct|union) (.*?)(?: \(empty\))?$', lines[0])
            if not head:
                continue
            name, leaves, stack, inside, named = strip_cv(head[1]), [], [], [], []
            for ln in lines[1:]:
                m = re.match(r'\s*(\d+)(?::(\d+)-(\d+))? \| (\s*)(.*)$', ln)
                if not m:
                    z = re.search(r'\[sizeof=(\d+)', ln)
                    if z:
                        self.sizes[name] = int(z[1])
                    continue
                off, depth, body = int(m[1]), len(m[4]), m[5]
                while stack and stack[-1][0] >= depth:
                    stack.pop()
                owner = stack[-1][1] if stack else name
                bits = (int(m[2]), int(m[3])) if m[2] is not None else None
                if body.endswith('vtable pointer)'):
                    leaves.append([off, 'vptr', body[1:].rsplit(' vtable', 1)[0], None, '', owner])
                    continue
                aggregate = re.match(r'(?:class|struct|union) ', body)
                body = re.sub(r' \((primary )?(virtual )?base\)( \(empty\))?$| \(empty\)$', '', body)
                typ, _, field = body.rpartition(' ')
                if aggregate and not (typ.endswith(('*', '&', ')')) and not m[5].endswith(BASE)):     # not a pointer to one
                    if not stack:       # held directly: a base or a member, kept to find containers by
                        inside.append([off, strip_cv(body if m[5].endswith(BASE) else typ), field])
                        named.append([off, 'field', '', None, field, owner])
                    stack.append((depth, strip_cv(body if m[5].endswith(BASE) else typ)))
                    if not typ.endswith(']') or m[5].endswith(BASE):     # clang prints nothing inside an array of them
                        continue
                leaves.append([off, 'field', typ, bits, field, owner])
            self.records[name] = leaves
            self.inside[name] = inside
            fields = [x for x in reversed(leaves + named) if x[4]]
            self.members[name] = {x[4]: x[0] for x in fields} | {x[4]: x[0] for x in fields if x[5] == name}      # its own before a member's

    # -- declarations
    def _walk(self, n, scope):
        k = n.get('kind')
        name = n.get('name', '')
        inner = scope
        if k == 'ClassTemplateSpecializationDecl':
            name = strip_cv(f"{name}<{', '.join(self._args(n))}>")
        if scope in self.spaces and name:
            if k == 'NamespaceDecl':
                self.spaces.add(f'{scope}::{name}' if scope else name)
            elif k in ('CXXRecordDecl', 'ClassTemplateDecl', 'EnumDecl'):
                self.known.setdefault(name, set()).add(f'{scope}::{name}' if scope else name)
            elif k == 'FunctionDecl':
                self.functions.setdefault(name, set()).add(f'{scope}::{name}' if scope else name)
        if k in ('CXXRecordDecl', 'ClassTemplateSpecializationDecl', 'NamespaceDecl'):
            inner = f'{scope}::{name}' if scope and name else (scope or name)
            if k != 'NamespaceDecl' and n.get('completeDefinition'):
                d = n.get('definitionData', {})
                self.classes[inner] = dict(
                    trivial=d.get('isTriviallyCopyable', False),
                    bases=[b['type'].get('desugaredQualType', b['type']['qualType']) for b in n.get('bases', [])],
                    virtuals=[self._method(c) for c in n.get('inner', [])
                              if c.get('kind') in ('CXXMethodDecl', 'CXXDestructorDecl')])
        elif k == 'ClassTemplateDecl' and name not in self.defaults:
            params = [c for c in n.get('inner', []) if c.get('kind', '').endswith('ParmDecl')]
            texts = []
            for c in params:
                d = c.get('defaultArg', {})
                t = d.get('type', {})
                texts.append(t.get('qualType') or (str(d['value']) if 'value' in d else None))
            if any(texts):
                self.defaults[name] = [c.get('name', '') for c in params], texts
        elif k == 'EnumDecl':
            vals, last = [], -1
            for c in n.get('inner', []):
                if c.get('kind') == 'EnumConstantDecl':
                    v = first_value(c)
                    last = int(v) if v is not None else last + 1
                    vals.append(last)
                    if name:
                        whole = [scope, name] if n.get('scopedEnumTag') else [scope]
                        self.valued.setdefault(('::'.join(filter(None, [scope, name])), last), '::'.join(filter(None, [*whole, c.get('name', '')])))
            value = vals, SCALARS.get(n.get('fixedUnderlyingType', {}).get('qualType', 'int'), 4)
            if name:
                full = f'{scope}::{name}' if scope else name
                if vals or full not in self.enums:
                    self.enums[full] = value
            elif vals:
                self.unnamed[n['id']] = value
        elif k in ('TypedefDecl', 'TypeAliasDecl') and name:
            self.typedefs[f'{scope}::{name}' if scope else name] = n['type'].get('desugaredQualType', n['type']['qualType'])
            todo = list(n.get('inner', []))
            while todo:                         # C's way to name an enum
                x = todo.pop()
                todo += x.get('inner', [])
                if x.get('decl', {}).get('id') in self.unnamed:
                    self.enums[f'{scope}::{name}' if scope else name] = self.unnamed[x['decl']['id']]
        elif k == 'VarDecl' and 'mangledName' in n:
            self.vars[n['mangledName']] = n['type'].get('desugaredQualType', n['type']['qualType'])
        elif k in ('FunctionDecl', 'CXXMethodDecl', 'CXXConstructorDecl', 'CXXDestructorDecl', 'CXXConversionDecl') \
                and 'mangledName' in n:
            f = self._method(n)
            if k == 'FunctionDecl' and scope:       # clang gives some parameters by an alias of the namespace, without the namespace
                f['params'] = [self._spelled(t, scope) for t in f['params']]
            prev = self.fns.get(n['mangledName'])
            f['cls'] = prev['cls'] if prev and prev['cls'] else scope if k != 'FunctionDecl' else ''
            f['static'] = f['static'] or bool(prev and prev['static'])
            self.fns[n['mangledName']] = f
            if self.bodies:
                self._lambdas(n, f['cls'])
            return
        for c in n.get('inner', []):
            if isinstance(c, dict):
                self._walk(c, inner)

    def _spelled(self, t, scope):
        parts = scope.split('::')
        full = lambda name: next((x for i in range(len(parts), 0, -1) for x in ['::'.join(parts[:i] + [name])] if x in self.typedefs), name)
        return t if '<' in t or '(' in t else re.sub(r'(?<![\w:])[A-Za-z_]\w*(?!\w|::)', lambda m: full(m[0]), t)

    def _lambdas(self, n, scope):
        """The closures' functions in a function's body. The class of one is the name the layouts give it."""
        todo = [c for c in n.get('inner', []) if isinstance(c, dict)]
        while todo:
            c = todo.pop()
            inner = [x for x in c.get('inner', []) if isinstance(x, dict)]
            todo += inner
            if c.get('kind') == 'CXXRecordDecl' and c.get('name'):          # a class of the function's own
                for x in inner:
                    if x.get('kind') == 'CXXMethodDecl' and 'mangledName' in x:
                        self.fns.setdefault(x['mangledName'], dict(self._method(x), cls=f'{scope}::{c["name"]}' if scope else c['name']))
            if c.get('kind') != 'LambdaExpr' or not inner:
                continue
            decls = inner[0].get('inner', [])
            cls = next((x['name'][1:] for x in decls if x.get('kind') == 'CXXDestructorDecl'), '')
            for x in decls:
                if x.get('kind') == 'CXXMethodDecl' and 'mangledName' in x:
                    f = self._method(x)
                    if f['ret'] == 'auto' and ' -> ' in f['type']:
                        f['type'], f['ret'] = f['type'].rsplit(' -> ', 1)
                    f['cls'] = '' if f['static'] else cls
                    self.fns[x['mangledName']] = f

    def _args(self, n):
        out = []
        for c in n.get('inner', []):
            if c.get('kind') == 'TemplateArgument':
                if 'type' in c:
                    out.append(c['type'].get('desugaredQualType', c['type']['qualType']))
                elif 'value' in c:
                    out.append(str(c['value']))
                elif 'decl' in c:           # a function
                    out.append('&' + c['decl'].get('name', ''))
                else:
                    out += self._args(c)
        return out

    @staticmethod
    def _method(n):
        t = n['type']
        q = t.get('desugaredQualType', t['qualType'])
        depth, cut = 0, len(q)       # the return type ends at the parameter list's bracket
        for i, ch in enumerate(q):
            if ch == '<':
                depth += 1
            elif ch == '>':
                depth -= 1
            elif ch == '(' and depth == 0:
                cut = i
                break
        ret = q[:cut].strip()
        if ret.startswith('typename ') and 'enable_if<' in ret and ret.endswith('>::type'):     # it is there: its condition holds
            ret = (split_args(ret[:-6]) + ['void'])[1]
        return dict(name=n.get('name', ''), kind=n['kind'], ret=ret, type=q[cut:],
                    params=[c['type'].get('desugaredQualType', c['type']['qualType'])
                            for c in n.get('inner', []) if c.get('kind') == 'ParmVarDecl'],
                    names=[c.get('name', '') for c in n.get('inner', []) if c.get('kind') == 'ParmVarDecl'],
                    virtual=n.get('virtual', False), static=n.get('storageClass') == 'static',
                    ctor=n['kind'] in ('CXXConstructorDecl', 'CXXDestructorDecl'), cls='')

    def _qualify(self, m):
        full = self.known.get(m[0], ())
        return next(iter(full)) if len(full) == 1 else m[0]

    def _qualify_function(self, m):
        full = self.functions.get(m[1], ())
        return '&' + (next(iter(full)) if len(full) == 1 else m[1])

    # -- questions
    @kept
    def canon(self, t):
        """A type's name with its namespaces, and without the template arguments that are the defaults."""
        t = re.sub(r'\b_Bool\b', 'bool', strip_cv(t))
        t = re.sub(r"'\\U([0-9a-fA-F]{8})'", lambda m: str(int(m[1], 16)), t)     # four letters as a template's argument
        if '<' in t and ')' in t:       # an enum's value the way somebody wrote it, E(6) or (E)6, for 6 or the name it has
            t = re.sub(r'(?<=[<, ])(?:([A-Za-z_][\w:]*)\((-?\d+)\)|\(([A-Za-z_][\w:]*)\)(-?\d+))(?= ?[,>])',
                       lambda m: self.valued.get((m[1] or m[3], int(m[2] or m[4])), m[2] or m[4]), t)
            t = re.sub(r'(?<=[<, ])(-?\d+)(?:[uU][lL]*|[lL]+)(?= ?[,>])', r'\1', t)
        t = re.sub(r'&([A-Za-z_]\w*)(?!\w|::)', self._qualify_function, t)
        t = re.sub(r'(?<![\w:])[A-Za-z_]\w*(?!\w|::)', self._qualify, t)
        if '<' not in t:
            return t
        out, i = '', 0
        while i < len(t):
            if t[i] != '<':
                out += t[i]
                i += 1
                continue
            depth, j, args = 1, i + 1, ['']
            while j < len(t) and depth:
                depth += (t[j] in '<(') - (t[j] in '>)')
                if t[j] == ',' and depth == 1:
                    args.append('')
                elif depth:
                    args[-1] += t[j]
                j += 1
            args = [self.canon(x) for x in args]
            names, texts = self.defaults.get(re.search(r'(\w*)$', out)[1], ([], []))
            while 1 < len(args) <= len(texts) and texts[len(args) - 1]:
                text = texts[len(args) - 1]
                for name, value in zip(names, args):
                    text = re.sub(rf'\b{name}\b', lambda _: value, text) if name else text
                if re.sub(r'\w+::', '', self.canon(text)) != re.sub(r'\w+::', '', args[-1]):
                    break
                args.pop()
            out += '<' + ', '.join(args) + '>'
            i = j
        return out

    @kept
    def within(self, name, scope):
        """The full name of a class or enum that is inside the class that mentions it or inside one of its bases, or None. What has the same
        bare name somewhere else (every container has an iterator) comes after it."""
        parts, seen = split_scope(scope), set()
        todo = ['::'.join(parts[:i]) for i in range(len(parts), 0, -1)]
        while todo:
            c = todo.pop(0)
            c = self.spelled().get(numbered(c), c)
            if c in seen:
                continue
            seen.add(c)
            if f'{c}::{name}' in self.typedefs:
                return None
            if f'{c}::{name}' in self.sizes or f'{c}::{name}' in self.enums:
                return f'{c}::{name}'
            todo += [self.canon(b) for b in self.classes.get(c, {}).get('bases', ())]
        return None

    @kept
    def resolve(self, t, scope=''):
        """A type's full name as the layouts and enums spell it, or the bare name when unknown."""
        t = strip_cv(t).removeprefix('typename ').replace('std::__1::', 'std::')          # symbols spell the library's inline namespace
        if t.startswith('std::enable_if<') and t.endswith('>::type'):   # it is there: its condition holds
            t = (split_args(t[:-6]) + ['void'])[1]
        if scope:
            t = re.sub(r'(?<![\w:])[A-Za-z_]\w*(?!\w|::|<)', lambda m: self.within(m[0], scope) or m[0], t)
        parts = split_scope(scope) if re.fullmatch(r'\w+', t) else ()
        for i in range(len(parts), 0, -1):      # a class's own typedef comes before a template of that name outside
            if '::'.join(parts[:i] + (t,)) in self.typedefs:
                t = self.typedefs['::'.join(parts[:i] + (t,))].removeprefix('typename ')
                break
        t = self.canon(t)
        if t.endswith('>') and t not in self.sizes:     # its arguments may be typedefs
            head = t[:t.index('<')]
            args = [self.argument(x, scope) for x in split_args(t)]
            full = self.canon(f'{head}<{", ".join(args)}>')
            t = full if full in self.sizes else self.spelled().get(numbered(full), t)
        for _ in range(4):
            if t in self.sizes or t in SCALARS:
                break
            parts = split_scope(scope) if scope else ()
            for i in range(len(parts), -1, -1):
                full = '::'.join(parts[:i] + (t,))
                if full in self.typedefs:
                    t = self.canon(self.typedefs[full].removeprefix('typename '))
                    break
            else:
                break
        if t in self.sizes or t in self.enums or t in SCALARS or t.endswith(('*', '&')):
            return t
        parts = split_scope(scope)
        for i in range(len(parts), 0, -1):
            full = '::'.join(parts[:i]) + '::' + t
            full = self.spelled().get(numbered(full), full)
            if full in self.sizes or full in self.enums:
                return full
        alias = {self.canon(v) for k, v in self.typedefs.items() if k.endswith('::' + t)}
        alias = {v for v in alias if v in self.sizes or v in self.enums or v in SCALARS}
        if len(alias) == 1:
            return alias.pop()
        hits = [x for x in self._names.get(split_scope(t)[-1], []) if x == t or x.endswith('::' + t)]
        return hits[0] if len(hits) == 1 else t

    @kept
    def pointed(self, t, scope=''):
        """The full name of what a pointer or reference leads to. A template's class that no declaration needs by value (a list that is only
        handed on) has no layout yet, nor is a name through a typedef found (TMovedSignal::slot): the compiler is asked for these."""
        full = self.resolve(t, scope)
        if self.size(full, scope) or full.endswith((')', '*', '&')):
            return full
        ask = full.endswith('>') or '::' in full and '::'.join(split_scope(full)[:-1]) not in self.spaces
        return ask and self.whole(strip_cv(t), scope) or full

    def argument(self, t, scope):
        """A template's argument with its full name, also when it's a pointer."""
        m = re.fullmatch(r'([^()]*[^*&()])([*&]+)', t)
        full = self.resolve(m[1] if m else t, scope)
        return LONG.get(full, full) + (m[2] if m else '')

    @kept
    def trivial(self, full):
        """Whether a class can be copied byte by byte, and so goes through registers when it's small. The declarations are read without
        function bodies: the compiler is asked about an instance that only a body uses, or whose name is spelled in another way there."""
        for n in (full, full.replace('(anonymous namespace)::', '')):
            if n in self.classes:
                return self.classes[n].get('trivial', False)
        if full not in self.sizes or '<' not in full or '(' in full:
            return False
        clang, flags, src = self.asked
        text = f'#include "{src}"\nstatic_assert(__is_trivially_copyable({full}), "");\n'.replace(os.sep, '/')
        return not subprocess.run([clang, *flags, '-fno-access-control', '-fsyntax-only', '-w', '-x', 'c++', '-'], input=text, text=True,
                                  stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode

    @kept
    def spelled(self):
        """Names with a true or false in them by the spelling with 1 or 0, which clang uses for a class's own name."""
        return {numbered(x): x for x in (*self.sizes, *self.enums) if re.search(r'\b(false|true)\b', x)}

    @kept
    def size(self, t, scope=''):
        t = self.resolve(t, scope)
        m = re.match(r'(.*?)\[(\d+)\](.*)$', t)
        if m:
            return int(m[2]) * (self.size(m[1] + m[3], scope) or 0)
        if '(' in t and t.endswith(')'):
            return 16 if '::*' in t else 8
        if t.endswith(('*', '&')):
            return 8
        return SCALARS.get(t) or self.sizes.get(t) or (self.enums[t][1] if t in self.enums else None)

    @kept
    def whole(self, t, scope=''):
        """The full name of a class whose layout the compiler left out because no declaration needs it, after asking for it; or None."""
        t = self.canon(t)
        if re.search(r'[^\w:<>, *&-]', t) or not re.search(r'[<:]', t):
            return None
        inside = re.sub(r'(?<=[<,\s])-1(?=[,>])', 'true', scope)     # as C++ takes it
        clang, flags, src = self.asked
        names = [t, *([f'{inside}::{t}'] if scope else [])]
        if t.endswith('>'):         # a bare name among its arguments is most likely the class's own
            head, args = t[:t.index('<')], split_args(t)
            own = [f'{inside}::{x}' if scope and re.fullmatch(r'\w+', x) and x not in SCALARS else x for x in args]
            names = [f'{head}<{", ".join(own)}>', f'{head}<{", ".join(self.argument(x, scope) for x in args)}>']
        for name in dict.fromkeys(names):
            text = (f'#include "{src}"\nusing namespace rstl;\nstruct MprWhole_ {{ {name} v; }};\n'
                    'static_assert(sizeof(MprWhole_) != 0, "");\n').replace(os.sep, '/')
            p = subprocess.run([clang, *flags, '-DMPR_AST', '-fsyntax-only', '-w', '-ferror-limit=0', '-fno-access-control', '-Xclang',
                                '-fdump-record-layouts-complete', '-x', 'c++', '-'], input=text.encode(), stdout=subprocess.PIPE,
                               stderr=subprocess.DEVNULL)
            kinds = ('records', 'sizes', 'inside', 'members')
            old = {k: getattr(self, k) for k in kinds}
            for k in kinds:
                setattr(self, k, {})
            self._layouts(p.stdout.decode('utf-8', 'replace'))
            for leaves in self.records.values():
                for x in leaves:
                    x[5] = self.canon(x[5])
            self.inside = {k: [(off, self.canon(typ), field) for off, typ, field in v] for k, v in self.inside.items()}
            held = self.inside.get('MprWhole_')
            for k in kinds:
                setattr(self, k, {**{self.canon(n): v for n, v in getattr(self, k).items()}, **old[k]})
            if held:
                for n in self.sizes:
                    if n not in old['sizes']:
                        self._names.setdefault(split_scope(n)[-1], []).append(n)
                self.typedefs[f'{scope}::{t}' if scope else t] = held[0][1]
                self.memo.clear()
                return held[0][1]
        return None

    @kept
    def shaped(self, t, scope='', at=0):
        """The containers in a type that have a builder: [offset, class], outermost only."""
        t = self.resolve(t, scope)
        m = re.match(r'(.*?)\[(\d+)\](.*)$', t)
        if m:
            one = self.size(m[1] + m[3], scope) or 0
            if self.long_table(strip_cv(t[:t.index('[')]), one * int(m[2]), scope):
                return []
            each = self.shaped(m[1] + m[3], scope)
            return [[at + i * one + off, c] for i in range(int(m[2])) for off, c in each]
        if template(t) in SHAPES and t in self.records:
            return [[at, t]]
        out = [x for off, typ, _ in self.inside.get(t, []) for x in self.shaped(typ, t, at + off)]
        for off, kind, typ, bits, _, _ in self.records.get(t, []):
            if '[' in typ:
                out += self.shaped(typ, t, at + off)
        return out

    def long_table(self, item, size, scope):
        """Whether an array has too many structures to make them all up: it stays empty but for what a builder puts there."""
        return size >= 0x10000 and self.resolve(item, scope) in self.records

    @kept
    def floats(self, t):
        """How many registers a homogeneous float aggregate takes, or 0, and which kind of number is in them."""
        leaves = self.flat(t)
        kinds = {x[1] for x in leaves}
        if len(kinds) != 1 or len(leaves) > 4 or not kinds <= {'float', 'double'}:
            return 0, 'float'
        return len(leaves), kinds.pop()

    @kept
    def flat(self, t, scope='', at=0):
        """Every scalar in a type: [offset, type, bits, field, owner]."""
        t = self.resolve(t, scope)
        m = re.match(r'(.*?)\[(\d+)\](.*)$', t)
        if m:
            one = self.size(m[1] + m[3], scope) or 0
            if strip_cv(m[1]) in ('char', 'unsigned char', 'uchar'):
                return [[at, t, None, '', scope]]
            item = strip_cv(t[:t.index('[')])
            if item in SCALARS and self.size(t, scope) >= 256 * SCALARS[item]:      # made up in one go
                return [[at, t, None, '', scope]]
            if self.long_table(item, one * int(m[2]), scope):
                return [[at, f'char[{one * int(m[2])}]', None, '', scope]]
            return [x for i in range(int(m[2])) for x in self.flat(m[1] + m[3], scope, at + i * one)]
        if t not in self.records:
            return [[at, t, None, '', scope]]
        out = []
        for off, kind, typ, bits, field, own in self.records[t]:
            if kind == 'vptr':
                out.append([at + off, 'vptr', None, typ, own])
            elif bits:
                out.append([at + off, typ, bits, field, own])
            else:
                for x in self.flat(typ, own, at + off):
                    out.append([x[0], x[1], x[2], x[3] or field, x[4]])
        return out

    @kept
    def pointee_sig(self, t):
        """The signature behind a function pointer or member function pointer type."""
        m = re.match(r'(.*?)\((?:(.*)::)?\*\)\((.*)\)( const)?', re.sub(r'\s+', ' ', t))
        if not m:
            return None
        params, depth = [''], 0
        for ch in m[3]:
            depth += (ch in '<(') - (ch in '>)')
            if ch == ',' and depth == 0:
                params.append('')
            else:
                params[-1] += ch
        params = [p.strip() for p in params if p.strip() not in ('', 'void')]
        return dict(name='', kind='pointer', ret=m[1].strip(), type='()' + (m[4] or ''), params=params, virtual=False,
                    static=not m[2], ctor=False, cls=m[2] or '')

    @kept
    def vtable(self, cls):
        """The functions behind a class's table, in order; a destructor takes two places."""
        c = self.classes.get(cls)
        if not c:
            return []
        slots = []
        for b in c['bases']:
            slots = [dict(s) for s in self.vtable(self.resolve(b, cls))]
            break
        for m in c['virtuals']:
            dtor = m['kind'] == 'CXXDestructorDecl'
            hit = [i for i, s in enumerate(slots) if (s['kind'] == 'CXXDestructorDecl') == dtor and
                   (dtor or s['name'] == m['name'] and s['type'].split(' noexcept')[0] == m['type'].split(' noexcept')[0])]
            if hit:
                for i in hit:
                    slots[i] = dict(m, cls=cls)
            elif m['virtual']:
                slots += [dict(m, cls=cls)] * (2 if dtor else 1)
        return slots
