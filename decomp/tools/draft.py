"""First drafts of the game's functions, by Ghidra, with the classes of our headers: C to read next to the instructions.

  draft.py CLASS... [-f REGEX] [-a]     a class's functions (those not proven yet; -a: all) into build/draft/out/CLASS.c
  draft.py -t                           read the headers again now (done anyway when a class's header is newer)

A draft is a start, not a proof: write the C++ it stands for, and let check.py say whether it's right. Offsets without a field
in our headers show as field_0x..; a field typed too coarsely shows as a cast. build/ghidra.txt says where Ghidra 12 and a
JDK 21 are, one folder per line. Several drafts can be made at the same time, each with a copy of the project."""
import argparse
import collections
import json
import os
import pickle
import re
import shutil
import struct
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import CLANG, GOOD, ROOT, Game, flags_of, game, sibling  # noqa: E402
from cxx import SCALARS, Cxx, strip_cv  # noqa: E402
from worklist import demangled  # noqa: E402

DIR = os.path.join(ROOT, 'build', 'draft')
INCLUDE = os.path.join(ROOT, 'include')
SLOTS = 6
PROPERTIES = 'properties'                     # a component's auto_ptr to them, as the drafts see it
PLAIN = {'bool': 'bool', '_Bool': 'bool', 'char': 'char', 'signed char': 'schar', 'unsigned char': 'uchar', 'uchar': 'uchar', 'short': 'short',
         'unsigned short': 'ushort', 'ushort': 'ushort', 'char16_t': 'ushort', 'int': 'int', 'unsigned int': 'uint', 'uint': 'uint',
         'wchar_t': 'uint', 'char32_t': 'uint', 'long': 'long', 'long long': 'long', 'unsigned long': 'ulong', 'ulong': 'ulong',
         'unsigned long long': 'ulong', 'size_t': 'ulong', 'float': 'float', 'double': 'double', 'void': 'void'}


class Busy(Exception):
    pass


class Lock:
    """A file only one process can hold; one left behind by a process that ended is taken over."""
    def __init__(self, path):
        self.path = path

    def take(self):
        try:
            self.f = os.open(self.path, os.O_CREAT | os.O_EXCL | os.O_RDWR | getattr(os, 'O_TEMPORARY', 0))
            return True
        except OSError:
            return False

    def __enter__(self):
        while not self.take():
            time.sleep(0.5)
        return self

    def __exit__(self, *_):
        os.close(self.f)
        if os.path.exists(self.path):
            os.remove(self.path)


def headers():
    for folder, _, files in os.walk(INCLUDE):
        for f in files:
            if f.endswith(('.hpp', '.h')):
                yield os.path.relpath(os.path.join(folder, f), INCLUDE).replace(os.sep, '/')


def read_types():
    """Every class and declaration of our headers, those left out that clash with others."""
    every = sorted(h for h in headers() if '/Entities/' not in h and not h.startswith(('libc', 'std')))
    out, path = set(), os.path.join(DIR, 'all.cpp')
    for _ in range(12):
        with open(path, 'w', encoding='utf-8') as f:
            f.write(''.join(f'#include "{h}"\n' for h in every if h not in out))
        r = subprocess.run([CLANG, *flags_of({}), '-fsyntax-only', '-ferror-limit=0', '-Wno-everything', path], capture_output=True, text=True)
        bad = {m[1].replace('\\', '/') for m in re.finditer(r'include[\\/]([^\n:]*?):\d+:\d+: (?:fatal )?error: ', r.stderr)} - out
        if not bad:
            break
        out |= bad
    c = Cxx(CLANG, flags_of({}), path)
    c.left_out = sorted(out)
    with open(os.path.join(DIR, 'types.tmp'), 'wb') as f:
        pickle.dump(c, f, pickle.HIGHEST_PROTOCOL)
    os.replace(os.path.join(DIR, 'types.tmp'), os.path.join(DIR, 'types.pickle'))
    return c


def types(newer_than=()):
    """The types of our headers; read again when one of the given headers changed since."""
    path = os.path.join(DIR, 'types.pickle')
    os.makedirs(DIR, exist_ok=True)

    def fresh():
        return os.path.exists(path) and all(os.path.getmtime(os.path.join(INCLUDE, h)) < os.path.getmtime(path) for h in newer_than)
    if not fresh():
        with Lock(os.path.join(DIR, 'types.lock')):
            if not fresh():
                return read_types()
    with open(path, 'rb') as f:
        return pickle.load(f)


class Drafts:
    def __init__(self, cxx):
        self.g, self.cxx = game(), cxx
        self.names = demangled(self.g)
        self.ids, self.real = {}, {}            # our types by the plain word Ghidra gets, and back

    # -- types
    def word(self, name):
        """The plain word for a class."""
        if name not in self.ids:
            short = re.sub(r'\W+', '_', re.sub(r'<.*', '', name).split('::')[-1])
            self.ids[name] = f'T{len(self.ids)}_{short}'
            self.real[self.ids[name]] = name
        return self.ids[name]

    def type(self, t, scope=''):
        """A type of our headers as Ghidra gets it, or None when it's incomplete or unknown."""
        c = self.cxx
        t = strip_cv(t)
        if t.startswith(PROPERTIES):
            return self.word(t)
        if t.endswith('&') or t.endswith('*'):
            inner = self.type(t.rstrip('&') if t.endswith('&') else t[:-1], scope)
            return (inner or 'void') + '*'
        if t.endswith(')'):
            return 'void' if '(*' not in t else 'void*'
        m = re.match(r'(.*?)((?:\[\d+\])+)$', t)
        if m:
            inner = self.type(m[1], scope)
            return inner and inner + ''.join(f'[{n}]' for n in reversed(re.findall(r'\d+', m[2])))
        if t in PLAIN:
            return PLAIN[t]
        full = c.resolve(t, scope)
        if full in PLAIN:
            return PLAIN[full]
        if full.endswith(('*', '&', ')')):
            return self.type(full)
        if full in c.enums:
            return {1: 'uchar', 2: 'ushort', 8: 'ulong'}.get(c.enums[full][1], 'int')
        if full in c.records or full in c.sizes:
            return self.word(full)
        return self.word(full) if re.match(r'[A-Z]\w*$', full.split('<')[0].split('::')[-1]) else None

    def fields(self, name, base=0, seen=()):
        """A class's own members and its bases' members, objects among them kept whole: offset, type, name, class."""
        c, out, spans = self.cxx, [], []
        for off, ty, field in c.inside.get(name, []):
            ty = c.canon(ty)
            if ty == name or ty in seen:
                continue
            size = c.sizes.get(ty, 0)
            spans.append((off, off + size))
            if field == '' or ty.endswith(field) and field[:1].isupper():
                out += self.fields(ty, base + off, (*seen, name))
            elif size:
                out.append((base + off, ty, field, name))
        for off, kind, t, bits, field, owner in c.records.get(name, []):
            if any(x <= off < y for x, y in spans):
                continue
            if kind == 'vptr':
                out.append((base + off, 'vptr', 'vt', name))
            elif bits is None:
                out.append((base + off, t, field, name))
        mine = f'SLdr{name[1:-3]}' if re.fullmatch(r'C\w+GOC', name) and not base else ''
        if mine in c.records:                   # a component's properties are always its own structure
            out = [(o, f'{PROPERTIES}<{mine}>' if f == 'mProperties' else t, f, w) for o, t, f, w in out]
        return out

    def slots(self, name):
        """The functions of a class's table by name, one word each: the game's own where it has one."""
        if name in self.tables:
            return self.tables[name]
        out, ours = [], []
        try:
            ours = self.cxx.vtable(name)
        except (KeyError, RecursionError, ValueError):
            pass
        at = self.vt.get(name)
        for i in range(2, self.g.size[self.g.entry_of[at]] // 8 if at else 0):
            v, = struct.unpack_from('<Q', self.g.image, at + 8 * i)
            t = self.names.get(self.g.entry.get(v, ''), '')
            if not v and i - 2 >= len(ours):
                break
            last = re.sub(r'\(.*', '', t).split('::')[-1] if t and '__cxa' not in t else ''
            out.append('dtor' if '~' in last else re.sub(r'\W+', '_', last))
        for i, x in enumerate(ours):
            if i >= len(out):
                out.append('')
            out[i] = out[i] or ('dtor' if '~' in x['name'] else re.sub(r'\W+', '_', x['name']))
        self.tables[name] = [f'v{8 * i:x}_{x}' for i, x in enumerate(out)]
        return self.tables[name]

    def write_types(self, path):
        """types.tsv for Draft.java. Asking for one type brings up more of them: until there are no new ones."""
        c = self.cxx
        self.tables = {}
        self.g.entry_of = {v: k for k, v in self.g.addr.items() if k.startswith('_ZTV')}
        self.vt = {}
        for s, at in self.g.addr.items():
            if s.startswith('_ZTV'):
                self.vt.setdefault(c.canon(self.symbol_class(s)), at)
        for name in list(c.records):
            if '(' not in name and 'lambda' not in name:
                self.word(name)
        lines, done = [], set()
        while len(done) < len(self.ids):
            for name in list(self.ids):
                if name in done:
                    continue
                done.add(name)
                w = self.ids[name]
                if name.startswith(PROPERTIES):
                    lines += [f'S\t{w}\t16', 'F\t0\tbool\tmOwns', f'F\t8\t{self.word(name[len(PROPERTIES) + 1:-1])}*\tmPtr']
                    continue
                known = name in c.records and c.sizes.get(name)
                table = name in self.vt or known and any(x[1] == 'vptr' and x[0] == 0 for x in self.fields(name))
                lines.append(f'S\t{w}\t{c.sizes[name] if known else 0x1000 if table else 0}')
                if table:
                    lines.append(f'V\tV{w[1:]}\t{";".join(self.slots(name))}')
                used = set()
                for off, t, field, owner in sorted(self.fields(name), key=lambda x: x[0]) if known else [(0, 'vptr', 'vt', name)] if table else []:
                    ty = (f'V{w[1:]}*' if table and off == 0 else 'void*') if t == 'vptr' else self.type(t, owner)
                    if off not in used and ty:
                        used.add(off)
                        lines.append(f'F\t{off}\t{ty}\t{field}')
        with open(path, 'w', encoding='utf-8') as f:
            f.write('\n'.join(lines) + '\n')

    def symbol_class(self, s):
        """The class of a table's symbol, by the names of the functions in it or c++filt."""
        if not hasattr(self, '_vtnames'):
            from worklist import CXXFILT
            all_ = sorted(x for x in self.g.addr if x.startswith('_ZTV'))
            out = subprocess.run([CXXFILT], input='\n'.join(all_), capture_output=True, text=True).stdout.splitlines()
            self._vtnames = {a: b.removeprefix('vtable for ') for a, b in zip(all_, out)}
        return self._vtnames[s]

    # -- functions
    def signature(self, at):
        """How to declare one of the game's functions: (result, class of this, parameters), '?' for a result we can't know."""
        names = [n for a in self.g.names[at] for n in (a, sibling(a), a.replace('D0Ev', 'D1Ev'))]
        known = next((self.cxx.fns[n] for n in names if n in self.cxx.fns), None)
        c = self.cxx
        if known:
            cls = known['cls']
            this = '' if known['static'] or not cls else self.type(cls)
            if known['ctor']:
                ret = 'void'
            else:
                t = strip_cv(known['ret'])
                full = t if t.endswith(('*', '&', ')')) or t in PLAIN else c.resolve(t, cls)
                ret = self.type(t, cls) or 'ulong'
                if full in c.records and not (c.classes.get(full, {}).get('trivial') and (c.sizes[full] <= 16 or c.floats(full)[0])):
                    ret = 'by address ' + ret
            return ret, this or '', self.parameters(known['params'], cls)
        t = self.names.get(self.g.entry[at], '')
        head, params, const = split_name(t)
        if params is None:
            return '?', '', ''
        cls, _, last = head.rpartition('::')
        short = re.sub(r'<.*', '', cls).split('::')[-1]
        static = not const and not re.match(r'[CIST][A-Z]', short) or not cls
        tor = '~' in last or last == short
        return 'void' if tor else self.guess(at), '' if static and not tor else self.type(c.canon(cls)) or '', self.parameters(params, cls)

    def parameters(self, params, cls):
        out = []
        for p in params:
            t = self.type(p, cls)
            s = strip_cv(p)
            full = s if s.endswith(('*', '&', ')')) or s in PLAIN else self.cxx.resolve(s, cls)
            if t and full in self.cxx.classes and not self.cxx.classes[full].get('trivial'):
                t += '*'                    # a class with a copy constructor goes by address
            if t != 'void':
                out.append(t or 'ulong')
        return ';'.join(out)

    def guess(self, at):
        """What a function without a declaration returns, from its instructions: nobody else says."""
        from check import MD
        size, kind = self.g.size[self.g.entry[at]], 'ulong'
        wrote = False
        for i in MD.disasm(self.g.image[at:at + size], at):
            o, ops = i.op_str, i.op_str.split(', ')
            if not wrote:
                if ops[0] in ('x8', 'w8') and not i.mnemonic.startswith('st') and not re.search(r'\bx8\b', o[2:]):
                    wrote = True
                elif re.search(r'\bx8\b', o):
                    return 'by address ulong'
            if i.mnemonic == 'bl':
                kind = 'ulong'
            elif not i.mnemonic.startswith(('st', 'cmp', 'fcmp', 'cb', 'tb')):
                if re.fullmatch(r's0', ops[0]):
                    kind = 'float'
                elif ops[0] in ('x0', 'w0'):
                    kind = 'ulong'
        return kind

    def decompile(self, wanted, chunk=400):
        """{address: C with plain words} of some functions."""
        wanted = [a for a in wanted if a in self.g.entry]
        out = {}
        with Slot() as slot:
            self.write_types(os.path.join(slot.dir, 'types.tsv'))
            for i in range(0, len(wanted), chunk):
                out.update(self.some(slot, wanted[i:i + chunk]))
        return out

    def some(self, slot, wanted):
        g, need = self.g, set(wanted)
        for a in wanted:
            for i, (w,) in enumerate(struct.iter_unpack('<I', g.image[a:a + g.size[g.entry[a]] // 4 * 4])):
                if w & 0x7C000000 == 0x14000000:
                    t = a + 4 * i + ((w & 0x3FFFFFF) - ((w & 0x2000000) << 1)) * 4
                    if t in g.entry:
                        need.add(t)
        job = os.path.join(slot.dir, 'job.tsv')
        with open(job, 'w', encoding='utf-8') as f:
            for a in sorted(need):
                ret, this, params = self.signature(a)
                f.write(f'F\t{a:#x}\tF{a:x}\t{ret}\t{this}\t{params}\n')
            for s, v in g.addr.items():
                if v not in g.entry and v >= g.text[1] and not s.startswith('_ZTV'):
                    f.write(f'L\t{v:#x}\tD{v:x}\n')
            for a in wanted:
                f.write(f'D\t{a:#x}\n')
        slot.ghidra('-process', 'image.bin', '-noanalysis', '-readOnly', '-scriptPath', os.path.join(ROOT, 'tools', 'ghidra'),
                    '-postScript', 'Draft.java', slot.dir, job)
        with open(job + '.out', encoding='utf-8') as f:
            parts = re.split(r'^//==== (\d+)\n', f.read(), flags=re.M)
        return {int(a): t.strip('\n') for a, t in zip(parts[1::2], parts[2::2])}

    # -- for reading
    def variable(self, m):
        """A nameless variable of the game, with what it holds once the game has started."""
        at = int(m[1], 16)
        if at in self.g.names:
            n = min(self.g.names[at])
            return split_name(self.names.get(n, n))[0]
        v = self.g.started[at:at + 4]
        return f'D{at:x}/*={int.from_bytes(v, "little"):#x}*/' if len(v) == 4 else m[0]

    def readable(self, text):
        """The names that the plain words stand for."""
        text = re.sub(r'\b[TV](\d+_\w+)', lambda m: self.real.get('T' + m[1], m[0]) + ('::table' if m[0][0] == 'V' else ''), text)

        def function(m):
            head, params, _ = split_name(self.names.get(self.g.entry.get(int(m[1], 16), ''), m[0]))
            return head
        text = re.sub(r'\bF([0-9a-f]{4,})\b', function, text)
        text = re.sub(r'\bD([0-9a-f]{6,})\b', lambda m: self.names.get(min(self.g.names.get(int(m[1], 16), [m[0]])), m[0]), text)
        text = re.sub(r'\b\w*?(?:Ram0*|_D|DAT_0*)([0-9a-f]{7,8})\b', self.variable, text)
        text = re.sub(r'[ \t]*/\* WARNING:.*?\*/\n?', '', text)
        text = re.sub(r'^  (?!return)[\w:]+[ *]+(?:[a-z]*Var\d+|extraout_\w+);\n', '', text, flags=re.M)
        return re.sub(r'\n\s*\n+', '\n', text)


def suggestions(texts):
    """What the drafts say about places a header still has as raw bytes: (offset, type) with how often, for the members of this."""
    seen = collections.defaultdict(collections.Counter)
    for text in texts:
        for m in re.finditer(r'(\*?)\(([\w:][\w:<>, *&]*?) ?\*\)\s*\(?&?(?:this->)(?:x([0-9a-f]+)_|field_0x([0-9a-f]+))(?: \+ (0x[0-9a-f]+|\d+))?', text):
            direct, t, at, field, more = m.groups()
            at = int(at or field, 16) + int(more or '0', 0)
            if t not in ('undefined', 'char') or direct:
                seen[at][t if direct else t + ' (its address is passed)'] += 1
        for m in re.finditer(r'this->x([0-9a-f]+)_\[(0x[0-9a-f]+|\d+)\]', text):
            seen[int(m[1], 16) + int(m[2], 0)]['bool or char'] += 1
    out = []
    last = None
    for at in sorted(seen):
        kinds = seen[at].most_common(4)
        if last is not None and at == last + 1 and kinds == [('bool or char', seen[at]['bool or char'])]:
            last = at                           # the next byte of something set to zero byte by byte
            continue
        last = at
        out.append(f'//   {at:#x}: ' + ', '.join(f'{t} {n}x' for t, n in kinds))
    return out


def split_name(t):
    """A demangled function as its name, parameters (None: not a function) and whether it's const."""
    t = t.replace('(anonymous namespace)', 'anon')
    const = t.endswith(' const')
    t = t.removesuffix(' const')
    if not t.endswith(')'):
        return t, None, const
    depth = 0
    for i in range(len(t) - 1, -1, -1):
        depth += (t[i] == ')') - (t[i] == '(')
        if not depth:
            break
    head, inside = t[:i], t[i + 1:-1]
    if '<' in head and 'operator' not in head:      # a template's name starts with the type of its result
        depth = cut = 0
        for j, ch in enumerate(head):
            depth += (ch == '<') - (ch == '>')
            if ch == ' ' and not depth:
                cut = j + 1
        head = head[cut:]
    out, depth = [''], 0
    for ch in inside:
        depth += (ch in '<(') - (ch in '>)')
        if ch == ',' and not depth:
            out.append('')
        else:
            out[-1] += ch
    return head, [x.strip() for x in out if x.strip()], const


class Slot:
    """A copy of the Ghidra project for one process."""
    def __enter__(self):
        while True:
            for i in range(SLOTS):
                self.dir = os.path.join(DIR, f'slot{i}')
                os.makedirs(self.dir, exist_ok=True)
                self.lock = Lock(os.path.join(self.dir, 'lock'))
                if self.lock.take():
                    self.prepare()
                    return self
            time.sleep(1)

    def __exit__(self, *a):
        self.lock.__exit__(*a)

    def prepare(self):
        with open(os.path.join(ROOT, 'build', 'ghidra.txt'), encoding='utf-8') as f:
            self.home, self.jdk = f.read().split('\n')[:2]
        if os.path.exists(os.path.join(self.dir, 'mpr.gpr')):
            return
        first = os.path.join(DIR, 'first')
        with Lock(os.path.join(DIR, 'first.lock')):
            if not os.path.exists(os.path.join(first, 'mpr.gpr')):
                os.makedirs(first, exist_ok=True)
                g = Game.load()
                with open(os.path.join(first, 'image.bin'), 'wb') as f:
                    f.write(g.image[:g.bss])
                self.ghidra('-import', os.path.join(first, 'image.bin'), '-loader', 'BinaryLoader', '-processor', 'AARCH64:LE:64:v8A', '-noanalysis',
                            '-scriptPath', os.path.join(ROOT, 'tools', 'ghidra'), '-postScript', 'DraftSetup.java', folder=first)
        for n in ('mpr.gpr', 'mpr.rep'):
            a, b = os.path.join(first, n), os.path.join(self.dir, n)
            shutil.copytree(a, b) if os.path.isdir(a) else shutil.copy(a, b)

    def ghidra(self, *args, folder=None):
        p = subprocess.run(['cmd', '/c', os.path.join(self.home, 'support', 'analyzeHeadless.bat'), folder or self.dir, 'mpr', *args],
                           env=dict(os.environ, JAVA_HOME=self.jdk), capture_output=True, text=True, errors='replace')
        for line in (p.stdout + p.stderr).splitlines():
            if re.search(r'Exception|ERROR|error:', line):
                print(line[:300], file=sys.stderr)


def proven(g):
    """The functions the last full check proved."""
    path = os.path.join(ROOT, 'build', 'report.json')
    if not os.path.exists(path):
        return set()
    with open(path, encoding='utf-8') as f:
        return {g.addr[r[0]] for rows in json.load(f).values() for r in rows if r[2] in GOOD and r[0] in g.addr}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cls', nargs='*')
    ap.add_argument('-f', default='', help='only functions whose name matches this')
    ap.add_argument('-a', action='store_true', help='those already proven too')
    ap.add_argument('-t', action='store_true', help='read the headers again')
    a = ap.parse_args()
    if a.t and os.path.exists(os.path.join(DIR, 'types.pickle')):
        os.remove(os.path.join(DIR, 'types.pickle'))
    short = {re.sub(r'<.*', '', x).split('::')[-1] for x in a.cls}
    c = types([h for h in headers() if h.split('/')[-1].rsplit('.', 1)[0] in short])
    d = Drafts(c)
    g, done = d.g, set() if a.a else proven(d.g)
    by = collections.defaultdict(list)
    for at, s in sorted(g.entry.items()):
        head = split_name(d.names.get(s, s))[0]
        cls = head.rpartition('::')[0]
        if at not in done and any(cls == x or cls.startswith(x + '<') for x in a.cls) and re.search(a.f, head):
            by[cls].append(at)
    if not by:
        print('nothing left with that name' if a.cls else 'headers read; clashing with others and left out: ' + ' '.join(getattr(c, 'left_out', [])))
        return
    text = d.decompile([x for v in by.values() for x in v])
    os.makedirs(os.path.join(DIR, 'out'), exist_ok=True)
    for cls, v in by.items():
        path = os.path.join(DIR, 'out', re.sub(r'\W+', '_', cls) + '.c')
        body = {at: d.readable(text.get(at, 'missing')) for at in v}
        with open(path, 'w', encoding='utf-8') as f:
            raw = suggestions(body.values())
            if raw:
                f.write('// Places of this that the header has as raw bytes, and how these functions use them:\n' + '\n'.join(raw) + '\n')
            for at in v:
                f.write(f'//==== {d.names.get(g.entry[at], g.entry[at])}, {g.size[g.entry[at]]} bytes at {at:#x}\n{body[at]}\n')
        print(f'{len(v)} functions in {os.path.relpath(path, ROOT)}')


if __name__ == '__main__':
    main()
