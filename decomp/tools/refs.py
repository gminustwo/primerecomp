"""Where the three older games' decompiled source has a class or function: refs.py NAME [NAME...]

  refs.py CPlayerStateMP1                 files with the class, in each game
  refs.py CMorphBall::ComputeBallMovement the function's file and line, in each game

Prime 1 (GameCube) is the guide for classes that end in MP1, Prime 3 (Wii) for the engine: it is the newest and fully
decompiled. An "MP1", "GOC" or "Base" ending is dropped before comparing. Set MP1_DECOMP, MP2_DECOMP, MP3_DECOMP to use other
folders. The older games' code is only read, never copied into the repo as it is.
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WII = '../../wii/'  # (beside this repo's folder)
GAMES = {
    'mp1': (os.environ.get('MP1_DECOMP', WII + 'prime_trilogy/build/w/mp1/games/mp1'), 'config/GM8E01_02'),
    'mp2': (os.environ.get('MP2_DECOMP', WII + 'prime_trilogy/build/w/mp2/games/mp2'), 'config/G2ME01'),
    'mp3': (os.environ.get('MP3_DECOMP', WII + 'phazon/build/wt5'), 'config/RM3E01_00'),
}


def cw_class(s):
    """The class in a CodeWarrior mangled name's part after the '__'."""
    m = re.match(r'Q(\d)', s)
    count, s = (int(m[1]), s[2:]) if m else (1, s)
    parts = []
    for _ in range(count):
        m = re.match(r'(\d+)', s)
        if not m:
            return ''
        n = int(m[1])
        parts.append(s[m.end():m.end() + n].split('<')[0])
        s = s[m.end() + n:]
    return '::'.join(parts)


def split_name(sym):
    """(class, method) of a CodeWarrior symbol, or None."""
    i = sym.find('__', 2 if sym.startswith('__') else 1)
    # a template's own arguments may hold a '__'
    if '<' in sym[:i]:
        depth, i = 0, -1
        for k, ch in enumerate(sym):
            depth += (ch == '<') - (ch == '>')
            if not depth and k and sym.startswith('__', k):
                i = k
                break
    if i <= 0:
        return None
    cls = cw_class(sym[i + 2:])
    method = sym[:i].split('<')[0]
    last = cls.split('::')[-1]
    return cls, {'__ct': last, '__dt': '~' + last}.get(method, method)


def spans(path):
    out, cur = [], None
    for ln in open(path):
        if ln[:1].strip() and ln.rstrip().endswith(':'):
            cur = ln.strip()[:-1]
        m = re.match(r'\s+\.text\s+start:0x(\w+) end:0x(\w+)', ln)
        if m and cur:
            out.append((int(m[1], 16), int(m[2], 16), cur))
    return sorted(out)


def dtk(folder):
    """(symbol, file, size) of a program described by dtk's symbols.txt and splits.txt."""
    if not os.path.exists(os.path.join(folder, 'splits.txt')):
        return
    table = spans(os.path.join(folder, 'splits.txt'))
    i = 0
    rows = []
    for ln in open(os.path.join(folder, 'symbols.txt')):
        m = re.match(r'(.+?) = \.text:0x(\w+); // type:function(?: size:0x(\w+))?', ln)
        if m:
            rows.append((int(m[2], 16), m[1], int(m[3] or '0', 16)))
    for at, sym, size in sorted(rows):
        while i < len(table) and table[i][1] <= at:
            i += 1
        yield sym, table[i][2] if i < len(table) and table[i][0] <= at else '', size


def rso(folder):
    """The same for Prime 3's modules: one text file per source file."""
    for d, _, files in os.walk(folder):
        if d == folder:
            continue
        for f in files:
            stem, ext = os.path.splitext(f[:-4])
            file = stem.replace('.', '/') + ext
            for ln in open(os.path.join(d, f)):
                m = re.match(r'[0-9A-F]{8} (\S.*)', ln)
                if m:
                    yield m[1].strip(), file, 0


def symbols(game):
    root, conf = GAMES[game]
    conf = os.path.join(root, conf)
    if not os.path.isdir(conf):
        return
    yield from dtk(conf)
    for sub in ('rels', 'modules'):
        folder = os.path.join(conf, sub)
        if os.path.isdir(folder):
            if sub == 'modules':
                yield from rso(folder)
            else:
                for name in sorted(os.listdir(folder)):
                    yield from dtk(os.path.join(folder, name))


def plain_class(cls):
    """A Remastered class name as the older games spell it."""
    return '::'.join(re.sub(r'(MP1)?(GOC)?(MP1)?$', '', p) for p in cls.split('::'))


def load():
    """{game: {'class::method': [file, size]}}, kept in build/refs.json."""
    kept = os.path.join(ROOT, 'build', 'refs.json')
    stamp = [[g, r, os.path.getmtime(os.path.join(r, c)) if os.path.isdir(os.path.join(r, c)) else 0]
             for g, (r, c) in GAMES.items()] + [os.path.getmtime(__file__)]
    try:
        was, out = json.load(open(kept))
        if was == stamp:
            return out
    except (OSError, ValueError):
        pass
    out = {}
    for g in GAMES:
        t = out[g] = {}
        for sym, file, size in symbols(g):
            name = split_name(sym)
            if not name:
                continue
            key = '::'.join(name).lstrip(':')
            # inlines land in whichever file used them first: the class's own file is the better guide
            own = os.path.basename(file).split('.')[0] == name[0].split('::')[0]
            if key not in t or own and os.path.basename(t[key][0]).split('.')[0] != name[0].split('::')[0]:
                t[key] = [file, size]
    os.makedirs(os.path.dirname(kept), exist_ok=True)
    with open(f'{kept}.{os.getpid()}', 'w') as f:
        json.dump([stamp, out], f)
    os.replace(f'{kept}.{os.getpid()}', kept)
    return out


def source(game, file):
    return os.path.join(GAMES[game][0], 'src', file).replace(os.sep, '/')


def where(game, file, name):
    """The line of a function's definition in a source file, or 0."""
    try:
        text = open(source(game, file), encoding='utf-8', errors='replace').read()
    except OSError:
        return 0
    cls, _, method = name.rpartition('::')
    m = re.search(rf'\b{re.escape(cls.split("::")[-1])}\s*(<[^;{{}}]*>)?::\s*{re.escape(method)}\b', text) if cls else \
        re.search(rf'\b{re.escape(method)}\s*\(', text)
    return text.count('\n', 0, m.start()) + 1 if m else 0


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    index = load()
    for want in sys.argv[1:]:
        cls, _, method = want.rpartition('::')
        for g, table in index.items():
            hit = table.get('::'.join(filter(None, (plain_class(cls), method)))) or table.get(want)
            if hit:
                print(f'{g}  {source(g, hit[0])}:{where(g, hit[0], plain_class(cls) + "::" + method)}  {want}')
                continue
            files = {}
            for key, (file, _) in table.items():
                if key.startswith(plain_class(want) + '::'):
                    files[file] = files.get(file, 0) + 1
            for file, n in sorted(files.items(), key=lambda x: -x[1])[:4]:
                print(f'{g}  {source(g, file)}  {n} functions of {plain_class(want)}')


if __name__ == '__main__':
    main()
