"""GameCube models and textures -> Remastered ones, and a package (.pak.patch) that holds them. The game loads it over its
own packages: each new model has the id of the one it replaces."""

import hashlib
import os
import struct
import zlib

import numpy as np

from prime1 import cinf, cmdl, gcmeshes, gctex, gcv, get
from remaster import ALL, buf, data, find, indices, layout, materials, readmodel, skeleton, swz, vbuffers

ARMOR, GLASS, GLOW = 4, 5, 1  # materials of the Varia body used as patterns
A = {}  # the package that is being made: id -> (type, versions, bytes, meta)
CACHE = {}
BLACK = 'b9d7837272a7004c81e0355f4a4b8cc7'
_flat = None
TB = None
fine = False  # the models are fine enough: their normals stay as they are


def flat():
    """the game's own flat normal map"""
    global _flat
    if _flat is None:
        _flat = find('87f95c49c9c1')
    return _flat


def start():
    """a new package"""
    global _flat, TB, fine
    _flat = TB = None
    fine = False
    A.clear(), CACHE.clear()


def newid(s):
    return hashlib.md5(('mpr fusion ' + s).encode()).digest()


def chunk(k, d, v=1):
    return k.encode() + struct.pack('<QIQ', len(d), v, 0) + d


def rfrm(kind, vers, body):
    return b'RFRM' + struct.pack('<QQ', len(body), 0) + kind.encode() + struct.pack('<2I', *vers) + body


def mipchain(im, srgb):
    im = im.astype(np.float64)
    out = [im]
    lin = lambda a: np.concatenate([(a[..., :3] / 255) ** 2.2, a[..., 3:] / 255], -1) if srgb else a / 255
    x = lin(im)
    while x.shape[0] > 1 or x.shape[1] > 1:
        if x.shape[0] > 1:
            x = (x[0::2] + x[1::2]) / 2
        if x.shape[1] > 1:
            x = (x[:, 0::2] + x[:, 1::2]) / 2
        out.append(np.concatenate([x[..., :3] ** (1 / 2.2), x[..., 3:]], -1) * 255 if srgb else x * 255)
    return [np.clip(np.round(m), 0, 255).astype(np.uint8) for m in out]


def txtr(im, srgb):
    h, w = im.shape[:2]
    assert w & (w - 1) == 0 and h & (h - 1) == 0
    ch = mipchain(im, srgb)
    fmt = 13 if srgb else 12
    L, size = layout(fmt, w, h, len(ch))
    G = bytearray(size)
    for m, (o, c, r, high, n) in zip(ch, L):
        G[o : o + n] = swz(m.tobytes(), c, r, high, 4, n)
    head = (
        struct.pack('<8I', 1, fmt, w, h, 1, 0, 0, len(ch))
        + struct.pack(f'<{len(ch)}I', *[m.nbytes for m in ch])
        + bytes.fromhex('03000000010001010100')
    )
    gpu = struct.pack('<I', 0) + bytes(G)
    body = chunk('HEAD', head) + chunk('GPU ', gpu)
    f = rfrm('TXTR', (47, 51), body)
    g = 0x20 + 0x18 + len(head)
    meta = (
        struct.pack('<6I', 5, 0, 0, g, 0x200, size)
        + struct.pack('<I', 1)
        + struct.pack('<BII', 0, 0, len(f))
        + struct.pack('<I', 1)
        + struct.pack('<5I', 0, g + 0x18, len(gpu), 0, size)
    )
    return f, meta


def template():
    global TB
    if TB is None:
        u = find('d95990afc274')
        b = data(u)
        M = readmodel(u)
        L, m, o = materials(b, M)
        TB = (L, m)
    return TB


def hashes(tid):
    """the names (CRC) by which cutscenes reach the replaced model's materials: {class: hash}; kept, so their effects go on working"""
    L, _, _ = materials(data(tid), readmodel(tid))
    out = {}
    for x in L:
        n = x['name'].split(':')[-1].lower()
        k = 1 if ('glass' in n or n.endswith('_visor_mat')) else 3 if 'visor_add' in n else 0 if 'armor' in n else None
        if k is not None:
            out.setdefault(k, x['hash'])
    return out


def material(kind, name, tex, T=None, h=None):
    L, m = T or template()
    x = L[kind]
    e = bytearray(m[x['start'] : x['end']])
    for d in x['data']:
        if d[1] == 'TXTR' and d[0] in tex:
            o = d[3] - x['start']
            assert e[o : o + 16].hex() == d[2]
            e[o : o + 16] = bytes.fromhex(tex[d[0]])
    l = struct.unpack_from('<I', e, 0)[0]
    q = 4 + l + 32
    assert struct.unpack_from('<2I', e, q) == (x['flags'], x['hash'])
    key = zlib.crc32(name.encode() + b''.join(bytes.fromhex(v) for v in tex.values()))
    struct.pack_into('<I', e, q + 4, key if h is None else h)
    n = name.encode()
    return struct.pack('<I', len(n)) + n + bytes(e[4 + l :])


def unwrap(x):
    """texture coordinates moved near 0..1 (half floats are too coarse at 4..5): one whole-number shift per triangle"""
    T = x['T']
    uv = x['UV']
    s = np.floor(uv[T].mean(1) + 1e-6)
    key = np.concatenate([T.reshape(-1, 1), np.repeat(s, 3, 0)], 1)
    u, inv = np.unique(key, axis=0, return_inverse=True)
    i = u[:, 0].astype(int)
    return dict(
        mat=x['mat'], P=x['P'][i], N=x['N'][i], UV=uv[i] - u[:, 1:], W=[x['W'][j] for j in i], T=inv.reshape(-1, 3)
    )


def tangents(P, N, UV, T):
    e1, e2 = P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]
    d1, d2 = UV[T[:, 1]] - UV[T[:, 0]], UV[T[:, 2]] - UV[T[:, 0]]
    r = d1[:, 0] * d2[:, 1] - d2[:, 0] * d1[:, 1]
    r = np.where(abs(r) < 1e-12, 1e-12, r)
    t = (e1 * d2[:, 1:] - e2 * d1[:, 1:]) / r[:, None]
    b = (e2 * d1[:, :1] - e1 * d2[:, :1]) / r[:, None]
    tt = np.zeros_like(P)
    bb = np.zeros_like(P)
    nrm = lambda a: a / np.maximum(np.linalg.norm(a, axis=1, keepdims=True), 1e-12)
    for k in range(3):
        np.add.at(tt, T[:, k], nrm(t))
        np.add.at(bb, T[:, k], nrm(b))
    tt = tt - N * (tt * N).sum(1, keepdims=True)
    bad = np.linalg.norm(tt, axis=1) < 1e-6
    alt = np.cross(N, [0, 1, 0])
    alt[np.linalg.norm(alt, axis=1) < 1e-3] = [1, 0, 0]
    tt[bad] = alt[bad]
    tt = nrm(tt)
    w = np.where((np.cross(N, tt) * bb).sum(1) < 0, -1.0, 1.0)
    return np.concatenate([tt, w[:, None]], 1)


def soften(parts, least=0.0062, turn=0.6):
    """narrow bevels (triangles under 6 mm, not on hands and head) that face elsewhere than the plates beside them catch the light as single bright pixels: they take the plates' normals"""
    P = np.concatenate([x['P'] for x in parts])
    N = np.concatenate([x['N'] for x in parts]).astype(float)
    o = 0
    T = []
    for x in parts:
        T.append(x['T'] + o)
        o += len(x['P'])
    T = np.concatenate(T)
    e = [P[T[:, (i + 1) % 3]] - P[T[:, i]] for i in range(3)]
    a = np.linalg.norm(np.cross(e[0], -e[2]), axis=1)
    thin = a / np.maximum(np.max([np.linalg.norm(v, axis=1) for v in e], 0), 1e-9) < least
    _, w = np.unique(np.round(P * 5000).astype(int), axis=0, return_inverse=True)
    w = w.ravel()
    S = np.zeros((w.max() + 1, 3))
    big = T[~thin]
    for k in range(3):
        np.add.at(S, w[big[:, k]], N[big[:, k]] * a[~thin][:, None])
    L = np.linalg.norm(S, axis=1)
    S /= np.maximum(L, 1e-12)[:, None]
    only = np.ones(len(P), bool)
    only[big.ravel()] = False
    used = np.zeros(len(P), bool)
    used[T.ravel()] = True
    hit = only & used & (L[w] > 1e-9) & ((N * S[w]).sum(1) < turn) & (abs(P[:, 0]) < 0.6) & (P[:, 1] < 1.58)
    N[hit] = S[w[hit]]
    o = 0
    for x in parts:
        x['N'] = N[o : o + len(x['P'])]
        o += len(x['P'])
    return int(hit.sum()), int(used.sum())


SHIFT = {'Spine_2': (0, 0, -0.027), 'Collar': (0, 0, -0.027)}


NAMES = {
    'Skeleton_Root': 'Skeleton_Root',
    'Pelvis': 'pelvis_bind',
    'Spine_1': 'spine_01_bind',
    'Spine_2': 'spine_03_bind',
    'Collar': 'spine_04_bind',
    'L_varias2_SDK': 'L_varia_SDK',
    'R_varias2_SDK': 'R_varia_SDK',
    'GRAPPLE': 'L_elbow',
}


def bonefor(id, B, S, log):
    """GameCube bone id -> (Remastered skin bone, how far the bind position moves)"""
    R = {n: i for i, n in enumerate(S['names'][: S['boneCount']])}
    b = B[id]
    n = b['name']
    p = id
    while True:
        m = NAMES.get(n, n)
        m = next((x for x in R if x.lower() == m.lower()), m)
        if m in R:
            break
        p = B[p]['parent']
        if p not in B:
            m = 'pelvis_bind'
            break
        n = B[p]['name']
    k = R[m]
    src = B.get(p, b)
    d = np.array(SHIFT[n]) if n in SHIFT else S['bind'][k][:3, 3] - src['pos']
    log[b['name']] = (m, np.round(d, 3))
    return k, d


def kept(tid, M0, keep, VB, mesh, mtrl, cls, tw, I, P):
    """keep(name of the material, mesh) -> True for the replaced model's meshes that stay: appended after ours, with their own vertices, materials and flags"""
    L0, m0, _ = materials(data(tid), M0)
    I0 = indices(M0, 0)
    r0 = M0['meshrest']
    n0 = len(M0['mesh'])
    o0 = (2 * n0 + 7) // 8
    used = {}
    stay = lambda z: keep(L0[z[0]]['name'].split(':')[-1], z)
    for q, e in enumerate(M0['mesh']):
        if not stay(e):
            continue
        x = L0[e[0]]
        k = e[1]
        if k not in used:  # only the vertices that kept meshes use
            c0, C, nb = M0['vb'][k]
            u0 = np.unique(np.concatenate([I0[z[3] : z[3] + z[4]] for z in M0['mesh'] if z[1] == k and stay(z)]))
            new = np.zeros(c0, np.int64)
            new[u0] = np.arange(len(u0))
            used[k] = (len(VB), new)
            VB.append(
                (
                    len(u0),
                    struct.pack('<II', len(u0), len(C)) + b''.join(struct.pack('<5I', *c) for c in C) + bytes([nb]),
                    *(
                        np.frombuffer(buf(M0, 'vbraw', 2 * k + j), np.uint8).reshape(c0, -1)[u0].tobytes()
                        for j in (0, 1)
                    ),
                )
            )
        t0 = I0[e[3] : e[3] + e[4]]
        mesh.append((len(mtrl), used[k][0], 0, I.size, t0.size) + tuple(e[5:]))
        mtrl.append(m0[x['start'] : x['end']])
        cls.append(r0[q // 4] >> (2 * (q % 4)) & 3)
        tw.append(r0[o0 + q // 8] >> (q % 8) & 1)
        I = np.concatenate([I, used[k][1][t0]])
        P = np.concatenate([P, vbuffers(M0, k)[0][np.unique(t0)][:, :3]])
    return I, P


def smdl(tid, cm, sk, B, S, mats, f32, log, pre=None, keep=None, switch=None):
    """tid: the Remastered model this replaces (its headers are kept); mats: GameCube material -> (class, material bytes)"""
    M0 = readmodel(tid)
    GM, parts = gcmeshes(cm, sk)
    parts = pre(parts) if pre else parts
    parts = [unwrap(x) for x in parts]
    if not fine:
        log['softened ' + tid[-12:]] = soften(parts)
    order = {0: 0, 2: 1, 1: 2, 3: 3}
    parts.sort(key=lambda x: order[mats[x['mat']][0]])
    vb = []
    ib = []
    mesh = []
    mtrl = []
    nv = 0
    ni = 0
    cls = []
    BI = []
    BW = []
    for x in parts:
        P = np.zeros_like(x['P'])
        bi = np.zeros((len(P), 4), np.uint8)
        bw = np.zeros((len(P), 4))
        for v, w in enumerate(x['W']):
            acc = {}
            mv = np.zeros(3)
            for b, f in w:
                k, d = bonefor(b, B, S, log) if (b not in CACHE) else CACHE[b]
                CACHE[b] = (k, d)
                acc[k] = acc.get(k, 0) + f
                mv += f * d
            P[v] = x['P'][v] + mv
            r = sorted(acc.items(), key=lambda a: -a[1])[:4]
            s = sum(a[1] for a in r)
            for j, (k, f) in enumerate(r):
                bi[v, j] = k
                bw[v, j] = f / s
        N = x['N'] / np.linalg.norm(x['N'], axis=1, keepdims=True)
        T = x['T']
        fn = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]])
        if ((fn * N[T].mean(1)).sum(1) > 0).mean() < 0.5:
            T = T[:, ::-1]
        tg = tangents(P, N, x['UV'], T)
        c, raw_ = mats[x['mat']]
        mesh.append(
            (len(mtrl), 0, 0, ni, T.size, int(c in (0, 2)) | (2 if switch and switch(x['mat']) else 0), 0x40, 0)
        )
        mtrl.append(raw_)
        cls.append(c)
        vb.append((P, N, tg, x['UV'], bi, bw))
        ib.append(T.ravel() + nv)
        nv += len(P)
        ni += T.size
    P, N, tg, UV, bi, bw = [np.concatenate([v[i] for v in vb]) for i in range(6)]
    I = np.concatenate(ib)
    eps = np.full((len(P), 1), 5.96e-8)
    if f32:
        s0 = P.astype('<f4').tobytes()
        st0, f0 = 12, 0x25
        wt = bw.astype('<f4')
        f1 = 0x28
        st1 = 44
    else:
        s0 = np.concatenate([P, eps], 1).astype('<f2').tobytes()
        st0, f0 = 8, 0x22
        wt = bw.astype('<f2')
        f1 = 0x22
        st1 = 36
    s1 = np.concatenate(
        [
            np.concatenate([N, eps], 1).astype('<f2').view(np.uint8),
            tg.astype('<f2').copy().view(np.uint8),
            np.concatenate([UV, np.zeros_like(UV)], 1).astype('<f2').view(np.uint8),
            bi,
            np.ascontiguousarray(wt).view(np.uint8),
        ],
        1,
    )
    assert s1.shape[1] == st1
    s1 = s1.tobytes()
    VB = [
        (
            nv,
            struct.pack('<III', 1, nv, 6)[4:]
            + b''.join(
                struct.pack('<5I', *c)
                for c in (
                    (0, 0, st0, f0, 0),
                    (1, 0, st1, 0x22, 1),
                    (1, 8, st1, 0x22, 2),
                    (1, 16, st1, 0x22, 5),
                    (1, 24, st1, 0x16, 10),
                    (1, 28, st1, f1, 11),
                )
            )
            + b'\2',
            s0,
            s1,
        )
    ]
    tw0 = [int(c == 2) for c in cls]
    if keep:
        I, P = kept(tid, M0, keep, VB, mesh, mtrl, cls, tw0, I, P)
    big = max(v[0] for v in VB) > 65535
    ix = I.astype('<u4' if big else '<u2').tobytes()
    n = len(mesh)
    tw = tw0
    bits = lambda a, k: sum(v << (k * i) for i, v in enumerate(a)).to_bytes((k * n + 7) // 8, 'little')
    nop = sum(c in (0, 2) for c in cls)
    num = list(range(n)) + [i for i in range(n) if cls[i] in (0, 2)] + [i for i in range(n) if cls[i] not in (0, 2)]
    M = (
        struct.pack('<I', n)
        + b''.join(struct.pack('<HBBIIHBB', *m) for m in mesh)
        + bits(cls, 2)
        + bits(tw, 1)
        + struct.pack('<I', 2 * n)
        + struct.pack(f'<{2*n}H', *num)
        + b'\1'
        + struct.pack('<10I', 0, n, n, nop, n + nop, n - nop, n, nop, 0, n)
        + bytes(4)
    )
    V = struct.pack('<I', len(VB)) + b''.join(v[1] for v in VB)
    raws = [x for v in VB for x in v[2:]] + [ix]
    bufs = [struct.pack('<I', 0) + x for x in raws]
    mn, mx = (P.min(0), P.max(0))
    head = struct.pack('<I6f', 0, *mn, *mx) + bytes(5)
    h0 = bytes(M0['skhd'])
    assert struct.unpack_from('<I', h0, 4)[0] == S['boneCount'] and n <= 32
    # (the same meshes have flag 2 in the mesh table, see-through ones lack flag 1: so in all 421 skinned models of the game)
    # SKHD: 0, bones, hash, meshes, words, a bit for each mesh that the character switches on and off (as GHelmetVis in the end cinema), then a state number for each mesh (none if no bit is set)
    sw = sum(1 << i for i, x in enumerate(parts) if switch and switch(x['mat']))
    assert bool(sw) == any(h0[20 : 20 + 4 * struct.unpack_from('<I', h0, 16)[0]]), (
        'this model has parts that are switched: ' + tid
    )
    skhd = h0[:12] + struct.pack('<4I', n, 1, sw, n if sw else 0) + bytes(n if sw else 0)
    vers = {k: v for k, (o, l, v) in M0['ch'].items()}
    pre = b''.join(
        chunk(k, d, vers[k])
        for k, d in (
            ('SKHD', bytes(skhd)),
            ('HEAD', head),
            (
                'MTRL',
                struct.pack('<II', struct.unpack_from('<I', data(tid), M0['ch']['MTRL'][0])[0], n) + b''.join(mtrl),
            ),
            ('MESH', M),
            ('VBUF', V),
            ('IBUF', struct.pack('<II', 1, 2 if big else 1)),
        )
    )
    g = 0x20 + len(pre)
    G = b''.join(bufs)
    f = rfrm('SMDL', (127, 133), pre + chunk('GPU ', G, vers['GPU ']))
    at = [sum(map(len, bufs[:i])) for i in range(len(bufs))]
    e = [(0, at[i], len(bufs[i]), len(raws[i])) for i in range(len(bufs))]
    meta = (
        struct.pack('<5I', 4, g, 1, len(G), g + 0x18)
        + struct.pack('<I', len(e) - 1)
        + b''.join(struct.pack('<4I', *x) for x in e[:-1])
        + struct.pack('<5I', 1, *e[-1])
    )
    return f, meta


def idkey(i):
    return struct.unpack('<IHH', i[:8]) + (i[8:],)


def pak(path, assets):
    """assets: {16-byte id: (type, versions, bytes, meta)}"""
    ids = sorted(assets, key=idkey)
    mt = b''
    off = []
    base = 4 + 20 * len(ids)
    for i in ids:
        m = assets[i][3]
        off.append(base + len(mt))
        mt += struct.pack('<I', len(m)) + m
        mt += bytes(-len(mt) % 4)
    META = chunk(
        'META', struct.pack('<I', len(ids)) + b''.join(i + struct.pack('<I', o) for i, o in zip(ids, off)) + mt
    )
    na = 0x18 + 4 + 52 * len(ids)
    at = 0x40 + na + len(META)
    D = struct.pack('<I', len(ids))
    blob = []
    for i in ids:
        k, v, b, m = assets[i]
        D += k.encode() + i + struct.pack('<2I3Q', *v, at, len(b), len(b))
        at += len(b)
        blob.append(b)
    toc = chunk('ADIR', D) + META
    assert 0x40 + len(toc) == at - sum(map(len, blob))
    body = b'RFRM' + struct.pack('<QQ', len(toc), 0) + b'TOCC' + struct.pack('<2I', 3, 3) + toc + b''.join(blob)
    f = b'RFRM' + struct.pack('<QQ', len(body), 0) + b'PACK' + struct.pack('<2I', 1, 1) + body
    f += bytes(-len(f) % 32)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(f)
    return len(f)


def cmdlout(tid, parts, mats, tan=True, keep=None):
    """tid: the Remastered model this replaces; parts: gcmeshes()'s; mats: GameCube material -> (class, material bytes)"""
    M0 = readmodel(tid)
    parts = [unwrap(dict(x, W=[0] * len(x['P']))) for x in parts]
    order = {0: 0, 1: 1, 3: 2}
    parts.sort(key=lambda x: order[mats[x['mat']][0]])
    mesh = []
    mtrl = []
    vb = []
    ib = []
    cls = []
    nv = ni = 0
    for x in parts:
        P = x['P']
        N = x['N'] / np.linalg.norm(x['N'], axis=1, keepdims=True)
        T = x['T']
        fn = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]])
        if ((fn * N[T].mean(1)).sum(1) > 0).mean() < 0.5:
            T = T[:, ::-1]
        c, r = mats[x['mat']]
        mesh.append((len(mtrl), 0, 0, ni, T.size, int(c == 0), 0x40, 0))
        mtrl.append(r)
        cls.append(c)
        vb.append((P, N, tangents(P, N, x['UV'], T), x['UV']))
        ib.append(T.ravel() + nv)
        nv += len(P)
        ni += T.size
    P, N, tg, UV = [np.concatenate([v[i] for v in vb]) for i in range(4)]
    I = np.concatenate(ib)
    eps = np.full((nv, 1), 5.96e-8)
    s0 = np.concatenate([P, eps], 1).astype('<f2').tobytes()
    s1 = np.concatenate([N, eps] + ([tg] if tan else []) + [UV, np.zeros_like(UV)], 1).astype('<f2')
    s1 = s1.tobytes()
    tw = [0] * len(mesh)
    V = (
        ((0, 0, 8, 0x22, 0), (1, 0, 24, 0x22, 1), (1, 8, 24, 0x22, 2), (1, 16, 24, 0x22, 5))
        if tan
        else ((0, 0, 8, 0x22, 0), (1, 0, 16, 0x22, 1), (1, 8, 16, 0x22, 5))
    )
    VB = [(nv, struct.pack('<II', nv, len(V)) + b''.join(struct.pack('<5I', *c) for c in V) + b'\2', s0, s1)]
    if keep:
        I, P = kept(tid, M0, keep, VB, mesh, mtrl, cls, tw, I, P)
    assert max(v[0] for v in VB) < 65536
    ix = I.astype('<u2').tobytes()
    n = len(mesh)
    bits = lambda a, k: sum(v << (k * i) for i, v in enumerate(a)).to_bytes((k * n + 7) // 8, 'little')
    nop = sum(c in (0, 2) for c in cls)
    num = list(range(n)) + [i for i in range(n) if cls[i] in (0, 2)] + [i for i in range(n) if cls[i] not in (0, 2)]
    M = (
        struct.pack('<I', n)
        + b''.join(struct.pack('<HBBIIHBB', *m) for m in mesh)
        + bits(cls, 2)
        + bits(tw, 1)
        + struct.pack('<I', 2 * n)
        + struct.pack(f'<{2*n}H', *num)
        + b'\1'
        + struct.pack('<10I', 0, n, n, nop, n + nop, n - nop, n, nop, 0, n)
        + bytes(4)
    )
    raws = [x for v in VB for x in v[2:]] + [ix]
    bufs = [struct.pack('<I', 0) + x for x in raws]
    head = struct.pack('<I6f', 0, *P.min(0), *P.max(0)) + bytes(5)
    b0 = data(tid)
    vers = {k: v for k, (o, l, v) in M0['ch'].items()}
    pre = b''.join(
        chunk(k, d, vers[k])
        for k, d in (
            ('HEAD', head),
            ('MTRL', struct.pack('<II', struct.unpack_from('<I', b0, M0['ch']['MTRL'][0])[0], n) + b''.join(mtrl)),
            ('MESH', M),
            ('VBUF', struct.pack('<I', len(VB)) + b''.join(v[1] for v in VB)),
            ('IBUF', struct.pack('<II', 1, 1)),
        )
    )
    g = 0x20 + len(pre)
    G = b''.join(bufs)
    f = rfrm('CMDL', (114, 125), pre + chunk('GPU ', G, vers['GPU ']))
    e = [(0, sum(map(len, bufs[:i])), len(bufs[i]), len(raws[i])) for i in range(len(bufs))]
    return (
        'CMDL',
        (114, 125),
        f,
        struct.pack('<5I', 4, g, 1, len(G), g + 0x18)
        + struct.pack('<I', len(e) - 1)
        + b''.join(struct.pack('<4I', *x) for x in e[:-1])
        + struct.pack('<5I', 1, *e[-1]),
    )


def pattern(u):
    L, m, _ = materials(data(u), readmodel(u))
    return L, m


def cut(x, t):
    """the part x with only the triangles t"""
    k, inv = np.unique(t, return_inverse=True)
    return dict(mat=x['mat'], P=x['P'][k], N=x['N'][k], UV=x['UV'][k], W=[x['W'][i] for i in k], T=inv.reshape(-1, 3))


def bonemap(gcid=432355586, chpr='3b448d15'):
    B = cinf(get('CINF', gcid))
    S = skeleton(data(find(chpr, 'CHPR')))
    R = {n: i for i, n in enumerate(S['names'])}
    out = {}
    for id, b in B.items():
        p = gcv(b['pos'])
        n = b.get('name', '?')
        d = np.linalg.norm(S['bind'][: S['boneCount'], :3, 3] - p, axis=1)
        k = int(d.argmin())
        out[id] = dict(
            name=n,
            pos=p,
            parent=b['parent'],
            near=S['names'][k],
            dist=d[k],
            same=R.get(n),
            samedist=d[R[n]] if n in R else None,
        )
    return out, S


def tex(name, im, srgb):
    k = newid(name)
    if k not in A:
        f, m = txtr(im, srgb)
        A[k] = ('TXTR', (47, 51), f, m)
    return k.hex()


def gct(id):
    return gctex(id)[0]


def lum(im):
    return im[..., :3].astype(float).mean(-1)


def resize(im, w, h):
    """im scaled to w x h: Catmull-Rom's cubic, widened when it shrinks (as Pillow's BICUBIC), in 8 bits"""

    def weights(n, m):
        scale = n / m
        wide = max(1.0, scale)
        at = (np.arange(m) + 0.5) * scale
        lo, hi = np.maximum((at - 2 * wide + 0.5).astype(int), 0), np.minimum((at + 2 * wide + 0.5).astype(int), n)
        W = np.zeros((m, n))
        for i in range(m):
            x = np.abs((np.arange(lo[i], hi[i]) + 0.5 - at[i]) / wide)
            W[i, lo[i] : hi[i]] = np.where(
                x < 1, (1.5 * x - 2.5) * x * x + 1, np.where(x < 2, ((-0.5 * x + 2.5) * x - 4) * x + 2, 0)
            )
        return W / W.sum(1, keepdims=True)

    def rounded(a):
        return np.clip(np.floor(a + 0.5), 0, 255)

    a = im.astype(float)
    a[..., :3] = rounded(a[..., :3] * a[..., 3:] / 255)  # (weighted by opacity: clear pixels lend no color)
    a = rounded(np.einsum('xi,yic->yxc', weights(im.shape[1], w), a))
    a = rounded(np.einsum('yi,ixc->yxc', weights(im.shape[0], h), a))
    a[..., :3] = np.clip(np.floor(a[..., :3] * 255 / np.maximum(a[..., 3:], 1)), 0, 255)
    return a.astype(np.uint8)
