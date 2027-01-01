"""Gather what is known about some classes: brief.py CLASS [CLASS...] [--re PATTERN] [--calls]

Writes build/brief/<first class>/:
  functions.tsv   every function: address, size, grade so far, symbol, C++ name (add --re for free functions)
  asm.txt         their instructions, with calls, strings, floats and named data spelled out
  vtables.txt     the classes' virtual tables, in order: which slot is which function, and whose
  refs.txt        for each function, its file and line in the older games' decompilations (tools/refs.py), then their headers
  callers.txt     (--calls) who calls each function: helps with parameter meanings and return types
These hold game code: they stay in the git-ignored build/ folder.
"""
import argparse
import collections
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import MD, ROOT, Game  # noqa: E402
import refs  # noqa: E402
from worklist import demangled, older, plain  # noqa: E402


def show_data(g, t):
    """What an address holds, in words."""
    if t in g.names:
        return min(g.names[t])
    if t >= g.bss:
        return f'bss {t:#x}'
    raw = g.image[t:t + 200]
    s = raw.split(b'\0')[0]
    if len(s) > 1 and all(32 <= c < 127 or c in (9, 10) for c in s):
        return f'{t:#x} "{s.decode()}"'
    f = struct.unpack('<4f', raw[:16])
    w = struct.unpack('<4I', raw[:16])
    nice = ' '.join(f'{x:.7g}' if x == 0 or 1e-6 < abs(x) < 1e7 else f'{y:#x}' for x, y in zip(f, w))
    return f'{t:#x} [{nice}]'


def disassemble(g, at, size, dem):
    out, page = [], {}
    for i in MD.disasm(g.image[at:at + size], at):
        note = ''
        m, ops = i.mnemonic, i.op_str
        if m in ('b', 'bl') or m.startswith('b.'):
            t = int(ops.lstrip('#'), 16)
            if not at <= t < at + size:
                note = dem.get(g.entry.get(t, ''), g.entry.get(t, 'import or unnamed'))
        elif m == 'adrp':
            r, t = ops.split(', #')
            page[r] = int(t, 16)
        else:
            q = re.match(r'(\w+), \[?(\w+)(?:, #(0x[0-9a-f]+|\d+))?\]?$', ops)
            if q and q[2] in page and (m == 'add' or m.startswith('ldr')):
                note = show_data(g, page[q[2]] + int(q[3] or '0', 0))
            w = re.match(r'(w\d+), #(0x[0-9a-f]+)$', ops)
            if m == 'mov' and w and int(w[2], 16) >= 0x30000000:
                note = f"{struct.unpack('<f', struct.pack('<I', int(w[2], 16)))[0]:.7g}f"
        out.append(f'{i.address - at:5x}  {m:8} {ops}' + (f'    ; {note}' if note else ''))
    return '\n'.join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('classes', nargs='+')
    ap.add_argument('--re', default='')
    ap.add_argument('--calls', action='store_true')
    a = ap.parse_args()
    g = Game.load()
    dem = demangled(g)
    out = os.path.join(ROOT, 'build', 'brief', re.sub(r'\W+', '_', a.classes[0]))
    os.makedirs(out, exist_ok=True)
    grades = {}
    try:
        for rows in json.load(open(os.path.join(ROOT, 'build', 'report.json'))).values():
            grades.update({g.addr.get(n): gr for n, _, gr, _ in rows})
    except OSError:
        pass
    pick = [at for at, n in sorted(g.entry.items())
            if any(re.search(rf'(^|\s){re.escape(c)}(<.*?>)?::', dem[n].split('(')[0]) for c in a.classes)
            or a.re and re.search(a.re, dem[n])]
    with open(os.path.join(out, 'functions.tsv'), 'w', encoding='utf-8') as f:
        for at in pick:
            n = g.entry[at]
            f.write(f'{at:#x}\t{g.size[n]}\t{grades.get(at, "")}\t{n}\t{dem[n]}\n')
    with open(os.path.join(out, 'asm.txt'), 'w', encoding='utf-8') as f:
        for at in pick:
            n = g.entry[at]
            f.write(f'==== {dem[n]}\n==== {n}  {at:#x} size {g.size[n]}\n{disassemble(g, at, g.size[n], dem)}\n\n')
    with open(os.path.join(out, 'vtables.txt'), 'w', encoding='utf-8') as f:
        for c in a.classes:
            for sym, at in g.addr.items():
                if sym.startswith('_ZTV') and re.fullmatch(rf'_ZTVN?{len(c)}{re.escape(c)}E?', sym):
                    f.write(f'==== {sym} {at:#x} size {g.size[sym]}\n')
                    for i in range(g.size[sym] // 8):
                        v, = struct.unpack_from('<Q', g.image, at + 8 * i)
                        name = min(g.names[v]) if v in g.names else hex(v)
                        f.write(f'{i - 2:4}  +{8 * (i - 2):#x}  {dem.get(name, name)}\n')
    index = refs.load()
    with open(os.path.join(out, 'refs.txt'), 'w', encoding='utf-8') as f:
        for at in pick:
            cls, _, method = plain(dem[g.entry[at]]).rpartition('::')
            key = older(cls, method)
            hits = [(game, index[game][key][0]) for game in refs.GAMES if key in index[game]]
            if hits:
                f.write(f'{dem[g.entry[at]]}\n' + ''.join(
                    f'    {game}  {refs.source(game, file)}:{refs.where(game, file, key)}\n' for game, file in hits))
        bases = {refs.plain_class(c.split('::')[0]) for c in a.classes}
        f.write('\nheaders:\n')
        for game, (root, _) in refs.GAMES.items():
            for d, _, files in os.walk(os.path.join(root, 'include')):
                for name in files:
                    if os.path.splitext(name)[0] in bases:
                        f.write(f'    {game}  {os.path.join(d, name).replace(os.sep, "/")}\n')
    if a.calls:
        want, hits = set(pick), collections.defaultdict(set)
        words = struct.unpack(f'<{g.text[1] // 4}I', g.image[:g.text[1] // 4 * 4])
        spans = sorted(g.entry)
        import bisect
        for i, w in enumerate(words):
            if w & 0x7C000000 == 0x14000000:
                t = 4 * i + ((w & 0x3FFFFFF) - ((w & 0x2000000) << 1)) * 4
                if t in want:
                    hits[t].add(g.entry[spans[bisect.bisect_right(spans, 4 * i) - 1]])
        with open(os.path.join(out, 'callers.txt'), 'w', encoding='utf-8') as f:
            for at in pick:
                f.write(f'{dem[g.entry[at]]}\n' + ''.join(f'    {dem[n]}\n' for n in sorted(hits[at])[:12]))
    total = sum(g.size[g.entry[x]] for x in pick)
    print(f'{len(pick)} functions, {total} bytes: {out}')


if __name__ == '__main__':
    main()
