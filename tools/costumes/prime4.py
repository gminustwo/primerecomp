"""Metroid Prime 4: Beyond's files: packages, models, skeletons, textures, read from the player's own unencrypted copy
(a .nup file or a folder with the extracted romfs). Same engine as the Remastered's, a few versions on."""

import re
import struct

import numpy as np

import remaster as R
from disc import PRIME4 as UNIVERSE

VERTEX = dict(R.VERTEX)
VERTEX[0x1E] = ('<u2', 4)
_files = {}  # path in the romfs -> where it can be read
_all = {}  # asset id -> (path, entry)
_name = {}  # name -> ids
_data = {}


def open_copy(files):
    """files: path in the romfs -> a real file"""
    if _files == files:
        return
    for d in (_files, _all, _name, _data):
        d.clear()
    _files.update(files)
    for s, p in files.items():
        A, N = R.package(p)
        for u, a in A.items():
            _all.setdefault(u, (s, a))
        for u, n in N:
            k = bytes.fromhex(u)
            k = (k[:4][::-1] + k[4:6][::-1] + k[6:8][::-1] + k[8:]).hex()
            _name.setdefault(n, set()).add(u if u in A else k)


def named(n, kind):
    return next(u for u in _name[n] if u in _all and _all[u][1][0] == kind)


def ending(e, kind):
    """the asset whose id ends like this"""
    return next(u for u, a in _all.items() if u.endswith(e) and a[1][0] == kind)


def data(u):
    if u not in _data:
        p, a = _all[u]
        with open(_files[p], 'rb') as f:
            f.seek(a[3])
            b = f.read(a[5])
        _data[u] = b if a[4] == a[5] else R.unpack(b, a[4])
    return _data[u]


def meta(u):
    with open(_files[_all[u][0]], 'rb') as f:
        f.seek(0x20)
        t = f.read(0x20)
        f.seek(0x20)
        toc = f.read(0x20 + struct.unpack_from('<Q', t, 4)[0])
    for k, o, n, v, s in R.chunks(toc, 0x20, len(toc)):
        if k == 'META':
            for i in range(struct.unpack_from('<I', toc, o)[0]):
                e = o + 4 + i * 20
                if toc[e : e + 16].hex() == u:
                    at = o + struct.unpack_from('<I', toc, e + 16)[0]
                    return toc[at + 4 : at + 4 + struct.unpack_from('<I', toc, at)[0]]


def model(u):
    """a model: its meshes with their material, vertices and triangles"""
    b = data(u)
    ch = {k: (o, n) for k, o, n, v, s in R.chunks(b, 0x20, len(b))}
    v = struct.unpack(f'<{len(m) // 4}I', m) if (m := meta(u)) else ()
    k = 3
    reads = [v[k + 2 * i : k + 2 + 2 * i] for i in range(v[2])]
    k += 2 * v[2]
    lists = []
    for _ in range(2):
        c = v[k]
        lists.append([v[k + 1 + 5 * i : k + 6 + 5 * i] for i in range(c)])
        k += 1 + 5 * c
    B, X = ([R.unpack(b[reads[r][1] + at :][:cs], us) for r, at, cs, us, _ in L] for L in lists)
    o, n = ch['VBUF']
    c = struct.unpack_from('<I', b, o)[0]
    o += 4
    vb = []
    s = 0
    for i in range(c):
        nc = struct.unpack_from('<I', b, o)[0]
        C = [struct.unpack_from('<5I', b, o + 4 + 20 * j) for j in range(nc)]
        o += 4 + 20 * nc + 4
        ns = b[o]  # streams
        o += 1
        out = {}
        for st, off, stride, fmt, sem in C:
            t, w = VERTEX[fmt]
            a = np.frombuffer(B[s + st], np.uint8).reshape(-1, stride)[:, off : off + w * np.dtype(t).itemsize]
            out[sem] = np.ascontiguousarray(a).view(t).reshape(-1, w)
        vb.append(out)
        s += ns
    o, n = ch['IBUF']
    c = struct.unpack_from('<I', b, o)[0]
    kinds = struct.unpack_from(f'<{c}I', b, o + 4)
    ib = [np.frombuffer(x, '<u2' if q == 1 else '<u4').astype(np.int64) for x, q in zip(X, kinds)]
    o, n = ch['MESH']
    c = struct.unpack_from('<I', b, o)[0]
    mesh = [struct.unpack_from('<HBBIIHBB', b, o + 4 + 16 * i) for i in range(c)]
    return dict(bytes=b, ch=ch, vb=vb, ib=ib, mesh=mesh)




def material(u):
    """a material instance: ({what for: (texture, number of the texture coordinates)}, {what for: color})"""
    b = data(u)
    o, n = next((o, n) for k, o, n, v, s in R.chunks(b, 0x20, len(b)) if k == 'MDAT')
    tex, val = {}, {}
    for m in re.finditer(rb'(?=([A-Z][A-Z0-9]{3})([\x03\x05]))', b[o : o + n]):
        name, at = m[1].decode(), o + m.start() + 5
        if m[2] == b'\x05' and at + 36 <= o + n and b[at : at + 16].hex() in _all:
            tex[name] = b[at : at + 16].hex(), *struct.unpack_from('<I', b, at + 16)
        elif m[2] == b'\x03' and at + 16 <= o + n and name != 'DIFC' or name == 'DIFC' and b[at - 5 - 4 : at - 5] != name:
            val[name] = struct.unpack_from('<4f', b, at)
    return tex, val


def materials(M):
    """the model's materials: [(instance, shader)]"""
    b, (o, n) = M['bytes'], M['ch']['MTRL']
    o += 4
    c, _, head = struct.unpack_from('<3I', b, o)
    o += 12 + 4 * head
    return [(b[o + 38 * i :][:16].hex(), b[o + 38 * i + 16 :][:16].hex()) for i in range(c)]


def texture(u):
    """as remaster.texture(): the header is one number shorter"""
    b = data(u)
    ch = {k: (o, n) for k, o, n, v, s in R.chunks(b, 0x20, len(b))}
    o, _ = ch['HEAD']
    kind, fmt, w, h, layers, _, mips = struct.unpack_from('<7I', b, o)
    m = meta(u)
    size, c = struct.unpack_from('<2I', m, 20)
    reads = [struct.unpack_from('<BII', m, 28 + 9 * i)[1:] for i in range(c)]
    out = bytearray(size)
    # the small sizes, or all: one block
    r, n, at, full, _ = struct.unpack_from('<5I', m, 28 + 9 * c)
    out[at : at + full] = R.unpack(b[reads[r][0] :][:n], full)
    # the large sizes: one block, around it what comes after it, as it is
    r, n, at, full, front, packed, skip = struct.unpack_from('<7I', m, 48 + 9 * c)
    if r:
        d = b[reads[r][0] :][:n]
        block = d[skip : skip + packed]
        out[at : at + front] = block if packed == front else R.unpack(block, front)
        out[at + front : at + full] = d[:skip] + d[skip + packed :]
    return dict(kind=kind, fmt=fmt, w=w, h=h, layers=layers, mips=mips, data=bytes(out))


def picture(u, most=None):
    """its colors, height x width x 4; most: the largest side wanted (a smaller one of its sizes)"""
    t = texture(u)
    i = 0
    while most and max(t['w'], t['h']) >> i > most and i + 1 < t['mips']:
        i += 1
    return R.image(t, i)


def joints():
    """where Samus' joints are: {name: place}, of the bones that her body hangs on"""
    b = data(named('samus_all_onlyskins', 'CHPR'))
    o = 0x2C
    n = struct.unpack_from('<I', b, o)[0]
    words = [x.decode('latin1') for x in b[o + 4 : o + 4 + n].split(b'\0')]
    o += 4 + n
    parts, lists = struct.unpack_from('<2H', b, o)
    counts = struct.unpack_from(f'<{parts + lists}I', b, o + 4)
    o += 4 + 4 * (parts + lists)
    word = {}
    for i in range(parts):
        o += 4
        for j in range(counts[i]):
            word[i << 28 | j] = words[len(word)]
    names, node = [], {}
    for i in range(lists):
        c = counts[parts + i]
        o += 4 + 4 * c
        names.append([word[x] for x in struct.unpack_from(f'<{c}I', b, o)])
        o += 4 * c
    for i, l in enumerate(names):  # the nodes: a number for each name
        at = b.find(struct.pack('<2H', len(l), i), o)
        while at >= 0:
            if b[at + 4 + 4 * len(l) :][:16] == b'\xff' * 16:
                for x, y in zip(struct.unpack_from(f'<{len(l)}I', b, at + 4), l):
                    node.setdefault(x & 0xFFFF, y)
                break
            at = b.find(struct.pack('<2H', len(l), i), at + 1)
        if node:
            break
    first = min(x for x, y in node.items() if y == 'spine_02_bind')
    at = o
    while (at := b.find(struct.pack('<H', first), at)) >= 0:  # the body's bones begin with this one
        c, more, last = struct.unpack_from('<3H', b, at - 12)
        q = at + 2 * (c + more + last)
        if b[at - 13] == 1 and 40 < c < 200 and q + 48 * c <= len(b):
            bones = struct.unpack_from(f'<{c}H', b, at)
            if all(x in node for x in bones):
                T = np.frombuffer(b, '<f4', 12 * c, q).reshape(-1, 3, 4)
                return {node[x]: np.linalg.solve(t[:, :3], -t[:, 3]) for x, t in zip(bones, T.astype(float))}
        at += 1
    raise ValueError("Samus' skeleton isn't there")
