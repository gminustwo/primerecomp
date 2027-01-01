"""A second look at functions that count as proven: the ways that check.py didn't try or whose difference it left out, and what differs there.

The ways of Bench.compare stop at the first that is good enough, so a difference in another one is never seen. Here both versions run with stand-ins for the functions they both
call (True) and for those they call through one that only one of them has inline ('deep'), and every difference is collected. So that few of them are false:
Calls without side effects: their stand-ins answer by name, arguments and the number of calls with effects so far, wherever and however often either version makes them,
and they aren't compared as calls: another function or another argument still gives another answer. And an argument that one version hands over as a copy on the stack, the other
as a reference to something that holds the same, is the same."""
import hashlib
import re
import struct

SLOTS, SLOT, MANY = 0x23000000, 0x8000, 512
LARGE, ROOM, FEW = 0x24000000, 0x40000, 64      # for what is 64 KB or larger
MATH = {'sqrtf', 'sinf', 'cosf', 'tanf', 'acosf', 'asinf', 'atanf', 'atan2f', 'powf', 'fmodf', 'expf', 'exp2f', 'logf', 'log2f', 'log10f', 'sqrt', 'sin', 'cos', 'strlen', 'strcmp', 'strncmp', 'memcmp', 'strchr', 'strrchr', 'strstr'}


def branches(img, base, at, size):
    return {at + 4 * i + ((w & 0x3FFFFFF) - ((w & 0x2000000) << 1)) * 4 for i, w in enumerate(struct.unpack_from(f'<{size // 4}I', img, at - base)) if w & 0x7C000000 == 0x14000000}


KEPT = 'ids', 'known', 'seen', 'apart', 'range', 'mocked', 'name', 'late'
CASTS = re.compile(r'^_ZN\d+\w+?\d+CastTo(Const)?Ptr|^_Z10TCastToPtr|^_Z15TCastToConstPtr')
RANGE = '_ZN9CRandom166RangeIEii'      # a random number from x1 to x2: any other is an index outside a table
PARTS = '_ZN4rstl', '_ZNK4rstl', '_ZSt', '_ZN17CStringHashedCase'      # small parts of strings and lists, inline here and there: a made-up one between real ones says nothing
MEMORY = re.compile(r"'?(alloc|free)")


def install(bench, imported):
    GROWN = re.compile(bench.GROWS.pattern + r'|_ZN4rstl(?:6vector|24growable_reserved_vector|16key_value_vector|5deque)I.*E\d+(?:reserve|insert_into|push_back)')     # inline in one version, perhaps
    B, A = bench.Bench, bench.A
    B.leave, B.one_sided, B.direct = set(), set(), False
    B.second = None             # a second look collects its differences here: {text: [runs]}
    D = bench.DETAIL

    def writes(self, t, depth=0):
        """Through which argument registers (8: the result's place) the game's function writes; None when it has other effects, or nobody knows."""
        know = self.__class__.__dict__['known_pure']
        if t in know: return know[t]
        know[t] = None              # one that calls itself
        name = self.g.entry.get(t); size = self.g.size.get(name, 0)
        if name is None or not 0 < size <= 2400 or depth > 7 or name.startswith(bench.ALLOC + bench.FREE + bench.POOLED) or name.startswith('_ZN6CEntityMP'): return None
        code = self.clean_img; out = set()
        tag0 = {f'x{i}': i for i in range(9)}; tag0['sp'] = 's'
        todo, seen = [(t, tuple(sorted(tag0.items())))], {}
        while todo:
            at, st = todo.pop(); st = dict(st)
            while True:
                if not t <= at < t + size: return None
                if at in seen:
                    old = seen[at]; both = {k: v for k, v in old.items() if st.get(k) == v}
                    if both == old: break
                    st = both
                seen[at] = dict(st)
                x = next(D.disasm(code[at:at + 4], at), None)
                if x is None: return None
                m, ops = x.mnemonic, x.op_str
                if m == 'ret': break
                if m in ('br', 'blr', 'svc', 'brk', 'udf') or m.startswith(('stx', 'stlx', 'ldax', 'ldx', 'cas', 'ldadd', 'swp', 'stlr')): return None
                if m in ('bl', 'b') and not t <= int(ops[1:], 16) < t + size:
                    to = int(ops[1:], 16)
                    if to in self.g.entry: w = writes(self, to, depth + 1)
                    else:
                        try: n = imported(to).removeprefix('import ')
                        except Exception: n = ''
                        w = set() if n in MATH else {0} if n in ('memcpy', 'memset', 'memmove') else None
                    if w is None: return None
                    for i in w:
                        v = st.get(f'x{i}')
                        if v is None: return None
                        if v != 's': out.add(v)
                    if m == 'b': break
                    for i in range(19): st.pop(f'x{i}', None)
                    at += 4; continue
                if m.startswith('st') or m.startswith('prfm'):
                    base = ops[ops.index('[') + 1:].split(',')[0].split(']')[0].strip()
                    if m.startswith('st'):
                        v = st.get(base)
                        if v is None: return None
                        if v != 's': out.add(v)
                    at += 4; continue
                if m == 'b' or m[:2] in ('b.', 'cb', 'tb'):
                    to = int(ops.split('#')[-1], 16)
                    if m == 'b': at = to; continue
                    todo.append((to, tuple(sorted(st.items(), key=str))))
                    at += 4; continue
                p = [q.strip() for q in ops.split(',')]
                if m == 'mov' and p[1] in ('sp',) or m == 'mov' and p[1][0] == 'x' and p[1] != 'xzr': new = st.get(p[1])
                elif m in ('add', 'sub') and p[2][0] == '#': new = st.get(p[1])
                else: new = None
                for r in x.regs_access()[1]:
                    n = x.reg_name(r); n = 'x' + n[1:] if n[0] == 'w' else n
                    n = {'fp': 'x29', 'lr': 'x30'}.get(n, n)
                    if '[' in ops and n == ops[ops.index('[') + 1:].split(',')[0].split(']')[0].strip(): continue       # write-back: still the same object
                    st.pop(n, None)
                if new is not None: st[p[0]] = new
                at += 4
        know[t] = frozenset(out)
        return know[t]
    B.known_pure = {}
    B.pure_writes = writes

    class Trace(list):
        """The calls of a run. One without effects isn't kept: it says what its answer is made from."""
        pure = None
        def append(self, item):
            if self.pure is None: return list.append(self, item)
            self.pure(item)

    class At(int):
        """An address, with what is there."""
        held = None
        def __eq__(self, o): return int.__eq__(self, o) if isinstance(o, int) else o == 'out' or o == self.held
        def __ne__(self, o): return not self == o
        __hash__ = int.__hash__

    normal0 = B.normal
    def normal(self, v, pointee=None):
        r = normal0(self, v, pointee)
        if type(r) is tuple and r[:1] == ('data',):
            r = r[1:]               # a constant in one version, on the stack in the other
        if pointee is not None and (self.quiet or pointee in self.cxx.members) and type(r) is str and r.startswith(('data:', 'text:')) and pointee not in bench.CHARS and 0 < (self.cxx.size(pointee) or 0) <= 64:
            return tuple(val for _, val in self.fields(pointee, lambda off, n: self.read(v + off, n)))      # a constant in one version, on the stack in the other
        if r is v and self.quiet and (0x1000 if pointee is not None else bench.HEAP) <= v < bench.HEAP + bench.HEAP_SIZE and (pointee is None or 0 < (self.cxx.size(pointee) or 0) <= 64):
            r = At(v)
            if pointee is None: return r
            try: r.held = tuple(val for _, val in self.fields(pointee, lambda off, n: self.read(v + off, n)))
            except Exception: pass
        return r
    B.normal = normal
    B.quiet = False

    run0 = B.run_one
    def run_one(self, pc, regs, ours, seed):
        if self.second is None: return run0(self, pc, regs, ours, seed)
        self.seed_now, self.slots_used, self.asked = seed, set(), []
        out = run0(self, pc, regs, ours, seed)
        out.slots, out.asked = self.slots_used, self.asked
        return out
    B.run_one = run_one

    alloc0 = bench.World.alloc
    def alloc(self, size):
        if self.next < SLOTS: return alloc0(self, size)
        if size >= 0x10000:
            if size > ROOM: return alloc0(self, size)
            a = self.next_large; self.sizes[a] = size; self.next_large = LARGE + (a + ROOM - LARGE) % (ROOM * FEW)
            return a
        a = self.next; self.sizes[a] = size; self.next = (a + max(size, 8) + 31) & ~15
        return a
    bench.World.alloc = alloc

    mock0 = B.mock
    def mock(self, name, sig, x, r):
        if self.second is None: return mock0(self, name, sig, x, r)
        if type(self.trace) is list: self.trace = Trace(self.trace)
        t, w = self.trace, self.world
        r.seed(f'{self.seed_now}:{len(t)}')
        at = self.g.addr.get(name)
        does = None if sig is None or at is None or name.startswith(('virtual:', 'fn:')) or name in bench.WAITS else writes(self, at)
        if does is None and CASTS.search(name): does = set()            # asks the object what it is
        on_stack = lambda v: bench.STACK <= v < bench.STACK + bench.STACK_SIZE
        # what a constructor builds is filled wherever it is, and the memory shows it. Not in a new block, though: that may be gone again before the end
        built = bool(sig) and sig['kind'] == 'CXXConstructorDecl' and not any(lo <= x[0] < lo + n for lo, n in self.made.items())
        if does is None or any(i < 8 and not on_stack(x[i]) for i in does if i or not built) or 8 in does and not on_stack(self.u.reg_read(bench.X[8])):
            self.quiet = True
            try: mock0(self, name, sig, x, r)
            finally: self.quiet = False
            if name == RANGE:
                lo, hi = ((v & 0xFFFFFFFF ^ 0x80000000) - 0x80000000 for v in x[1:3])
                v = self.u.reg_read(bench.X[0]) & 0xFFFFFFFF
                self.u.reg_write(bench.X[0], (lo + v % (hi - lo + 1) if hi >= lo else lo) & 0xFFFFFFFF)
            return
        state = {}

        def answer(item):
            item = (item[0], *(v.held if type(v) is At and v.held is not None else v for v in item[1:]))      # a member in one version, its copy in the other
            # which object something is doesn't change with the calls between, what it holds may
            key = repr((0 if str(sig['ret']).rstrip().endswith(('*', '&')) else len(t), (item[0], *item[1 + built:])))          # in place in one version, built on the stack and copied in the other
            h = int(hashlib.md5(key.encode()).hexdigest()[:8], 16) % MANY
            self.slots_used.add(h); self.asked.append(item)
            r.seed(f'{self.seed_now}:{key}')
            state['world'] = w.state()
            w.next, w.next_large = SLOTS + h * SLOT, LARGE + h % FEW * ROOM
        t.pure, self.quiet = answer, True
        try:
            mock0(self, name, sig, x, r)
            if not x[0] and CASTS.search(name): self.u.reg_write(bench.X[0], 0)      # nothing stays nothing
        finally:
            t.pure, self.quiet = None, False
            if 'world' in state:
                huge, odd, sizes = w.next_huge, w.odd, w.sizes
                w.__dict__ = dict(state['world'], next_huge=huge, odd=odd, sizes={**state['world']['sizes'], **sizes})
    B.mock = mock

    judge0 = B.judge
    def judge(self, sig, a, b, again):
        if self.second is None: return judge0(self, sig, a, b, again)
        one = a.slots ^ b.slots
        if one:                 # what only one of them asked for, the other can't have
            for o in (a, b):
                o.mem = {at: v for at, v in o.mem.items() if not (SLOTS <= at < SLOTS + SLOT * MANY and (at - SLOTS) // SLOT in one
                                                                  or LARGE <= at < LARGE + ROOM * FEW and any(h % FEW == (at - LARGE) // ROOM for h in one))}
        for i, (x, y) in enumerate(zip(a.trace, b.trace)):      # what an earlier call left in a register: whoever hands that over knows that nobody reads it
            if x != y and x[0] == y[0] and len(x) == len(y) and any(type(v) is int and v >> 3 == 0xDEAD0000 >> 3 for v in x + y):
                left = [j for j, (v, w) in enumerate(zip(x, y)) if any(type(z) is int and z >> 3 == 0xDEAD0000 >> 3 for z in (v, w))]
                a.trace[i], b.trace[i] = (tuple('left over' if j in left else v for j, v in enumerate(z)) for z in (x, y))
        d = judge0(self, sig, a, b, again)
        if not d: return d
        p, q = ({repr(x): x[0] for x in o.asked} for o in (a, b))
        self.one_sided |= {p[x] for x in p.keys() - q.keys()} ^ {q[x] for x in q.keys() - p.keys()}      # inline in the other version, perhaps; asked otherwise by both is no such thing
        k = 'values '
        if a.trace != b.trace:
            i = next((i for i, (x, y) in enumerate(zip(a.trace, b.trace)) if x != y), min(len(a.trace), len(b.trace)))
            two = [t[i] if i < len(t) else ('nothing',) for t in (a.trace, b.trace)]
            memory = any(str(x[0]).startswith(('alloc', 'free')) for x in two)
            order = sorted(map(repr, a.trace)) == sorted(map(repr, b.trace))
            k = 'memory ' if memory else 'order ' if order else 'calls '
        self.second.setdefault(k + re.sub(r'0x[0-9a-f]+|\d{4,}', '#', d)[:300], []).append((self.turn_now, d))
        return ''               # and on to the next run
    B.judge = judge

    start0 = B.start
    def start(self, sig, r, turn):
        self.turn_now = turn
        return start0(self, sig, r, turn)
    B.start = start

    back0 = B.put_back_runs
    B.put_back_runs = lambda self, *a: 0 if self.second is not None else back0(self, *a)      # differences there say nothing

    deep0 = B.deep
    def deep(self, theirs, size, ours, our_size):
        """Bench.deep, with what a function of ours calls taken from our object: what our compiler has inline there, ours never calls."""
        if self.second is None: return deep0(self, theirs, size, ours, our_size)
        if ('second', theirs, ours) in self.deeper: return self.deeper['second', theirs, ours]
        name = lambda t: self.their_entry.get(t) or ''
        if self.direct:
            both = self.calls(self.clean_img, 0, theirs, size) & self.calls(self.clean_our, bench.OURS, ours, our_size)
            self.deeper['second', theirs, ours] = {t for t in both if name(t) not in self.leave and not GROWN.match(name(t))}, set()
            return self.deeper['second', theirs, ours]
        mine = {self.obj.sec[sh]['addr'] + v: long for _, i, sh, v, long in self.obj.sym if i & 15 == 2 and sh and 'addr' in self.obj.sec[sh]}

        def helpers(at, long):          # of ours that the game doesn't have, and theirs
            todo, been = [(at, long)], set()
            while todo:
                for t in branches(self.clean_our, bench.OURS, *todo.pop()):
                    if t in mine and t not in been and self.ours_entry.get(t) not in self.g.addr:
                        been.add(t)
                        todo.append((t, mine[t]))
            return been

        def under(t, real):
            own = next((x for x in self.ours_at.get(t, ()) if x in mine), None) if real else None
            if own is None: return self.calls(self.clean_img, 0, t, self.g.size.get(self.g.entry.get(t), 0))
            return set().union(*(self.calls(self.clean_our, bench.OURS, x, mine[x]) for x in {own, *helpers(own, mine[own])}))

        a, b = self.calls(self.clean_img, 0, theirs, size), self.calls(self.clean_our, bench.OURS, ours, our_size)
        for t in helpers(ours, our_size): b |= self.calls(self.clean_our, bench.OURS, t, mine[t])
        first = a & b
        for _ in range(2):
            more = [{x for t in one - other - {theirs} for x in under(t, k)} for k, one, other in ((0, a, b), (1, b, a))]
            a, b = a | more[0], b | more[1]
        both = {t for t in a & b if name(t) not in self.leave and not GROWN.match(name(t)) and (t in first or not name(t).startswith(PARTS))}
        self.deeper['second', theirs, ours] = both, both - first
        return self.deeper['second', theirs, ours]
    B.deep = deep

    compare0 = B.compare

    def second_look(self, name, sig, theirs, size, ours, our_size, runs=60, seconds=1., grade='', least=1):
        """(what differs that must be looked at, what differs besides), each a text or ''. Differences in the calls count: another function, another argument, one more or
        one less, another order. Values and accesses that differ behind the same calls are nearly always an answer that the real function can't give."""
        a, b = self.calls(self.clean_img, 0, theirs, size), self.calls(self.clean_our, bench.OURS, ours, our_size)
        if len(a - {theirs}) < least and len(b - {theirs}) < least: return ['', '']
        self.second, self.leave, self.direct = {}, set(), False
        keep = [self.__dict__.get(k) for k in KEPT]
        found = []
        self.u.mem_protect(0, 0x1000, bench.uc.UC_PROT_EXEC)            # a null pointer leads there: whoever follows it stops
        try:
            deeper = bool(self.deep(theirs, size, ours, our_size)[1])
            for way in [True] * bool(a & b - {theirs} and not (deeper and grade == 'mocked')) + ['deep'] * deeper:      # mocked: it was compared like that just now
                self.leave, self.direct = set(), way != 'deep'
                before = {}
                for _ in range(4):              # a function without effects that only one version asks this runs for real then: the other may have it inline
                    self.second.clear()
                    self.one_sided = set()
                    self.deeper.pop(('second', theirs, ours), None)
                    try: ok, why, _ = compare0(self, name, sig, theirs, size, ours, our_size, runs, seconds, 'deep')
                    except (TypeError, RecursionError, struct.error, LookupError, AttributeError, ValueError, StopIteration): ok, why = None, ''
                    if ok is None and before:   # too few runs without them: what was seen before stands
                        self.second.update(before)
                    before = dict(self.second)
                    if ok is None or not self.second or not self.one_sided - self.leave: break
                    self.leave |= self.one_sided
                for d, at in self.second.items(): found.append((d.split(' ')[0], len(at), way, at[0]))
                if ok is False: found.append(('values', 1, way, (int(re.match(r'run (\d+)', why)[1]), re.sub(r'^run \d+: ', '', why))))
        finally:
            self.second, self.leave, self.direct = None, set(), False
            self.u.mem_protect(0, 0x1000, bench.uc.UC_PROT_ALL)
            self.deeper.pop(('second', theirs, ours), None)
            self.__dict__.update(zip(KEPT, keep))
        out = []
        for kinds in (('calls', 'order'), ('memory', 'values')):
            some = sorted((f for f in found if f[0] in kinds), key=lambda f: -f[1])
            out.append(f'{"deep" if some[0][2] == "deep" else "stand-ins"}, run {some[0][3][0]} and {sum(f[1] for f in some) - 1} more: {some[0][3][1]}'[:400] if some else '')
        return out
    B.second_look = second_look
