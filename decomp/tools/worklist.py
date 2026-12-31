"""What is decompiled and what to do next: worklist.py [--top N] [--classes] [text]

Matches Remastered's functions with those of the three older games' decompilations (tools/refs.py) by class and method
name, groups them by the source file that guides best (Prime 1 for classes ending in MP1, else Prime 3, 2, 1), and
writes the whole table to build/worklist.tsv. --classes groups by Remastered's own classes instead, also those without
a counterpart. Same name means a guide to start from, not that the code is the same.
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import refs  # noqa: E402
from check import GOOD, ROOT, Game  # noqa: E402

CXXFILT = os.environ.get('CXXFILT', 'C:/msys64/ucrt64/bin/c++filt.exe')


def plain(name):
    """A demangled name without template arguments, parameters and return type."""
    name = re.sub(r'operator(<<|>>|<=|>=|->|<|>)', 'operator', name)
    out, depth = '', 0
    for ch in name:
        depth += (ch == '<') - (ch == '>')
        if depth == 0 and ch != '>':
            out += ch
    return out.split('(')[0].split(' ')[-1]


def demangled(g):
    """Every symbol's C++ name, kept in build/names.json."""
    kept = os.path.join(ROOT, 'build', 'names.json')
    if not os.path.exists(kept):
        names = sorted(g.entry.values())
        p = subprocess.run([CXXFILT], input='\n'.join(names), capture_output=True, text=True)
        with open(f'{kept}.{os.getpid()}', 'w') as f:
            json.dump(dict(zip(names, p.stdout.splitlines())), f)
        os.replace(f'{kept}.{os.getpid()}', kept)
    return json.load(open(kept))


def older(cls, method):
    """The name a Remastered method has in the older games."""
    plain_cls = refs.plain_class(cls)
    last, new = cls.split('::')[-1], plain_cls.split('::')[-1]
    return '::'.join(filter(None, (plain_cls, {last: new, '~' + last: '~' + new}.get(method, method))))


def guide(index, cls, method):
    """(game, file) of the best guide for a function, or None."""
    key = older(cls, method)
    for game in ('mp1', 'mp3', 'mp2') if 'MP1' in cls else ('mp3', 'mp2', 'mp1'):
        if key in index[game]:
            return game, index[game][key][0]
    return None


def progress(g):
    """{address: grade} of the last full check."""
    try:
        report = json.load(open(os.path.join(ROOT, 'build', 'report.json')))
    except OSError:
        print('run tools/check.py first for the progress columns')
        return {}
    return {g.addr[name]: grade for rows in report.values() for name, _, grade, _ in rows if name in g.addr}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('only', nargs='?', default='')
    ap.add_argument('--top', type=int, default=25)
    ap.add_argument('--classes', action='store_true')
    a = ap.parse_args()
    g = Game.load()
    dem, index, done = demangled(g), refs.load(), progress(g)
    rows, total = collections.defaultdict(lambda: [0, 0, 0]), [0, 0]
    guided = [0, 0]
    for addr, name in g.entry.items():
        size = g.size[name]
        total[0] += 1
        total[1] += size
        cls, _, method = plain(dem[name]).rpartition('::')
        at = guide(index, cls, method)
        if at:
            guided[0] += 1
            guided[1] += size
        r = rows[cls or '(free functions)'] if a.classes else rows[' '.join(at) if at else '(no counterpart)']
        r[0] += 1
        r[1] += size
        r[2] += done.get(addr) in GOOD
    table = sorted(rows.items(), key=lambda x: -x[1][1])
    with open(os.path.join(ROOT, 'build', 'classes.tsv' if a.classes else 'worklist.tsv'), 'w') as f:
        f.write('guide\tfunctions\tbytes\tdone\n')
        for key, (n, size, ok) in table:
            f.write(f'{key}\t{n}\t{size}\t{ok}\n')
    ok = [x for x, grade in done.items() if grade in GOOD]
    size = sum(g.size[g.entry[x]] for x in ok if x in g.entry)
    print(f'functions: {total[0]}, {total[1] / 1e6:.2f} MB')
    print(f'done: {len(ok)} functions ({100 * len(ok) / total[0]:.2f}%), {size} bytes ({100 * size / total[1]:.3f}%)')
    print(f'with a counterpart in an older game: {guided[0]} functions, {guided[1] / 1e6:.2f} MB\n')
    for key, (n, sz, k) in [t for t in table if a.only in t[0] and t[0] != '(no counterpart)'][:a.top]:
        print(f'{sz:8} bytes {n:5} functions {k:4} done  {key}')


if __name__ == '__main__':
    main()
