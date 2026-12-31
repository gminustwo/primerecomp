"""Metroid Prime 3: Corruption's files (the Wii disc, and the same game in the Trilogy's MP3/): packages, models, skins,
skeletons, textures, read from the player's own disc."""
import struct
import zlib

import numpy as np

import prime1

IDX = {}  # id -> (package, type, packed, size, where)
NAMES = {}  # name -> (type, id)
_disc = None
_kept = {}


def packages(disc):
    """the game's packages on the disc, {name in small letters, without folder: name on the disc}; empty: not there"""
    names = [n for n in disc.names() if n.lower().endswith('.pak')]
    inside = [n for n in names if n.startswith('MP3/')]
    found = {n.rsplit('/', 1)[-1].lower(): n for n in inside or names if not n.startswith(('MP1/', 'MP2/', 'fe/'))}
    return found if 'samgunfx.pak' in found and 'universearea.pak' in found else {}


def open_game(disc, which=None):
    """disc: disc.open_disc()'s; which: the packages wanted, by name (all of them take a while)"""
    global _disc
    _disc = disc
    IDX.clear(), NAMES.clear(), _kept.clear()
    for n, p in sorted(packages(disc).items()):
        if which is None or n[:-4] in which:
            names, there = package(p)
            for i, e in there.items():
                IDX.setdefault(i, (p, *e))
            for name, t, i in names:
                NAMES.setdefault(name, (t, i))


def package(p):
    """([(name, type, id)], {id: (type, packed, size, where)})"""
    head = _disc.read(p, 0, 0x80)
    version, head_size = struct.unpack_from('>2I', head, 0)
    if version != 2:
        raise ValueError('%s: not one of Metroid Prime 3' % p)
    count, at, parts = struct.unpack_from('>I', head, head_size)[0], head_size + 0x40, {}
    for i in range(count):
        k, n = struct.unpack_from('>4sI', head, head_size + 4 + 8 * i)
        parts[k] = at, n
        at += n
    b = _disc.read(p, *parts[b'STRG'])
    names, o = [], 4
    for _ in range(struct.unpack_from('>I', b, 0)[0]):
        e = b.index(b'\0', o)
        t, i = struct.unpack_from('>4sQ', b, e + 1)
        names.append((b[o:e].decode('latin1'), t.decode('latin1'), i))
        o = e + 13
    b = _disc.read(p, *parts[b'RSHD'])
    there, base = {}, parts[b'DATA'][0]
    for j in range(struct.unpack_from('>I', b, 0)[0]):
        z, t, i, n, w = struct.unpack_from('>I4sQ2I', b, 4 + 24 * j)
        there[i] = t.decode('latin1'), z, n, base + w
    return names, there


def lzo(b, size):
    """LZO1X, one piece"""
    out = bytearray()
    o = 0

    def more(n, least):
        nonlocal o
        if n:
            return n
        while not b[o]:
            n += 255
            o += 1
        n += b[o] + least
        o += 1
        return n

    state = 0  # literals after the last match: 0..3, 4 = a run
    t = b[0]
    if t > 17:
        n = t - 17
        o = 1
        out += b[o:o + n]
        o += n
        state = 4 if n > 3 else n
    while True:
        t = b[o]
        o += 1
        if t < 16:
            if state == 0:
                n = more(t, 15) + 3
                out += b[o:o + n]
                o += n
                state = 4
                continue
            if state == 4:
                n, d = 3, 0x801 + (t >> 2) + (b[o] << 2)
            else:
                n, d = 2, 1 + (t >> 2) + (b[o] << 2)
            o += 1
            state = t & 3
        elif t >= 64:
            n, d = (t >> 5) + 1, 1 + (t >> 2 & 7) + (b[o] << 3)
            o += 1
            state = t & 3
        elif t >= 32:
            n = more(t & 31, 31) + 2
            d = 1 + (b[o] >> 2) + (b[o + 1] << 6)
            state = b[o] & 3
            o += 2
        else:
            n = more(t & 7, 7) + 2
            d = (t & 8) << 11 | b[o] >> 2 | b[o + 1] << 6
            state = b[o] & 3
            o += 2
            if not d:
                break
            d += 0x4000
        s = len(out) - d
        if s < 0:
            raise ValueError('a damaged package')
        if d >= n:
            out += out[s:s + n]
        else:
            out += (out[s:] * (n // d + 1))[:n]
        if state:
            out += b[o:o + state]
            o += state
    if len(out) != size:
        raise ValueError('a damaged package: %d of %d bytes' % (len(out), size))
    return bytes(out)


def unpack(b):
    """an asset as it is in the package: CMPD, blocks packed with LZO (pieces of 16 KB) or zlib"""
    if b[:4] != b'CMPD':
        return b
    n = struct.unpack_from('>I', b, 4)[0]
    o, out = 8 + 8 * n, bytearray()
    for i in range(n):
        packed, size = struct.unpack_from('>2I', b, 8 + 8 * i)
        packed &= 0xFFFFFF
        d = b[o:o + packed]
        o += packed
        if packed == size:
            out += d
        elif d[0] == 0x78 and not (d[0] << 8 | d[1]) % 31:
            out += zlib.decompress(d)
        else:
            q, left = 0, size
            while left > 0:
                k = struct.unpack_from('>h', d, q)[0]
                q += 2
                if k < 0:  # a piece that isn't packed
                    piece = d[q:q - k]
                    q -= k
                else:
                    piece = lzo(d[q:q + k], min(left, 0x4000))
                    q += k
                out += piece
                left -= len(piece)
    return bytes(out)


def get(i):
    if i not in _kept:
        p, _, z, n, at = IDX[i]
        b = _disc.read(p, at, n)
        _kept[i] = unpack(b) if z else b
    return _kept[i]


def has(i):
    return i in IDX


def kind(i):
    return IDX[i][1]


def char(i):
    """a character: name, model, skin, [(kind, model, skin)] over it, skeleton"""
    b = get(i)
    e = b.index(b'\0', 2)
    model, skin, n = struct.unpack_from('>2QI', b, e + 1)
    o = e + 21
    over = [(b[o + 20 * j:o + 20 * j + 4].decode('latin1'), *struct.unpack_from('>2Q', b, o + 20 * j + 4))
            for j in range(n)]
    return dict(name=b[2:e].decode('latin1'), model=model, skin=skin, over=over,
                skeleton=struct.unpack_from('>Q', b, o + 20 * n)[0])


def _materials(b, o):
    """a set of materials, and where the next one is"""
    out = []
    n = struct.unpack_from('>I', b, o)[0]
    o += 4
    for _ in range(n):
        size, flags = struct.unpack_from('>2I', b, o)
        attr = struct.unpack_from('>I', b, o + 16)[0]
        end, m = o + 4 + size, dict(flags=flags, attr=attr, passes=[], colors={}, ints={})
        q = o + 32
        while q < end:
            k = b[q:q + 4]
            q += 4
            if k == b'END ':
                break
            if k == b'PASS':
                size = struct.unpack_from('>I', b, q)[0]
                kind, settings, tex, source, anim = b[q + 4:q + 8], *struct.unpack_from('>IQ2I', b, q + 8)
                m['passes'].append(dict(kind=kind.decode('latin1').strip(), settings=settings, tex=tex, source=source,
                                        anim=b[q + 28:q + 4 + size] if anim else b''))
                q += 4 + size
            elif k == b'CLR ':
                m['colors'][b[q:q + 4].decode('latin1').strip()] = tuple(b[q + 4:q + 8])
                q += 8
            elif k == b'INT ':
                m['ints'][b[q:q + 4].decode('latin1').strip()] = struct.unpack_from('>I', b, q + 4)[0]
                q += 8
            else:
                raise ValueError('an unknown part of a material: %r' % k)
        out.append(m)
        o = end
    return out, o


def model(i):
    """a model: materials, positions, normals, texture coordinates and its surfaces' triangles
    [(material, matrix bank, {what: number for each corner})]"""
    b = get(i)
    magic, version, flags = struct.unpack_from('>3I', b, 0)
    if magic != 0xDEADBABE or version != 5:
        raise ValueError('a model of another kind')
    count, sets = struct.unpack_from('>2I', b, 36)
    sizes = struct.unpack_from('>%dI' % count, b, 44)
    o, parts = (44 + 4 * count + 31) // 32 * 32, []
    for s in sizes:
        parts.append((o, s))
        o += s
    mats, k, o = [], 1, parts[0][0]
    for _ in range(sets):  # (all in the first part, one after another)
        m, o = _materials(b, o)
        mats.append(m)

    def array(kind, width):
        nonlocal k
        o, s = parts[k]
        k += 1
        n = np.dtype(kind).itemsize * width
        return np.frombuffer(b, kind, s // n * width, o).reshape(-1, width)

    M = dict(flags=flags, bounds=struct.unpack_from('>6f', b, 12), mats=mats[0], sets=mats)
    M['P'] = array('>f4', 3).astype(float)
    M['N'] = array('>i2', 3) / 16384. if flags & 2 else array('>f4', 3).astype(float)
    k += 1  # (colors)
    M['UV'] = array('>f4', 2).astype(float)
    if flags & 4:
        M['UV2'] = array('>i2', 2) / 8192.
    M['surf'] = []
    n = struct.unpack_from('>I', b, parts[k][0])[0]
    for o, s in parts[k + 1:k + 1 + n]:
        mat, size, _, _, extra = struct.unpack_from('>5I', b, o + 12)
        bank = struct.unpack_from('>h', b, o + 44)[0]
        at = mats[0][mat]['attr']
        q = o + ((0x4F + extra) & ~31)
        fields = [('m%d' % j, 1) for j in range(8) if at >> (24 + j) & 1]
        fields += [(j, at >> (2 * j) & 3) for j in range(12) if at >> (2 * j) & 3]
        if any(w == 1 and not isinstance(j, str) for j, w in fields):
            raise ValueError('a model with its numbers in the display list')
        fields = [(j, 1 if w < 3 else 2) for j, w in fields]
        step, end, tris = sum(w for _, w in fields), q + (size & 0x7FFFFFFF), []
        while q < end and b[q] & 0xF8 in (0x80, 0x90, 0x98, 0xA0):
            op, c = b[q] & 0xF8, struct.unpack_from('>H', b, q + 1)[0]
            q += 3
            R = np.frombuffer(b, np.uint8, step * c, q).reshape(c, step).astype(np.int32)
            q += step * c
            V, a = [], 0
            for _, w in fields:
                V.append(R[:, a] if w == 1 else R[:, a] << 8 | R[:, a + 1])
                a += w
            if op == 0x90:
                F = [(j, j + 1, j + 2) for j in range(0, c - 2, 3)]
            elif op == 0x98:
                F = [(j, j + 1, j + 2) if j % 2 == 0 else (j + 1, j, j + 2) for j in range(c - 2)]
            elif op == 0xA0:
                F = [(0, j + 1, j + 2) for j in range(c - 2)]
            else:
                F = [t for j in range(0, c - 3, 4) for t in ((j, j + 1, j + 2), (j, j + 2, j + 3))]
            if F:
                tris.append(np.stack(V, 1)[np.array(F)].reshape(-1, len(fields)))
        T = np.concatenate(tris)
        M['surf'].append((mat, bank, {j: T[:, c] for c, (j, _) in enumerate(fields)}))
    return M


def skin(i):
    """a skin: [[(bone, weight)]] and the banks of ten of them that surfaces use"""
    b = get(i)
    if b[:4] != b'SKIN':
        raise ValueError('a skin of another kind')
    n, o, groups = struct.unpack_from('>I', b, 8)[0], 12, []
    for _ in range(n):
        c = struct.unpack_from('>I', b, o)[0]
        groups.append([struct.unpack_from('>If', b, o + 4 + 8 * j) for j in range(c)])
        o += 8 + 8 * c
    n = struct.unpack_from('>I', b, o)[0]
    return groups, struct.unpack_from('>%dh' % n, b, o + 4)


def skeleton(i):
    """{bone: name, parent, place, turn}"""
    b = get(i)
    n, o, B = struct.unpack_from('>I', b, 0)[0], 4, {}
    for _ in range(n):
        bone, parent = struct.unpack_from('>2I', b, o)
        v = struct.unpack_from('>11f', b, o + 8)
        c = struct.unpack_from('>I', b, o + 52)[0]
        o += 56 + 4 * c
        B[bone] = dict(parent=parent, pos=v[:3], turn=v[3:7], turn2=v[7:11])
    o += 4 + 4 * struct.unpack_from('>I', b, o)[0]
    n = struct.unpack_from('>I', b, o)[0]
    o += 4
    for _ in range(n):
        e = b.index(b'\0', o)
        bone = struct.unpack_from('>I', b, e + 1)[0]
        if bone in B:
            B[bone]['name'] = b[o:e].decode('latin1')
        o = e + 5
    return B


def gctex(i):
    """a texture's picture (the format is Prime 1's)"""
    prime1._kept['TXTR', i] = get(i)
    try:
        return prime1.gctex(i)
    finally:
        prime1._kept.clear()


def meshes(m, s=None):
    """the model m with the skin s in the form of prime1.gcmeshes: [{mat, P, N, UV, W, T}], one vertex for each place,
    normal, texture place and bones; axes turned to the Remastered's"""
    M = model(m)
    groups, banks = skin(s) if s else (None, None)
    by, out = {}, []
    for mat, bank, c in M['surf']:
        n = len(c[0])
        g = np.array(banks[10 * bank:10 * bank + 10])[c['m0'] // 3] if groups else np.zeros(n, int)
        uv = c.get(4)
        by.setdefault(mat, []).append(np.stack([c[0], c[1], uv if uv is not None else np.zeros(n, int), g], 1))
    for mat, rows in sorted(by.items()):
        rows = np.concatenate(rows)
        u, inv = np.unique(rows, axis=0, return_inverse=True)
        UV = M['UV2'] if M['flags'] & 4 and M['mats'][mat]['flags'] & 0x2000 else M['UV']
        out.append(dict(mat=mat, P=prime1.gcv(M['P'][u[:, 0]]), N=prime1.gcv(M['N'][u[:, 1]]),
                        UV=UV[u[:, 2]] if len(UV) else np.zeros((len(u), 2)),
                        W=[groups[k] for k in u[:, 3]] if groups else None, T=inv.reshape(-1, 3)))
    return M, out
