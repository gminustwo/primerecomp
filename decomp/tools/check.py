"""Compile the decompiled units and check every function against the original game.

  check.py                          all units, in parallel
  check.py CAABox                   units whose path contains the text
  check.py CAABox --fn GetPoint     only functions whose symbol contains the text ('A|B': either)
  check.py CAABox --diff GetPoint   also write both versions' instructions to build/diff/

Each function gets one grade:
  exact       the same instructions, constants and call targets
  equivalent  other instructions, but the same results, memory and calls in every emulated run
  mocked      the same, with the calls both versions make logged and answered with made-up results
  partial     no difference found, but the runs reached less than 3/4 of the game's code
              Code that never runs (a vector's growth right behind its reserve) counts as reached when both versions, made to
              go there by changing the same branch in both, do the same: the row says how many stretches were entered by force.
  untested    can't be run (the reason follows)
  WRONG       a run differed: the C++ is not what the game does
Constant data and virtual tables with names are compared too.
"""
import argparse
import bisect
import concurrent.futures as cf
import copy
import ctypes
import difflib
import dis
import functools
import gc
import hashlib
import multiprocessing
import threading
import inspect
import json
import os
import pickle
import re
import struct
import subprocess
import sys
import time
import traceback

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402

from bench import ATEXIT, FILES_OWN, GROWS, OURS, PAGE, STUBS, Bench  # noqa: E402
from cxx import Cxx, strip_cv  # noqa: E402
from nso import Nso  # noqa: E402
import second  # noqa: E402
import shapes  # noqa: E402
import startup  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CLANG = os.environ.get('CLANG', 'C:/msys64/ucrt64/bin/clang.exe')
FLAGS = ('--target=aarch64-none-elf -mcpu=cortex-a57 -std=c++17 -ffreestanding -nostdinc++ -fno-exceptions '
         '-fno-rtti -ffp-contract=off -fno-math-errno -fno-lifetime-dse -ffunction-sections -fno-stack-protector '
         '-fno-strict-aliasing -fno-slp-vectorize -fno-vectorize -fno-delete-null-pointer-checks -fno-aligned-allocation -mno-implicit-float '
         '-Wall -Wno-unused-private-field -Wno-invalid-offsetof').split()

# ---- ELF object -----------------------------------------------------------------------------------------------------
class Obj:
    """The parts of a relocatable AArch64 object the checks need."""

    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        shoff, = struct.unpack_from('<Q', d, 0x28)
        n, strndx = struct.unpack_from('<HH', d, 0x3C)
        self.sec = []
        for i in range(n):
            name, typ, fl, _, off, size, link, info, align, _ = struct.unpack_from('<IIQQQQIIQQ', d, shoff + 64 * i)
            self.sec.append(dict(n=name, type=typ, flags=fl, off=off, size=size, link=link, info=info, align=max(align, 1)))
        st = self.sec[strndx]['off']
        for s in self.sec:
            s['name'] = self.cstr(st + s['n'])
        self.sym, self.rel = [], {}
        for s in self.sec:
            if s['type'] == 2:
                strs = self.sec[s['link']]['off']
                for o in range(s['off'], s['off'] + s['size'], 24):
                    nm, info, _, shndx, val, size = struct.unpack_from('<IBBHQQ', d, o)
                    self.sym.append((self.cstr(strs + nm), info, shndx, val, size))
        for s in self.sec:
            if s['type'] == 4:
                self.rel[s['info']] = [(o, i & 0xFFFFFFFF, i >> 32, a) for o, i, a in
                                       struct.iter_unpack('<QQq', d[s['off']:s['off'] + s['size']])]
        # lay the loaded sections out after one another
        at = OURS
        for s in self.sec:
            if s['flags'] & 2:
                at = (at + s['align'] - 1) & -s['align']
                s['addr'] = at
                at += s['size']
        self.end = at

    def cstr(self, o):
        return self.d[o:self.d.index(b'\0', o)].decode()

    def name_at(self, v):
        """The named symbol at an address of the linked object."""
        if not hasattr(self, '_at'):
            self._at = {self.sec[sh]['addr'] + val: n for n, i, sh, val, _ in self.sym
                        if n and i >> 4 and 0 < sh < 0xFF00 and 'addr' in self.sec[sh]}
        return self._at.get(v, '')

    def objects(self, own=()):
        return {n: (sh, v, s) for n, i, sh, v, s in self.sym
                if i & 15 == 1 and (i >> 4 or n in own) and 0 < sh < 0xFF00 and self.sec[sh]['type'] != 8}

    def is_text(self, v):
        """Whether an address is in a section of zero-terminated texts."""
        return any('addr' in s and s['flags'] & 0x20 and s['addr'] <= v < s['addr'] + s['size'] for s in self.sec)

    def weak(self, name):
        return any(n == name and i >> 4 == 2 for n, i, _, _, _ in self.sym)

    def functions(self, own=()):
        """Those with a name others can see, and of the file's own the given ones."""
        return {n: (sh, v, s) for n, i, sh, v, s in self.sym if i & 15 == 2 and sh and (i >> 4 or n in own)}

    def link(self, game, stub=None):
        """The object's image with relocations applied; symbols it lacks come from the game."""
        out = bytearray(self.end - OURS)
        for s in self.sec:
            if 'addr' in s and s['type'] != 8:
                out[s['addr'] - OURS:s['addr'] - OURS + s['size']] = self.d[s['off']:s['off'] + s['size']]
        missing = set()
        for idx, rels in self.rel.items():
            if 'addr' not in self.sec[idx]:
                continue
            for off, typ, si, add in rels:
                name, info, sh, val, _ = self.sym[si]
                # named data is the game's own, so that both versions share it; so are addresses of functions
                called = info & 15 == 2 and typ in (282, 283)
                if name not in game.addr and info & 15 == 2 and not called:
                    name = sibling(name)            # in tables: the game may have kept the other name of the same code
                if name in game.addr and info & 15 in (1, 2) and not called:
                    t = game.addr[name]
                elif sh:
                    t = self.sec[sh]['addr'] + val
                elif name in game.addr:
                    t = game.addr[name]
                elif sibling(name) in game.addr:    # without virtual bases both constructors, or destructors, are the same code
                    t = game.addr[sibling(name)]
                elif stub:
                    if name not in game.import_names and name not in ('__cxa_atexit', '__dso_handle'):
                        missing.add(name)
                    t = stub(name)
                else:
                    continue
                self.patch(out, self.sec[idx]['addr'] + off, typ, t + add)
        return bytes(out), missing

    @staticmethod
    def patch(out, p, typ, t):
        o = p - OURS
        if typ == 257:
            struct.pack_into('<Q', out, o, t)
            return
        if typ in (260, 261):
            struct.pack_into('<i', out, o, t - p)
            return
        w, = struct.unpack_from('<I', out, o)
        if typ in (282, 283):
            w |= ((t - p) >> 2) & 0x3FFFFFF
        elif typ in (275, 276):
            v = (t >> 12) - (p >> 12)
            w |= (v & 3) << 29 | ((v >> 2) & 0x7FFFF) << 5
        elif typ == 274:
            v = t - p
            w |= (v & 3) << 29 | ((v >> 2) & 0x7FFFF) << 5
        elif typ in (277, 278, 284, 285, 286, 299):
            w |= ((t & 0xFFF) >> {277: 0, 278: 0, 284: 1, 285: 2, 286: 3, 299: 4}[typ]) << 10
        else:
            raise ValueError(f'relocation type {typ}')
        struct.pack_into('<I', out, o, w)


# ---- the game -------------------------------------------------------------------------------------------------------
def move(new, path):
    """Put a finished file in its place. Windows refuses while another check reads the old one, which takes a moment."""
    for i in range(200):
        try:
            return os.replace(new, path)
        except PermissionError:
            if i == 199:
                raise
            time.sleep(0.1)


def discard(path):
    """Delete a file of this check's own. The virus scanner may hold it for a moment; one that stays is no reason to fail."""
    for _ in range(50):
        try:
            return os.remove(path)
        except FileNotFoundError:
            return
        except PermissionError:
            time.sleep(0.1)


def asked(only, name):
    """Whether --fn asks for a function: its symbol contains the text, or one of several with | between them."""
    return any(x in name for x in only.split('|'))


class Game:
    def __init__(self):
        n = Nso(os.path.join(ROOT, 'orig', 'main'))
        self.addr, self.size, self.text = {}, {}, n.text
        for name, info, sh, v, s in n.syms:
            if sh and name:
                self.addr[name] = v
                self.size[name] = s
        self.names, self.entry, self.private = {}, {}, set()
        for name, v in self.addr.items():
            self.names.setdefault(v, []).append(name)
        for name, info, sh, v, s in n.syms:
            if sh and info & 15 == 2 and s:
                self.entry[v] = min(self.names[v])
        self.spans = sorted((v, s) for name, info, sh, v, s in n.syms if sh and info & 15 == 1 and s)
        self.plt = max(self.entry)
        self.bss = n.data[0] + n.data[1]
        self.import_names = {x[0] for x in n.syms if x[0] and not x[2]}
        self.imports = [(off, n.syms[si][0]) for off, typ, si, _ in n.relocs if typ in (257, 1025, 1026) and not n.syms[si][2]]
        img = bytearray(n.image)
        for off, typ, si, add in n.relocs:
            if typ == 1027:
                struct.pack_into('<Q', img, off, add)
            elif typ in (257, 1025, 1026) and n.syms[si][2]:
                struct.pack_into('<Q', img, off, n.syms[si][3] + add)
        self.image = self.started = bytes(img) + bytes(-len(img) % PAGE)

    def named(self, at):
        """Whether an address of the game's data belongs to a named variable."""
        i = bisect.bisect_right(self.spans, (at + 7, 1 << 60)) - 1
        return i >= 0 and at < self.spans[i][0] + self.spans[i][1]

    @staticmethod
    def load():
        """The parsed game, kept in build/ because reading its symbols takes a while."""
        src, kept = os.path.join(ROOT, 'orig', 'main'), os.path.join(ROOT, 'build', 'game.pickle')
        st = os.stat(src)
        stamp = (st.st_size, st.st_mtime_ns, inspect.getsource(Game))
        try:
            with open(kept, 'rb') as f:
                was, kept_fields = pickle.load(f)
            if was == stamp:
                g = Game.__new__(Game)
                g.__dict__ = kept_fields
                return g
        except (OSError, ValueError, EOFError, pickle.PickleError, AttributeError):
            pass
        g = Game()
        tmp = f'{kept}.{os.getpid()}'
        with open(tmp, 'wb') as f:
            pickle.dump((stamp, g.__dict__), f, pickle.HIGHEST_PROTOCOL)
        move(tmp, kept)
        return g


MD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
MD.detail = False


def same_data(a, b, o):
    """Whether two variables hold the same. A pointer to a text without a name may lead to another copy of it, and one to a
    function that only jumps to another may lead there at once, which clang does when it sees both."""
    if len(a) != len(b) or len(a) % 8 or a == b:
        return a == b
    g = game().image

    def text(img, at):
        return img[at:img.index(b'\0', at)]

    def leads(p):
        for _ in range(4):
            i, = struct.unpack_from('<I', g, p) if p % 4 == 0 and 0 < p < sum(game().text) - 4 else (0,)
            if i >> 26 != 5:
                break
            p += ((i & 0x3FFFFFF ^ 0x2000000) - 0x2000000) * 4
        return p
    for (p,), (q,) in zip(struct.iter_unpack('<Q', a), struct.iter_unpack('<Q', b)):
        if p != q and leads(p) != q and not (o.is_text(q) and 0 < p < len(g) and text(g, p) == text(o.linked, q - OURS)):
            return False
    return True


def listing(code, addr, image_at):
    """Instructions with addresses replaced by what they mean, so two layouts can be compared."""
    out, page = [], {}
    end = addr + len(code)
    # where nothing may ever get, the game's compiler put a trap that ours writes in another way (and nobody can decode)
    words = [0xD4200020 if w == 0xE7FFDEFE else w for w, in struct.iter_unpack('<I', code)]
    for i in MD.disasm(struct.pack(f'<{len(words)}I', *words), addr):
        m, ops = i.mnemonic, i.op_str
        if '#0x' in ops or '#' in ops:
            head, _, imm = ops.rpartition('#')
            if m == 'adrp':
                page[ops.split(',')[0]] = int(imm, 16)
                ops = head + 'PAGE'
            elif m in ('b', 'bl', 'cbz', 'cbnz', 'tbz', 'tbnz', 'adr') or m.startswith('b.'):
                t = int(imm, 16)
                ops = head + (f'.{t - addr:+#x}' if addr <= t < end else image_at(t, True))
        parts = ops.replace('[', '').replace(']', '').split(', ')
        base = parts[1] if len(parts) > 1 else ''
        if base in page and m in ('add', 'ldr', 'ldrb', 'ldrsw', 'ldrh'):
            off = int(parts[2].strip('#!'), 0) if len(parts) > 2 and parts[2].startswith('#') else 0
            ops = f'{parts[0]}, {image_at(page[base] + off, False)}'
            if m == 'add':
                page.pop(base, None)
        out.append((m, ops))
    return out


# ---- one unit --------------------------------------------------------------------------------------------------------
_game = None


def game():
    global _game
    if _game is None:
        _game = Game.load()
        _game.started = startup.with_words(_game.image, startup.of_game(_game))     # its constants are only there after the start
    return _game


class LazyBench:
    """The emulator, made when first needed."""

    def __init__(self, *args):
        self.args, self.made = args, None

    def __call__(self):
        if not self.made:
            gc.collect()        # the last unit's emulator, 200 MB, goes only now
            g, o, cxx, rules, variables, blocks = self.args
            b = Bench(g, o, bytes(o.end - OURS), cxx, rules)
            ours, _ = o.link(g, lambda n: b.stub(n, None))
            b.set_ours(ours)
            b.globals = variables
            b.most = blocks or b.most
            b.guards = sorted(g.addr[n] for n, *_ in set(o.sym) if n.startswith('_ZGV') and n in g.addr)
            self.start(b, g, o, ours)
            self.made = b
        return self.made

    @staticmethod
    def start(b, g, o, ours):
        """Run our startup functions. The unit's own named variables are kept to be compared, then both versions share the game's."""
        own = {n: (g.addr[n], size) for n, _, _, size in zeroed(o, g.private) if n in g.addr}
        for at, size in own.values():
            b.u.mem_write(at, bytes(size))
        now, b.failed = startup.run(b, startup.functions_of_unit(o, ours), True)
        b.own = {n: bytes(b.u.mem_read(at, size)) for n, (at, size) in own.items()}
        for n, sh, v, size in zeroed(o, g.private):        # clang addresses neighbors from one base, which leads to our own copy
            here = bytes(b.u.mem_read(o.sec[sh]['addr'] + v, size))
            if n in own and any(here):
                b.own[n] = here
        for n, sh, v, size in zeroed(o, g.private):        # or from a neighbor's place in the game, which has them in another order
            want = g.started[g.addr[n]:g.addr[n] + size] if n in own else b.own.get(n)
            for m, s, w, _ in zeroed(o, g.private) if n in own and b.own[n] != want else ():
                p = g.addr.get(m, 0) + v - w
                if s == sh and m in own and any(a in now for a in range(p & -8, p + size, 8)) and bytes(b.u.mem_read(p, size)) == want:
                    b.own[n] = want
        for at in {a & -PAGE for a in now if a < OURS} | {p for at, size in own.values() for p in range(at & -PAGE, at + size, PAGE)}:
            b.u.mem_write(at, b.img[at:at + PAGE])
        b.set_ours(startup.with_words(ours, {at - OURS: v for at, v in now.items() if at >= OURS}))

    def used(self):
        """The containers whose builders the grades depend on."""
        return self.made.filled if self.made else set()


def zeroed(o, private=()):
    """(name, section, offset, size) of the object's variables that hold nothing before the start: the named ones and these private ones."""
    return [(n, sh, v, size) for n, i, sh, v, size in o.sym
            if i & 15 == 1 and (i >> 4 or n in private) and 0 < sh < 0xFF00 and o.sec[sh]['type'] == 8 and size]


def nobodys(o, g):
    """The file's own functions whose address goes somewhere, a table say, and that no sidecar gives a place in the game: no row is about them."""
    of = {(sh, v): n for n, i, sh, v, _ in o.sym if i == 2 and 0 < sh < 0xFF00 and n not in g.addr and not n.startswith(('_GLOBAL_', '__cxx_global'))}
    return sorted({of[to] for idx, rels in o.rel.items() if 'addr' in o.sec[idx] for _, typ, si, add in rels
                   for to in [(o.sym[si][2], o.sym[si][3] + add)] if typ not in (282, 283) and to in of} - {n for n in of.values() if re.search('D[012]Ev$', n)})


def sibling(name):
    """A constructor's or destructor's other symbol: the game often keeps only one of the two."""
    return re.sub(r'([CD])([12])E', lambda m: f'{m[1]}{3 - int(m[2])}E', name)


def both_names(rows):
    """A report's rows, with one more for the other symbol of a constructor or destructor when both name the same code of the game."""
    g, have = game(), {r[0] for r in rows}
    other = [(sibling(r[0]), r) for r in rows if r[1]]
    return rows + [[n, r[1], r[2], f'the same code as {r[0]}'] for n, r in other if n not in have and n in g.addr and g.addr[n] == g.addr.get(r[0])]


def look(unit, conf, only, effort, fresh, save):
    """A first look at a unit: (the compiler's words, what to keep its grades by, the rows that still hold, the containers they used,
    what is left to check, which functions need more time, how much they had). Leaves the object there for the check when there is something left."""
    g, (runs, seconds) = game(), effort
    key = fingerprint(unit, conf, runs)
    was = kept_grades(unit)
    longer = was.get('long', {}) if was else {}
    if was and 'seconds' not in was and (time_given(was, conf, runs) or 0) > 3:         # as they were kept until Dec 30
        longer = {r[0]: time_given(was, conf, runs) for r in was['rows'] if r[2] == 'WRONG'}
    was = None if fresh else was
    code = was['code'] if was and was['key'] == key and 'code' in was and was.get('names') == NAMES else None
    compiled = code is None
    if compiled:
        err, path, _ = compile_unit(unit, conf)
        if err:
            return err, None, {}, set(), [], {}, None
        code = code_of(Obj(path), conf, g)
    settings, given = settings_of(conf, runs), time_given(was, conf, runs) if was else None
    kept, used = {}, set()
    if given is not None and all(shape_hash(n) == h for n, h in was['shapes'].items()):
        used = set(was['shapes'])
        kept = {r[0]: tuple(r) for r in was['rows'] if r[2] in GOOD + ('exact data',) and not outdated(r, was.get('rules', 1)) and r[0] in code
                and max(given, was.get('each', {}).get(r[0], 0)) >= seconds
                and (was['key'] == key or was.get('code', {}).get(r[0]) == code[r[0]])}
    # a constructor's two names, or two functions the linker made one, are the same code twice and get one row
    done = {(g.addr.get(n), code[n]) for n in kept}
    left, first = [], set()
    for n in code:
        same = g.addr.get(n) or n, code[n]
        if n not in kept and asked(only, n) and same not in done | first:
            left.append(n)
            first.add(same)
    this = {'key': key, 'settings': settings, 'code': code, 'names': NAMES}
    if not left and compiled:
        if save:
            keep_grades(unit, this, list(kept.values()), used, seconds, longer, given)
        discard(path)
    elif left and not compiled:
        err = compile_unit(unit, conf)[0]
        if err:
            return err, None, {}, set(), [], {}, None
    return '', this, kept, used, left, longer, given


def code_of(o, conf, g):
    """{name: a fingerprint of its code or contents and of everything of this file that it leads to} for each function and variable a
    row can be about. Headers change all the time without changing what a file compiles to."""
    raw, leads = {}, {}
    own = {**conf.get('statics', {}), **conf.get('functions', {})}

    def content(at):
        x = o.sec[at]
        return o.d[x['off']:x['off'] + x['size']] if x['type'] != 8 else b''

    for i, x in enumerate(o.sec):
        if not x['flags'] & 2:
            continue
        leads[i], text = set(), [x['type'], x['flags'], x['size'], content(i)]
        for off, typ, si, add in o.rel.get(i, ()):
            name, info, sh, val, _ = o.sym[si]
            called = info & 15 == 2 and typ in (282, 283)
            if not sh or (name in g.addr or name in own) and info & 15 in (1, 2) and not called:
                text.append((off, typ, add, name))              # the game's own, or outside
            elif o.sec[sh]['flags'] & 0x30 == 0x30:             # a text among others
                text.append((off, typ, content(sh)[val + add:].split(b'\0')[0]))
            elif o.sec[sh]['flags'] & 0x10:                     # a number among others
                text.append((off, typ, content(sh)[val + add & -16:][:32], val + add & 15))
            else:
                text.append((off, typ, val + add))
                leads[i].add(sh)
        raw[i] = hashlib.sha256(repr(text).encode()).digest()
    starts = [i for i in raw if o.sec[i]['name'].startswith(('.init_array', '.ctors'))]

    @functools.lru_cache(None)
    def whole(i):
        todo, seen = [i], set()
        while todo:
            n = todo.pop()
            if n not in seen:
                seen.add(n)
                todo += leads[n]
                if o.sec[n]['flags'] & 1 and n != i:            # what the startup functions write there counts too
                    todo += starts
        return hashlib.sha256(raw[i] + b''.join(sorted(raw[n] for n in seen))).hexdigest()

    out = {}
    for n, (sh, v, _) in o.functions(conf.get('functions', {})).items():
        if n in g.addr or n in own or not o.weak(n) and sibling(n) not in g.addr:
            out[n] = f'{whole(sh)}:{v}'
    statics = {n: int(at, 0) for n, at in conf.get('statics', {}).items()}
    for n, (sh, v, size) in o.objects(statics).items():
        if statics.get(n, g.addr.get(n, g.bss)) < g.bss:
            out[n] = f'{whole(sh)}:{v}:{size}'
    for n, sh, v, size in zeroed(o, statics):
        if n in g.addr or n in statics:
            out[n] = ':'.join([*(whole(x) for x in starts), str(size)])
    return out


def split(unit, conf, only, kept):
    """Read a unit's declarations and say in how many parts to check it."""
    g = game()
    obj, flags, err = object_of(unit), flags_of(conf), ''
    if not os.path.exists(obj):
        err, obj, flags = compile_unit(unit, conf)
    if err:
        return 0, err
    fns = Obj(obj).functions(conf.get('functions', {}))
    known = [f for f in fns if f in g.addr or f in conf.get('functions', {})]
    todo = [f for f in known if asked(only, f) and f not in kept]

    def declared(f):
        return any(alt in cxx.fns for n in g.names.get(g.addr.get(f), [f]) for alt in (n, re.sub('([CD])[02]E', r'\g<1>1E', n)))

    # templates that only a function's body makes, constructors nobody wrote and lambdas show up only with the bodies, which take longer
    cxx = Cxx(CLANG, flags, source(unit), any(re.search('ENK?Ul|EUl', f) for f in fns))
    if todo and not cxx.bodies and not all(declared(f) or f.startswith(('_GLOBAL_', '_ZThn')) for f in known):      # all of them: the ones to check call the others
        cxx = Cxx(CLANG, flags, source(unit), True)
    for f in todo:          # asked for once, not by every worker
        for sig in [cxx.fns[n] for n in g.names.get(g.addr.get(f), [f]) if n in cxx.fns][:1]:
            for t in sig['params']:
                if t.rstrip().endswith(('*', '&')) and '(' not in t:
                    cxx.pointed(strip_cv(t)[:-1].removesuffix('&'), sig['cls'])
    with open(obj + '.types', 'wb') as f:
        pickle.dump(cxx, f, pickle.HIGHEST_PROTOCOL)
    return max(1, min(24, (len(todo) + 7) // 8)), ''


# ---- grades that still hold

# When this check began. Its workers get it from the environment.
STARTED = float(os.environ.setdefault('MPR_STARTED', str(time.time())))
def code_words(x, found, doc=None):
    """What a piece of shapes.py is, for a fingerprint: its compiled code without docstrings, comments and places. The functions and
    builders it uses are added to `found`."""
    if inspect.isfunction(x):
        inner = [c.cell_contents for c in x.__closure__ or ()] + [getattr(x, '__wrapped__', None), x.__defaults__, x.__kwdefaults__]
        return [code_words(x.__code__, found, x.__doc__), [code_words(y, found) for y in inner]]
    if inspect.iscode(x):
        names = sorted({i.argval for i in dis.get_instructions(x) if i.opname in ('LOAD_GLOBAL', 'LOAD_NAME')} & set(vars(shapes)))
        by_name = [k for k in x.co_consts if isinstance(k, str)] if {'SHAPES', 'CALLS'} & set(names) else []
        found.update(k for k in by_name if k in shapes.SHAPES or k in shapes.CALLS)
        values = []
        for n in names:
            v = vars(shapes)[n]
            if inspect.isfunction(v) and v.__module__ == 'shapes':
                found.add(n)
            elif n not in ('SHAPES', 'CALLS'):
                values.append((n, code_words(v, found)))
        body = [code_words(k, found) for k in x.co_consts[bool(doc) and x.co_consts[:1] == (doc,):]]
        return [x.co_code.hex(), x.co_names, x.co_varnames, body, values]
    if isinstance(x, dict):
        return [(repr(k), code_words(v, found)) for k, v in x.items()]
    if isinstance(x, (list, tuple)):
        return [code_words(y, found) for y in x]
    if isinstance(x, (set, frozenset)):
        return sorted(map(repr, x))
    return repr(x) if isinstance(x, (str, bytes, int, float, type(None), re.Pattern)) else type(x).__name__


@functools.lru_cache(None)
def piece(name):
    """The builders and the function of this name, and what they use themselves."""
    words, found = [], set()
    for f in (shapes.SHAPES.get(name), dict.get(shapes.CALLS, name.removeprefix('call ')), vars(shapes).get(name)):
        if inspect.isfunction(f):
            words.append((name, code_words(f, found)))
    return words, found


@functools.lru_cache(None)
def shape_hash(name):
    """A fingerprint of a container's builder in shapes.py and of everything there that it uses; '' when it has none."""
    parts, todo, seen = [], {name}, set()
    while todo:
        n = min(todo)
        todo.remove(n)
        seen.add(n)
        words, found = piece(n)
        parts += words
        todo |= found - seen
    return hashlib.sha256(repr(parts).encode()).hexdigest() if parts else ''


# The rules a grade was given by. Raise the number when a change to the checker makes it stricter, so that something proven might no
# longer be: then everything is checked again. A change that only proves more doesn't need it, because what isn't proven is
# tried again every time.
RULES = 1
# Which things code_of() names. Raise it when there are more: the units are compiled again, and what has no row yet is checked.
NAMES = 2


def game_stamp():
    st = os.stat(os.path.join(ROOT, 'orig', 'main'))
    return st.st_size, st.st_mtime_ns


TOOLS = RULES, game_stamp()


def fingerprint(unit, conf, runs):
    """The preprocessed source, the settings and the rules: with the same ones nothing can have changed."""
    p = subprocess.run([CLANG, *flags_of(conf), '-E', '-P', source(unit, conf)], capture_output=True)
    return hashlib.sha256(p.stdout + repr((TOOLS, sorted(conf.items()), runs)).encode()).hexdigest()


def settings_of(conf, runs):
    return hashlib.sha256(repr((TOOLS, sorted(conf.items()), runs)).encode()).hexdigest()


def time_given(was, conf, runs):
    """The most seconds each function had when these grades were made with the same settings; None with others."""
    if 'seconds' in was:
        return was['seconds'] if was.get('settings') == settings_of(conf, runs) else None
    return next((s for s in (3, 3.0, 5.0, 8.0, 10.0, 15.0, 20.0, 25.0, 30.0, 40.0, 60.0) if was.get('settings') == settings_of(conf, (runs, s))), None)


def grades_file(unit):
    return os.path.join(ROOT, 'build', 'grades', os.path.splitext(unit)[0] + '.json')


def kept_grades(unit):
    try:
        with open(grades_file(unit), encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return None


def outdated(row, rules):
    """Whether a kept grade says less than it would today. 2: runs with a value outside its enum are repeated with one inside, and stand-ins
    look at what they are handed over with &&. 3: and at both halves of a small class that comes in two registers."""
    return rules < 2 and 'outside its enum' in row[3] or rules < 3 and row[2] == 'mocked' or rules < 4 and row[2] in ('equivalent', 'mocked')


def keep_grades(unit, this, rows, used, seconds, longer, was_given=None):
    """`longer` has the functions that got more time than the rest. Those are the ones whose mistake only a longer run found, or that only
    a longer run could reach: every later check gives them that time too, and a shorter one never takes their grade away."""
    path = grades_file(unit)
    was = kept_grades(unit)
    if was and was.get('started', 0) > STARTED and any(was.get(k) != v for k, v in this.items()):
        return  # a check that began after this one looked at other source: a snapshot's, say, is older than the tree
    before = {r[0]: r for r in was['rows']} if was else {}
    known, out, each = {**longer, **(was or {}).get('long', {})}, [], {}
    for r in rows:
        n, old = r[0], before.get(r[0])
        had = max(seconds, longer.get(n, 0))
        if old and known.get(n, 0) > had and old[2] in ('WRONG', *GOOD) and was.get('code', {}).get(n) == this['code'].get(n):
            r = old
        elif seconds > 3 and (r[2] == 'WRONG' or old and r[2] in GOOD and old[2] in ('partial', 'untested', 'WRONG')):
            known[n] = min(max(known.get(n, 0), seconds), 40)
        if old and tuple(old) == tuple(r) and was.get('code', {}).get(n) == this['code'].get(n):       # a kept one, from a longer check perhaps
            had = max(had, was_given or 0, was.get('each', {}).get(n, 0))
        if had > seconds:
            each[n] = had
        out.append(r)
    rows = out
    known = {n: s for n, s in known.items() if n in this['code']}
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(f'{path}.{os.getpid()}', 'w', encoding='utf-8') as f:
        json.dump({**this, 'started': STARTED, 'rules': 4, 'seconds': seconds, 'each': each, 'long': known, 'shapes': {n: shape_hash(n) for n in sorted(used)}, 'rows': rows}, f)
    move(f'{path}.{os.getpid()}', path)


def source(unit, conf=None):
    """The file to compile. A bundle's is written here: many small units go through the compiler much faster together."""
    src = os.environ.get('MPR_SRC', os.path.join(ROOT, 'src'))
    if BUNDLED not in unit:
        return os.path.join(src, unit)
    path = os.path.join(ROOT, 'build', 'bundles', unit)
    if conf:
        text = ''.join(f'#include "{os.path.join(src, x)}"\n' for x in conf['bundle']).replace(os.sep, '/')
        if not os.path.exists(path) or open(path, encoding='utf-8').read() != text:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'w', encoding='utf-8') as f:
                f.write(text)
    return path


def flags_of(conf):
    language = [x for x in FLAGS if x not in ('-std=c++17', '-nostdinc++', '-fno-rtti', '-fno-aligned-allocation', '-Wall')] + ['-std=gnu89', '-w'] if conf.get('c') else FLAGS
    return language + ['-I', os.path.join(ROOT, 'include'), conf.get('opt', '-O3')] + conf.get('flags', [])


def object_of(unit, pid=None):
    return os.path.join(os.environ.get('MPR_OBJ', os.path.join(ROOT, 'build', 'obj')), os.path.splitext(unit)[0]) + f'.{pid or os.getppid()}.o'


def compile_unit(unit, conf):
    obj, flags = object_of(unit), flags_of(conf)
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    p = subprocess.run([CLANG, *flags, '-c', source(unit, conf), '-o', obj], capture_output=True, text=True)
    return (p.stderr if p.returncode else ''), obj, flags


@functools.lru_cache(None)
def imported(t):
    """What the game's jump at t, in the table of imports, leads to."""
    g = game()
    if t == ATEXIT:
        return 'import __cxa_atexit'
    adrp, ldr = struct.unpack_from('<II', g.image, t)
    slot = (t & ~0xFFF) + ((adrp >> 5 & 0x7FFFF) << 2 | adrp >> 29 & 3) * 0x1000 + (ldr >> 10 & 0xFFF) * 8
    name = dict(g.imports).get(slot)
    to, = struct.unpack_from('<Q', g.image, slot)
    return f'import {name}' if name else min(g.names.get(to, [hex(to)]))


second.install(sys.modules[Bench.__module__], imported)


def bind_statics(o, g, statics, functions):
    """A file's own variables and functions have no name in the game. Told where it has them, both versions share the variables
    like named data, and the functions are compared like named ones: relocations against one become relocations against an
    undefined symbol at that address. The address is a claim of whoever wrote the sidecar; a wrong one shows as a
    difference as soon as it's used."""
    g, of = copy.copy(g), {}
    g.private = set(statics)
    g.addr, g.size, g.spans, g.names, g.entry = dict(g.addr), dict(g.size), list(g.spans), dict(g.names), dict(g.entry)
    for n, info, sh, val, size in list(o.sym):
        if sh and info & 15 == 1 and n in statics:
            g.addr[n], g.size[n] = int(statics[n], 0), size
            g.spans.append((g.addr[n], size))
        elif sh and info & 15 == 2 and n in functions:
            g.addr[n], g.size[n] = int(functions[n][0], 0), functions[n][1]
            g.names[g.addr[n]], g.entry[g.addr[n]] = [n], n
        else:
            continue
        of.setdefault(sh, []).append((val, size, len(o.sym)))
        o.sym.append((n, info & 15, 0, 0, size))
    g.spans.sort()
    for idx, rels in o.rel.items():
        for i, (off, typ, si, add) in enumerate(rels):
            _, info, sh, val, _ = o.sym[si]
            for v, size, new in of.get(sh, ()) if typ not in (282, 283) else ():     # not calls
                if v <= val + add < v + size:
                    rels[i] = off, typ, new, val + add - v
    return g


def check_unit(unit, conf, runs, seconds, diff, only, part, parts, kept):
    obj, g = object_of(unit), game()
    o = Obj(obj)
    if 'statics' in conf or 'functions' in conf:
        g = bind_statics(o, g, conf.get('statics', {}), conf.get('functions', {}))
    imports = {}
    ours, missing = o.link(g, lambda n: STUBS + 4 * imports.setdefault(n, len(imports)))
    with open(obj + '.types', 'rb') as f:
        cxx = pickle.load(f)
    wanted = {n for n, i, sh, _, _ in o.sym if n in g.addr and (not sh or i & 15 == 1 and g.addr[n] >= g.bss)}
    own = {n for n, _, sh, _, _ in o.sym if sh}
    variables = sorted((n, t, n in own) for n, t in cxx.vars.items() if n in wanted)
    most = max(seconds, conf.get('seconds', 0))
    bench = LazyBench(g, o, cxx, conf.get('types', {}), variables, conf.get('blocks'))
    skip = conf.get('skip', {})
    after = bench().clean_our if startup.functions_of_unit(o, ours) else ours       # with what its startup functions write
    fns = o.functions(conf.get('functions', {}))
    rows, seen, t0 = [], set(), time.time()
    spent = {}
    for name, (sh, v, size) in sorted(fns.items(), key=lambda x: g.addr.get(x[0], 0)):
        if name not in g.addr:
            if part == 0 and name in cxx.fns and not o.weak(name) and sibling(name) not in g.addr:
                rows.append((name, 0, 'NOT IN GAME', 'check the spelling and the parameter types'))
            continue
        theirs, tsize = g.addr[name], g.size[name]
        if theirs in seen or not asked(only, name):
            continue
        seen.add(theirs)
        if name in kept or len(seen) % parts != part:
            continue
        at = o.sec[sh]['addr'] + v
        spent[name] = -time.time()
        seconds = max(most, conf.get('long', {}).get(name, 0))
        if name in conf.get('dead', {}):
            ends = [[int(str(q), 0) for q in x[:2]] for x in conf['dead'][name]]
            assert all(0 <= a < b <= tsize and not (a | b) & 3 for a, b in ends), ('dead', name)
            bench().never = {theirs: {theirs + q for a, b in ends for q in range(a, b, 4)}}

        def ours_means(t, code):
            if STUBS <= t < STUBS + PAGE:
                return f'import {list(imports)[(t - STUBS) // 4]}'
            if t < OURS:
                return min(g.names.get(t, [hex(t)]))
            n = o.name_at(t)
            if n:
                return min(g.names.get(g.addr.get(n, -1), [n]))
            return 'code' if code else 'data:' + after[t - OURS:t - OURS + 16].hex()

        def game_means(t, code):
            if t in g.names:
                return min(g.names[t])
            if code:
                return imported(t) if t > g.plt or t == ATEXIT else 'code'
            return 'data:' + g.started[t:t + 16].hex()

        la = listing(g.image[theirs:theirs + tsize], theirs, game_means)
        lb = listing(ours[at - OURS:at - OURS + size], at, ours_means)
        if diff and diff in name:
            os.makedirs(os.path.join(ROOT, 'build', 'diff'), exist_ok=True)
            with open(os.path.join(ROOT, 'build', 'diff', name[:80] + '.txt'), 'w') as f:
                a, b = [' '.join(x) for x in la], [' '.join(x) for x in lb]
                for tag, i, j, k, m in difflib.SequenceMatcher(None, a, b, False).get_opcodes():
                    for n in range(max(j - i, m - k)):
                        x, y = (a[i + n] if i + n < j else ''), (b[k + n] if k + n < m else '')
                        f.write(f'{" " if tag == "equal" else "|"} {x:70} {y}\n')
        if la == lb:
            rows.append((name, tsize, 'exact', ''))
            continue
        if name in skip:
            rows.append((name, tsize, 'untested', skip[name]))
            continue
        try:
            bench().closed, bench().different = {theirs: [x[0] for x in conf.get('settled', {}).get(name, ())]}, []
            sig = bench().sig_of(name)
            if sig is None:
                rows.append((name, tsize, 'untested', 'no declaration found'))
                continue
            ok, why, cover = bench().compare(name, sig, theirs, tsize, at, size, runs, seconds)
            grade, way = 'equivalent', False
            if ok is None or ok and cover < 0.75:
                ok2, why2, cover2 = bench().compare(name, sig, theirs, tsize, at, size, runs, seconds, True)
                way2 = True
                other = ['own'] * any(FILES_OWN.match(n) for n in conf.get('functions', {})) + ['grows'] * bench().grows(theirs, tsize)
                other += ['deep'] * bool(bench().deep(theirs, tsize, at, size)[1])
                for way3 in other:
                    if way3 == 'deep' and ok2 is False:     # more stand-ins must not hide what the real functions have shown
                        break
                    if ok2 and cover2 >= 0.75 or ok2 is False and way3 == 'grows' and not GROWS.search(why2) and 'Invalid memory' not in why2 and \
                            not bench().indexes(theirs, tsize):
                        break                   # but when only one of the two has such a call inline, or one runs over the room, the real function has to show it
                    ok3, why3, cover3 = bench().compare(name, sig, theirs, tsize, at, size, runs, seconds, way3)
                    if ok3 and (not ok2 or cover3 > cover2):
                        ok2, why2, cover2, way2 = ok3, why3, cover3, way3
                if ok is None or ok2 is False or cover2 > cover:
                    ok, why, cover, grade, way = ok2, why2, cover2, 'mocked', way2
            if ok and cover < 0.75 and not bench().different:       # values that turn its branches around; the rest may be code that never runs: Bench.forced_runs
                ok3, why3, cover3 = bench().compare(name, sig, theirs, tsize, at, size, runs, seconds, way, True)
                if ok3 and (cover3 > cover or 'when steered' in why3):
                    why, cover = why3, cover3
        except (TypeError, RecursionError, struct.error, LookupError, AttributeError, ValueError, StopIteration) as e:   # a builder's mistake costs this
            rows.append((name, tsize, 'untested', f'{type(e).__name__}: {e}'))                         # function, not the unit
            continue
        if ok and bench().different and 'when steered' not in why:
            why, cover = why + bench().different[0], min(cover, 0.74)
        if ok and cover >= 0.75:
            try:
                must, may = bench().second_look(name, sig, theirs, tsize, at, size, 60, 1., grade)
            except (TypeError, RecursionError, struct.error, LookupError, AttributeError, ValueError, StopIteration):
                must = may = ''
            known = conf.get('looked', {}).get(name)
            if must and not known:
                cover = 0.74
            if must or may:
                why += f', BUT WITH OTHER STAND-INS {must}' if must and not known else f', other stand-ins: {must or may}' + f' ({known})' * bool(known)
        if ok and cover < 0.75:
            grade = 'partial'
        rows.append((name, tsize, grade if ok else 'WRONG' if ok is False else 'untested', why))
    if os.environ.get('MPR_TIMES'):
        ends = [-v for v in spent.values()][1:] + [time.time()]
        for (name, v), end in zip(spent.items(), ends):
            print(f'time {end + v:6.2f} s  {name}', flush=True)
        print(f'time {time.time() - t0:6.2f} s in all for part {part} of {unit}', flush=True)
    for name, (sh, v, size) in sorted(o.objects(conf.get('statics', {})).items()) if part == 0 else ():
        if name not in g.addr or g.addr[name] >= g.bss or not asked(only, name) or name in kept:
            continue
        at, theirs = o.sec[sh]['addr'] + v, g.addr[name]
        a, b, o.linked = g.image[theirs:theirs + g.size[name]], ours[at - OURS:at - OURS + size], ours
        same = same_data(a, b, o)
        rows.append((name, 0, 'exact data' if same else 'WRONG DATA', '' if same else f'sizes {len(a)} / {len(b)}, '
                     f'first difference at {next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), "the end")}'))
    for name, _, _, size in sorted(zeroed(o, g.private)) if part == 0 else ():
        if name not in g.addr or not asked(only, name) or name in kept:
            continue
        if name in skip:
            rows.append((name, 0, 'untested', skip[name]))
            continue
        b, at = bench(), g.addr[name]
        if name in g.private and name.startswith(('_ZZ', '_ZGV')) and not any(b.own.get(name, b'')):
            continue            # made at its first use, or by another unit's startup
        o.linked = b.clean_our
        if b.failed:
            rows.append((name, 0, 'untested', f'a startup function failed: {b.failed[0][1]}'))
        elif size != g.size[name] or not same_data(g.started[at:at + size], b.own[name], o):
            rows.append((name, 0, 'WRONG DATA', f'after the start: game {g.started[at:at + min(size, 32)].hex()} ({g.size[name]} bytes), '
                         f'ours {b.own[name][:32].hex()} ({size} bytes)'))
        else:
            rows.append((name, 0, 'exact data', ''))
    alone = nobodys(o, g) if part == 0 else ()
    return bench.used(), rows, '; '.join(['not in the game: ' + ' '.join(sorted(missing))] * bool(missing) + ['no row, no place in the sidecar: ' + ' '.join(alone)] * bool(alone))


BUNDLED = '-to-'
GOOD = ('exact', 'equivalent', 'mocked')
PROBLEMS = ('WRONG', 'WRONG DATA', 'NOT IN GAME')


def step_back():
    """Let everything else on the PC go first."""
    # a worker whose check was stopped (a timeout, a closed terminal) would run on for hours: it ends with its parent
    threading.Thread(target=lambda: (multiprocessing.parent_process().join(), os._exit(1)), daemon=True).start()
    if os.name == 'nt':
        import ctypes
        k = ctypes.windll.kernel32
        k.GetCurrentProcess.restype = ctypes.c_void_p
        k.SetPriorityClass(ctypes.c_void_p(k.GetCurrentProcess()), 0x4000)
        # and never let one of the workers fill the memory: it fails on its own from 3 GB
        limits = bytearray(144)                                     # JOBOBJECT_EXTENDED_LIMIT_INFORMATION
        struct.pack_into('<I', limits, 16, 0x100)                   # JOB_OBJECT_LIMIT_PROCESS_MEMORY
        struct.pack_into('<Q', limits, 112, 3 << 30)
        k.CreateJobObjectW.restype = ctypes.c_void_p
        job = ctypes.c_void_p(k.CreateJobObjectW(None, None))
        if k.SetInformationJobObject(job, 9, (ctypes.c_char * 144).from_buffer(limits), 144):
            k.AssignProcessToJobObject(job, ctypes.c_void_p(k.GetCurrentProcess()))
    else:
        os.nice(5)


def unit_list(only=''):
    """Every .cpp in src/, and .c, with its settings: an optional .json next to it (opt, flags, types, skip)."""
    out = {}
    base = os.path.join(ROOT, 'src')
    for d, _, files in os.walk(base):
        for f in files:
            if f.endswith(('.cpp', '.c')):
                unit = os.path.relpath(os.path.join(d, f), base).replace(os.sep, '/')
                if only not in unit:
                    continue
                side = os.path.join(d, os.path.splitext(f)[0] + '.json')
                out[unit] = json.load(open(side)) if os.path.exists(side) else {}
                if f.endswith('.c'):
                    out[unit]['c'] = True
    return dict(sorted(out.items()))


def bundles(todo):
    """The many small units of one folder are compiled together, 16 at a time, unless only a few are left to check: ({unit: settings} of
    bundles, the other units)."""
    folders, out, rest = {}, {}, []
    for unit, conf in sorted(todo, key=lambda x: x[0]):
        if conf:
            rest.append((unit, conf))
        else:
            folders.setdefault(os.path.dirname(unit), []).append(unit)
    for units in folders.values():
        for i in range(0, len(units), 16):
            part = units[i:i + 16]
            if len(units) > 24:
                out[f'{part[0][:-4]}{BUNDLED}{os.path.basename(part[-1])}'] = {'bundle': part}
            else:
                rest += [(u, {}) for u in part]
    return out, rest


def submit(ex, *job):
    """Hand a job to the pool. Once a worker has died the pool takes none: then the job has failed, like those that were waiting."""
    try:
        return ex.submit(*job)
    except cf.process.BrokenProcessPool as e:
        f = cf.Future()
        f.set_exception(e)
        return f


def run_checks(ex, a, todo, kept):
    """Check units and bundles in the pool; gives each one's name, new rows (None without any), the containers they used, the compiler's
    words, and whether the checker itself had trouble."""
    first = [(u, c, submit(ex, split, u, c, a.fn, kept.get(u, {}))) for u, c in todo]
    parts = {}
    for u, c, f in first:
        try:
            n, err = f.result()
            parts[u] = err, [submit(ex, check_unit, u, c, a.runs, a.seconds, a.diff, a.fn, i, n, kept.get(u, {})) for i in range(n)]
        except Exception as e:  # noqa: BLE001 - one unit's trouble must not hide the others' results
            parts[u] = e, []
    for unit in list(parts):
        msg, runs = parts.pop(unit)
        rows, used = None if msg else [], set()
        for f in runs:
            try:
                more_used, more, msg = f.result()
                rows += more
                used |= more_used
            except Exception as e:  # noqa: BLE001
                rows, msg = None, e
                break
        own = isinstance(msg, Exception)
        if own:
            msg = 'checker error: ' + ''.join(traceback.format_exception(msg))[-1500:]
        stem = object_of(unit, os.getpid())
        for end in ('', '.types'):
            if os.path.exists(stem + end):
                move(stem + end, f'{stem[:-2 - len(str(os.getpid()))]}o{end}')
        yield unit, rows, used, msg, own


def graded(todo, a, jobs):
    """Check the units; gives each one's name, rows (None without any), the compiler's words, and whether the checker itself had trouble."""
    effort, only_some = (a.runs, a.seconds), bool(a.diff or a.fn or 'MPR_SRC' in os.environ)

    def by_place(rows):
        return sorted(rows, key=lambda r: game().addr.get(r[0], 0))

    def drop(unit):
        for end in ('', '.types'):
            discard(object_of(unit, os.getpid()) + end)

    with cf.ProcessPoolExecutor(jobs, initializer=step_back) as ex:
        this, kept, shapes_of, needs, longer, given, left = {}, {}, {}, {}, {}, {}, []
        looks = [(u, c, submit(ex, look, u, c, a.fn, effort, a.fresh or only_some, not only_some)) for u, c in todo]
        for u, c, f in looks:
            try:
                err, this[u], kept[u], shapes_of[u], needs[u], longer[u], given[u] = f.result()
            except Exception as e:  # noqa: BLE001
                yield u, None, 'checker error: ' + ''.join(traceback.format_exception(e))[-1500:], True
                continue
            if err:
                yield u, None, err, False
            elif needs[u]:
                left.append((u, {**c, 'long': longer[u]} if longer[u] else c))
            else:
                yield u, by_place(kept[u].values()), '', False
        together, alone = ({}, left) if only_some else bundles(left)
        most = {b: {n: r for u in c['bundle'] for n, r in kept[u].items()} for b, c in together.items()}
        for b, rows, used, msg, _ in run_checks(ex, a, together.items(), most) if together else ():
            place = {game().addr.get(r[0]): r for r in rows or ()}
            rows = {r[0]: r for r in rows or ()}
            for u in together[b]['bundle']:
                new = {n: rows.get(n) or place[game().addr[n]] for n in needs[u] if n in rows or game().addr.get(n) in place}
                if msg or len(new) < len(needs[u]):
                    alone.append((u, {}))           # two of them clash, or something of it isn't in the bundle
                    continue
                if any(r[2] not in GOOD + ('exact data',) for r in new.values()):
                    # compiled together, a function may use what the compiler knows of the others: only the unit by itself shows a mistake
                    kept[u].update((n, r) for n, r in new.items() if r[2] in GOOD + ('exact data',))
                    shapes_of[u] |= used
                    alone.append((u, {}))
                    continue
                keep_grades(u, this[u], [*kept[u].values(), *new.values()], shapes_of[u] | used, a.seconds, {}, given[u])
                drop(u)
                yield u, by_place([*kept[u].values(), *new.values()]), '', False
            drop(b)
        for u, rows, used, msg, own in run_checks(ex, a, alone, kept):
            if rows is not None:
                rows = by_place([*kept[u].values(), *rows])
                if not only_some:
                    keep_grades(u, this[u], rows, shapes_of[u] | used, a.seconds, longer[u], given[u])
            yield u, rows, msg, own


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('only', nargs='?', default='')
    ap.add_argument('--fn', default='')
    ap.add_argument('--runs', type=int, default=300)
    ap.add_argument('--seconds', type=float, default=3, help='the most time for one function')
    ap.add_argument('--diff', default='')
    ap.add_argument('--opt', default='', help='try another optimization level, e.g. -O3 or -Os')
    ap.add_argument('--quiet', action='store_true', help='only the totals and problems')
    ap.add_argument('--fresh', action='store_true', help='check everything again, also what has not changed')
    ap.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 2) * 9 // 16))
    a = ap.parse_args()
    if os.name == 'nt':         # the workers inherit it: whatever else the PC is doing goes first
        ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x4000)
    todo = [(u, dict(c, **({'opt': a.opt} if a.opt else {}))) for u, c in unit_list(a.only).items()]
    total, size, bad, missing, report = {}, {}, 0, 0, {}
    game()                 # so the workers find it kept
    lost = []               # to the checker's own trouble, such as a lack of memory: tried again by fewer workers
    # a worker that dies takes all that is waiting with it, so the second time in small groups, then one by one
    for jobs, many, last in ((a.jobs, len(todo), False), (a.jobs, 40, False), (max(1, a.jobs // 3), 1, True)):
        groups = [todo[i:i + many] for i in range(0, len(todo), max(many, 1))]
        for unit, rows, msg, own in (x for group in groups for x in graded(group, a, jobs)):
            if own and not last:
                lost.append(unit)
                continue
            if rows is None:
                print(f'== {unit}: FAILED\n{msg}')
                bad += 1
                missing += own
                continue
            report[unit] = [list(r) for r in rows]
            print(f'== {unit}' + (f'  ({msg.strip()})' if msg.strip() else ''))
            for name, sz, grade, why in rows:
                total[grade] = total.get(grade, 0) + 1
                size[grade] = size.get(grade, 0) + sz
                bad += grade in PROBLEMS
                if not a.quiet or grade not in GOOD + ('exact data',):
                    print(f'  {grade:12}{sz:6}  {name}  {why}')
        todo, lost = [x for x in todo if x[0] in lost], []
        if not todo:
            break
    print(', '.join(f'{v} {k} ({size[k]} bytes)' for k, v in sorted(total.items())) or 'NO FUNCTION was checked')
    if not a.only and not a.opt and not a.fn:
        if missing:             # never take it for the whole
            print(f'{missing} units are missing: the checker itself failed on them. See build/report_partial.json.')
        with open(os.path.join(ROOT, 'build', 'report_partial.json' if missing else 'report.json'), 'w') as f:
            json.dump({u: both_names(rows) for u, rows in report.items()}, f, indent=1)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
