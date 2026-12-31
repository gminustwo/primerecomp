"""The doors of the original Metroid Prime (GameCube) in Metroid Prime Remastered.

Both games' doors have the same parts in the same places, and even the same numbers. So the Remastered's models, their
animation and their levels of detail stay, and what changes is the look: the GameCube door's picture is laid onto the
Remastered door's texture (each texel takes the color that the GameCube's door has at that spot), and the energy shields
become the GameCube's own: its ring of light, and the pane of moving light in front of the door.
"""

import struct

import numpy as np

import convert
import prime1
from prime1 import gcmeshes, gctex, gcv
from remaster import ALL, data, find, image, indices, materials, meta, readmodel, skeleton, texture, vbuffers

SAME = '00000010000000f0f0000000'  # an id of the GameCube's game in the Remastered: this, then its 8 digits


# --- pictures


def blur(a, s):
    """a (h, w, ...) softened by s texels; the texture repeats"""
    n = int(3 * s + 1)
    k = np.exp(-0.5 * (np.arange(-n, n + 1) / s) ** 2)
    k /= k.sum()
    for axis in (0, 1):
        a = sum(w * np.roll(a, i - n, axis) for i, w in enumerate(k))
    return a


def larger(im, k):
    """im (h, w, channels) k times as large, with a Lanczos filter"""
    for axis in (0, 1):
        n = im.shape[axis]
        x = (np.arange(n * k) + 0.5) / k - 0.5
        first = np.floor(x).astype(int) - 2
        out = 0
        total = 0
        for i in range(6):
            d = x - (first + i)
            w = np.sinc(d) * np.sinc(d / 3)
            total = total + w
            shape = [1] * im.ndim
            shape[axis] = -1
            out = out + np.take(im, np.clip(first + i, 0, n - 1), axis) * w.reshape(shape)
        im = out / total.reshape(shape)
    return im


def at(im, x, y):
    """im at the places x, y (in texels), between its texels"""
    h, w = im.shape[:2]
    x, y = np.clip(x, 0, w - 1), np.clip(y, 0, h - 1)
    i, j = x.astype(int), y.astype(int)
    a, b = (x - i)[..., None], (y - j)[..., None]
    k, m = np.minimum(i + 1, w - 1), np.minimum(j + 1, h - 1)
    return (im[j, i] * (1 - a) + im[j, k] * a) * (1 - b) + (im[m, i] * (1 - a) + im[m, k] * a) * b


def smooth_edges(im, texel):
    """an enlarged picture shows the old texels as steps along slanting lines: each point becomes the mean of its
    neighbors along the line it lies on (texel: how large an old one is now)"""
    light = im.mean(-1)
    gy, gx = np.gradient(blur(light, texel / 4))
    xx, yy, xy = (blur(v, texel * 0.75) for v in (gx * gx, gy * gy, gx * gy))
    along = 0.5 * np.arctan2(2 * xy, xx - yy) + np.pi / 2
    sure = np.clip(np.hypot(xx - yy, 2 * xy) / (xx + yy + 0.05), 0, 1)
    y, x = np.mgrid[: im.shape[0], : im.shape[1]].astype(float)
    out, total = 0, 0
    for s in np.arange(-1.5, 1.51, 0.25) * texel:
        w = np.exp(-0.5 * (s / texel) ** 2)
        out = out + w * at(im, x + s * sure * np.cos(along), y + s * sure * np.sin(along))
        total += w
    out /= total
    return np.clip(out + 0.6 * (out - blur(out, texel * 0.4)), 0, 255)


def cover(uv, tris, w, h):
    """for each texel of a w x h texture: the first triangle over it (-1: none), and the weights of its corners"""
    which = np.full((h, w), -1, np.int32)
    weight = np.zeros((h, w, 3))
    c = (uv * [w, h] - 0.5)[tris]
    lo = np.clip(np.floor(c.min(1)), 0, [w - 1, h - 1]).astype(int)
    hi = np.clip(np.ceil(c.max(1)) + 1, 0, [w, h]).astype(int)
    for i, (p, q, r) in enumerate(c):
        d = (q[0] - p[0]) * (r[1] - p[1]) - (r[0] - p[0]) * (q[1] - p[1])
        if abs(d) < 1e-9:
            continue
        x, y = np.meshgrid(np.arange(lo[i, 0], hi[i, 0]), np.arange(lo[i, 1], hi[i, 1]))
        b = ((x - p[0]) * (r[1] - p[1]) - (r[0] - p[0]) * (y - p[1])) / d
        g = ((q[0] - p[0]) * (y - p[1]) - (x - p[0]) * (q[1] - p[1])) / d
        a = 1 - b - g
        s = np.s_[lo[i, 1] : hi[i, 1], lo[i, 0] : hi[i, 0]]
        m = (np.minimum(np.minimum(a, b), g) >= -1e-4) & (which[s] < 0)
        which[s][m] = i
        weight[s][m] = np.stack([a, b, g], -1)[m]
    return which, weight


def halve(a):
    """the sums of 2 x 2 texels"""
    if a.shape[0] > 1:
        a = a[0::2] + a[1::2]
    return a[:, 0::2] + a[:, 1::2] if a.shape[1] > 1 else a


def fill(im, ok):
    """texels that nothing covers take the mean of those around them: from a picture half as large, filled the same"""
    if ok.all() or not ok.any():
        return im
    count = halve(ok.astype(float))
    less = fill(halve(im * ok[..., None]) / np.maximum(count, 1)[..., None], count > 0)
    y, x = np.mgrid[: ok.shape[0], : ok.shape[1]]
    around = at(less, (x + 0.5) * less.shape[1] / ok.shape[1] - 0.5, (y + 0.5) * less.shape[0] / ok.shape[0] - 0.5)
    return np.where(ok[..., None], im, around)


# --- the GameCube door's picture on the Remastered's


def facing(p, n, tris):
    """the triangles' own directions, on the side their corners' normals point to"""
    f = np.cross(p[tris[:, 1]] - p[tris[:, 0]], p[tris[:, 2]] - p[tris[:, 0]])
    f /= np.maximum(np.linalg.norm(f, axis=1), 1e-12)[:, None]
    return f * np.where((f * n[tris].mean(1)).sum(1) < 0, -1, 1)[:, None]


def old_model(model, others=(), k=8):
    """a GameCube model's meshes, one for each material: positions, triangles, their directions, and its pictures, k
    times as large, each with the triangles' texture coordinates. others: {material: more pictures, laid on like the
    first}"""
    m = gcmeshes(model)[0]
    found = {}
    for mat, fields, corners in m['surf']:
        found.setdefault(mat, []).append((fields, corners.reshape(-1, corners.shape[2])))
    out = []
    for mat, parts in sorted(found.items()):
        pick = lambda what, table: np.concatenate([table[c[:, f.index(what)]] for f, c in parts])
        p, n = gcv(pick(0, m['P'])).astype(float), gcv(pick(1, m['N'])).astype(float)
        tris = np.arange(len(p)).reshape(-1, 3)
        layers = [(t, pick(4 + i, m['U']).astype(float)) for i, t in enumerate(m['mats'][mat]['tex'])]
        layers += [(t, layers[0][1]) for t in dict(others).get(mat, ())]
        ims = []
        for t, uv in layers:
            im = gctex(t)[0][..., :3]
            if uv.min() > -0.1 and uv.max() < 1.1:
                # (what the model doesn't use of the picture is white: filled in, or it would show at the edges)
                im = fill(im, cover(uv, tris, im.shape[1], im.shape[0])[0] >= 0)
            else:  # (the picture repeats)
                uv = uv - np.repeat(np.floor(uv.reshape(-1, 3, 2).min(1)), 3, 0)
                times = 2 ** int(np.ceil(np.log2(uv.max())))
                im, uv = np.tile(im, (times, times, 1)), uv / times
            ims.append((uv, smooth_edges(larger(im, k), k)))
        out.append((p, tris, facing(p, n, tris), ims))
    return out


def look(points, meshes, count, axis=0):
    """what is seen of old meshes when points are looked at along axis: count pictures' colors, and where any is"""
    u, v = [i for i in range(3) if i != axis]
    near = np.full(len(points), -1e9)
    color = np.zeros((count, len(points), 3))
    for p, tris, face, ims in meshes:
        hit = np.full(len(points), -1)
        where = np.zeros((len(points), 3))
        for i in np.nonzero(face[:, axis] > 0.03)[0]:
            a, b, c = p[tris[i]]
            d = (b[u] - a[u]) * (c[v] - a[v]) - (c[u] - a[u]) * (b[v] - a[v])
            if abs(d) < 1e-9:
                continue
            x, y = points[:, u] - a[u], points[:, v] - a[v]
            s = (x * (c[v] - a[v]) - (c[u] - a[u]) * y) / d
            t = ((b[u] - a[u]) * y - x * (b[v] - a[v])) / d
            r = 1 - s - t
            depth = r * a[axis] + s * b[axis] + t * c[axis]
            m = (np.minimum(np.minimum(r, s), t) >= -1e-3) & (depth > near)
            near[m], hit[m] = depth[m], i
            where[m] = np.stack([r, s, t], -1)[m]
        m = hit >= 0
        color[:, m] = 0  # (a mesh without the later pictures has no light)
        for k, (uv, im) in enumerate(ims[:count]):
            q = (uv[tris[hit[m]]] * where[m][:, :, None]).sum(1)
            color[k, m] = at(im, q[:, 0] * im.shape[1] - 0.5, q[:, 1] * im.shape[0] - 0.5)
    return color, near > -1e9


# the panels in the front leaves sit a little nearer to the door's center in the Remastered: distances from the center,
# there and in the old door (meters): center, the latch's lower end, the panel's inner and outer edge, the groove, rim
THERE = (0, 0.244, 0.476, 0.929, 0.998, 1.21)
HERE = (0, 0.25, 0.574, 0.995, 1.035, 1.21)


def stretch(points, center):
    """the places on the old door's front leaves that belong to those on the Remastered's"""
    turn = np.arange(6) * np.pi / 3
    flat = points[:, 1:] - center[1:]
    far = np.maximum((flat @ np.stack([np.cos(turn), np.sin(turn)])).max(1), 1e-6)  # (from the center of a hexagon)
    out = points.copy()
    out[:, 1:] = center[1:] + flat * (np.interp(far, THERE, HERE) / far)[:, None]
    return out


def bake(model, character, old, size=1024):
    """the old model's pictures laid on the texture of the Remastered's (character: its bones' names tell a door's front
    and rear leaves apart): [colors], and which texels have any"""
    m = readmodel(find(model))
    v = vbuffers(m, 0)
    first = m['mesh'][0]
    tris = indices(m, 0)[first[3] : first[3] + first[4]].reshape(-1, 3)
    p, n, uv = v[0][:, :3].astype(float), v[1][:, :3].astype(float), v[5][:, :2].astype(float)
    face = facing(p, n, tris)
    order = np.argsort(-face[:, 0], kind='stable')  # (front faces decide where a part's front and back share texels)
    tris, face = tris[order], face[order]
    which, weight = cover(uv, tris, size, size)
    on = which >= 0
    t = which[on]
    points = (p[tris[t]] * weight[on][:, :, None]).sum(1)
    count = len(old[0][3])
    if character:
        names = skeleton(data(find(character, 'CHPR')))['names']
        rear = np.array(['inner' in x for x in names])[v[10][tris[t][:, 0], 0]]
        # (the two doors differ by some millimeters in size and place)
        lo, hi = p.min(0), p.max(0)
        old_lo = np.min([x[0].min(0) for x in old], 0)
        old_hi = np.max([x[0].max(0) for x in old], 0)
        points = (points - lo) / (hi - lo) * (old_hi - old_lo) + old_lo
        points[~rear] = stretch(points[~rear], (old_lo + old_hi) / 2)
        color, seen = np.zeros((count, len(points), 3)), np.zeros(len(points), bool)
        for meshes, part in ((old[:1], ~rear), (old[1:], rear)):
            color[:, part], seen[part] = look(points[part], meshes, count)
    else:
        color, seen = look(points, old, count)
    ok = np.zeros((size, size), bool)
    ok[on] = seen
    pictures = []
    for c in color:
        picture = np.zeros((size, size, 3))
        picture[on] = c
        pictures.append(fill(picture, ok))
    return pictures, ok


def replace(id, im):
    """a new color texture in the place of the Remastered's with this id; its opacity stays (it says what glows)"""
    old = image(texture(id))
    assert old.shape[:2] == im.shape[:2]
    b, m = convert.txtr(np.dstack([np.clip(np.round(im), 0, 255).astype(np.uint8), old[..., 3]]), True)
    convert.A[bytes.fromhex(id)] = ('TXTR', (47, 51), b, m)


def own(kind, model):
    """the texture of a kind that a Remastered model's first material uses"""
    m = readmodel(find(model))
    return next(d[2] for d in materials(m['bytes'], m)[0][0]['data'] if d[0] == kind)


def opaque(im):
    return np.concatenate([im, np.full(im.shape[:2] + (1,), 255.0)], -1)


def dress(model, textures):
    """the Remastered's model with other textures: {what for: id}"""
    b = bytearray(data(model))
    m = readmodel(model)
    start = m['ch']['MTRL'][0]
    for x in materials(bytes(b), m)[0]:
        for d in x['data']:
            if d[0] in textures:
                assert b[start + d[3] : start + d[3] + 16].hex() == d[2]
                b[start + d[3] : start + d[3] + 16] = bytes.fromhex(textures[d[0]])
    p, a = ALL[model][0]
    convert.A[bytes.fromhex(model)] = (a[0], (a[1], a[2]), bytes(b), meta(model))


DOOR, LOCKED = '1539042bc286d64daa4dfa7e895cffd5', 'a7cd16dfb7e918499db0405b1a7c503a'


def leaves():
    """the door's leaves; the floors' and ceilings' doors use the same texture. A locked door has clamps on its leaves:
    the Remastered has a model of its own for it, which looks like the other"""
    old = old_model(0xD3D3AB81, {0: [0x1AC141E0], 1: [0x4E75CD72]})
    (color, clamps), _ = bake(DOOR, SAME + '26886945', old)
    replace(own('BCLR', DOOR), bright(color))
    dress(LOCKED, {'BCLR': convert.tex('door locked', np.uint8(opaque(bright(clamps)).round()), True)})


# the Morph Ball's doors: a model for each world, all alike
BALL = (
    '057388d9b6d8144ca6c17c0b8584f6a9',
    'ee78371f1c06a54688e6761e8e7e1aed',
    'e3aa83244c0a7e4e921e383cfbb442c6',
    '4c870aa27dbfd044aac8d2fdd8ee9da2',
    '30a02ca27630be44a7db2c66eee4e065',
    '0912fc04564a214baab4ec9e2878e18b',
    '964ad93b6f3d804a92a39a465b89caba',
    '5b3096ccfb072a4681c17c6281f6900f',
    'b4d11792ff14484c8eb2305747510031',
)


def ball_doors():
    (color, light), ok = bake(BALL[0], None, old_model(0x2A4D3447))
    # (without the faint waves that enlarging leaves around the lights)
    light = np.where(ok[..., None], np.clip((light - 16) * 1.07, 0, 255), 0)
    look = {
        'BCLR': convert.tex('ball door', np.uint8(opaque(bright(color)).round()), True),
        'ICAN': convert.tex('ball door light', np.uint8(opaque(light).round()), True),
    }
    for model in BALL:
        dress(model, look)


LOCK, MISSILE = SAME + '6e5d6796', SAME + 'efdffb8c'


def locks():
    """the locks before the doors; the floors' and ceilings' have the same texture, and so have the pieces into which a
    missile lock breaks: what isn't on the lock itself keeps the Remastered's colors"""
    for model, light in ((LOCK, 0.6), (MISSILE, 0)):  # (the Remastered's own light is on the missile lock)
        pictures, ok = bake(find(model), None, old_model(int(model[-8:], 16)))
        id = own('BCLR', find(model))
        before = image(texture(id))[..., :3].astype(float)
        color = bright(np.clip(pictures[0] + light * pictures[1], 0, 255))
        replace(id, np.where(ok[..., None], color, before))


def bright(color):
    """the GameCube's light made its doors brighter than their picture; the Remastered's takes a color as it is"""
    return 255 * (color / 255) ** 0.8


# --- the energy shields

# the old shield's model (also the Remastered's), the solid color of its pane
SHIELDS = (
    ('0734977a', 0x8A7F3683),  # blue
    ('33188d1b', 0xF68DF7F1),  # purple: Wave Beam
    ('59649e9d', 0xBE4CD99D),  # white: Ice Beam
    ('bbba1ec7', 0xFC095F6C),  # red: Plasma Beam
    ('18d0aee6', 0x8A7F3683),  # the same in floors and ceilings
    ('095b0b93', 0xF68DF7F1),
    ('b7a8a4c9', 0xBE4CD99D),
)
RIPPLES = 0x544A9892  # the pattern that moves over the pane, in two layers
RIM = 205  # how bright the ring of light is (a vertex color: 255 is twice the texture's own)
PANE = 70  # and each layer of the pane
WAVES = 0.45  # how much of the ripples' gray is in the pane's color
# how far the pane lies behind the ring (meters), in a wall and in a floor or ceiling: in front of the latches of the
# leaves, but behind what may be locked onto the door
DEPTH = (0.124, -0.01)
LAYERS = ((1 / 3, 0, 0.45), (0.141, 0.141, 0.38))  # (how far each moves in a second, how often it repeats in a meter)


def glow(template, textures, move=(0, 0)):
    """the Remastered's shield material (light that is added to what is behind it) with another texture and movement"""
    mats, raw = template
    x = mats[0]
    b = bytearray(convert.material(0, x['name'], {'BCLR': textures}, template, x['hash']))
    d = next(d for d in x['data'] if d[0] == 'CCH0')
    o = d[3] - x['start']
    assert struct.unpack_from('<4f', b, o) == tuple(np.float32(d[2]))
    struct.pack_into('<4f', b, o, d[2][0], *move, d[2][3])
    return bytes(b)


def light_model(id, parts):
    """a model of light in the place of the Remastered's with this id: [(positions, normals, colors, texture
    coordinates, triangles, material)]; what convert.cmdlout does, but for models with colors at their corners"""
    old = readmodel(id)
    mesh, start, first = [], 0, 0
    for k, x in enumerate(parts):
        mesh.append((k, 0, 0, start, x[4].size, 0, 0x40, 0))
        start += x[4].size
    ib = []
    for x in parts:
        ib.append(x[4].ravel() + first)
        first += len(x[0])
    p, n, c, uv = (np.concatenate([x[i] for x in parts]) for i in range(4))
    tiny = np.full((len(p), 1), 5.96e-8)
    s0 = np.concatenate([p, tiny], 1).astype('<f2').tobytes()
    s1 = np.zeros((len(p), 20), np.uint8)
    s1[:, :8] = np.concatenate([n, tiny], 1).astype('<f2').view(np.uint8).reshape(-1, 8)
    s1[:, 8:12] = c
    s1[:, 12:] = np.concatenate([uv, np.zeros_like(uv)], 1).astype('<f2').view(np.uint8).reshape(-1, 8)
    raws = [s0, s1.tobytes(), np.concatenate(ib).astype('<u2').tobytes()]
    fields = ((0, 0, 8, 0x22, 0), (1, 0, 20, 0x22, 1), (1, 8, 20, 0x15, 9), (1, 12, 20, 0x22, 5))
    m = len(mesh)
    bits = sum(3 << (2 * i) for i in range(m)).to_bytes((2 * m + 7) // 8, 'little')  # (3: drawn as light)
    meshes = (
        struct.pack('<I', m)
        + b''.join(struct.pack('<HBBIIHBB', *x) for x in mesh)
        + bits
        + bytes((m + 7) // 8)
        + struct.pack('<I', 2 * m)
        + struct.pack('<%dH' % (2 * m), *range(m), *range(m))
        + b'\1'
        + struct.pack('<10I', 0, m, m, 0, m, m, m, 0, 0, m)
        + bytes(4)
    )
    b0 = old['bytes']
    kind = struct.unpack_from('<I', b0, old['ch']['MTRL'][0])[0]
    pre = b''.join(
        convert.chunk(k, d, old['ch'][k][2])
        for k, d in (
            ('HEAD', struct.pack('<I6f', 0, *p.min(0), *p.max(0)) + bytes(5)),
            ('MTRL', struct.pack('<II', kind, m) + b''.join(x[5] for x in parts)),
            ('MESH', meshes),
            ('VBUF', struct.pack('<3I', 1, len(p), 4) + b''.join(struct.pack('<5I', *f) for f in fields) + b'\2'),
            ('IBUF', struct.pack('<II', 1, 1)),
        )
    )
    bufs = [bytes(4) + x for x in raws]
    gpu = b''.join(bufs)
    b = convert.rfrm('CMDL', (114, 125), pre + convert.chunk('GPU ', gpu, old['ch']['GPU '][2]))
    at = 0x20 + len(pre)
    e = [(0, sum(map(len, bufs[:i])), len(bufs[i]), len(raws[i])) for i in range(3)]
    m = struct.pack('<5I', 4, at, 1, len(gpu), at + 0x18) + struct.pack('<I', 2)
    m += b''.join(struct.pack('<4I', *x) for x in e[:2]) + struct.pack('<5I', 1, *e[2])
    convert.A[bytes.fromhex(id)] = ('CMDL', (114, 125), b, m)


def shield(name, color):
    """the ring of light from the GameCube's model, and the pane that its script draws inside: two layers of ripples"""
    id = find(SAME + name)
    template = convert.pattern(id)
    out = vbuffers(readmodel(id), 0)[1][:, :3].astype(float).mean(0)  # (which way the room is)
    axis = int(np.argmax(abs(out)))
    away = np.eye(3)[axis] * np.sign(out[axis])
    m, (x, *_) = gcmeshes(int(name, 16))
    p, t = x['P'], x['T']
    face = np.cross(p[t[:, 1]] - p[t[:, 0]], p[t[:, 2]] - p[t[:, 0]])
    t = t[face @ away > 0]
    ring = gctex(m['mats'][x['mat']]['tex'][0])[0].astype(float)
    ring = opaque(np.clip(larger(ring[..., :3], 4), 0, 255)).astype(np.uint8)
    white = lambda n, v: np.tile(np.uint8([v, v, v, 255]), (n, 1))
    norm = np.tile(away, (len(p), 1))
    parts = [(p, norm, white(len(p), RIM), x['UV'], t, glow(template, convert.tex('door ring ' + name, ring, True)))]
    # the pane: the hexagon inside the ring's outer edge
    r = np.linalg.norm(p, axis=1)
    rim = np.unique(p[r > r.max() - 0.05].round(3), axis=0)
    u, v = [i for i in range(3) if i != axis]
    rim = rim[np.argsort(np.arctan2(rim[:, v], rim[:, u]))]
    n = len(rim)
    depth = DEPTH[axis] * away
    q = np.concatenate([[-depth], rim * 0.8 - depth, rim])
    fan = [(0, i + 1, (i + 1) % n + 1) for i in range(n)]
    for i in range(n):
        a, b = i + 1, (i + 1) % n + 1
        fan += [(a, a + n, b + n), (a, b + n, b)]
    fan = np.array(fan)
    if np.cross(rim[0], rim[1]) @ away < 0:
        fan = fan[:, ::-1]
    tint = gctex(color)[0][..., :3].reshape(-1, 3).mean(0)
    waves = larger(gctex(RIPPLES)[0][..., :3].astype(float).mean(-1, keepdims=True), 4)
    pane = opaque(np.clip(tint + WAVES * 255 * (waves / 255) ** 2, 0, 255)).astype(np.uint8)
    pane = convert.tex('door pane %08x' % color, pane, True)
    for dx, dy, often in LAYERS:
        uv = q[:, [u, v]] * often + 0.5
        norm = np.tile(away, (len(q), 1))
        parts.append((q, norm, white(len(q), PANE), uv, fan, glow(template, pane, (dx, dy))))
    light_model(id, parts)


def make(id, disc, progress):
    prime1.open_game(disc)
    progress(0.05, 'the leaves')
    leaves()
    progress(0.6, "the Morph Ball's doors")
    ball_doors()
    progress(0.75, 'the locks')
    locks()
    for i, (name, color) in enumerate(SHIELDS):
        progress(0.9 + 0.1 * i / len(SHIELDS), 'the shields')
        shield(name, color)
