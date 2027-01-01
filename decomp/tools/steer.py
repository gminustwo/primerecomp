"""Gets both versions into code that no made-up world reached: it follows where the operands of a compare came from in the game's run (memory that was there before, a stand-in's result, an
argument), puts a value there that turns the branch around, and runs both versions with it like any other data. What that opens is the start for the next step.
Used by Bench.compare after its ordinary runs. Agreement counts like that of any run. A difference only says something when the game can have the values, which are named: somebody has to read it."""
import bisect, collections, math, os, random, re, struct, time
import capstone
import unicorn as uc
from capstone import arm64 as C
import bench
from bench import HEAP, HEAP_SIZE, STACK, STACK_SIZE, SVC, X, Q

MDD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
MDD.detail = True
TEXT, DATA = 0x1028960, 0x2060000         # the end of the game's code, the start of its data that isn't read only
CONDS = ('eq', 'ne', 'hs', 'lo', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le', 'al')


def key_of(name):
    """(register, bytes, is it a vector register)"""
    if name in ('wzr', 'xzr', 'sp', 'wsp'):
        return (None if 'z' in name else 'sp'), 8, False
    if name == 'fp':
        return 'x29', 8, False
    if name == 'lr':
        return 'x30', 8, False
    c, n = name[0], name[1:]
    if c in 'wx':
        return 'x' + n, 4 if c == 'w' else 8, False
    return 'v' + n, dict(b=1, h=2, s=4, d=8, q=16, v=16)[c], True


def signed(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> bits - 1 else v


def as_float(v, n):
    return struct.unpack('<d' if n == 8 else '<f', (v & (1 << 8 * n) - 1).to_bytes(n, 'little'))[0]


def single(v):
    return struct.unpack('<f', struct.pack('<f', v))[0]


def forward(ops, v):
    """What a chain of float operations makes of a value."""
    for o in ops:
        k, c = o[0], o[1] if len(o) > 1 else 0
        v = v + c if k == 'fadd' else v - c if k == 'fsub' else c - v if k == 'rfsub' else v * c if k == 'fmul' else -(v * c) if k == 'fnmul' else v / c if k == 'fdiv' else c / v if k == 'rfdiv' else \
            v * v if k == 'square' else math.sqrt(v) if k == 'fsqrt' else -v if k == 'fneg' else abs(v) if k == 'fabs' else math.nan
        v = single(v)
    return v


class Ins:
    pass


SMALL = {**dict.fromkeys(('char', 'uchar', 'signed char', 'unsigned char', 'bool', 'void', 'uint8_t', 'int8_t'), 1),
         **dict.fromkeys(('short', 'ushort', 'unsigned short', 'uint16_t', 'int16_t', 'char16_t'), 2)}
POINTER = re.compile(r'(.*[^&\s]) *\*(?: ?const)?$|(?:\w+::)*pointer_iterator<([^,<>]*)')


def step_of(full):
    """How far apart two places are at least that a pointer of this type can lead to: 1 for text, 2 for wide text, else 4; 0 if it isn't a pointer"""
    m = POINTER.match(full)
    return SMALL.get(re.sub(r'\bconst\b', '', m[1] or m[2] or '').strip(), 4) if m else 0


class Steer:
    def __init__(self, b, name, sig, theirs, size, ours):
        self.b, self.u, self.name, self.sig, self.theirs, self.size, self.ours = b, b.u, name, sig, theirs, size, ours
        self.ins, self.diffs, self.found, self.tries = {}, [], [], collections.Counter()
        self.tables = b.tables_in(sig['cls']) if 'Destructor' in sig['kind'] else []
        self.fixed = {'x0'} if sig['cls'] and not sig['static'] else set()       # arguments that are never null: `this` and references
        for i, t in enumerate(sig['params'], len(self.fixed)):
            if t.endswith('&'):
                self.fixed.add(f'x{i}')
            elif not t.endswith('*'):
                break
        self.types = {f'x{i}': t for i, t in enumerate(sig['params'], 1 if sig['cls'] and not sig['static'] else 0)}      # roughly: numbers of the kind float aren't counted out
        self.new, self.sizes = {}, {}
        self.runs, self.left, self.equal, self.ends = 0, [], 0, collections.Counter()     # how the game's runs ended
        # branches that need a value the game can't have (somebody has read them), and code that is dead
        self.closed = getattr(b, 'closed', {}).get(theirs, ())
        self.never = getattr(b, 'never', {}).get(theirs, ())

    # -- one run of a version with values put into place
    def start(self, k, pokes):
        r = random.Random(f'{self.name}:{k}')
        r.ties = [0, 0, 0, 2, 3, 4][k % 6]
        regs = self.b.start(self.sig, r, k)
        self.b.dead = {regs.x[0] - self.sig.get('adjust', 0) + o for o in self.tables}
        self.later = collections.defaultdict(list)
        self.was = {where: self.b.read(where, len(data)) for (when, where), data in pokes.items() if when < 0 and type(where) is int}
        self.was |= {where: regs.x[int(where[1:])].to_bytes(8, 'little') for (when, where), data in pokes.items()
                     if when < 0 and type(where) is str and where[0] == 'x' and int(where[1:]) < len(regs.x) and 0 <= regs.x[int(where[1:])] < 1 << 64}
        self.pairs = [(where & ~7, self.head(where & ~7)) for (when, where), data in pokes.items() if when < 0 and type(where) is int and len(data) == 4]
        for (when, where), data in pokes.items():
            if when >= 0:
                self.later[when].append((where, data))
            elif type(where) is int:
                self.b.write(where, data)
            elif where[0] == '#':
                self.longer(int(where[1:], 16), int.from_bytes(data, 'little'))
            elif where[0] == '=':
                self.apart(regs.x, where[1:])
            else:
                into, i = (regs.x, int(where[1:])) if where[0] == 'x' else (regs.d, int(where[1:]))
                if i < len(into):
                    into[i] = int.from_bytes(data, 'little')
        self.crowded = any(was and was[0] <= was[1] and (now := self.head(at)) and not 0 <= now[0] <= now[1] for at, was in self.pairs)
        return regs

    def head(self, at):
        """The count and the room of a list there, or None if it doesn't look like one: two numbers and a pointer to its items"""
        try:
            count, room, items = struct.unpack('<iiQ', self.b.read(at, 16))
        except (uc.UcError, struct.error, TypeError):
            return None
        return (count, room) if not items or HEAP <= items < HEAP + HEAP_SIZE else None

    def same(self, x):
        """Arguments that lead to the object an earlier one leads to: in a large world two of the same type always do."""
        return [j for j, v in enumerate(x[:8]) if v in x[:j] and v in self.b.world.sizes]

    def apart(self, x, where):
        """Gives an argument (4) or a pointer in memory (0x20001000) an object of its own: a copy with other numbers."""
        w, r = self.b.world, random.Random(1)
        at = int(where, 0)
        old = x[at] if at < 8 else int.from_bytes(self.b.read(at, 8), 'little')
        size = w.sizes.get(old)
        if not size:
            return
        data = bytearray(self.b.read(old, size))
        for i in range(0, size - 3, 4):
            v = as_float(int.from_bytes(data[i:i + 4], 'little'), 4)
            if 1e-4 < abs(v) < 1e6:
                data[i:i + 4] = struct.pack('<f', v + r.uniform(-3, 3))
        new = w.alloc(size)
        self.b.write(new, bytes(data))
        if at < 8:
            x[at] = new
        else:
            self.b.write(at, struct.pack('<Q', new))

    def longer(self, a, n):
        """Makes a list (count, room, address) longer: its items again and again in a new block. False when there is none."""
        b, w = self.b, self.b.world
        try:
            count, room, at = struct.unpack('<iiQ', b.read(a, 16))
        except uc.UcError:
            return False
        if not 0 < count <= room or count >= n or w.sizes.get(at, 0) < room or w.sizes[at] % room:
            return False
        step = w.sizes[at] // room
        old, to = b.read(at, count * step), w.alloc(n * step)
        b.write(to, (old * (n // count + 1))[:n * step])
        b.write(a, struct.pack('<iiQ', n, n, to))
        return True

    def run(self, mine, regs, k, trace=False):
        b, u = self.b, self.u
        self.tracing, inner, self.n = trace, type(b).stand_in, 0
        steer = self

        def stand_in(at, r):
            had = len(b.trace)
            into = [u.reg_read(X[i]) for i in range(9)]
            if trace:
                steer.wrote = []
            inner(b, at, r)
            n = len(b.trace)
            if trace and n > had:
                steer.callee[n] = b.their_entry.get(at) or '', into
            if trace:
                steer.after_call(n if n > had else None, into)
            if n > had:
                for where, data in steer.later.get(n, ()):
                    if type(where) is int:
                        b.write(where, data)
                    elif where[0] == '+':
                        b.write(into[where[1]] + where[2], data)
                    elif where[0] == 'x':
                        u.reg_write(X[int(where[1:])], int.from_bytes(data, 'little'))
                    else:
                        u.reg_write(Q[int(where[1:])], int.from_bytes(data, 'little'))
        b.stand_in = stand_in
        hook = None
        if trace:
            self.reg = {f'x{i}': [(('a', f'x{i}'), ())] for i in range(8)} | {f'v{i}': [(('a', f'v{i}'), ())] for i in range(8)}
            self.compares, self.outer, self.last, self.callee, self.after = {}, [], [], {}, {}
            self.shadow, self.flags, self.branches, self.steps, self.writer, self.on_stack = {}, [], {}, 0, {}, []
            writes = b.write

            def write(addr, data):
                steer.wrote.append((addr, len(data)))
                writes(addr, data)
            self.wrote, self.copies = [], []
            copied = b.libc_write

            def libc_write(name, x):
                if name in ('memcpy', 'memmove') and 0 < x[2] <= 0x400:     # what is copied keeps its origin (a stream's numbers, for example)
                    for i in range(0, x[2], 4):
                        long = min(16, x[2] - i)
                        steer.copies.append((x[0] + i, steer.shadow.get(x[1] + i) or (long, steer.from_memory(x[1] + i, long)), steer.writer.get(x[1] + i)))
                return copied(name, x)
            b.libc_write = libc_write
            u.ctl_flush_tb()
            hook = u.hook_add(uc.UC_HOOK_CODE, self.step, None, 0, TEXT - 1)
            b.write = write
        try:
            return b.run(self.ours if mine else self.theirs, regs, mine, f'{self.name}:{k}')
        finally:
            del b.stand_in
            if trace:
                self.new, self.sizes = dict(b.made), dict(b.world.sizes)
                del b.write, b.libc_write
                u.hook_del(hook)
                u.ctl_flush_tb()

    def after_call(self, n, into):
        """What a stand-in returned and wrote comes from it."""
        for i in range(19):
            self.reg.pop(f'x{i}', None)
        for i in (*range(8), *range(16, 32)):
            self.reg.pop(f'v{i}', None)
        self.flags = []
        for at, long in self.wrote:
            for a in range(at, at + long, 4) if long < 0x4000 else ():
                self.shadow.pop(a, None)
                if n is None:
                    continue
                if STACK <= a < STACK + STACK_SIZE:
                    base = min(((a - v, i) for i, v in enumerate(into) if 0 <= a - v < 0x1000), default=None)
                    self.writer[a] = (n, ('+', base[1], base[0])) if base else None
                else:
                    self.writer[a] = n, a
        for a, e, w in self.copies:
            if e[1]:
                self.shadow[a] = e
            elif w:
                self.writer[a] = w
        self.copies = []
        if n is not None and self.b.trace[n - 1][0] in ('alloc', 'alloc pooled'):
            self.reg['x0'] = [(('new', n), ())]
        elif n is not None:
            for r in ('x0', 'x1', 'v0', 'v1', 'v2', 'v3'):
                self.reg[r] = [(('r', n, r), ())]

    # -- where values come from
    def decode(self, at):
        code = bytes(self.u.mem_read(at, 4))
        d = Ins()
        i = next(MDD.disasm(code, at), None) if code != SVC else None
        d.mn = i.mnemonic if i else None
        d.ops = []
        for o in i.operands if i else ():
            if o.type == C.ARM64_OP_REG:
                key, n, vec = key_of(i.reg_name(o.reg))
                d.ops.append(('r', key, n, vec, o.vector_index, o.shift.type, o.shift.value, o.ext))
            elif o.type == C.ARM64_OP_IMM:
                d.ops.append(('i', o.imm << (o.shift.value if o.shift.type == C.ARM64_SFT_LSL else 0)))
            elif o.type == C.ARM64_OP_FP:
                d.ops.append(('i', o.fp))
            elif o.type == C.ARM64_OP_MEM:
                base = key_of(i.reg_name(o.mem.base))[0]
                index = key_of(i.reg_name(o.mem.index)) if o.mem.index else None
                d.ops.append(('m', base, index, o.mem.disp, o.shift.value, o.ext))
            else:
                d.ops.append(('?',))
        d.writes = [key_of(i.reg_name(r)) for r in i.regs_access()[1] if i.reg_name(r) not in ('nzcv', 'fpcr', 'fpsr')] if i else []
        d.reads = [key_of(i.reg_name(r))[0] for r in i.regs_access()[0] if i.reg_name(r) not in ('nzcv', 'fpcr', 'fpsr')] if i else []
        d.cond = CONDS[i.cc - 1] if i and i.cc and 0 < i.cc <= len(CONDS) else None
        d.sets = bool(i and i.update_flags)
        d.group = None
        m = d.mn or ''
        if m.startswith(('ldr', 'ldur', 'ldp', 'ldar', 'ldax', 'ldx', 'ldnp')):
            d.group = 'load'
        elif m.startswith(('str', 'stur', 'stp', 'stlr', 'stnp')):
            d.group = 'store'
        elif m.startswith('b.') or m in ('cbz', 'cbnz', 'tbz', 'tbnz'):
            d.group = 'branch'
        elif m in ('cmp', 'cmn', 'tst', 'ccmp', 'ccmn', 'fcmp', 'fcmpe', 'fccmp'):
            d.group = 'cmp'
        elif m in ('bl', 'blr', 'b', 'br', 'ret', 'nop', '') or m.startswith(('dmb', 'dsb', 'isb', 'prfm')):
            d.group = 'skip'
        return d

    def val(self, key, n):
        if key is None:
            return 0
        if key == 'sp':
            return self.u.reg_read(uc.arm64_const.UC_ARM64_REG_SP)
        i = int(key[1:])
        v = self.u.reg_read(Q[i]) if key[0] == 'v' else self.u.reg_read(X[i] if i < 29 else uc.arm64_const.UC_ARM64_REG_X29 + i - 29)
        return v & (1 << 8 * n) - 1

    def operand(self, o):
        """(value, bytes, where it came from) of an operand that is read"""
        if o[0] == 'i':
            return o[1], 8, []
        if o[0] != 'r':
            return 0, 8, []
        _, key, n, vec, lane, st, sv, ext = o
        v, e = self.val(key, n), self.reg.get(key, []) if key else []
        if vec and lane >= 0:
            v, n = self.val(key, 16) >> 32 * lane & 0xffffffff, 4
            e = [((s[0], s[1] + 4 * lane, 4), p) if s[0] == 'm' and s[2] == 16 and not p else (s, p + (('?',),)) for s, p in e]
        elif vec and n < 16:
            e = [((s[0], s[1], n), p) if s[0] == 'm' and s[2] == 16 and not p else (s, p) for s, p in e]
        if ext in (C.ARM64_EXT_SXTW, C.ARM64_EXT_SXTH, C.ARM64_EXT_SXTB):
            v = signed(v, {C.ARM64_EXT_SXTW: 32, C.ARM64_EXT_SXTH: 16, C.ARM64_EXT_SXTB: 8}[ext])
        elif ext in (C.ARM64_EXT_UXTW, C.ARM64_EXT_UXTH, C.ARM64_EXT_UXTB):
            v &= {C.ARM64_EXT_UXTW: 0xffffffff, C.ARM64_EXT_UXTH: 0xffff, C.ARM64_EXT_UXTB: 0xff}[ext]
        if sv and st == C.ARM64_SFT_LSL:
            v, e = v << sv, self.then(e, ('shl', sv))
        elif sv and st in (C.ARM64_SFT_LSR, C.ARM64_SFT_ASR):
            v, e = v >> sv, self.then(e, ('shr', sv))
        return v, n, e

    def then(self, e, op):
        return [(s, p + (op,)) for s, p in e if len(p) < 12][:4]

    def place(self, o):
        base = self.val(o[1], 8) + o[3]
        if o[2]:
            i = self.val(o[2][0], o[2][1])
            if o[5] in (C.ARM64_EXT_SXTW,):
                i = signed(i, 32)
            base += i << o[4]
        return base & (1 << 64) - 1

    def step(self, u, at, size, _):
        self.steps += 1
        if self.steps > 40000:
            return
        d = self.ins.get(at)
        if d is None:
            d = self.ins[at] = self.decode(at)
        g = d.group
        inside = self.theirs <= at < self.theirs + self.size
        if inside and self.outer:               # back from a function that ran: a result without an origin (true, null) came from its last branches
            for r in ('x0', 'v0'):
                if not self.reg.get(r):
                    self.reg[r] = [(('f', tuple(self.outer[:3])), ())]
            self.outer = []
        if g == 'skip' or d.mn is None:
            return
        reg, ops = self.reg, d.ops
        if g == 'load':
            mem = next((o for o in ops if o[0] == 'm'), None)
            if mem is None:
                return
            a = self.place(mem)
            self.last = reg.get(mem[1], []) + (reg.get(mem[2][0], []) if mem[2] else [])
            n = 1 if d.mn.endswith('b') else 2 if d.mn.endswith('h') else 4 if d.mn.endswith('w') and 'sw' in d.mn else 0
            got, table = [], []
            if a < self.b.g.bss and mem[2] and self.reg.get(mem[2][0]):         # a constant from a table: its index can be another one
                table = self.then(self.reg[mem[2][0]], ('table', a - (self.val(*mem[2][:2]) << mem[4]), 1 << mem[4]))
            for o in ops:
                if o[0] != 'r':
                    break
                long = n or o[2]
                e = self.from_memory(a, long)
                if 'xr' in d.mn or 'xp' in d.mn:        # a reference count: whoever comes here holds one, so it is never less than 1 before
                    e = [(s, p if ('count',) in p else p + (('count',),)) for s, p in e]
                got.append((o[1], [(s, p[:-1] + (p[-1] + (long,),)) for s, p in table] or e, 's' in d.mn[3:6] and d.mn[:3] == 'ldr' or 'sw' in d.mn))
                a += long
            for key, e, _ in got:
                if key:
                    reg[key] = e
            return
        if g == 'store':
            mem = next((o for o in ops if o[0] == 'm'), None)
            if mem is None:
                return
            a = self.place(mem)
            self.last = reg.get(mem[1], []) + (reg.get(mem[2][0], []) if mem[2] else [])
            n = 1 if d.mn.endswith('b') else 2 if d.mn.endswith('h') else 0
            src = [o for o in ops if o[0] == 'r']
            if 'x' in d.mn[2:4]:
                src = src[1:]               # stxr: the first register gets the result
            for o in src:
                long = n or o[2]
                for x in range(a & ~3, a + long, 4):
                    self.shadow.pop(x, None)
                self.shadow[a] = long, self.reg.get(o[1], []) if o[1] else []
                a += long
            return
        if g == 'branch':
            if not inside:
                self.outer = [r for r in self.wants(d, ops) if r[1] or r[3]][:2] + self.outer[:3]
            else:
                seen = self.branches.setdefault(at, [])
                self.after.setdefault(at, set()).add(len(self.b.trace))
                rec = self.wants(d, ops)
                if len(seen) < 5:
                    seen.append(rec)
                else:
                    seen[4] = rec
            return
        if g == 'cmp':
            rec = self.record(d, ops)
            if self.theirs <= at < self.theirs + self.size and rec[0] != 'tst' and (rec[1] or rec[3]):
                self.compares.setdefault(at, []).append(rec)
            self.flags = [rec] + (self.flags[:2] if d.mn in ('ccmp', 'ccmn', 'fccmp') else [])
            return
        self.compute(d, ops)

    def record(self, d, ops):
        a, b = self.operand(ops[0]), self.operand(ops[1]) if len(ops) > 1 else (0, 8, [])
        kind = 'tst' if d.mn in ('tst', 'ands', 'bics') else 'float' if d.mn[0] == 'f' else 'cmp'
        va, vb, n = a[0], b[0], a[1]
        if kind == 'float':
            va = as_float(va, n)
            vb = as_float(vb, n) if len(ops) > 1 and ops[1][0] == 'r' else float(vb)
        elif 'n' in d.mn[1:] and d.mn in ('cmn', 'ccmn', 'adds'):
            vb = -vb
        return kind, a[2], va, b[2], vb, n

    def wants(self, d, ops):
        """The compares behind a branch."""
        if d.mn[0] == 'b':
            return list(self.flags)
        v, n, e = self.operand(ops[0])
        if d.mn[0] == 't':
            return [('tst', e, v, [], 1 << ops[1][1], n)]
        return [('cmp', e, v, [], 0, n)]

    def from_memory(self, a, long):
        e = self.shadow.get(a)
        if e and e[0] == long:
            return e[1]
        for back in (4, 8, 12, 1, 2, 3):
            f = self.shadow.get(a - back)
            if f and f[0] >= back + long:
                return [((s[0], s[1] + back, long), p) for s, p in f[1] if s[0] == 'm' and s[2] >= back + long and not p]
        if e:
            return [((s[0], s[1], long), p) for s, p in e[1] if s[0] == 'm' and not p] if e[0] > long else []
        w = self.writer.get(a & ~3)
        if STACK <= a < STACK + STACK_SIZE:
            if not w:
                return []
            n, (_, i, off) = w
            return [(('s', n, ('+', i, off + (a & 3)), long), ())] if long != 16 else [(('m', a, 16), ())]
        return [(('m', a, long), ())]

    def compute(self, d, ops):
        m, reg = d.mn, self.reg
        if not d.writes:
            return
        out = d.writes[0][0]
        vec = d.writes[0][2]
        src = [self.operand(o) for o in ops[1:]] if ops and ops[0][0] == 'r' else []
        e = []
        if d.sets and len(ops) > 2:
            self.flags = [self.record(d, ops[1:])]
        if m in ('mov', 'fmov', 'sxtw', 'uxtw', 'mvn', 'neg', 'fneg', 'fabs', 'fsqrt', 'uxtb', 'uxth', 'sxtb', 'sxth', 'scvtf', 'ucvtf', 'fcvtzs', 'fcvtzu', 'fcvt', 'dup') and len(src) >= 1:
            v, n, e = src[0]
            nd = d.writes[0][1]
            if m in ('mvn', 'neg', 'fneg', 'fabs', 'fsqrt'):
                e = self.then(e, (m,))
            elif m in ('uxtb', 'uxth', 'sxtb', 'sxth'):
                e = self.then(e, ('bits', 0, 8 if m[-1] == 'b' else 16, v))
            elif m in ('scvtf', 'ucvtf'):
                e = self.then(e, ('?',) if vec and ops[1][3] and ops[1][2] == 16 else ('float', nd if nd < 16 else 4))
            elif m in ('fcvtzs', 'fcvtzu'):
                e = self.then(e, ('int', n))
            elif m == 'fcvt':
                e = self.then(e, ('cvt', n, nd))
        elif m == 'rev' and len(src) == 1:
            e = self.then(src[0][2], ('rev', d.writes[0][1]))
        elif m in ('ubfx', 'sbfx') and len(ops) == 4:
            e = self.then(src[0][2], ('bits', ops[2][1], ops[3][1], src[0][0]))
        elif m in ('ubfiz', 'sbfiz') and len(ops) == 4:
            e = self.then(src[0][2], ('shl', ops[2][1]))
        elif m in ('add', 'adds', 'sub', 'subs', 'and', 'ands', 'orr', 'eor', 'mul', 'lsl', 'lsr', 'asr', 'fadd', 'fsub', 'fmul', 'fdiv', 'fnmul', 'fmax', 'fmin', 'fmaxnm', 'fminnm') and len(src) >= 2:
            (va, na, ea), (vb, nb, eb) = src[:2]
            if m[0] == 'f':
                if na == 16:
                    e = self.then(ea + eb, ('?',))
                else:
                    n, fa, fb = na, as_float(va, na), as_float(vb, na) if ops[2][0] == 'r' else float(vb)
                    if m in ('fmax', 'fmin', 'fmaxnm', 'fminnm'):
                        e = (ea if (fa >= fb) == ('max' in m) else eb) + (eb if (fa >= fb) == ('max' in m) else ea)
                        e = e[:4]
                    else:
                        e = self.then(ea, ('square',)) if m == 'fmul' and ops[1] == ops[2] else self.then(ea, (m, fb)) + self.then(eb, (m, fa) if m in ('fadd', 'fmul', 'fnmul') else ('r' + m, fa))
            elif m[:3] in ('add', 'mul', 'eor', 'orr', 'and', 'sub'):
                e = self.then(ea, (m[:3], vb, va)) + self.then(eb, (m[:3] if m[:3] != 'sub' else 'rsub', va, vb))
            elif ops[2][0] == 'i':
                e = self.then(ea, ('shl' if m == 'lsl' else 'shr', vb))
            else:
                e = self.then(ea + eb, ('?',))
        elif m in ('csel', 'fcsel', 'csinc', 'csinv', 'csneg') and len(src) >= 2:
            took = self.holds(d.cond)
            v, n, e = src[0 if took else 1]
            if m not in ('csel', 'fcsel') and not took:
                e = self.then(e, ('?',))
            e = [(('f', tuple(self.flags)), ())] + e[:3]
        elif m in ('cset', 'csetm', 'cinc', 'cneg', 'cinv'):
            e = [(('f', tuple(self.flags)), ())]
        elif m in ('movz', 'movi', 'adrp', 'adr'):
            e = []
        elif m == 'movk':
            e = []
        else:
            every = [x for k in d.reads if k != out or True for x in reg.get(k, [])] if len(d.reads) <= 5 else []
            e = [(s, p if p[-1:] == (('?',),) else p + (('?',),)) for s, p in every if len(p) < 12][:8]
        if out:
            reg[out] = e
        for key, _, _ in d.writes[1:]:
            if key:
                reg.pop(key, None)

    def holds(self, cond):
        f = self.u.reg_read(uc.arm64_const.UC_ARM64_REG_NZCV) >> 28
        n, z, c, v = f >> 3 & 1, f >> 2 & 1, f >> 1 & 1, f & 1
        return bool(dict(eq=z, ne=not z, hs=c, lo=not c, mi=n, pl=not n, vs=v, vc=not v, hi=c and not z, ls=not c or z, ge=n == v, lt=n != v, gt=not z and n == v,
                         le=z or n != v, al=1).get(cond, 1))

    # -- which values turn a branch around
    def solve(self, e, t, real):
        """The bytes its origin needs for the value t at the end; several where that can't be told."""
        (src, ops), goal = e, t
        size = src[2] if src[0] == 'm' else src[3] if src[0] == 's' else 8 if src[0] in 'ra' and not real else 4
        if t == 'any' or any(o[0] == '?' for o in ops):
            isf = real or any(o[0][0] in 'fr' and o[0] not in ('rsub', 'float') for o in ops)
            return [self.pack(v, size, isf) for v in ((0.0, 1.0, -1.0, 100.0, -100.0, 0.01, 10.0, 1e6, -1e6) if isf else (0, 1, 2, 3, -1))]
        try:
            for o in reversed(ops):
                k = o[0]
                if k == 'table':
                    _, base, step, long = o
                    want = (int(t) & (1 << 8 * long) - 1).to_bytes(long, 'little') if not real else self.pack(t, long, True)
                    t = next((i for i in range(256) if self.b.clean_img[base + i * step:base + i * step + long] == want), None)
                    if t is None:
                        return []
                    real = False
                elif k == 'add':
                    t = t - o[1]
                elif k == 'sub':
                    t = t + o[1]
                elif k == 'rsub':
                    t = o[1] - t
                elif k == 'mul':
                    if not o[1] or t % o[1]:
                        t = t // o[1] if o[1] else t
                    else:
                        t = t // o[1]
                elif k == 'shl':
                    t = t >> o[1]
                elif k == 'shr':
                    t = t << o[1]
                elif k == 'and':
                    t = o[2] & ~o[1] | t & o[1]
                elif k == 'orr':
                    t = o[2] & o[1] | t & ~o[1]
                elif k == 'eor':
                    t = t ^ o[1]
                elif k == 'bits':
                    m = (1 << o[2]) - 1
                    t = o[3] & ~(m << o[1]) | (t & m) << o[1]
                elif k == 'rev':
                    t = self.pack(t, o[1], real)
                    t, real = int.from_bytes(t.ljust(o[1], b'\0'), 'big'), False
                elif k == 'mvn':
                    t = ~t
                elif k == 'neg' or k == 'fneg':
                    t = -t
                elif k == 'float':              # the end is a float, its origin a whole number
                    t, real = int(round(t)), False
                elif k == 'int':
                    t, real = float(t), True
                elif k == 'fadd':
                    t = t - o[1]
                elif k == 'fsub':
                    t = t + o[1]
                elif k == 'rfsub':
                    t = o[1] - t
                elif k == 'fmul':
                    t = t / o[1]
                elif k == 'fnmul':
                    t = -t / o[1]
                elif k == 'fdiv':
                    t = t * o[1]
                elif k == 'rfdiv':
                    t = o[1] / t
                elif k == 'fsqrt':
                    t = t * t
                elif k == 'square':
                    t = math.sqrt(t)
            if ('count',) in ops and t < 1:
                return []
            if real and size == 4 and goal != t:
                near = t = as_float(int.from_bytes(self.pack(t, 4, True), 'little'), 4)
                step = max(abs(t), 1e-30) * 2 ** -24        # rounding on the way: the neighbor that gives the exact value, if there is one
                t = next((x for n in range(12) for x in (single(near + n * step), single(near - n * step)) if forward(ops, x) == goal), near)
            return [self.pack(t, size, real)]
        except (ArithmeticError, ValueError, TypeError):
            return []

    def pack(self, v, size, real):
        if real:
            try:
                return struct.pack('<d' if size == 8 else '<f', max(-3e38, min(3e38, float(v))))[:size]
            except (OverflowError, ValueError):
                return bytes(size)
        return (int(v) & (1 << 8 * size) - 1).to_bytes(size, 'little')

    def values(self, rec, depth=0, equal=False, off=0):
        """What to put where for one compare: ((when, where), bytes), the likeliest first. `equal`: only values that make both sides equal, or the first one `off` more than the second."""
        kind, ea, va, eb, vb, n = rec
        if any(a <= v < a + max(z, 1) for a, z in self.new.items() for v in (va, vb)) or any(x[0][0] == 'new' for x in ea + eb):
            return                              # a block that this run allocated is never null and never at an old address
        for e, v, other, first in ((ea, va, vb, True), (eb, vb, va, False)):
            if not e:
                continue
            if kind == 'tst':
                low = vb & -vb if vb else 1
                goals = [v | other, v & ~other, v ^ low] if first else []
            elif kind == 'float':
                if other != other or abs(other) > 1e37:
                    other = 0.0
                step = max(abs(other) * 1e-3, 1e-3)
                goals = [other, other + step, other - step, other + 1.0, other - 1.0, 0.0, other * 2, other / 2, -other, other + 100.0, other - 100.0, 'any']
            else:
                goals = [other + off if first else other - off] if equal else [other, other + 1, other - 1, 0, 1, other * 2 + 2]
            if kind == 'float' and not equal and 0 < other < 1e30:      # a distance: all its coordinates have to be close together at once
                near = {}
                for src, ops in e:
                    if ('square',) in ops and self.where(src):
                        near.update((self.where(src), data) for data in self.solve((src, ops[:ops.index(('square',))]), math.sqrt(other) / 4, True)[:1])
                if len(near) > 1:
                    yield 'all', tuple(near.items())
            if n == 8 and kind == 'cmp' and STACK <= other < STACK + STACK_SIZE:
                continue                        # the address of a local variable: each version has its own
            pointer = kind == 'cmp' and HEAP <= v < HEAP + HEAP_SIZE
            if off and (pointer or HEAP <= other < HEAP + HEAP_SIZE):
                return
            if pointer and v == other and not equal:            # in a large world two of a type are always the same object
                for src, ops in e:
                    if not ops and (src[0] == 'a' and src[1] != 'x0' or src[0] == 'm' and src[2] == 8 and HEAP <= src[1] < HEAP + HEAP_SIZE and self.where(src) == (-1, src[1])):
                        yield (-1, '=' + (src[1][1:] if src[0] == 'a' else hex(src[1]))), b''
                continue
            for t in goals[:1] if equal or pointer else goals:
                for x in e:
                    src = x[0]
                    if pointer and src[0] == 'a' and src[1] in self.fixed and (t == 0 or src[1] == 'x0'):
                        continue
                    if t == 'any' and len(x[1]) < 2:
                        continue
                    if src[0] == 'f':
                        if depth < 3 and t == goals[0]:
                            for r in src[1]:
                                yield from self.values(r, depth + 1)
                        continue
                    where = self.where(src)
                    if where:
                        for data in self.solve(x, t, kind == 'float'):
                            yield where, data

    def where(self, src):
        b = self.b
        if src[0] == 'm':
            a = src[1]
            if not (HEAP <= a < HEAP + HEAP_SIZE or DATA <= a < len(b.img)) or src[2] not in (1, 2, 4, 8):
                return None
            if a < b.g.bss and not self.shared(a) or b.g.bss <= a < HEAP and b.clean_img[a:a + src[2]] != bytes(src[2]):
                return None                     # a constant, or one that the start of the program puts there
            w = self.writer.get(a & ~3)
            return (w[0], a) if w else (-1, a)
        if src[0] == 'r':
            return src[1], src[2]
        if src[0] == 's':
            return src[1], src[2]
        return -1, src[1]

    def shared(self, at):
        """A variable of the data segment with a name that other files know and that isn't a constant's (kThis, skThis): no compiler can take its value for granted."""
        g = self.b.g
        i = bisect.bisect_right(g.spans, (at, 1 << 60)) - 1
        return i >= 0 and at < sum(g.spans[i]) and any(n and not n.startswith(('_ZL', '_ZZ', '_ZT', '_ZGV')) and not re.search(r'\ds?k[A-Z\d]', n) for n in g.names.get(g.spans[i][0], ()))

    # -- the search
    def each(self, seen):
        end = self.theirs + self.size
        return {y for a, n in seen for y in range(a, min(a + n, end), 4) if y >= self.theirs}

    def sides(self, at):
        w = int.from_bytes(self.b.clean_img[at:at + 4], 'little')
        off = signed(w >> 5, 14) if w >> 25 & 0x3f == 0x1b else signed(w >> 5, 19)
        return at + 4 * off, at + 4

    def impossible(self, pokes, a):
        """Does one of these values say nothing, because no run of the game can have it? Then a difference behind it says nothing either.
        a: the game's run with them."""
        if self.crowded:
            return True                         # more items than there is room for
        heap = lambda v: HEAP <= v < HEAP + HEAP_SIZE
        for (when, where), data in pokes.items():
            v = int.from_bytes(data, 'little')
            if type(where) is str and where[0] not in 'x+':
                continue
            old, full = self.was.get(where) if when < 0 else None, self.types.get(where, '') if when < 0 and type(where) is str else ''
            old = None if old is None else int.from_bytes(old, 'little')
            if len(data) == 1 and old is not None and old < 2 <= v:
                return True                     # a bool, perhaps. Where it is a count, other runs have more than 1
            if len(data) != 8 or not v:
                continue
            if STACK <= v < STACK + STACK_SIZE and not (old and STACK <= old < STACK + STACK_SIZE):
                return True                     # each version has its variables in other places
            if when < 0 and any(at <= v < at + max(size, 1) for at, size in a.made.items()):
                return True                     # what was there before leads to a block that the run itself asked for
            if when > 0 and when <= len(a.trace) and str(a.trace[when - 1][0]).startswith('alloc'):
                return True                     # new gives a block that nobody has
            pointer = step_of(full)
            if (pointer or old and heap(old)) and (0 < v < 0x10000 or v >> 48):
                return True                     # an address where nothing is, but not null
            # `at - items >= 1` is what the compiler makes of `index >= 1`, counted in bytes: what turns it around leads into the middle of an item
            if v % (pointer or 4) and (heap(v) or pointer) and not (old and old & 3):
                return True
            # a pointer may go on in its object, or lead to the same place of another one, but two objects can't overlay each other
            if when < 0 and old and heap(old) and heap(v):
                (a0, a1), (b0, b1) = self.object_at(old), self.object_at(v)
                if a0 and b0 and a0 != b0 and v - b0 != old - a0 and v != b0 and v != b1:
                    return True
            # nor can what an object leads to begin in the middle of its own variables; its own buffer for a short text can, but that is a multiple of 8
            if type(where) is int and when < 0 and heap(v) and v & 7:
                b0, b1 = self.object_at(v)
                if b0 <= where < b1 and not (old and b0 <= old < b1):
                    return True
        return False

    def object_at(self, at):
        """Start and end of the made-up object that the address is in or right behind, or (0, 0)"""
        best = 0, 0
        for a, size in self.b.world.sizes.items():
            if a <= at < a + size and a > best[0]:
                best = a, a + size
        return best

    def attempt(self, k, pokes, cov, always=False):
        """Runs both with these values if the game's gets anywhere new. (new places, difference or None); `always` says None for the places when the game's run failed"""
        b = self.b
        self.runs += 1
        b.seen = set()
        try:
            regs = self.start(k, pokes)
            a = self.run(False, regs, k)
            got = self.each(b.seen)
            self.ends[a.err] += 1
            self.stuck = a.err in (bench.ENDLESS, 'too many calls')
            if a.err or not got - cov and not always:
                return None if always else set(), None
            o = self.run(True, regs, k)
            odd = b.world.odd
            if o.err and odd:
                return None if always else set(), None
            if o.err:
                if o.err == bench.ENDLESS or 'stand-in' in o.err or 'many calls' in o.err:
                    return set(), None
                if self.impossible(pokes, a):
                    return None if always else set(), None
                return got - cov, f'game ok, ours {o.err}'
            d = b.judge(self.sig, a, o, lambda: self.run(False, regs, k))
            if d and (odd or self.impossible(pokes, a)):        # says nothing: a compiler may do anything with a value outside its enum
                return None if always else set(), None
            return got - cov, d
        except (MemoryError, TypeError, struct.error):
            return set(), None
        finally:
            b.reset()

    def go(self, seconds, came=(), edges=True):
        """Gives how many runs with new code agreed; b.seen grows by what they reached."""
        if getattr(self.b, 'second', None) is not None:         # a second look collects every difference, those that say nothing, too
            return 0
        try:
            return self.steer(seconds, came, edges)
        except (LookupError, ValueError, TypeError, AttributeError, ArithmeticError, RecursionError, struct.error, uc.UcError) as e:
            # a mistake here must not cost what the ordinary runs have shown; it is written down, so that somebody corrects it
            self.b.reset()
            trace = e.__traceback__
            while trace.tb_next:
                trace = trace.tb_next
            try:
                with open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'build', 'steer_errors.txt'), 'a', encoding='utf-8') as f:
                    f.write(f'{self.name} {type(e).__name__}: {e} (line {trace.tb_lineno})\n')
            except OSError:
                pass
            return len(self.found)

    def steer(self, seconds, came, edges):
        b, keep = self.b, self.b.seen
        t0, cov = time.process_time(), self.each(keep)
        self.cov0 = cov0 = len(cov)
        ways = {}                               # the two sides of each branch of the function
        for p in range(self.theirs, self.theirs + self.size, 4):
            if self.is_branch(p):
                ways[p] = [s for s in self.sides(p) if self.theirs <= s < self.theirs + self.size and s not in self.never and
                           f'{p - self.theirs:x}>{s - self.theirs:x}' not in self.closed]

        def open_():
            return {(p, s) for p, both in ways.items() if p in cov for s in both if s not in cov}
        late = lambda: time.process_time() - t0 > seconds
        try:
            todo, worlds = [], iter(came)        # the ordinary runs: (number, blocks of the game's function)
            good = {k for k, _ in came}
            failed = iter([k for k in range(12) if k not in good])
            while not late() and open_():
                if todo:
                    k0, pokes = todo.pop()
                else:                           # another made-up world, if it comes to an open branch that wasn't tried from six others
                    k0, blocks = next(worlds, (None, ()))
                    if k0 is None:
                        k0 = next(failed, None)             # the first ones that failed, often at an index into a list that is too large
                        if k0 is None or self.tries['repair'] >= 12:
                            break
                    here, pokes = self.each(blocks), {}
                    if blocks and not any(p in here and self.tries[p, s, 'worlds'] < 6 for p, s in open_()):
                        continue
                b.seen = set()
                try:
                    regs = self.start(k0, pokes)
                    same = self.same(regs.x)
                    end = self.run(False, regs, k0, True).err
                except (MemoryError, TypeError, struct.error) as e:
                    self.ends[f'trace: {type(e).__name__} {e}'] += 1
                    b.reset()
                    continue
                b.reset()
                self.ends[f'traces with {len(self.branches)} branches, {self.steps // 1000}k steps'] += 1
                branches = self.branches
                if end and 'UNMAPPED' in end:
                    self.repair(k0, pokes, cov, keep, todo)
                for j in same:
                    if self.tries['=', j] < 4 and not late():
                        self.tries['=', j] += 1
                        new = {(-1, f'={j}'): b'', **pokes}
                        got, d = self.attempt(k0, new, cov)
                        if d:
                            self.diffs.append((0, 0, k0, new, d))
                        elif got:
                            cov |= got
                            keep |= {(y, 4) for y in got}
                            self.found.append((k0, new, 4 * len(got)))
                            todo.append((k0, new))
                for p, s in sorted(open_()):
                    if p not in branches or late():
                        continue
                    self.tries[p, s, 'worlds'] += 1
                    done = set()
                    for rec in (r for occ in branches[p] for r in occ):
                        for where, data in self.values(rec):
                            if s in cov or len(done) > 80 or late():
                                break
                            if (where, data) in done:
                                continue
                            done.add((where, data))
                            self.tries[p, s] += 1
                            new = {**pokes, **(dict(data) if where == 'all' else {where: data})}
                            self.stuck = False
                            got, d = self.attempt(k0, new, cov)
                            for n in range(1, 4) if self.stuck and where != 'all' and where[0] < 0 and where[1] in self.was and self.tries[p, s, 'loop'] < 6 else ():
                                self.tries[p, s, 'loop'] += 1       # a loop that waits for somebody else to change it back
                                new = {**pokes, where: data, (n, where[1]): self.was[where[1]]}
                                got, d = self.attempt(k0, new, cov)
                                if got:
                                    break
                            if d:
                                self.tries[p, s, 'bad'] += 1
                                if self.tries[p, s, 'bad'] <= 3:
                                    self.diffs.append((p - self.theirs, s - self.theirs, k0, new, d))
                                if self.tries[p, s, 'bad'] > 6:
                                    break
                            elif got:
                                cov |= got
                                keep |= {(y, 4) for y in got}
                                self.found.append((k0, new, 4 * len(got)))
                                todo.append((k0, new))
                        if s in cov:
                            break
                    if s not in cov and self.tries[p, s, 'lists'] < 3 and not late():
                        self.lists(p, s, k0, pokes, cov, keep, todo)
                    if s not in cov and self.tries[p, s, 'fields'] < 3 and not late():
                        self.fields(p, s, k0, pokes, cov, keep, todo)
            if edges:
                self.edges(came, cov, keep, late)
        finally:
            b.seen = keep
        self.left = sorted((p - self.theirs, s - self.theirs, self.tries[p, s]) for p, s in open_())
        return len(self.found)

    def repair(self, k0, pokes, cov, keep, todo):
        """The game's run ended at an address that isn't there: when a number took part in it, it was an index that the list doesn't have. The first item instead."""
        for (src, ops) in self.last:
            where = self.where(src) if src[0] in 'ms' and src[-1] == 4 else None
            if not where or (where, bytes(4)) in pokes.items() or self.tries['repair'] >= 12:
                continue
            self.tries['repair'] += 1
            new = {**pokes, where: bytes(4)}
            got, d = self.attempt(k0, new, cov, True)
            if d:
                self.diffs.append((0, 0, k0, new, d))
                continue
            if got:
                cov |= got
                keep |= {(y, 4) for y in got}
                self.found.append((k0, new, 4 * len(got)))
            todo.append((k0, new))
            return

    def fields(self, p, s, k0, pokes, cov, keep, todo):
        """A branch on a field of an object that a stand-in was called with: a method that isn't const may have changed it."""
        calls = [n for n in sorted(self.after.get(p, ()), reverse=True) if n in self.callee and not self.callee[n][0].startswith('_ZNK')][:2]
        done = 0
        for rec in (r for occ in self.branches[p][:2] for r in occ):
            for where, data in self.values(rec):
                if where == 'all' or where[0] != -1 or type(where[1]) is not int or done >= 12:
                    continue
                for n in calls:
                    if not any(v <= where[1] < v + self.sizes.get(v, 0) for v in self.callee[n][1]):
                        continue
                    done += 1
                    new = {**pokes, (n, where[1]): data}
                    got, d = self.attempt(k0, new, cov)
                    if d:
                        self.diffs.append((p - self.theirs, s - self.theirs, k0, new, d))
                        self.tries[p, s, 'fields'] += 3
                        return
                    if got:
                        cov |= got
                        keep |= {(y, 4) for y in got}
                        self.found.append((k0, new, 4 * len(got)))
                        todo.append((k0, new))
                    if s in cov:
                        return
        self.tries[p, s, 'fields'] += bool(done)

    def lists(self, p, s, k0, pokes, cov, keep, todo):
        """A branch on numbers that the function counted up itself: longer lists for its loops."""
        recs = [r for occ in self.branches[p] for r in occ]
        if any(x[0][0] != 'f' for r in recs for x in r[1] + r[3]):
            return
        most = max((v for r in recs for v in (r[2], r[4]) if type(v) is int and v < 100), default=8)
        froms = dict.fromkeys(x[0][1] for occ in self.branches.values() for o in occ for r in o for x in r[1] + r[3] if x[0][0] == 'm' and x[0][2] == 4)
        self.tries[p, s, 'lists'] += 1
        for a in list(froms)[:12]:
            try:
                self.start(k0, pokes)
                there = self.longer(a, 400)
            except MemoryError:
                there = False
            self.b.reset()
            for n in (most + 1, 2 * most + 2, 4 * most + 4) if there else ():
                new = {**pokes, (-1, f'#{a:x}'): n.to_bytes(4, 'little')}
                got, d = self.attempt(k0, new, cov)
                if d:
                    self.diffs.append((p - self.theirs, s - self.theirs, k0, new, d))
                elif got:
                    cov |= got
                    keep |= {(y, 4) for y in got}
                    self.found.append((k0, new, 4 * len(got)))
                    todo.append((k0, new))
                if d or s in cov:
                    return

    def beside(self, at):
        """What has to be tried besides equality for `a < b` and its kind to differ from the same with a number one more or less: how much more the first operand is."""
        for q in range(at + 4, at + 24, 4):
            d = self.ins.get(q) or self.decode(q)
            if d.cond:
                return 1 if d.cond in ('hi', 'ls', 'gt', 'le') else -1 if d.cond in ('hs', 'lo', 'ge', 'lt') else 0
        return 0

    def edges(self, came, cov, keep, late):
        """Each compare once with two equal values, whole numbers also one apart: made-up ones hardly ever are, and only there < and <= or a number and the next one differ."""
        done, worlds = set(), [(k, {}) for k, _ in came[:40]]
        worlds = [w for pair in zip(worlds, [(k, p) for k, p, _ in self.found] + [None] * len(worlds)) for w in pair if w]
        for k0, pokes in worlds[:12]:
            if late():
                return
            try:
                self.run(False, self.start(k0, pokes), k0, True)
            except (MemoryError, TypeError, struct.error):
                self.b.reset()
                continue
            self.b.reset()
            for at, recs in sorted(self.compares.items()):
                if f'{at - self.theirs:x}>{at - self.theirs:x}' in self.closed:       # somebody has read what equal values do there
                    continue
                for off in (0, self.beside(at)) if recs[0][0] == 'cmp' and self.beside(at) else (0,):
                    for rec in (recs[0], recs[-1]) if len(recs) > 1 else recs:
                        if (at, off) in done or late():
                            break
                        if rec[2] == rec[4] + off:
                            done.add((at, off))     # they were in an ordinary run
                            continue
                        for (where, data), _ in zip(self.values(rec, 1, True, off), range(3)):
                            new = {**pokes, **(dict(data) if where == 'all' else {where: data})}
                            got, d = self.attempt(k0, new, cov, True)
                            if got is None:
                                continue
                            done.add((at, off))
                            self.equal += 1
                            if d:
                                self.diffs.append((at - self.theirs, at - self.theirs, k0, new, d))
                            elif got:
                                cov |= got
                                keep |= {(y, 4) for y in got}
                                self.found.append((k0, new, 4 * len(got)))
                            break

    def is_branch(self, at):
        w = int.from_bytes(self.b.clean_img[at:at + 4], 'little')
        return w >> 24 == 0x54 or w >> 25 & 0x3f in (0x1a, 0x1b)

    @staticmethod
    def show(pokes):
        return ', '.join(f'{"start" if w < 0 else f"call {w}"} {hex(p) if type(p) is int else p}={d.hex()}' for (w, p), d in pokes.items())
