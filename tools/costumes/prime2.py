"""Metroid Prime 2: Echoes' files (GameCube, and the same game in the Trilogy): what differs from Prime 1's (prime1.py).
The packages are the same, but their files are packed with LZO; models are version 4 and skeletons hold turned bones."""

import contextlib
import struct

import numpy as np

import convert
import prime1

IDX = {}  # (type, id) -> where it is
NAMES = {}  # name -> (type, id)
_disc = None
_kept = {}


def paks(disc):
    """the packages of Prime 2 on the disc (the Trilogy has the game in MP2/)"""
    names = [n for n in disc.names() if n.lower().endswith('.pak')]
    if any(n.startswith('MP2/') for n in names):
        return sorted(n for n in names if n.startswith('MP2/'))
    return sorted(n for n in names if '/' not in n)


def matches(disc):
    """is this disc Prime 2, or a Trilogy that has it"""
    names = {n.rsplit('/', 1)[-1].lower() for n in paks(disc)}
    # (Prime 1 has Metroid1 to Metroid8 and no SamGunFxMulti)
    return 'samgunfxmulti.pak' in names and 'metroid1.pak' in names


def package(p):
    """what a package holds: names [(name, type, id)] and {(type, id): (packed, size, at)}"""
    size = 0x100000
    while True:
        b = _disc.read(p, 0, size)
        try:
            n, o, names, res = struct.unpack_from('>I', b, 8)[0], 12, [], {}
            for _ in range(n):
                t = b[o : o + 4].decode('latin1')
                i, l = struct.unpack_from('>2I', b, o + 4)
                names.append((b[o + 12 : o + 12 + l].decode('latin1'), t, i))
                o += 12 + l
            n = struct.unpack_from('>I', b, o)[0]
            o += 4
            for _ in range(n):
                z, t, i, s, at = struct.unpack_from('>I4s3I', b, o)
                o += 20
                res[t.decode('latin1'), i] = (z, s, at)
            return names, res
        except struct.error:
            if size >= _disc.size(p):
                raise ValueError('a damaged package: ' + p)
            size *= 4


def open_game(disc):
    global _disc
    _disc = disc
    IDX.clear(), NAMES.clear(), _kept.clear()
    for p in paks(disc):
        if 'audio' in p.lower() or 'midi' in p.lower():
            continue
        names, res = package(p)
        for k, v in res.items():
            IDX.setdefault(k, (p, v))
        for n, t, i in names:
            NAMES.setdefault(n, (t, i))


def has(t, i):
    return (t, i) in IDX


def lzo(s, out):
    """one LZO1X block: s unpacked onto the end of out"""
    o, state, base = 0, 0, len(out)
    if s[0] > 17:
        n = s[0] - 17
        out += s[1 : 1 + n]
        o, state = 1 + n, n if n < 4 else 4
    while True:
        t = s[o]
        o += 1
        if t < 16 and state == 0:
            if t == 0:
                while s[o] == 0:
                    t += 255
                    o += 1
                t += 15 + s[o]
                o += 1
            out += s[o : o + t + 3]
            o += t + 3
            state = 4
            continue
        if t < 16:
            back = 1 + (t >> 2) + (s[o] << 2) + (0x800 if state == 4 else 0)
            n, state = 3 if state == 4 else 2, t & 3
            o += 1
        elif t >= 64:
            back, n, state = 1 + (t >> 2 & 7) + (s[o] << 3), (t >> 5) + 1, t & 3
            o += 1
        else:
            most = 31 if t >= 32 else 7
            n = t & most
            if n == 0:
                while s[o] == 0:
                    n += 255
                    o += 1
                n += most + s[o]
                o += 1
            n += 2
            w = s[o] | s[o + 1] << 8
            o += 2
            state = w & 3
            back = 1 + (w >> 2) if t >= 32 else ((t & 8) << 11) + (w >> 2)
            if back == 0:
                return
            if t < 32:
                back += 0x4000
        at = len(out) - back
        if at < base:
            raise ValueError('a damaged package')
        if back >= n:
            out += out[at : at + n]
        else:
            run = bytes(out[at:])
            out += (run * (n // back + 1))[:n]
        out += s[o : o + state]
        o += state


def get(t, i):
    if (t, i) not in _kept:
        p, (z, s, at) = IDX[t, i]
        b = _disc.read(p, at, s)
        if z:
            n, o, out = struct.unpack_from('>I', b, 0)[0], 4, bytearray()
            while len(out) < n:
                k = struct.unpack_from('>h', b, o)[0]
                o += 2
                if k < 0:  # (the Trilogy: a part that didn't get smaller)
                    out += b[o : o - k]
                else:
                    part = bytearray()
                    lzo(b[o : o + k], part)
                    out += part
                o += abs(k)
            b = bytes(out)
        _kept[t, i] = b
    return _kept[t, i]


def cmdl(b):
    """a model: materials, positions, normals, texture coordinates, and its surfaces' triangles as rows of indices"""
    magic, ver, flags = struct.unpack_from('>3I', b, 0)
    if magic != 0xDEADBABE or ver != 4:
        raise ValueError('not a model of Prime 2')
    n, sets = struct.unpack_from('>2I', b, 36)
    o, at = (44 + 4 * n + 31) // 32 * 32, []
    for s in struct.unpack_from(f'>{n}I', b, 44):
        at.append((o, s))
        o += s
    M = dict(flags=flags, bounds=struct.unpack_from('>6f', b, 12), mats=[], surf=[])
    o = at[0][0]
    n = struct.unpack_from('>I', b, o)[0]
    tex = struct.unpack_from(f'>{n}I', b, o + 4)
    o += 4 + 4 * n
    n = struct.unpack_from('>I', b, o)[0]
    ends = struct.unpack_from(f'>{n}I', b, o + 4)
    base = o + 4 + 4 * n
    for q in (base + e for e in (0, *ends[:-1])):

        def words(k):
            nonlocal q
            q += 4 * k
            return struct.unpack_from(f'>{k}I', b, q - 4 * k)

        f, n = words(2)
        idx = words(n)
        attr, _, _, group = words(4)
        konst = [tuple(struct.pack('>I', x)) for x in words(words(1)[0])] if f & 8 else []
        dst, src = divmod(words(1)[0], 0x10000)
        ind = words(1)[0] if f & 0x400 else None
        chan = words(words(1)[0])
        n = words(1)[0]
        tev = [struct.unpack_from('>4I4B', b, q + 20 * i) for i in range(n)]
        q += 20 * n
        order = [struct.unpack_from('>H2B', b, q + 4 * i) for i in range(n)]
        q += 4 * n
        gen = words(words(1)[0])
        size = words(1)[0]
        M['mats'].append(
            dict(
                flags=f,
                tex=[tex[i] for i in idx],
                attr=attr,
                group=group,
                konst=konst,
                blend=(src, dst),
                ind=ind,
                chan=chan,
                tev=tev,
                order=order,
                texgen=gen,
                uvanim=b[q : q + size],
            )
        )
    k = sets
    vec = [np.frombuffer(b, '>f4', s // 4, o) for o, s in at[k : k + 1]][0]
    M['P'] = vec[: len(vec) // 3 * 3].reshape(-1, 3).astype(np.float32)
    o, s = at[k + 1]
    if flags & 2:
        M['N'] = np.frombuffer(b, '>i2', s // 6 * 3, o).reshape(-1, 3).astype(np.float32) / 16384
    else:
        M['N'] = np.frombuffer(b, '>f4', s // 12 * 3, o).reshape(-1, 3).astype(np.float32)
    o, s = at[k + 3]
    M['U'] = np.frombuffer(b, '>f4', s // 8 * 2, o).reshape(-1, 2).astype(np.float32)
    k += 5 if flags & 4 else 4
    for o, s in at[k + 1 : k + 1 + struct.unpack_from('>I', b, at[k][0])[0]]:
        end = o + s
        mat = struct.unpack_from('>I', b, o + 12)[0]
        q = o + (48 + struct.unpack_from('>I', b, o + 28)[0] + 31) // 32 * 32
        attr = M['mats'][mat]['attr']
        skip = sum(attr >> j & 1 for j in range(24, 32))
        have = [j for j in range(12) if attr >> 2 * j & 3 == 3]
        row, tris = 2 * len(have) + skip, []
        while q < end and b[q] & 0xF8 in (0x80, 0x90, 0x98, 0xA0):
            op, c = b[q] & 0xF8, struct.unpack_from('>H', b, q + 1)[0]
            r = np.frombuffer(b, np.uint8, row * c, q + 3).reshape(c, row).astype(np.int32)
            v = r[:, skip::2] << 8 | r[:, skip + 1 :: 2]
            q += 3 + row * c
            if op == 0x90:
                f = [(j, j + 1, j + 2) for j in range(0, c - 2, 3)]
            elif op == 0x98:
                f = [(j, j + 1, j + 2) if j % 2 == 0 else (j + 1, j, j + 2) for j in range(c - 2)]
            elif op == 0xA0:
                f = [(0, j + 1, j + 2) for j in range(c - 2)]
            else:
                f = [t for j in range(0, c - 3, 4) for t in ((j, j + 1, j + 2), (j, j + 2, j + 3))]
            if f:
                tris.append(v[np.array(f)])
        if tris:
            M['surf'].append((mat, have, np.concatenate(tris)))
    return M


def cskr(b):
    """a skin: for each position its [(bone, weight)]"""
    n, o, groups = struct.unpack_from('>I', b, 0)[0], 4, []
    for _ in range(n):
        c = struct.unpack_from('>I', b, o)[0]
        groups.append(
            (
                [struct.unpack_from('>If', b, o + 4 + 8 * j) for j in range(c)],
                struct.unpack_from('>I', b, o + 4 + 8 * c)[0],
            )
        )
        o += 8 + 8 * c
    o += 4 + 4 * struct.unpack_from('>I', b, o)[0]
    n = struct.unpack_from('>I', b, o)[0]
    if n:
        return [groups[i][0] for i in b[o + 4 : o + 4 + n]]
    return [w for w, n in groups for _ in range(n)]


def cinf(b):
    """a skeleton: bone -> parent, place, name"""
    n, o, B = struct.unpack_from('>I', b, 0)[0], 4, {}
    for _ in range(n):
        i, parent = struct.unpack_from('>2I', b, o)
        B[i] = dict(parent=parent, pos=struct.unpack_from('>3f', b, o + 8), turn=struct.unpack_from('>4f', b, o + 20))
        o += 56 + 4 * struct.unpack_from('>I', b, o + 52)[0]
    o += 4 + 4 * struct.unpack_from('>I', b, o)[0]
    n = struct.unpack_from('>I', b, o)[0]
    o += 4
    for _ in range(n):
        e = b.index(b'\0', o)
        B[struct.unpack_from('>I', b, e + 1)[0]]['name'] = b[o:e].decode()
        o = e + 5
    return B


def gcmeshes(cm, sk=None):
    """like prime1's: one part per material, one vertex per (position, normal, texture coordinate)"""
    M = cmdl(get('CMDL', cm))
    W = cskr(get('CSKR', sk)) if sk else None
    if W:
        W = W + [None] * (len(M['P']) - len(W))
    by, out = {}, []
    for mat, have, T in M['surf']:
        by.setdefault(mat, []).append((have, T.reshape(-1, T.shape[2])))
    for mat, L in sorted(by.items()):
        keys = np.concatenate(
            [
                np.stack([t[:, h.index(0)], t[:, h.index(1)], t[:, h.index(4)] if 4 in h else 0 * t[:, 0]], 1)
                for h, t in L
            ]
        )
        u, inv = np.unique(keys, axis=0, return_inverse=True)
        out.append(
            dict(
                mat=mat,
                P=prime1.gcv(M['P'][u[:, 0]]).astype(float),
                N=prime1.gcv(M['N'][u[:, 1]]).astype(float),
                UV=M['U'][u[:, 2]].astype(float),
                W=[W[i] for i in u[:, 0]] if W else None,
                T=inv.reshape(-1, 3),
                pidx=u[:, 0],
            )
        )
    return M, out


# (Prime 2's skeleton stands where the Remastered's does, so its spine needs no shift)
HERE = {
    'get': get,
    'cmdl': cmdl,
    'cinf': cinf,
    'cskr': cskr,
    'gcmeshes': gcmeshes,
    'SHIFT': {'Spine_2': (0, 0, 0), 'Collar': (0, 0, 0)},
}


@contextlib.contextmanager
def reading():
    """within this, the converter reads Prime 2's files instead of Prime 1's"""
    old = [(m, n, getattr(m, n)) for m in (convert, prime1) for n in HERE if hasattr(m, n)]
    for m, n, _ in old:
        setattr(m, n, HERE[n])
    try:
        yield
    finally:
        for m, n, f in old:
            setattr(m, n, f)
