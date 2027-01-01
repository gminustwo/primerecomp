"""Metroid Prime Remastered's files: packages, models, materials, skeletons, textures, read from the player's own game
files (romfs)."""

import collections
import os
import re
import struct

import numpy as np

import native

ALL = {}  # asset id -> [(package, entry)]
NAME = {}  # name -> ids
INV = collections.defaultdict(list)  # id -> names
KIND = {}  # id -> type
_root = ''
_data = {}


def open_game(romfs):
    """reads what is in the packages of romfs"""
    global _root
    _root = romfs.replace('\\', '/').rstrip('/') + '/'
    for d in (ALL, NAME, INV, KIND, _data):
        d.clear()
    paks = sorted(
        os.path.join(d, f).replace('\\', '/') for d, _, fs in os.walk(_root) for f in fs if f.endswith('.pak')
    )
    for p in paks:
        A, N = package(p)
        s = p[len(_root) :]
        for u, n in N:
            k = bytes.fromhex(u)
            k2 = (k[:4][::-1] + k[4:6][::-1] + k[6:8][::-1] + k[8:]).hex()
            NAME.setdefault(n, set()).add(u if u in A else k2)
        for u, a in A.items():
            ALL.setdefault(u, []).append((s, a))
    for n, us in NAME.items():
        for u in us:
            INV[u].append(n)
    KIND.update({u: a[0][1][0] for u, a in ALL.items()})


def package(p):
    with open(p, 'rb') as h:
        h.seek(0x20)
        t = h.read(0x20)
        n = struct.unpack_from('<Q', t, 4)[0]
        h.seek(0x20)
        b = h.read(0x20 + n)
    A = {}
    N = []
    o = 0x20
    while o + 0x18 <= len(b):
        k = b[o : o + 4]
        n = struct.unpack_from('<Q', b, o + 4)[0]
        q = o + 0x18
        o = q + n
        if k == b'ADIR':
            c = struct.unpack_from('<I', b, q)[0]
            s = (n - 4) // c
            for i in range(c):
                e = q + 4 + i * s
                A[b[e + 4 : e + 20].hex()] = (
                    b[e : e + 4].decode('latin1'),
                    *struct.unpack_from('<II', b, e + 20),
                    *struct.unpack_from('<QQQ', b, e + 28),
                )
        if k == b'STRG':
            c = struct.unpack_from('<I', b, q)[0]
            q += 4
            for i in range(c):
                l = struct.unpack_from('<I', b, q + 20)[0]
                N.append((b[q + 4 : q + 20].hex(), b[q + 24 : q + 24 + l].decode('latin1')))
                q += 24 + l
    return A, N


def unpack(b, n):
    m = struct.unpack_from('<I', b, 0)[0]
    return b[4 : 4 + n] if m == 0 else native.lz(b, n, m)


def raw(u, pak=None):
    p, a = next((x for x in ALL[u] if pak is None or x[0] == pak))
    with open(_root + p, 'rb') as f:
        f.seek(a[3])
        return f.read(a[5]), a, p


def data(u):
    if u not in _data:
        b, a, _ = raw(u)
        _data[u] = b if a[4] == a[5] else unpack(b, a[4])
    return _data[u]


def find(h, kind=None):
    return next(x for x in ALL if x.endswith(h) and (kind is None or KIND[x] == kind))


def chunks(b, o, end):
    while o + 0x18 <= end:
        k = b[o : o + 4]
        n = struct.unpack_from('<Q', b, o + 4)[0]
        v = struct.unpack_from('<I', b, o + 12)[0]
        s = struct.unpack_from('<Q', b, o + 16)[0]
        yield k.decode('latin1'), o + 0x18 + s, n, v, s
        o += 0x18 + s + n


def meta(u):
    p, a = ALL[u][0]
    with open(_root + p, 'rb') as f:
        f.seek(0x20)
        t = f.read(0x20)
        f.seek(0x20)
        toc = f.read(0x20 + struct.unpack_from('<Q', t, 4)[0])
    for k, o, n, v, s in chunks(toc, 0x20, len(toc)):
        if k == 'META':
            for i in range(struct.unpack_from('<I', toc, o)[0]):
                e = o + 4 + i * 20
                if toc[e : e + 16].hex() == u:
                    at = o + struct.unpack_from('<I', toc, e + 16)[0]
                    return toc[at + 4 : at + 4 + struct.unpack_from('<I', toc, at)[0]]


def readmodel(u=None, b=None, m=None):
    if b is None:
        b = data(u)
    if m is None:
        m = meta(u)
    M = dict(kind=b[0x14:0x18].decode(), bytes=b, meta=m, ch={})
    for k, o, n, v, s in chunks(b, 0x20, len(b)):
        M['ch'][k] = (o, n, v)
    o, n, _ = M['ch']['HEAD']
    M['bounds'] = struct.unpack_from('<6f', b, o + 4)
    M['head'] = b[o : o + n]
    if 'SKHD' in M['ch']:
        o, n, _ = M['ch']['SKHD']
        M['skhd'] = b[o : o + n]
    o, n, _ = M['ch']['MESH']
    c = struct.unpack_from('<I', b, o)[0]
    M['mesh'] = [struct.unpack_from('<HBBIIHBB', b, o + 4 + 16 * i) for i in range(c)]
    M['meshrest'] = b[o + 4 + 16 * c : o + n]
    o, n, _ = M['ch']['VBUF']
    c = struct.unpack_from('<I', b, o)[0]
    o += 4
    M['vb'] = []
    for i in range(c):
        nv, nc = struct.unpack_from('<II', b, o)
        o += 8
        C = [struct.unpack_from('<5I', b, o + 20 * j) for j in range(nc)]
        o += 20 * nc
        M['vb'].append((nv, C, b[o]))
        o += 1
    o, n, _ = M['ch']['IBUF']
    c = struct.unpack_from('<I', b, o)[0]
    M['ib'] = struct.unpack_from(f'<{c}I', b, o + 4)
    v = [struct.unpack_from('<I', m, i)[0] for i in range(0, len(m) - 3, 4)]
    M['metav'] = v
    k = 3
    reads = [tuple(v[k + 2 * i : k + 2 + 2 * i]) for i in range(v[2])]
    k += 2 * v[2]
    nb = v[k]
    k += 1
    vb = [tuple(v[k + 4 * i : k + 4 + 4 * i]) for i in range(nb)]
    k += 4 * nb
    ni = v[k]
    k += 1
    ib = [tuple(v[k + 4 * i : k + 4 + 4 * i]) for i in range(ni)]
    M['reads'] = reads
    M['vbraw'] = []
    M['ibraw'] = []
    M['modes'] = []
    for L, D in ((vb, 'vbraw'), (ib, 'ibraw')):
        for r, at, cs, us in L:
            s = reads[r][1] + at
            x = b[s : s + cs]
            M['modes'].append(x[0])
            M[D].append((x, us))
    return M


def buf(M, D, i):
    x, us = M[D][i]
    if isinstance(x, bytes):
        x = unpack(x, us)
        assert len(x) == us
    return x


VERTEX = {
    0x22: ('<f2', 4),
    0x15: ('u1', 4),
    0x14: ('<f2', 2),
    0x18: ('<f2', 2),
    0x25: ('<f4', 3),
    0x16: ('u1', 4),
    0x28: ('<f4', 4),
    0x17: ('u1', 4),
}


def vbuffers(M, i):
    nv, C, nb = M['vb'][i]
    first = 2 * i
    out = {}
    for b, off, stride, fmt, sem in C:
        d = buf(M, 'vbraw', first + b)
        t, n = VERTEX[fmt]
        a = np.frombuffer(d, np.uint8).reshape(nv, stride)[:, off : off + n * np.dtype(t).itemsize]
        out[sem] = np.ascontiguousarray(a).view(t).reshape(nv, n)
    return out


def indices(M, i):
    x = buf(M, 'ibraw', i)
    return np.frombuffer(x, '<u2' if M['ib'][i] == 1 else '<u4').astype(np.int64)


def materials(b, M):
    o, n, _ = M['ch']['MTRL']
    m = b[o : o + n]
    x, c = struct.unpack_from('<II', m, 0)
    q = 8
    out = []
    for i in range(c):
        s = q
        l = struct.unpack_from('<I', m, q)[0]
        name = m[q + 4 : q + 4 + l].decode()
        q += 4 + l
        sh = m[q : q + 16].hex()
        sh2 = m[q + 16 : q + 32].hex()
        q += 32
        fl, h = struct.unpack_from('<II', m, q)
        q += 8
        nt = struct.unpack_from('<I', m, q)[0]
        q += 4
        tags = [m[q + 4 * j : q + 4 * j + 4].decode() for j in range(nt)]
        q += 4 * nt
        ni = struct.unpack_from('<I', m, q)[0]
        q += 4
        ints = []
        for j in range(ni):
            ints.append(
                (m[q : q + 4].decode(), m[q + 4 : q + 8].decode(), m[q + 8 : q + 10].hex())
                if False
                else m[q : q + 10].hex()
            )
            q += 10
        out.append(dict(i=i, name=name, shader=sh, shader2=sh2, flags=fl, hash=h, tags=tags, ints=ni, start=s, q=q))
        nd = struct.unpack_from('<I', m, q)[0]
        q += 4
        q += 8 * nd  # table of tag and type
        d = []
        for j in range(nd):
            t = m[q : q + 4].decode('latin1')
            k = m[q + 4 : q + 8].decode('latin1')
            q += 8
            if k == 'TXTR':
                u = m[q : q + 16].hex()
                q += 16
                if u != '0' * 32:
                    d.append((t, 'TXTR', u, q - 16, m[q : q + 20].hex()))
                    q += 20
                else:
                    d.append((t, 'TXTR', None, q - 16, ''))
            elif k == 'COLR':
                d.append((t, 'COLR', [round(v, 3) for v in struct.unpack_from('<4f', m, q)], q))
                q += 16
            elif k in ('REAL', 'SCLR'):
                d.append((t, 'REAL', round(struct.unpack_from('<f', m, q)[0], 3), q))
                q += 4
            elif k == 'INT1':
                d.append((t, k, struct.unpack_from('<i', m, q)[0], q))
                q += 4
            elif k == 'INT4':
                d.append((t, k, struct.unpack_from('<4i', m, q), q))
                q += 16
            elif k == 'MAT4':
                d.append((t, k, None, q))
                q += 64
            elif k == 'CPLX':
                raise Exception('CPLX')
            else:
                raise Exception((name, t, k, m[q : q + 32].hex()))
        out[-1].update(data=d, end=q)
    assert q == n, (q, n)
    return out, m, o


def skeleton(b):
    o = 0x25
    n = struct.unpack_from('<I', b, o)[0]
    L = b[o + 4 : o + 4 + n].split(b'\0')
    o += 4 + n
    pc, sc = struct.unpack_from('<HH', b, o)
    o += 4
    cn = struct.unpack_from(f'<{pc+sc}I', b, o)
    o += 4 * (pc + sc)
    ref = {}
    k = 0
    for i in range(pc):
        c = struct.unpack_from('<I', b, o)[0]
        assert c == cn[i], (c, cn[i])
        o += 4
        for j in range(c):
            ref[i << 28 | j] = L[k].decode('latin1')
            k += 1
    sets = []
    for i in range(sc):
        c = struct.unpack_from('<I', b, o)[0]
        assert c == cn[pc + i], (i, c, cn[pc + i])
        o += 4 + 4 * c
        sets.append([ref[x] for x in struct.unpack_from(f'<{c}I', b, o)])
        o += 4 * c
    # pose info
    c = b[o]
    o += 2 + 2 * c
    dbg = o
    # animation context
    fc, dc, rs, ds, xs = struct.unpack_from('<BBHHH', b, o)
    o += 8
    o += fc * 6 + rs
    o += 2 * dc + ds - 8 * dc if dc else ds
    o += 2 * fc + xs - 8 * fc if fc else xs
    c, si = struct.unpack_from('<HH', b, o)
    o += 4 + 4 * c
    assert si < sc and c == len(sets[si]), (c, si)
    # absolute context
    fc, nc, o1, o2, o3 = struct.unpack_from('<BHHHH', b, o)
    o += 9 + fc * 6 + o1 + o2 + o3
    c, si = struct.unpack_from('<HH', b, o)
    assert c == len(sets[si]), (c, si)
    nodes = struct.unpack_from(f'<{c}I', b, o + 4)
    o += 4 + 4 * c
    names = sets[si]
    par = struct.unpack_from(f'<{nc}I', b, o)
    o += 4 * nc + 1
    bc, stc, dwc, lc, ex = struct.unpack_from('<HHHHi', b, o)
    o += 12
    bones = struct.unpack_from(f'<{bc}H', b, o)
    q = o + 2 * (bc + stc + dwc)
    leg = struct.unpack_from(f'<{lc}H', b, q)
    q += 2 * lc
    T = np.frombuffer(b, '<f4', (bc + 1 + lc) * 12, q).reshape(-1, 3, 4)
    low = {x & 0xFFFF: (names[i], i) for i, x in enumerate(nodes) if (x >> 16 & 31) != 99}
    nm = []
    for x in bones:
        c = [names[i] for i, y in enumerate(nodes) if y & 0xFFFF == x]
        nm.append('/'.join(c))
    inv = []
    for t in T:
        M = np.eye(4)
        M[:3] = t
        inv.append(np.linalg.inv(M))
    return dict(
        names=nm,
        absinv=T,
        bind=np.array(inv),
        legacy=leg,
        boneCount=bc,
        extra=ex,
        allnames=names,
        nodes=nodes,
        parents=par,
    )


# --- textures
ASTC_SZ = [
    (4, 4),
    (5, 4),
    (5, 5),
    (6, 5),
    (6, 6),
    (8, 5),
    (8, 6),
    (8, 8),
    (10, 5),
    (10, 6),
    (10, 8),
    (10, 10),
    (12, 10),
    (12, 12),
]


def bhigh(rows, cap=16):
    h = 1
    while h < cap and (rows + 7) // 8 > h:
        h *= 2
    return h


def layout(fmt, w, h, mips):
    bw, bh, bpb = block(fmt)
    out = []
    o = 0
    high = bhigh((h + bh - 1) // bh)
    for i in range(mips):
        W_, H = max(1, w >> i), max(1, h >> i)
        c = (W_ + bw - 1) // bw
        r = (H + bh - 1) // bh
        while high > 1 and (r + 7) // 8 <= high // 2:
            high //= 2
        gw = (c * bpb + 63) // 64
        gh = ((r + 7) // 8 + high - 1) // high * high
        out.append((o, c, r, high, gw * gh * 512))
        o += gw * gh * 512
    return out, o


def block(fmt):
    if 53 <= fmt <= 80:
        bw, bh = ASTC_SZ[(fmt - 53) % 14]
        return bw, bh, 16
    if fmt in (12, 13):
        return 1, 1, 4
    if fmt in (20, 21, 26):
        return 4, 4, 8
    if fmt in (22, 23, 24, 25, 28, 29):
        return 4, 4, 16
    if 81 <= fmt <= 84:
        return 4, 4, 16  # BC6H, BC7
    if fmt == 0:
        return 1, 1, 1
    raise Exception(fmt)


def addr(cols, rows, high, bpb):
    x = np.arange(cols * bpb)[None, :]
    y = np.arange(rows)[:, None]
    wide = (cols * bpb + 63) // 64
    g = (y // (8 * high)) * wide * high + (x // 64) * high + (y // 8) % high
    X = x % 64
    Y = y % 8
    return g * 512 + ((X & 0x20) << 3) + ((Y & 6) << 5) + ((X & 0x10) << 1) + ((Y & 1) << 4) + (X & 15)


def swz(lin, cols, rows, high, bpb, size):
    out = np.zeros(size, np.uint8)
    out[addr(cols, rows, high, bpb).ravel()] = np.frombuffer(lin, np.uint8)
    return out.tobytes()


def unswz(d, o, cols, rows, high, bpb):
    a = np.frombuffer(d, np.uint8)
    return a[o + addr(cols, rows, high, bpb)].tobytes()


def bc1(lin, w, h):
    bw, bh = (w + 3) // 4, (h + 3) // 4
    B = np.frombuffer(lin, '<u2').reshape(bh * bw, 4)
    c = B[:, :2].astype(int)
    bits = B[:, 2].astype(np.int64) | B[:, 3].astype(np.int64) << 16

    def rgb(v):
        return np.stack([(v >> 11) * 255 // 31, (v >> 5 & 63) * 255 // 63, (v & 31) * 255 // 31], -1)

    a, b = rgb(c[:, 0]), rgb(c[:, 1])
    op = (c[:, 0] > c[:, 1])[:, None]
    p = np.stack([a, b, np.where(op, (2 * a + b) // 3, (a + b) // 2), np.where(op, (a + 2 * b) // 3, 0)], 1)
    al = np.ones((len(B), 4), int) * 255
    al[~op[:, 0], 3] = 0
    p = np.concatenate([p, al[:, :, None]], 2)
    out = np.zeros((bh * 4, bw * 4, 4), np.uint8)
    for i in range(16):
        s = bits >> (2 * i) & 3
        out[np.arange(bh * bw) // bw * 4 + i // 4, np.arange(bh * bw) % bw * 4 + i % 4] = p[np.arange(bh * bw), s]
    return out[:h, :w]


def astc(lin, w, h, fmt):
    bw, bh, _ = block(fmt)
    return np.frombuffer(native.astc(bytes(lin), w, h, bw, bh, 67 <= fmt <= 80), np.uint8).reshape(h, w, 4).copy()


def parsemeta(m):
    v = struct.unpack_from('<6I', m, 0)
    o = 24
    n = struct.unpack_from('<I', m, o)[0]
    o += 4
    I = [struct.unpack_from('<BII', m, o + 9 * i) for i in range(n)]
    o += 9 * n
    n = struct.unpack_from('<I', m, o)[0]
    o += 4
    B = [struct.unpack_from('<5I', m, o + 20 * i) for i in range(n)]
    assert o + 20 * n == len(m)
    return v, I, B


def texture(u, b=None, m=None):
    if b is None:
        b = raw(u)[0]
        m = meta(u)
    c = {k: (o, n) for k, o, n, v, s in chunks(b, 0x20, len(b))}
    o, n = c['HEAD']
    kind, fmt, w, h, l, x, y, mips = struct.unpack_from('<8I', b, o)
    sizes = struct.unpack_from(f'<{mips}I', b, o + 32)
    tail = b[o + 32 + 4 * mips : o + n]
    v, I, B = parsemeta(m)
    out = bytearray(v[5])
    assert v[3] == c['GPU '][0] - 0x18, (v, c)
    for i, a, s, d, ds in B:
        r = I[i][1]
        out[d : d + ds] = unpack(b[r + a : r + a + s], ds)
    return dict(
        kind=kind,
        fmt=fmt,
        w=w,
        h=h,
        layers=l,
        mips=mips,
        sizes=sizes,
        tail=tail,
        data=bytes(out),
        meta=(v, I, B),
        xy=(x, y),
    )


def image(t, mip=0, layer=0):
    L, tot = layout(t['fmt'], t['w'], t['h'], t['mips'])
    o, c, r, high, s = L[mip]
    bpb = block(t['fmt'])[2]
    ls = len(t['data']) // max(1, t['layers'] if t['kind'] != 2 else 1)
    lin = unswz(t['data'], o + layer * ls, c, r, high, bpb)
    w, h = max(1, t['w'] >> mip), max(1, t['h'] >> mip)
    if t['fmt'] in (12, 13):
        return np.frombuffer(lin, np.uint8).reshape(h, w, 4)
    if t['fmt'] in (20, 21):
        return bc1(lin, w, h)
    if t['fmt'] in (83, 84):
        W = (w + 3) & ~3
        return np.frombuffer(native.bc7(lin, w, h), np.uint8).reshape(-1, W, 4)[:h, :w].copy()
    if 24 <= t['fmt'] <= 29:
        W = (w + 3) & ~3
        d = native.bc(lin, w, h, t['fmt'] // 2 - 9)  # 24, 25: BC3; 26, 27: BC4; 28, 29: BC5
        return np.frombuffer(d, np.uint8).reshape(-1, W, 4)[:h, :w].copy()
    if 53 <= t['fmt'] <= 80:
        return astc(lin, w, h, t['fmt'])
    raise Exception('format %d' % t['fmt'])
