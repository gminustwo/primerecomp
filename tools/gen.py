"""Generate C for a whole NSO module.

Usage: gen.py <name> <nso> <base> <outdir> [--hle hle_symbols.txt] [--chunk N] [--simd asm|c]

--simd: FP/SIMD/CRC32 as AArch64 inline asm (default on arm64 hosts) or portable C (default elsewhere).
"""
import os
import sys

if __name__ == '__main__' and sys.argv[1:2] == ['costumes']:  # (the helper program's other job: tools/costumes/command.py)
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'costumes'))
    import command
    sys.exit(command.main(sys.argv[2:]))

import argparse
import bisect
import platform
import re
import struct
import time
from collections import Counter

import unicorn as uc
from unicorn import arm64_const as A

from analyze import eh_frame_functions
import capstone as _capstone
from lifter import Insn, Lifter, Unsupported, bits, emit_asm_batch, hx, sext
from nso import Nso, R_AARCH64_RELATIVE

SCRATCH_MEM = 0x7300000000
_CS = _capstone.Cs(_capstone.CS_ARCH_ARM64, _capstone.CS_MODE_ARM)


def sext26(w):
    v = w & 0x03FFFFFF
    return v - 0x04000000 if v & 0x02000000 else v


def fname(a):
    return f'f_{a:x}'


def sanitize(sym):
    return 'hle_' + re.sub(r'[^A-Za-z0-9_]', '_', sym)


class Module:
    def __init__(self, name, path, base, simd='asm', patches=()):
        self.name = name
        self.nso = Nso(path)
        # code patches from mods (runtime/gamebuild.c --patch): applied to the image before anything reads it
        if patches:
            self.nso.apply_patches(patches, lambda s: print(f'{name}: {s}', flush=True))
        self.base = base
        n = self.nso
        # a mod's code past .text, in the gap before .rodata (the code segment's own pages, zeros until then: where
        # patches put their code caves - issue #154, a translation's text shaping at main + 0x102a4dc, 0x14c past
        # .text): compiled too, up to the end of the patched bytes there
        end = n.text[0] + n.text[1]
        for at, size in getattr(n, 'patched', ()):
            if end <= at < n.rodata[0]:
                end = max(end, min(at + size, n.rodata[0]))
        end = (end + 3) & ~3
        if end > n.text[0] + n.text[1]:
            print(f'{name}: code from a patch past .text: {end - n.text[0] - n.text[1]:#x} bytes, compiled too', flush=True)
        self.lo = base + n.text[0]
        self.hi = base + end
        self.words = struct.unpack(f'<{(end - n.text[0]) // 4}I', bytes(n.image[n.text[0]:end]))
        self.lifter = Lifter(base, simd)
        self.cache = {}
        self.stats = Counter()
        self.mu = None
        self.eh = sorted(base + a for a in eh_frame_functions(n))  # real function starts (unwind info)
        self.unresolved_split = set()  # computed jumps that may land in a later piece (logged)
        self.resumable = set()  # pieces that can be entered at any instruction (see emit_function)

    def in_text(self, a):
        return self.lo <= a < self.hi and a % 4 == 0

    def real_start(self, pc, entry):
        """Start of the real function holding pc (unwind info), or the piece's entry if that is earlier."""
        i = bisect.bisect_right(self.eh, pc) - 1
        return min(entry, self.eh[i]) if i >= 0 else entry

    def table_range(self, br_pc, entry):
        """Where a jump table's targets may lie: the real function holding the br (by unwind info). Pieces split
        off at code pointers inside a function (a switch's `adr` base looks like one) leave case targets in
        other pieces, before or after; those become entries of their own."""
        i = bisect.bisect_right(self.eh, br_pc)
        return self.real_start(br_pc, entry), self.eh[i] if i < len(self.eh) else self.hi

    def word(self, a):
        return self.words[(a - self.lo) // 4]

    def lift(self, a):
        ins = self.cache.get(a)
        if ins is None:
            try:
                ins = self.lifter.lift(self.word(a), a)
            except Unsupported as e:
                self.stats['unsupported'] += 1
                ins = Insn('trap', f'rt_udf(c, {hx(a)}); /* {e} */')
            self.cache[a] = ins
        return ins

    def boundaries(self):
        n, b = self.nso, self.base
        starts = set()
        for a in eh_frame_functions(n):
            starts.add(b + a)
        for name, info, shndx, value, size in n.syms:
            if shndx and (info & 0xF) == 2:
                starts.add(b + value)
        for off, typ, sym, add in n.relocs:
            if typ == R_AARCH64_RELATIVE:
                starts.add(b + add)
        starts = sorted(a for a in starts if self.in_text(a))
        return starts

    # ------------------------------------------------------------ jump tables

    def emu(self):
        if self.mu is None:
            mu = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
            n = self.nso
            mu.mem_map(self.base, len(n.image))
            mu.mem_write(self.base, bytes(n.image))
            mu.mem_map(SCRATCH_MEM, 0x100000)
            mu.reg_write(A.UC_ARM64_REG_CPACR_EL1, 0x300000)
            self.mu = mu
        return self.mu

    def jump_table(self, br_pc, entry, end):
        """Resolve `br xN` targets from a bounds-checked jump table, or None. The recognizers look at the whole
        real function (unwind info), not just this piece: later rounds split functions at other tables' cases,
        sometimes between a table's bounds check and its br."""
        entry, end = self.table_range(br_pc, entry)[0], max(end, self.table_range(br_pc, entry)[1])
        r = self._jump_table_fallthrough(br_pc, entry, end)
        if r is None:
            r = self._jump_table_taken(br_pc, entry, end)
        if r is None:
            r = self._jump_table_masked(br_pc, entry, end)
        return r

    def _jump_table_masked(self, br_pc, entry, end):
        """Form: and idx, src, #(2^k - 1) ; <table math> ; br -- no bounds check, the mask bounds the index
        (memcpy-style alignment dispatch)."""
        a = br_pc - 4
        while a >= entry and br_pc - a <= 4 * 12:
            if self.lift(a).kind not in ('op', 'asm'):
                return None
            w = self.word(a)
            if (w & 0x7F800000) == 0x12000000:  # AND (imm)
                ins = next(_CS.disasm(struct.pack('<I', w), a), None)
                imm = ins.op_str.rsplit('#', 1)[-1] if ins else ''
                mask = int(imm, 0) if imm[:2] == '0x' or imm.isdigit() else 0
                if 0 < mask < 4096 and mask & (mask + 1) == 0:
                    r = self._emulate_table(br_pc, entry, end, a + 4, w & 31, mask + 1, a + 4)
                    if r:
                        return r
            elif (w & 0x7F800000) == 0x53000000 and bits(w, 10, 6) >= bits(w, 16, 6):  # UBFX: a field bounds it too
                width = bits(w, 10, 6) - bits(w, 16, 6) + 1
                if width <= 12:
                    r = self._emulate_table(br_pc, entry, end, a + 4, w & 31, 1 << width, a + 4)
                    if r:
                        return r
            a -= 4
        return None

    def _index_regs(self, start, at, idx):
        """The index register plus registers holding the same value in start..at: sources it was
        copied/masked/extracted from, and copies of those (the table lookup sometimes recomputes the index
        from another copy after the bounds check), with each one's shift: register r holds index << shift
        (a bitfield extract `ubfx rd, src, #8, #8` means src holds the index at bit 8)."""
        def copy_src(w):  # (source, the bit the destination's value starts at in the source)
            if (w & 0x7F800000) == 0x12000000:  # AND (imm)
                return bits(w, 5, 5), 0
            if (w & 0x7FE0FFE0) == 0x2A0003E0:  # MOV (ORR with zr)
                return bits(w, 16, 5), 0
            if (w & 0x7F800000) in (0x53000000, 0x13000000):  # UBFM/SBFM (uxtb, uxth, sxtw, ubfx...)
                immr, imms = bits(w, 16, 6), bits(w, 10, 6)
                return bits(w, 5, 5), (immr if imms >= immr else 0)
            return None, 0
        regs = {idx: 0}
        changed = True
        while changed:
            changed = False
            for a in range(start, at + 4 * 8, 4):  # (and the few instructions after the bounds check)
                if a >= at + 4 * 8 or not self.in_text(a):
                    break
                w = self.word(a)
                rd, (src, lsb) = w & 31, copy_src(w)
                if src is None or src >= 31 or rd >= 31 or rd == src:
                    continue
                if rd in regs and src not in regs:
                    regs[src] = regs[rd] + lsb
                    changed = True
                elif src in regs and rd not in regs and regs[src] >= lsb:
                    regs[rd] = regs[src] - lsb
                    changed = True
        return regs

    def _set_index(self, mu, regs, i):
        for r, shift in (regs.items() if isinstance(regs, dict) else ((r, 0) for r in regs)):
            mu.reg_write(A.UC_ARM64_REG_X0 + r if r < 29 else A.UC_ARM64_REG_X29, i << shift)

    def _emulate_table(self, br_pc, entry, end, start, idx, count, set_at):
        """Run start..br for each index value (set at address set_at), collect targets."""
        mu = self.emu()
        rn = bits(self.word(br_pc), 5, 5)

        def step_to(frm, to):
            pc = frm
            for _ in range(64):
                if pc == to:
                    return True
                mu.emu_start(pc, 0, count=1)
                pc = mu.reg_read(A.UC_ARM64_REG_PC)
            return False

        targets = []
        try:
            for i in range(count):
                for r in range(29):
                    mu.reg_write(A.UC_ARM64_REG_X0 + r, SCRATCH_MEM + 0x80000)
                mu.reg_write(A.UC_ARM64_REG_SP, SCRATCH_MEM + 0x80000)
                a2 = self.real_start(br_pc, entry)
                while a2 < start:
                    w2 = self.word(a2)
                    if (w2 & 0x1F000000) == 0x10000000 or (w2 & 0xFF800000) == 0x91000000:
                        mu.emu_start(a2, 0, count=1)
                    a2 += 4
                if set_at != start and not step_to(start, set_at):
                    return None
                self._set_index(mu, [idx], i)
                if not step_to(set_at, br_pc):
                    return None
                t = mu.reg_read(A.UC_ARM64_REG_X0 + rn if rn < 29 else
                                (A.UC_ARM64_REG_X29 if rn == 29 else A.UC_ARM64_REG_X30))
                lo, hi = self.table_range(br_pc, entry)
                if not (min(lo, entry) <= t < max(end, hi)) or t % 4:
                    return None
                targets.append(t)
        except uc.UcError:
            return None
        return sorted(set(targets))

    def _ls_lo_branches_to(self, t):
        """The b.ls / b.lo instructions that branch to t, ascending: a module-wide index built once. Scanning the whole
        real function for them at each br was most of the generator's time (sdk: 30 of 37 s, its br's in big ranges)."""
        index = getattr(self, '_ls_lo_index', None)
        if index is None:
            index = {}
            for i, w in enumerate(self.words):
                if (w & 0xFF000010) == 0x54000000 and bits(w, 0, 4) in (9, 3):
                    g = self.lo + i * 4
                    index.setdefault(g + sext(bits(w, 5, 19), 19) * 4, []).append(g)
            self._ls_lo_index = index
        return index.get(t, ())

    def _jump_table_taken(self, br_pc, entry, end):
        """Form: cmp idx, #N ; b.ls/b.lo table ... table: <address math> ; br"""
        # start of the block holding the br
        s = br_pc
        while s - 4 >= entry and br_pc - (s - 4) <= 4 * 12 and self.lift(s - 4).kind in ('op', 'asm'):
            s -= 4
        # the b.ls / b.lo in entry..end branching to s, in address order (as a scan of entry..end finds them)
        if self.lo <= entry and end <= self.hi:
            branches = [g for g in self._ls_lo_branches_to(s) if entry <= g < end and (g - entry) % 4 == 0]
        else:
            branches = range(entry, end, 4)
        for g in branches:
            w = self.word(g)
            if (w & 0xFF000010) != 0x54000000 or bits(w, 0, 4) not in (9, 3):
                continue
            t = g + sext(bits(w, 5, 19), 19) * 4
            if t != s:
                continue
            cw = self.word(g - 4) if g - 4 >= entry else 0
            if (cw & 0x7F80001F) != 0x7100001F or bits(cw, 22, 1):
                continue
            limit = bits(cw, 10, 12)
            count = limit + 1 if bits(w, 0, 4) == 9 else limit
            if count <= 0 or count > 4096:
                continue
            return self._emulate_table(br_pc, entry, end, s, bits(cw, 5, 5), count, s)
        return None

    def _jump_table_fallthrough(self, br_pc, entry, end):
        rn = bits(self.word(br_pc), 5, 5)
        # find the guarding b.hi / b.hs and its cmp, scanning backwards
        a = br_pc - 4
        guard = cmp = None
        while a >= entry and br_pc - a <= 4 * 16:
            w = self.word(a)
            if (w & 0xFF000010) == 0x54000000 and bits(w, 0, 4) in (8, 2):
                guard = a
                break
            if self.lift(a).kind in ('b', 'bl', 'blr', 'br', 'ret', 'trap'):
                return None
            a -= 4
        if guard is None:
            return None
        a = guard - 4
        while a >= entry and guard - a <= 4 * 8:
            w = self.word(a)
            # SUBS (imm) with Rd = zr, i.e. CMP #imm
            if (w & 0x7F80001F) == 0x7100001F:
                cmp = a
                break
            if self.lift(a).kind != 'op':
                return None
            a -= 4
        if cmp is None:
            return None
        w = self.word(cmp)
        if bits(w, 22, 1):
            return None
        limit = bits(w, 10, 12)
        count = limit + 1 if bits(self.word(guard), 0, 4) == 8 else limit
        if count <= 0 or count > 4096:
            return None
        idx = bits(w, 5, 5)
        # window start: back from cmp to the first control-flow instruction
        start = cmp
        while start - 4 >= entry and cmp - (start - 4) <= 4 * 12 and self.lift(start - 4).kind in ('op', 'asm'):
            start -= 4
        # the window from `start` first (registers the table math uses besides the index); when replaying it
        # faults (a load through a pointer only known at run time), from the cmp alone: the index is set there
        for s in (start, cmp) if start != cmp else (cmp,):
            r = self._emulate_fallthrough(br_pc, entry, end, s, cmp, idx, count, rn)
            if r is not None:
                return r
        return None

    def _emulate_fallthrough(self, br_pc, entry, end, start, cmp, idx, count, rn):
        idx_regs = self._index_regs(start, cmp, idx)
        mu = self.emu()
        targets = []

        def step_to(frm, to):
            # single-step: Unicorn's `until` is unreliable mid translation-block
            pc = frm
            for _ in range(64):
                if pc == to:
                    return True
                mu.emu_start(pc, 0, count=1)
                pc = mu.reg_read(A.UC_ARM64_REG_PC)
            return False

        try:
            for i in range(count):
                for r in range(29):
                    mu.reg_write(A.UC_ARM64_REG_X0 + r, SCRATCH_MEM + 0x80000)
                mu.reg_write(A.UC_ARM64_REG_SP, SCRATCH_MEM + 0x80000)
                # replay address materialization (ADRP/ADR/ADD-imm) from the function entry, so table
                # bases computed before loops or branches are known
                a2 = self.real_start(br_pc, entry)
                while a2 < start:
                    w2 = self.word(a2)
                    if (w2 & 0x1F000000) == 0x10000000 or (w2 & 0xFF800000) == 0x91000000:
                        mu.emu_start(a2, 0, count=1)
                    a2 += 4
                if not step_to(start, cmp):
                    return None
                self._set_index(mu, idx_regs, i)
                if not step_to(cmp, br_pc):
                    return None
                t = mu.reg_read(A.UC_ARM64_REG_X0 + rn if rn < 29 else
                                (A.UC_ARM64_REG_X29 if rn == 29 else A.UC_ARM64_REG_X30))
                lo, hi = self.table_range(br_pc, entry)
                if not (min(lo, entry) <= t < max(end, hi)) or t % 4:
                    return None
                targets.append(t)
        except uc.UcError:
            return None
        return sorted(set(targets))

    # ------------------------------------------------------------ functions

    def computed_target(self, br_pc, entry):
        """True if the br register comes from address arithmetic (a table) rather than a load."""
        rn = bits(self.word(br_pc), 5, 5)
        a = br_pc - 4
        while a >= entry and br_pc - a <= 4 * 16:
            w = self.word(a)
            if self.lift(a).kind not in ('op', 'asm'):
                return False
            if (w & 31) == rn:
                if (w & 0x1F000000) == 0x0B000000:  # ADD/SUB (shifted or extended register)
                    return True
                if (w & 0x9F000000) == 0x10000000:  # ADR
                    return True
                return False
            a -= 4
        return False

    def scan(self, entry, end):
        """Collect labels and external entries referenced by a function."""
        labels, ext, tables = {entry}, set(), {}
        terminated = False
        for a in range(entry, end, 4):
            ins = self.lift(a)
            if ins.kind in ('b', 'bcond'):
                t = ins.target
                if entry <= t < end:
                    labels.add(t)
                elif self.in_text(t):
                    ext.add(t)
            elif ins.kind == 'bl':
                if self.in_text(ins.target):
                    ext.add(ins.target)
            elif ins.kind == 'br':
                jt = self.jump_table(a, entry, end)
                if jt:
                    tables[a] = jt
                    labels.update(t for t in jt if entry <= t < end)
                    ext.update(t for t in jt if not entry <= t < end)  # (cases in other pieces: their entries)
                    self.stats['jumptables'] += 1
                elif self.computed_target(a, self.real_start(a, entry)):
                    # unresolved table jump: allow jumping to any instruction of the function
                    tables[a] = 'all'
                    self.stats['br_all_labels'] += 1
                    lo, hi = self.table_range(a, entry)
                    if hi > end or lo < entry:  # (the real function goes on past this piece)
                        self.stats['br_unresolved_split'] += 1
                        self.unresolved_split.add(a)
                else:
                    self.stats['br_dispatch'] += 1
            terminated = ins.kind in ('b', 'br', 'ret', 'trap')
        if not terminated and end < self.hi:
            ext.add(end)
        return labels, ext, tables

    def render_single(self, ins, a, jump, refs):
        """C for one lifted instruction (no batching); used for patch variants."""
        k = ins.kind
        if k == 'asm':
            return [emit_asm_batch([ins.asm])]
        if k in ('op', 'trap'):
            return [ins.code]
        if k == 'b':
            return [jump(ins.target)]
        if k == 'bcond':
            return [f'if ({ins.cond}) {{ {jump(ins.target)} }}']
        if k == 'bl':
            t = ins.target
            if self.in_text(t):
                refs.add(t)
                return [f'c->x[30] = {hx(a + 4)}; {fname(t)}(c);']
            return [f'c->x[30] = {hx(a + 4)}; c->pc = {hx(t)}; rt_dispatch(c);']
        if k == 'blr':
            return [f'c->pc = {ins.target}; c->x[30] = {hx(a + 4)}; rt_dispatch(c);']
        if k == 'br':
            return [f'c->pc = {ins.target}; __attribute__((musttail)) return rt_dispatch(c);']
        if k == 'ret':
            return ['return;']
        raise Unsupported(k)

    def emit_function(self, entry, end, labels, tables, hle):
        out = [f'void {fname(entry)}(Cpu *c) {{']
        if entry in hle:
            out.append(f'    {sanitize(hle[entry])}(c);')
            out.append('}')
            return out
        out.append(f'    FN_ENTER({hx(entry)});')
        resumable = entry in self.resumable
        if resumable:  # (a jump into the middle of this piece from another one: runtime/dispatch.c dispatch_slow)
            out.append('    if (__builtin_expect(c->resume != 0, 0)) { c->pc = c->resume; c->resume = 0; goto L_dispatch; }')
        batch = []
        refs = set()

        def flush():
            if batch:
                out.append('    ' + emit_asm_batch(batch))
                batch.clear()

        def jump(t):
            if entry <= t < end:
                return f'goto L_{t:x};'
            if not self.in_text(t):
                return f'c->pc = {hx(t)}; __attribute__((musttail)) return rt_dispatch(c);'
            refs.add(t)
            return f'__attribute__((musttail)) return {fname(t)}(c);'

        # Functions with jump tables also get the all-instruction fallback: a table whose emulation
        # missed some cases then still reaches the right instruction instead of aborting.
        all_labels = bool(tables) or resumable
        if all_labels:
            labels = set(range(entry, end, 4))
        last = None
        for a in range(entry, end, 4):
            ins = self.lift(a)
            if a in labels:
                flush()
                out.append(f'L_{a:x}:;')
            if a in PATCHES:  # hand-written replacement for one instruction (tools/patches.py)
                flush()
                out.append('    ' + PATCHES[a](self, a))
                last = 'op'
                continue
            k = ins.kind
            if k == 'asm':
                if len(batch) >= 24:
                    flush()
                batch.append(ins.asm)
                try:
                    emit_asm_batch(batch)
                except Unsupported:
                    batch.pop()
                    flush()
                    batch.append(ins.asm)
                last = k
                continue
            flush()
            if k == 'op' or k == 'trap':
                out.append('    ' + ins.code)
            elif k == 'b':
                out.append('    ' + jump(ins.target))
            elif k == 'bcond':
                out.append(f'    if ({ins.cond}) {{ {jump(ins.target)} }}')
            elif k == 'bl':
                t = ins.target
                if self.in_text(t):
                    refs.add(t)
                    out.append(f'    c->x[30] = {hx(a + 4)}; {fname(t)}(c);')
                else:
                    out.append(f'    c->x[30] = {hx(a + 4)}; c->pc = {hx(t)}; rt_dispatch(c);')
            elif k == 'blr':
                out.append(f'    c->pc = {ins.target}; c->x[30] = {hx(a + 4)}; rt_dispatch(c);')
            elif k == 'br':
                jt = tables.get(a)
                if jt == 'all':
                    out.append(f'    c->pc = {ins.target}; goto L_dispatch;')
                    continue
                if jt:
                    cases = ' '.join(f'case {hx(t)}: {jump(t)}' for t in jt)  # (a later piece: tail call)
                    out.append(f'    switch ({ins.target}) {{ {cases} default: break; }}')
                    out.append(f'    c->pc = {ins.target}; goto L_dispatch;')
                    continue
                out.append(f'    c->pc = {ins.target}; __attribute__((musttail)) return rt_dispatch(c);')
            elif k == 'ret':
                out.append('    return;')
            last = k
        flush()
        if last not in ('b', 'br', 'ret', 'trap'):
            out.append('    ' + jump(end) if end < self.hi else f'    rt_udf(c, {hx(end)});')
        if all_labels:
            out.append('L_dispatch:')
            cases = ' '.join(f'case {hx(t)}: goto L_{t:x};' for t in range(entry, end, 4))
            out.append(f'    switch (c->pc) {{ {cases} default: break; }}')
            out.append('    __attribute__((musttail)) return rt_dispatch(c);')
        out.append('}')
        self._refs = refs
        return out


from patches import PATCHES


def write_if_changed(path, text):
    """Leaves unchanged chunks untouched so make only recompiles what a patch affected."""
    try:
        with open(path) as f:
            if f.read() == text:
                return
    except FileNotFoundError:
        pass
    with open(path, 'w') as f:
        f.write(text)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('name')
    ap.add_argument('nso')
    ap.add_argument('base', type=lambda s: int(s, 0))
    ap.add_argument('outdir')
    ap.add_argument('--hle')
    ap.add_argument('--chunk', type=int, default=1500)  # functions per file at most
    ap.add_argument('--chunk-bytes', type=int, default=1500000)  # and about this much C (even compile times)
    ap.add_argument('--big-fn', type=int, default=100000)  # bytes of C from which a function gets its own file
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--simd', choices=('asm', 'c'),
                    default='asm' if platform.machine().lower() in ('arm64', 'aarch64') else 'c')
    # a mod's code patch (.ips / .pchtxt; any number, lowest priority first): applied if it is for this module
    ap.add_argument('--patch', action='append', default=[])
    # a program built from decomp/ (tools/decomp_main.py): what tools/patches.py does by address, its source does itself
    ap.add_argument('--decomp', action='store_true')
    args = ap.parse_args()
    if args.decomp:
        PATCHES.clear()

    t0 = time.time()
    m = Module(args.name, args.nso, args.base, args.simd, args.patch)
    starts = m.boundaries()
    hle = {}
    if args.hle and os.path.exists(args.hle):
        want = {l.strip() for l in open(args.hle) if l.strip() and not l.startswith('#')}
        for name, info, shndx, value, size in m.nso.syms:
            if shndx and name in want:
                hle[args.base + value] = name

    # Partition text into functions; any branch/call target outside its function becomes a new
    # boundary (splitting the containing function) until a fixpoint is reached.
    start_set = set(starts)
    for i, w in enumerate(m.words):
        if (w & 0xFC000000) == 0x94000000:
            t = m.lo + i * 4 + sext26(w) * 4
            if m.in_text(t):
                start_set.add(t)
    # Code addresses materialized in registers (callbacks, vtables built at runtime): ADR, or
    # ADRP followed shortly by ADD on the same register.
    adrp_regs = {}
    for i, w in enumerate(m.words):
        pc = m.lo + i * 4
        if (w & 0x9F000000) == 0x10000000:  # ADR
            imm = ((w >> 5) & 0x7FFFF) << 2 | ((w >> 29) & 3)
            if imm & (1 << 20):
                imm -= 1 << 21
            if m.in_text(pc + imm):
                start_set.add(pc + imm)
        elif (w & 0x9F000000) == 0x90000000:  # ADRP
            imm = ((w >> 5) & 0x7FFFF) << 2 | ((w >> 29) & 3)
            if imm & (1 << 20):
                imm -= 1 << 21
            adrp_regs[w & 31] = ((pc & ~0xFFF) + (imm << 12), i)
        elif (w & 0xFFC00000) == 0x91000000:  # ADD (imm, 64-bit, no shift)
            rn, rd = (w >> 5) & 31, w & 31
            if rn in adrp_regs and i - adrp_regs[rn][1] <= 8:
                t = adrp_regs[rn][0] + ((w >> 10) & 0xFFF)
                if m.in_text(t):
                    start_set.add(t)
    scanned = {}
    rounds = 0
    while True:
        rounds += 1
        order = sorted(start_set)
        new = set()
        for i, a in enumerate(order):
            end = order[i + 1] if i + 1 < len(order) else m.hi
            key = (a, end)
            if key not in scanned:
                scanned[key] = m.scan(a, end)
            new |= scanned[key][1] - start_set
        if not new:
            break
        start_set |= new
    entries = {}
    for i, a in enumerate(order):
        end = order[i + 1] if i + 1 < len(order) else m.hi
        labels, ext, tables = scanned[(a, end)]
        entries[a] = (end, labels, tables)
    # Computed jumps whose real function was split into several pieces may land in another piece, at any
    # instruction: unresolved ones, and resolved tables too (an emulated table can miss cases; within a piece the
    # all-instruction fallback catches those). Every piece of such a function can be entered anywhere (the runtime
    # finds the piece).
    spans = []
    for a, (end, labels, tables) in entries.items():
        for br, t in tables.items():
            lo, hi = m.table_range(br, a)
            if lo < a or hi > end:
                spans.append((lo, hi))
    for lo, hi in spans:
        i = bisect.bisect_left(order, lo)
        while i < len(order) and order[i] < hi:
            m.resumable.add(order[i])
            i += 1
    print(f'{args.name}: {len(m.resumable)} resumable functions', file=sys.stderr)
    print(f'{args.name}: {len(starts)} boundaries, {len(entries)} functions, {rounds} rounds, {dict(m.stats)}, '
          f'{time.time() - t0:.0f}s', file=sys.stderr)

    os.makedirs(args.outdir, exist_ok=True)
    order = sorted(entries)
    if args.limit:
        order = order[:args.limit]
    nchunks = 0
    ci = 0
    pending = None  # (address, lines, refs) of a big function that starts the next file
    while ci < len(order) or pending:
        body, refs, size, fns = [], set(), 0, []
        while (pending or ci < len(order)) and len(fns) < args.chunk and size < args.chunk_bytes:
            if pending:
                a, lines, r = pending
                pending = None
            else:
                a = order[ci]
                ci += 1
                end, labels, tables = entries[a]
                lines = m.emit_function(a, end, labels, tables, hle)
                r = getattr(m, '_refs', set())
                m._refs = set()
            n = sum(len(l) + 1 for l in lines)
            if n > args.big_fn and fns:  # (a big function gets a file of its own: they compile in parallel)
                pending = (a, lines, r)
                break
            body += lines
            size += n
            fns.append(a)
            refs |= r
            if n > args.big_fn:
                break
        path = os.path.join(args.outdir, f'{args.name}_{nchunks:03d}.c')
        text = ['#include "cpu.h"\n' + ('#include "simd.h"\n' if m.lifter.sc else '')]
        text += [f'void {fname(r)}(Cpu *c);\n' for r in sorted(refs)]
        text += [f'void {sanitize(hle[a])}(Cpu *c);\n' for a in sorted(set(hle) & set(fns))]
        text += ['\n'.join(body), '\n']
        write_if_changed(path, ''.join(text))
        nchunks += 1
        # (the start screen's setup reads these for its progress bar: runtime/gamebuild.c)
        print(f'{args.name}: progress {ci}/{len(order)} files {nchunks}', file=sys.stderr, flush=True)
    for fn in os.listdir(args.outdir):  # an earlier run's extra chunks
        mm = re.fullmatch(re.escape(args.name) + r'_(\d{3})\.c', fn)
        if mm and int(mm.group(1)) >= nchunks:
            os.remove(os.path.join(args.outdir, fn))
    import io
    with io.StringIO() as f:
        f.write('#include "cpu.h"\n')
        for a in order:
            f.write(f'void {fname(a)}(Cpu *c);\n')
        f.write(f'const uint64_t {args.name}_fn_addrs[] = {{\n')
        f.write(',\n'.join(hx(a) for a in order))
        f.write('};\n')
        f.write(f'const GuestFn {args.name}_fn_ptrs[] = {{\n')
        f.write(',\n'.join(fname(a) for a in order))
        f.write('};\n')
        f.write(f'const uint64_t {args.name}_fn_count = {len(order)};\n')
        f.write(f'const unsigned char {args.name}_fn_resumable[] = {{\n')
        f.write(','.join('1' if a in m.resumable else '0' for a in order))
        f.write('};\n')
        write_if_changed(os.path.join(args.outdir, f'{args.name}_table.c'), f.getvalue())
    print(f'{args.name}: wrote {nchunks} chunks, {time.time() - t0:.0f}s total', file=sys.stderr)


if __name__ == '__main__':
    main()
