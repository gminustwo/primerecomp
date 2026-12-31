"""Metroid Prime's files (GameCube, and the same game in the Trilogy): packages, models, skins, skeletons, textures, read
from the player's own disc."""

import struct
import zlib

import numpy as np

IDX = {}  # (type, id) -> where it is
NAMES = {}  # name -> (type, id)
_disc = None
_kept = {}


def open_game(disc):
    """disc: disc.open_disc()'s; reads what is in its packages (the Trilogy has the game in MP1/)"""
    global _disc
    _disc = disc
    IDX.clear(), NAMES.clear(), _kept.clear()
    names = [n for n in disc.names() if n.lower().endswith('.pak')]
    if any(n.startswith('MP1/') for n in names):
        names = [n for n in names if n.startswith('MP1/')]
    for p in sorted(n for n in names if 'Audio' not in n and 'Midi' not in n):
        n, r = package(p)
        for k, v in r.items():
            IDX.setdefault(k, (p, v))
        for nm, t, i in n:
            NAMES.setdefault(nm, (t, i))


def has(t, i):
    return (t, i) in IDX


def package(p):
    b = _disc.read(p, 0, 0x400000)
    v, _, n = struct.unpack_from('>3I', b, 0)
    o = 12
    names = []
    for _ in range(n):
        t = b[o : o + 4].decode('latin1')
        i, l = struct.unpack_from('>2I', b, o + 4)
        names.append((b[o + 12 : o + 12 + l].decode('latin1'), t, i))
        o += 12 + l
    c = struct.unpack_from('>I', b, o)[0]
    o += 4
    res = {}
    for _ in range(c):
        z, t, i, s, at = struct.unpack_from('>I4s3I', b, o)
        o += 20
        res[(t.decode('latin1'), i)] = (z, s, at)
    return names, res


def get(t, i):
    if (t, i) not in _kept:
        p, (z, s, at) = IDX[t, i]
        b = _disc.read(p, at, s)
        _kept[t, i] = zlib.decompressobj().decompress(b[4:]) if z else b
    return _kept[t, i]


def cmdl(b):
    magic, ver, flags = struct.unpack_from('>3I', b, 0)
    assert magic == 0xDEADBABE and ver == 2, (hex(magic), ver)
    bb = struct.unpack_from('>6f', b, 12)
    ns, nm = struct.unpack_from('>2I', b, 36)
    sz = struct.unpack_from(f'>{ns}I', b, 44)
    o = (44 + 4 * ns + 31) // 32 * 32
    S = []
    for s in sz:
        S.append((o, s))
        o += s
    M = dict(flags=flags, bounds=bb, mats=[])
    o = S[0][0]
    nt = struct.unpack_from('>I', b, o)[0]
    tex = struct.unpack_from(f'>{nt}I', b, o + 4)
    o += 4 + 4 * nt
    nmat = struct.unpack_from('>I', b, o)[0]
    ends = struct.unpack_from(f'>{nmat}I', b, o + 4)
    base = o + 4 + 4 * nmat
    M['tex'] = tex
    st = 0
    for e in ends:
        q = base + st
        st = e
        f, ti = struct.unpack_from('>2I', b, q)
        q += 8
        idx = struct.unpack_from(f'>{ti}I', b, q)
        q += 4 * ti
        va, grp = struct.unpack_from('>2I', b, q)
        q += 8
        kon = []
        if f & 8:
            c = struct.unpack_from('>I', b, q)[0]
            kon = [tuple(b[q + 4 + 4 * i : q + 8 + 4 * i]) for i in range(c)]
            q += 4 + 4 * c
        dst, src = struct.unpack_from('>2H', b, q)
        q += 4
        ind = None
        if f & 0x400:
            ind = struct.unpack_from('>I', b, q)[0]
            q += 4
        c = struct.unpack_from('>I', b, q)[0]
        ch = struct.unpack_from(f'>{c}I', b, q + 4)
        q += 4 + 4 * c
        c = struct.unpack_from('>I', b, q)[0]
        q += 4
        tev = [struct.unpack_from('>4I4B', b, q + 20 * i) for i in range(c)]
        q += 20 * c
        to = [struct.unpack_from('>H2B', b, q + 4 * i) for i in range(c)]
        q += 4 * c
        c = struct.unpack_from('>I', b, q)[0]
        tg = struct.unpack_from(f'>{c}I', b, q + 4)
        q += 4 + 4 * c
        us = struct.unpack_from('>2I', b, q)
        uv = b[q + 8 : q + 4 + us[0]] if us[1] else b''
        M['mats'].append(
            dict(
                flags=f,
                tex=[tex[i] for i in idx],
                attr=va,
                konst=kon,
                blend=(src, dst),
                ind=ind,
                chan=ch,
                tev=tev,
                tevtex=to,
                texgen=tg,
                uvanim=(us, uv),
            )
        )
    k = nm
    o, s = S[k]
    P = np.frombuffer(b, '>f4', s // 12 * 3, o).reshape(-1, 3).astype(np.float32)
    o, s = S[k + 1]
    N = (
        np.frombuffer(b, '>i2', s // 6 * 3, o).reshape(-1, 3) / 16384.0
        if flags & 2
        else np.frombuffer(b, '>f4', s // 12 * 3, o).reshape(-1, 3)
    )
    o, s = S[k + 3]
    U = np.frombuffer(b, '>f4', s // 8 * 2, o).reshape(-1, 2).astype(np.float32)
    k += 4
    if flags & 4:
        k += 1
    o, s = S[k]
    nsur = struct.unpack_from('>I', b, o)[0]
    M['surf'] = []
    for i in range(nsur):
        o, s = S[k + 1 + i]
        end = o + s
        mat = struct.unpack_from('>I', b, o + 12)[0]
        dl = struct.unpack_from('>I', b, o + 16)[0] & 0x7FFFFFFF
        ex = struct.unpack_from('>I', b, o + 28)[0]
        q = o + 44 + ex
        q = S[0][0] + (q - S[0][0] + 31) // 32 * 32 if False else (q + 31) // 32 * 32
        at = M['mats'][mat]['attr']
        A = []
        for j in range(12):
            if at >> (2 * j) & 3 == 3:
                A.append(j)
        tris = []
        while q < end and b[q] & 0xF8 in (0x80, 0x90, 0x98, 0xA0):
            op = b[q] & 0xF8
            c = struct.unpack_from('>H', b, q + 1)[0]
            q += 3
            extra = [j for j in range(24, 32) if at >> j & 1]
            st = len(A) * 2 + len(extra)
            R = np.frombuffer(b, np.uint8, st * c, q).reshape(c, st)
            q += st * c
            V = R[:, len(extra) :: 2].astype(np.int32) << 8 | R[:, len(extra) + 1 :: 2]
            if op == 0x90:
                F = [(j, j + 1, j + 2) for j in range(0, c - 2, 3)]
            elif op == 0x98:
                F = [(j, j + 1, j + 2) if j % 2 == 0 else (j + 1, j, j + 2) for j in range(c - 2)]
            elif op == 0xA0:
                F = [(0, j + 1, j + 2) for j in range(c - 2)]
            else:
                F = [t for j in range(0, c - 3, 4) for t in ((j, j + 1, j + 2), (j, j + 2, j + 3))]
            tris.append(V[np.array(F)])
        M['surf'].append((mat, A, np.concatenate(tris)))
    M.update(P=P, N=N.astype(np.float32), U=U)
    return M


def cskr(b):
    n = struct.unpack_from('>I', b, 0)[0]
    o = 4
    G = []
    for i in range(n):
        c = struct.unpack_from('>I', b, o)[0]
        o += 4
        w = [struct.unpack_from('>If', b, o + 8 * j) for j in range(c)]
        o += 8 * c
        nv = struct.unpack_from('>I', b, o)[0]
        o += 4
        G.append((w, nv))
    return G


def cinf(b):
    n = struct.unpack_from('>I', b, 0)[0]
    o = 4
    B = {}
    for i in range(n):
        id, par = struct.unpack_from('>2I', b, o)
        pos = struct.unpack_from('>3f', b, o + 8)
        c = struct.unpack_from('>I', b, o + 20)[0]
        o += 24 + 4 * c
        B[id] = dict(parent=par, pos=pos)
    c = struct.unpack_from('>I', b, o)[0]
    o += 4 + 4 * c
    c = struct.unpack_from('>I', b, o)[0]
    o += 4
    for i in range(c):
        e = b.index(b'\0', o)
        nm = b[o:e].decode()
        id = struct.unpack_from('>I', b, e + 1)[0]
        o = e + 5
        B[id]['name'] = nm
    return B


def c565(v):
    return np.stack([(v >> 11) * 255 // 31, (v >> 5 & 63) * 255 // 63, (v & 31) * 255 // 31, np.full_like(v, 255)], -1)


def c5a3(v):
    v = v.astype(int)
    a = np.stack(
        [(v >> 10 & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v & 31) * 255 // 31, np.full_like(v, 255)], -1
    )
    b = np.stack([(v >> 8 & 15) * 17, (v >> 4 & 15) * 17, (v & 15) * 17, (v >> 12 & 7) * 255 // 7], -1)
    return np.where((v >> 15)[..., None] == 1, a, b)


def cia8(v):
    v = v.astype(int)
    return np.stack([v & 255, v & 255, v & 255, v >> 8], -1)


def tiles(a, w, h, tw, th):  # a: (n,th,tw,...) -> image
    W, H = (w + tw - 1) // tw, (h + th - 1) // th
    a = a[: W * H].reshape((H, W, th, tw) + a.shape[3:])
    a = np.moveaxis(a, 2, 1).reshape((H * th, W * tw) + a.shape[4:])
    return a[:h, :w]


def gctex(id):
    b = get('TXTR', id)
    fmt, w, h, m = struct.unpack_from('>IHHI', b, 0)
    o = 12
    pal = None
    if fmt in (4, 5):
        pf, pw, ph = struct.unpack_from('>IHH', b, o)
        o += 8
        p = np.frombuffer(b, '>u2', pw * ph, o).astype(int)
        o += 2 * pw * ph
        pal = {0: cia8, 1: c565, 2: c5a3}[pf](p)
    d = np.frombuffer(b, np.uint8, -1, o)
    if fmt == 0:
        n = ((w + 7) // 8) * ((h + 7) // 8)
        x = d[: n * 32]
        x = np.stack([x >> 4, x & 15], -1).reshape(n, 8, 8) * 17
        g = tiles(x, w, h, 8, 8)
        im = np.stack([g] * 4, -1)
    elif fmt == 1:
        n = ((w + 7) // 8) * ((h + 3) // 4)
        g = tiles(d[: n * 32].reshape(n, 4, 8), w, h, 8, 4)
        im = np.stack([g] * 4, -1)
    elif fmt == 2:
        n = ((w + 7) // 8) * ((h + 3) // 4)
        x = d[: n * 32].reshape(n, 4, 8)
        g = tiles((x & 15) * 17, w, h, 8, 4)
        a = tiles((x >> 4) * 17, w, h, 8, 4)
        im = np.stack([g, g, g, a], -1)
    elif fmt in (3, 7, 8):
        n = ((w + 3) // 4) * ((h + 3) // 4)
        x = np.frombuffer(b, '>u2', n * 16, o).reshape(n, 4, 4).astype(int)
        im = {3: cia8, 7: c565, 8: c5a3}[fmt](tiles(x, w, h, 4, 4))
    elif fmt == 4:
        n = ((w + 7) // 8) * ((h + 7) // 8)
        x = d[: n * 32]
        x = np.stack([x >> 4, x & 15], -1).reshape(n, 8, 8)
        im = pal[tiles(x, w, h, 8, 8)]
    elif fmt == 5:
        n = ((w + 7) // 8) * ((h + 3) // 4)
        im = pal[tiles(d[: n * 32].reshape(n, 4, 8), w, h, 8, 4)]
    elif fmt == 9:
        n = ((w + 3) // 4) * ((h + 3) // 4)
        x = d[: n * 64].reshape(n, 64)
        r = np.zeros((n, 4, 4, 4), np.uint8)
        r[..., 3] = x[:, 0:32:2].reshape(n, 4, 4)
        r[..., 0] = x[:, 1:32:2].reshape(n, 4, 4)
        r[..., 1] = x[:, 32::2].reshape(n, 4, 4)
        r[..., 2] = x[:, 33::2].reshape(n, 4, 4)
        im = tiles(r, w, h, 4, 4)
    elif fmt == 10:
        n = ((w + 7) // 8) * ((h + 7) // 8)
        B = d[: n * 32].reshape(n * 4, 8).astype(np.int64)
        c0 = B[:, 0] << 8 | B[:, 1]
        c1 = B[:, 2] << 8 | B[:, 3]
        a, bb = c565(c0), c565(c1)
        op = (c0 > c1)[:, None]
        p = np.stack(
            [a, bb, np.where(op, (2 * a + bb) // 3, (a + bb) // 2), np.where(op, (a + 2 * bb) // 3, (a + bb) // 2)], 1
        )
        p[..., 3] = 255
        p[~op[:, 0], 3, 3] = 0
        bits = np.stack([(B[:, 4 + i // 4] >> (6 - 2 * (i % 4))) & 3 for i in range(16)], 1)
        x = p[np.arange(n * 4)[:, None], bits].reshape(n * 4, 4, 4, 4)
        x = x.reshape(n, 2, 2, 4, 4, 4)
        x = np.moveaxis(x, 3, 2).reshape(n, 8, 8, 4)
        im = tiles(x, w, h, 8, 8)
    else:
        raise Exception(fmt)
    return im.astype(np.uint8), fmt, m


def gcv(v):
    v = np.asarray(v)
    return np.stack([-v[..., 0], v[..., 2], v[..., 1]], -1)


def gcmeshes(cm, sk=None):
    """[(material index, positions, normals, uv, bone groups, tris)] with one vertex per (position, normal, uv)."""
    M = cmdl(get('CMDL', cm))
    G = cskr(get('CSKR', sk)) if sk else None
    W = None
    if G:
        W = []
        for w, nv in G:
            W += [w] * nv
        W += [None] * (len(M['P']) - len(W))
    out = []
    by = {}
    for mat, A, T in M['surf']:
        by.setdefault(mat, []).append((A, T.reshape(-1, T.shape[2])))
    for mat, L in sorted(by.items()):
        keys = np.concatenate(
            [
                np.stack([t[:, A.index(0)], t[:, A.index(1)], t[:, A.index(4)] if 4 in A else 0 * t[:, 0]], 1)
                for A, t in L
            ]
        )
        u, inv = np.unique(keys, axis=0, return_inverse=True)
        out.append(
            dict(
                mat=mat,
                P=gcv(M['P'][u[:, 0]]).astype(float),
                N=gcv(M['N'][u[:, 1]]).astype(float),
                UV=M['U'][u[:, 2]].astype(float),
                W=[W[i] for i in u[:, 0]] if W else None,
                T=inv.reshape(-1, 3),
                pidx=u[:, 0],
            )
        )
    return M, out
