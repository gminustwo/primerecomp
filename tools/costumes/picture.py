"""A picture of Samus in a costume, for the picker: drawn from the costume's package with a small renderer in numpy, on
the player's machine. draw(package, out_png): package = the path of a costume.pak.patch, or convert.A, or None for the
look the game itself has (the Varia Suit). remaster.open_game() comes first."""
import os
import struct
import zlib
from concurrent.futures import ThreadPoolExecutor

import numpy as np

import remaster

POWER, VARIA, GRAVITY, PHAZON = '1831715f5318', 'd95990afc274', '176da4cd3422', '63e45f1660b8'  # the cutscene bodies
GUN = 'ffbc09063c4a'  # CinematicGunPower
SKELETON = '3b448d15'
SS = 3  # samples across a pixel
THREADS = min(4, os.cpu_count() or 1)  # more only stand in each other's way
F = np.float32

# --- the pose: each joint's turn against its parent, from the T-pose (degrees about x = her left, y = up, z = forward)
POSE = {
    'pelvis_bind': (-4, 5, 0), 'spine_04_bind': (-2, 3, -2), 'Head_1': (6, 18, 2),
    'R_collar': (-2, -7, -6), 'R_shoulder': (30, 2, 76), 'R_elbow': (0, 62, 0), 'R_varia_SDK': (18, -3, 12),
    'L_collar': (-6, 12, 4), 'L_shoulder': (50, -15, -66), 'L_elbow': (0, -40, 0), 'L_varia_SDK': (14, 0, -5),
    'L_wrist': (-10, -11, -18), 'L_thumb_0': (35, 0, 0),
    'R_hip': (9, -12, -9), 'R_knee': (-3, 0, 4), 'R_ankle': (0, -7, 5),
    'L_hip': (14, 9, 13), 'L_knee': (-7, 0, -3), 'L_ankle': (0, 13, -11),
}
# a fist: finger joints, degrees about their own hinge
CURL = {'L_%s_%d' % (f, i): a for f, k in (('Index', 0), ('middle', -2), ('Ring', -5), ('Pinky', -5))
        for i, a in ((1, -70 + k), (2, -85), (3, -60))} | {'L_thumb_1': -25, 'L_thumb_2': -40}
GUN_AT = (-.079, -.014, .002)  # the cannon's origin, from the right elbow


class Package:
    """the assets of a costume, and behind them the game's own"""

    def __init__(self, source):
        self.own = {}
        self.images = {}
        if isinstance(source, dict):
            self.own = {k.hex(): (v[2], v[3]) for k, v in source.items()}
        elif source:
            self.read(source)

    def read(self, path):
        with open(path, 'rb') as h:
            f = h.read()
        entries, _ = remaster.package(path)
        n = struct.unpack_from('<Q', f, 0x24)[0]
        o = next(o for k, o, n, v, s in remaster.chunks(f, 0x40, 0x40 + n) if k == 'META')
        for i in range(struct.unpack_from('<I', f, o)[0]):
            u = f[o + 4 + 20 * i:o + 20 + 20 * i].hex()
            at = o + struct.unpack_from('<I', f, o + 20 + 20 * i)[0]
            m = f[at + 4:at + 4 + struct.unpack_from('<I', f, at)[0]]
            _, _, _, at, size, packed = entries[u]
            b = f[at:at + packed]
            self.own[u] = (b if size == packed else remaster.unpack(b, size), m)

    def model(self, end):
        """the model whose id ends so: (model, materials)"""
        u = remaster.find(end)
        M = remaster.readmodel(b=self.own[u][0], m=self.own[u][1]) if u in self.own else remaster.readmodel(u)
        return M, remaster.materials(M['bytes'], M)[0]

    def image(self, u, srgb):
        """a texture, ready to be sampled"""
        if (u, srgb) not in self.images:
            t = remaster.texture(u, *self.own[u]) if u in self.own else remaster.texture(u)
            self.images[u, srgb] = Image(t, srgb)
        return self.images[u, srgb]


class Image:
    """a texture with its smaller versions, sampled bilinearly in linear light"""
    LINE = (np.arange(256) / 255).astype(F)
    CURVE = np.where(LINE < .0405, LINE / 12.92, ((LINE + .055) / 1.055)**2.4).astype(F)

    def __init__(self, t, srgb):
        self.t, self.srgb, self.levels = t, srgb, {}
        self.size = t['w'] * t['h']
        self.plain = None
        a = self.level(0)[0]
        if len(a) <= 256 and (a == a[0]).all():
            self.plain = self.color(a[:1])[0]

    def color(self, a):
        out = np.empty(a.shape, F)
        out[:, :3] = (self.CURVE if self.srgb else self.LINE)[a[:, :3]]
        out[:, 3] = self.LINE[a[:, 3]]
        return out

    def level(self, i):
        if i not in self.levels:
            a = remaster.image(self.t, i)
            self.levels[i] = (np.ascontiguousarray(a).reshape(-1, 4), a.shape[1], a.shape[0])
        return self.levels[i]

    def ready(self, density):
        """decodes the versions that will be needed (before the threads start)"""
        if self.plain is None:
            for i in np.unique(self.pick(density)):
                self.level(int(i))

    def pick(self, density):
        """density: covered part of the texture for one sample"""
        lod = .5 * np.log2(np.maximum(density * self.size, 1e-9))
        return np.clip(np.round(lod), 0, self.t['mips'] - 1).astype(np.int32)

    def sample(self, u, v, density):
        if self.plain is not None:
            return np.broadcast_to(self.plain, (len(u), 4))
        out = np.empty((len(u), 4), F)
        lod = self.pick(density)
        for i in np.unique(lod):
            k = np.nonzero(lod == i)[0]
            a, w, h = self.level(int(i))
            x, y = u[k] * w - F(.5), v[k] * h - F(.5)
            x0, y0 = np.floor(x), np.floor(y)
            fx, fy = (x - x0)[:, None], (y - y0)[:, None]
            x0, y0 = x0.astype(np.int64) % w, y0.astype(np.int64) % h
            x1, y1 = (x0 + 1) % w, (y0 + 1) % h
            c = [self.color(a[q * w + p]) for p, q in ((x0, y0), (x1, y0), (x0, y1), (x1, y1))]
            top, low = c[0] + (c[1] - c[0]) * fx, c[2] + (c[3] - c[2]) * fx
            out[k] = top + (low - top) * fy
        return out


# --- the figure
def turn(v):
    """a turn (degrees about the axis v) as a matrix"""
    v = np.radians(np.asarray(v, float))
    a = np.linalg.norm(v)
    if a < 1e-9:
        return np.eye(3)
    x, y, z = v / a
    K = np.array([[0, -z, y], [z, 0, -x], [-y, x, 0]])
    return np.eye(3) + np.sin(a) * K + (1 - np.cos(a)) * K @ K


def joints(pose, curl):
    """for each bone of the skeleton how it moves a point of the T-pose: (matrix, shift)"""
    S = remaster.skeleton(remaster.data(remaster.find(SKELETON, 'CHPR')))
    names = S['names'][:S['boneCount']]
    node = {h: i for i, h in enumerate(S['nodes'])}
    up = {n: S['allnames'][node[p]] if p in node else None for n, p in zip(S['allnames'], S['parents'])}
    done = {}

    def go(n):
        if n not in names:
            return np.eye(3), np.zeros(3)
        if n not in done:
            R, t = go(up[n])
            B = S['bind'][names.index(n)]
            at = B[:3, 3]
            r = turn(pose[n]) if n in pose else turn(B[:3, 2] * curl[n]) if n in curl else np.eye(3)
            done[n] = (R @ r, R @ (at - r @ at) + t)
        return done[n]

    at = {n: S['bind'][i][:3, 3] for i, n in enumerate(names)}
    return [go(n) for n in names], at, names


def lod0(M):
    """the numbers of the finest meshes, and for each mesh its class (0 solid, 1 see-through, 2 dissolving, 3 added
    light) and whether it is seen from behind too"""
    n, r = len(M['mesh']), M['meshrest']
    kind = [r[i // 4] >> (2 * (i % 4)) & 3 for i in range(n)]
    o = (2 * n + 7) // 8
    both = [r[o + i // 8] >> (i % 8) & 1 for i in range(n)]
    o += (n + 7) // 8
    c = struct.unpack_from('<I', r, o)[0]
    order = struct.unpack_from('<%dH' % c, r, o + 4)
    first, count = struct.unpack_from('<2I', r, o + 5 + 2 * c)
    return order[first:first + count], kind, both


class Mesh:
    pass


def meshes(M, L, move):
    """the finest meshes in the pose; move: a list of bone movements, or one movement for a model without bones"""
    use, kind, both = lod0(M)
    buffers, out = {}, []
    for i in use:
        mat, vb, ib, first, count = M['mesh'][i][:5]
        if vb not in buffers:
            buffers[vb] = remaster.vbuffers(M, vb)
        V = buffers[vb]
        k, T = np.unique(remaster.indices(M, ib)[first:first + count], return_inverse=True)
        if not len(k):
            continue
        P, N, G = (V[s][k].astype(float) if s in V else np.zeros((len(k), 4)) for s in (0, 1, 2))
        x = Mesh()
        if isinstance(move, list):
            w = V[11][k].astype(float)
            w /= np.maximum(w.sum(1, keepdims=True), 1e-9)
            R = np.array([m[0] for m in move])
            t = np.array([m[1] for m in move])
            b = np.minimum(V[10][k].astype(int), len(move) - 1)
            R, t = np.einsum('ij,ijkl->ikl', w, R[b]), np.einsum('ij,ijk->ik', w, t[b])
        else:
            R, t = np.broadcast_to(move[0], (len(k), 3, 3)), np.broadcast_to(move[1], (len(k), 3))
        put = lambda a: np.einsum('ikl,il->ik', R, a)
        unit = lambda a: a / np.maximum(np.linalg.norm(a, axis=1, keepdims=True), 1e-9)
        x.P, x.N, x.G = put(P[:, :3]) + t, unit(put(N[:, :3])), unit(put(G[:, :3]))
        x.side = np.sign(G[:, 3:4]) + (G[:, 3:4] == 0)
        x.UV = V[5][k].astype(float)[:, :2]
        x.T, x.kind, x.both = T.reshape(-1, 3), kind[i], both[i]
        m = L[mat]
        x.name = m['name'].split(':')[-1]
        x.tex = {d[0]: d[2] for d in m['data'] if d[1] == 'TXTR' and d[2]}
        x.values = {d[0]: d[2] for d in m['data'] if d[1] != 'TXTR'}
        out.append(x)
    return out


def join(parts):
    """several meshes as one; .part: the number of the mesh each triangle comes from"""
    x = Mesh()
    for k in ('P', 'N', 'G', 'side', 'UV'):
        setattr(x, k, np.concatenate([getattr(p, k) for p in parts]).astype(F))
    at = np.cumsum([0] + [len(p.P) for p in parts])
    x.T = np.concatenate([p.T + a for p, a in zip(parts, at)])
    x.part = np.repeat(np.arange(len(parts)), [len(p.T) for p in parts])
    x.both = np.array([p.both for p in parts], bool)[x.part]
    return x


# --- which triangle is seen where
class View:
    """from the point eye to the point at; or, without angle, a parallel view of width x height meters (for shadows)"""

    def __init__(self, eye, at, size, angle=None, extent=None):
        eye, at = np.asarray(eye, float), np.asarray(at, float)
        z = eye - at
        z /= np.linalg.norm(z)
        x = np.cross([0, 1, 0] if abs(z[1]) < .99 else [0, 0, 1], z)
        x /= np.linalg.norm(x)
        self.R, self.eye, self.size = np.array([x, np.cross(z, x), z]), eye, size
        self.far = angle is not None
        self.k = size[1] / 2 / np.tan(np.radians(angle) / 2) if self.far else size[1] / extent
        self.t = -self.R @ eye

    def __call__(self, P):
        """x and y in samples, and a depth that grows toward the viewer"""
        q = P @ self.R.T.astype(P.dtype) + self.t.astype(P.dtype)
        z = -1 / q[:, 2] if self.far else q[:, 2]
        k = self.k * z if self.far else self.k
        return q[:, 0] * k + self.size[0] / 2, self.size[1] / 2 - q[:, 1] * k, z


def least(a):
    return np.minimum(np.minimum(a[:, 0], a[:, 1]), a[:, 2])


def most(a):
    return np.maximum(np.maximum(a[:, 0], a[:, 1]), a[:, 2])


def cover(x, y, w, h):
    """the samples (at half numbers) inside of each triangle: (triangle, column, row); x, y: corners (n, 3)"""
    r0 = np.maximum(np.ceil(least(y) - .5), 0).astype(np.int64)
    r1 = np.minimum(np.ceil(most(y) - .5), h).astype(np.int64)
    some = np.nonzero(r1 > r0)[0]  # most triangles are smaller than a sample in the shadows' views
    x, y, r0, n = x[some], y[some], r0[some], (r1 - r0)[some]
    t = np.repeat(np.arange(len(x)), n)
    r = np.arange(len(t)) - np.repeat(np.cumsum(n) - n, n) + r0[t]
    lo, hi = np.full(len(t), np.inf), np.full(len(t), -np.inf)
    for i in range(3):
        j = (i + 1) % 3
        # both triangles of an edge get the same crossing: always from the upper to the lower end
        s = (y[:, i] < y[:, j]) | ((y[:, i] == y[:, j]) & (x[:, i] < x[:, j]))
        xa, ya = np.where(s, x[:, i], x[:, j]), np.where(s, y[:, i], y[:, j])
        xb, yb = np.where(s, x[:, j], x[:, i]), np.where(s, y[:, j], y[:, i])
        g = (xb - xa) / np.where(yb > ya, yb - ya, 1)
        c = r + .5
        ok = (c >= ya[t]) & (c < yb[t])
        c = xa[t] + (c - ya[t]) * g[t]
        lo, hi = np.where(ok, np.minimum(lo, c), lo), np.where(ok, np.maximum(hi, c), hi)
    ok = hi >= lo
    t, r, lo, hi = t[ok], r[ok], lo[ok], hi[ok]
    c0 = np.maximum(np.ceil(lo - .5), 0).astype(np.int64)
    n = np.maximum(np.minimum(np.ceil(hi - .5), w).astype(np.int64) - c0, 0)
    k = np.repeat(np.arange(len(t)), n)
    return some[t[k]], np.arange(len(k)) - np.repeat(np.cumsum(n) - n, n) + c0[k], r[k]


def slopes(x, y, v):
    """v, linear over each triangle, as (at 0/0, per column, per row)"""
    ax, ay, bx, by = x[:, 1] - x[:, 0], y[:, 1] - y[:, 0], x[:, 2] - x[:, 0], y[:, 2] - y[:, 0]
    d = ax * by - bx * ay
    d = np.where(abs(d) < 1e-12, 1e-12, d)
    a, b = v[:, 1] - v[:, 0], v[:, 2] - v[:, 0]
    gx, gy = (a * by - b * ay) / d, (b * ax - a * bx) / d
    return v[:, 0] - gx * x[:, 0] - gy * y[:, 0], gx, gy


def visible(view, x, y, z, T, behind=None):
    """the nearest triangle at each sample: (its number, or -1; depths); behind: depths that it has to be nearer than"""
    w, h = view.size
    X, Y, D = x[T], y[T], z[T]
    t, c, r = cover(X, Y, w, h)
    z0, gx, gy = slopes(X, Y, D)
    d = np.clip(z0[t] + gx[t] * (c + .5) + gy[t] * (r + .5), least(D)[t], most(D)[t]).astype(F)
    Z = np.full(w * h, -np.inf, F) if behind is None else behind.copy()
    at = r * w + c
    if behind is not None:
        k = d > behind[at]
        t, at, d = t[k], at[k], d[k]
    np.maximum.at(Z, at, d)
    who = np.full(w * h, -1, np.int32)
    k = d == Z[at]
    who[at[k]] = t[k]
    return who, Z


def facing(x, y, T):
    """the triangles that show their front"""
    X, Y = x[T], y[T]
    return (X[:, 1] - X[:, 0]) * (Y[:, 2] - Y[:, 0]) - (X[:, 2] - X[:, 0]) * (Y[:, 1] - Y[:, 0]) < 0


# --- light
class Shadow:
    """what a light from the direction to sees of the figure"""

    def __init__(self, solid, to, height, soft):
        lo, hi = solid.P.min(0), solid.P.max(0)
        mid, r = (lo + hi) / 2, np.linalg.norm(hi - lo) / 2 * 1.02
        self.view = View(mid + np.asarray(to) * 4, mid, (height, height), extent=2 * r)
        x, y, z = self.view(solid.P.astype(float))
        _, Z = visible(self.view, x, y, z, solid.T)
        self.Z, self.h, self.soft = Z, height, soft

    def __call__(self, P, dx=0, dy=0):
        """how much of the light reaches the points P: 0..1"""
        x, y, z = self.view(P)
        x, y = x + F(dx - .5), y + F(dy - .5)
        x0, y0 = np.floor(x), np.floor(y)
        fx, fy = x - x0, y - y0
        at = np.clip(y0, 0, self.h - 2).astype(np.int64) * self.h + np.clip(x0, 0, self.h - 2).astype(np.int64)
        lit = lambda i: np.clip(F(1) + (z - self.Z[at + i]) / F(self.soft), 0, 1)
        a, b = lit(0), lit(self.h)
        a, b = a + (lit(1) - a) * fx, b + (lit(self.h + 1) - b) * fx
        return a + (b - a) * fy


def ball(n):
    """n directions, spread evenly"""
    y = 1 - 2 * (np.arange(n) + .5) / n
    a = np.arange(n) * np.pi * (3 - 5**.5)
    s = np.sqrt(1 - y * y)
    return np.stack([np.cos(a) * s, y, np.sin(a) * s], 1).astype(F)


def norm(v):
    v = np.asarray(v, float)
    return v / np.linalg.norm(v)


def dot(a, b):
    return np.einsum('ij,ij->i', a, b)


class Studio:
    """the light: a dim sky with a few large soft lamps, seen in the metal too, and lamps that throw shadows. Directions
    as the viewer sees them: x right, y up, z toward the viewer"""
    SKY = ((1.0, (.30, .36, .46)), (.15, (.15, .175, .22)), (-.25, (.05, .052, .06)), (-1.0, (.065, .055, .05)))
    # direction, color, how small (the larger the smaller)
    SOFT = (((-.62, .55, .62), (1.7, 1.62, 1.5), 10), ((.85, .20, .35), (.55, .68, .9), 9),
            ((-.2, -.75, .55), (.13, .105, .09), 3), ((.15, .95, -.1), (.8, .9, 1.05), 8))
    # direction, color, size of the lamp (adds to the roughness), softness of the shadow in meters
    LAMPS = (((-.50, .66, .70), (2.7, 2.5, 2.2), .12, .012), ((.72, .36, -.85), (1.5, 2.0, 2.9), .30, .012),
             ((-.80, .25, -.80), (1.3, 1.75, 2.5), .30, .012))
    MATTE = .78  # fabric and paint are held back a little against metal
    N = 64

    def __init__(self, solid, view):
        turn_ = view.R.astype(F)
        way = lambda v: norm(v) @ turn_
        self.up = turn_[1] * F(.3) + np.array([0, .7, 0], F)
        self.up /= np.linalg.norm(self.up)
        self.soft = [(way(d).astype(F), np.array(c, F), F(s)) for d, c, s in self.SOFT]
        self.dirs = ball(self.N)
        self.light = self.sky(self.dirs, None)
        jobs = [lambda d=d: Shadow(solid, d, 400, .012) for d in self.dirs]
        self.lamps = [(way(d).astype(F), np.array(c, F), size, soft) for d, c, size, soft in self.LAMPS]
        jobs += [lambda d=d: Shadow(solid, d, 900, .006) for d, _, _, _ in self.lamps]
        with ThreadPoolExecutor(THREADS) as pool:
            maps = list(pool.map(lambda j: j(), jobs))
        self.near, self.maps = maps[:self.N], maps[self.N:]
        a = np.arange(30) * 2.399963
        self.taps = np.stack([np.cos(a), np.sin(a)], 1) * np.sqrt((np.arange(30) + .5) / 30)[:, None]

    def sky(self, d, rough):
        """the light from the directions d; rough: blurred as a surface of that roughness sees it"""
        blur = F(.03) if rough is None else (rough * rough)[:, None]
        y = (d @ self.up)[:, None]
        y = y * (1 - F(.45) * blur)
        out = np.empty((len(d), 3), F)
        at = np.array([s[0] for s in self.SKY][::-1])
        for i in range(3):
            out[:, i] = np.interp(y[:, 0], at, [s[1][i] for s in self.SKY][::-1])
        for to, color, sharp in self.soft:
            lobe = 2 / np.maximum(blur * blur, F(1e-3))  # lamp and highlight are both round, together a wider round one
            both = sharp * lobe / (sharp + lobe)
            out += color * (np.exp(both * ((d @ to)[:, None] - 1)) * (both / sharp))
        return out

    def around(self, P, N, R, rough):
        """the light of the whole surroundings on the points P: (for the matte part, how much of what the mirrored
        direction R points at is free, how open the place is)"""
        matte = np.zeros((len(P), 3), F)
        seen, total = np.full(len(P), F(1e-3)), np.full(len(P), F(1e-3))
        free = np.zeros(len(P), F)
        sharp = 1 / np.maximum(rough * rough * F(.6), F(.06))
        Q = P + N * F(.006)
        for d, light, near in zip(self.dirs, self.light, self.near):
            c, m = N @ d, R @ d
            k = np.nonzero((c > 0) | (m > F(.2)))[0]
            v = near(Q[k] + d * F(.004))
            part = np.maximum(c[k], 0) * v
            free[k] += part
            matte[k] += part[:, None] * light
            g = np.exp(sharp[k] * (m[k] - 1)) * np.clip(c[k] * 4 + F(.2), 0, 1)
            seen[k] += g * v
            total[k] += g
        return matte * F(4 / self.N), seen / total, free * F(4 / self.N)

    def shine(self, P, N, V, base, metal, rough, group, dense=1):
        """what the surface sends to the viewer, without its own glow; group: samples of the same number lie beside each
        other in one pixel, what reaches them is worked out once; dense: how much of the matte part a glass has"""
        nv = np.clip(dot(N, V), F(.02), 1)
        R = 2 * dot(N, V)[:, None] * N - V
        f0 = F(.04) + (base - F(.04)) * metal[:, None]
        skin = base * (1 - metal)[:, None] * dense * F(self.MATTE)
        count = np.bincount(group).astype(F)
        mean = lambda a: np.stack([np.bincount(group, v) for v in a.T], 1).astype(F) / count[:, None]
        unit = lambda a: a / np.maximum(np.linalg.norm(a, axis=1, keepdims=True), F(1e-6))
        P1, N1 = mean(P), unit(mean(N))
        matte, seen, free = self.around(P1, N1, unit(mean(R)), mean(rough[:, None])[:, 0])
        matte, seen = matte[group], seen[group]
        free = np.clip(free * F(2.5) - F(.25), 0, 1)  # no lamp shines into the narrow gaps between two plates
        # the share of the light around that is mirrored (Karis' fit for mobile hardware)
        x, y = 1 - rough, F(.0425) - F(.0275) * rough
        a = np.minimum(x * x, np.exp2(F(-9.28) * nv)) * x + y
        A, B = F(-1.04) * a + F(1.04) - F(.572) * rough + F(.022), F(1.04) * a - F(.04) + F(.022) * rough
        A, B = np.clip(A, 0, 1), np.clip(B, 0, 1)
        out = skin * matte + self.sky(R, rough) * (f0 * A[:, None] + B[:, None]) * seen[:, None]
        for (to, color, size, soft), near in zip(self.lamps, self.maps):
            nl = N @ to
            r = soft * near.view.k
            q = P1 + N1 * F(.005) + to * F(.004)
            lit = (sum(near(q, dx * r, dy * r) for dx, dy in self.taps) / F(len(self.taps)) * free)[group]
            k = np.nonzero((nl > 0) & (lit > 0))[0]
            if not len(k):
                continue
            H = V[k] + to
            H /= np.linalg.norm(H, axis=1, keepdims=True)
            nh, vh, n_l, n_v = np.clip(dot(N[k], H), 0, 1), np.clip(H @ to, 0, 1), nl[k], nv[k]
            a = np.minimum(rough[k]**2 + F(size), 1)
            a2 = a * a
            D = a2 / (np.pi * (nh * nh * (a2 - 1) + 1)**2)
            G = F(.5) / (n_l * np.sqrt(n_v * n_v * (1 - a2) + a2) + n_v * np.sqrt(n_l * n_l * (1 - a2) + a2))
            fr = f0[k] + (1 - f0[k]) * ((1 - vh)**5)[:, None]
            out[k] += (skin[k] * F(1 / np.pi) + fr * (D * G)[:, None]) * color * (lit[k] * n_l * F(np.pi))[:, None]
        return out


# --- colors
def surface(pack, part, u, v, density):
    """a mesh's material at its samples: base color with alpha, shade, roughness, metal, map normal or None, glow"""
    n, t = len(u), part.tex
    get = lambda k, srgb: pack.image(t[k], srgb).sample(u, v, density) if k in t else None
    base = get('BCLR', True)
    if base is None:
        base = np.full((n, 4), F(.5))
    m = get('METL', False)
    if m is None:
        m = np.broadcast_to(np.array([1, .5, 0, 1], F), (n, 4))
    normal = get('NMAP', False) if 'NMAP' in t and pack.image(t['NMAP'], False).plain is None else None
    glow = None
    if 'ICAN' in t:
        if 'TCH0' in t:  # the cannon's lights: a ramp of color, and a mask that says where
            ramp = pack.image(t['ICAN'], True)
            at = F(.80) if part.name.endswith('insets') else F(.3)
            glow = ramp.sample(np.full(n, at), np.full(n, F(.4)), np.zeros(n, F))[:, :3] * get('TCH0', False)[:, :1]
            glow = glow * F(1.6 if part.name.endswith('insets') else .8)
        elif (pack.image(t['ICAN'], True).plain is None) or pack.image(t['ICAN'], True).plain[:3].max() > .001:
            glow = get('ICAN', True)[:, :3] * np.array(part.values.get('ICNC', (1, 1, 1, 1))[:3], F)
    return base, m[:, 0], np.clip(m[:, 1], F(.06), 1), m[:, 2], normal, glow


class Scene:
    def __init__(self, pack, view, studio, samples):
        self.pack, self.view, self.studio, self.samples = pack, view, studio, samples
        self.eye = view.eye.astype(F)

    def layer(self, mesh, parts, who, use):
        """light and glow of the samples `use` (numbers in the picture) that show the triangles who[use]"""
        w, h = self.view.size
        x, y, z = self.view(mesh.P.astype(float))
        T = mesh.T
        X, Y, D = x[T], y[T], z[T]
        a1 = slopes(X, Y, D * [0, 1, 0])
        a2 = slopes(X, Y, D * [0, 0, 1])
        a0 = slopes(X, Y, D)
        area = abs((X[:, 1] - X[:, 0]) * (Y[:, 2] - Y[:, 0]) - (X[:, 2] - X[:, 0]) * (Y[:, 1] - Y[:, 0]))
        U = mesh.UV[T].astype(float)
        e, g = U[:, 1] - U[:, 0], U[:, 2] - U[:, 0]
        density = (abs(e[:, 0] * g[:, 1] - e[:, 1] * g[:, 0]) / np.maximum(area, 1e-6)).astype(F)
        light, glow = np.zeros((len(use), 3), F), np.zeros((len(use), 3), F)
        alpha = np.ones(len(use), F)
        part = mesh.part[who[use]]
        jobs = []
        for p in np.unique(part):
            at = np.nonzero(part == p)[0]
            for k in ('BCLR', 'METL', 'NMAP', 'ICAN', 'TCH0'):
                if k in parts[p].tex:
                    self.pack.image(parts[p].tex[k], k in ('BCLR', 'ICAN')).ready(density[who[use[at]]])
            jobs += [(parts[p], at[i:i + 160000]) for i in range(0, len(at), 160000)]

        def work(job):
            p, at = job
            s = use[at]
            t = who[s]
            c, r = s % w + .5, s // w + .5
            line = lambda q: q[0][t] + q[1][t] * c + q[2][t] * r
            q = line(a0)
            b1, b2 = np.clip(line(a1) / q, 0, 1), np.clip(line(a2) / q, 0, 1)
            b = np.stack([1 - b1 - b2, b1, b2], 1).astype(F)
            C = T[t]
            mix = lambda v: b[:, :1] * v[C[:, 0]] + b[:, 1:2] * v[C[:, 1]] + b[:, 2:] * v[C[:, 2]]
            unit = lambda v: v / np.maximum(np.linalg.norm(v, axis=1, keepdims=True), F(1e-6))
            P, N, uv = mix(mesh.P), unit(mix(mesh.N)), mix(mesh.UV)
            V = unit(self.eye - P)
            base, shade, rough, metal, normal, own = surface(self.pack, p, uv[:, 0], uv[:, 1], density[t])
            if p.both:
                N = N * np.where(dot(N, V) < 0, F(-1), F(1))[:, None]
            if normal is not None:
                G = mix(mesh.G)
                G = unit(G - N * dot(G, N)[:, None])
                B = np.cross(N, G) * mesh.side[C[:, 0]]
                nx, ny = normal[:, :1] * 2 - F(1.0039), normal[:, 1:2] * 2 - F(1.0039)
                N = unit(G * nx + B * ny + N * np.sqrt(np.maximum(1 - nx * nx - ny * ny, F(.01))))
            N = unit(N + V * np.maximum(F(.03) - dot(N, V), 0)[:, None])  # it must not look away from the viewer
            away = np.linalg.norm(self.eye - P, axis=1)
            pixel = (s // w // self.samples) * w + s % w // self.samples
            _, group = np.unique(pixel * 1024 + (away * 25).astype(np.int64) % 1024, return_inverse=True)
            dense = base[:, 3:] if p.kind == 1 else 1
            metal = metal * F(p.kind != 1)
            col = self.studio.shine(P, N, V, base[:, :3], metal, rough, group, dense)
            if own is not None:
                glow[at] = own
            light[at] = col * (F(.25) + F(.75) * shade)[:, None]
            alpha[at] = base[:, 3]

        with ThreadPoolExecutor(THREADS) as pool:
            list(pool.map(work, jobs))
        return light, glow, alpha


# --- the picture
def png(path, a):
    """a: height x width x RGBA"""
    h, w = a.shape[:2]
    d = a.astype(np.int16)
    d[1:] -= a[:-1]
    rows = np.concatenate([np.full((h, 1), 2, np.uint8), d.astype(np.uint8).reshape(h, -1)], 1)
    part = lambda k, b: struct.pack('>I', len(b)) + k + b + struct.pack('>I', zlib.crc32(k + b))
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + part(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) +
                part(b'IDAT', zlib.compress(rows.tobytes(), 9)) + part(b'IEND', b''))


def film(x):
    """light -> what a screen shows: bright parts roll off softly"""
    x = x * F(.56)
    x = np.clip(x * (F(2.51) * x + F(.03)) / (x * (F(2.43) * x + F(.59)) + F(.14)), 0, 1)
    return np.where(x <= F(.0031308), x * F(12.92), F(1.055) * x**F(1 / 2.4) - F(.055))


def blur(a, s):
    r = int(np.ceil(s * 2.5))
    k = np.exp(-.5 * (np.arange(-r, r + 1) / s)**2)
    k = (k / k.sum()).astype(F)
    for ax in (0, 1):
        pad = [(r, r) if i == ax else (0, 0) for i in range(a.ndim)]
        b = np.pad(a, pad)
        n = a.shape[ax]
        a = sum(w * np.take(b, np.arange(i, i + n), ax) for i, w in enumerate(k))
    return a


def close(a):
    """gaps one pixel wide, where two parts of a model don't quite meet, closed"""
    near = [(i, j) for i in (-1, 0, 1) for j in (-1, 0, 1)]
    big = lambda v, pick: pick.reduce([np.roll(v, n, (0, 1)) for n in near])
    return np.maximum(a, big(big(a, np.maximum), np.minimum))


def spread(a, far=6):
    """the edge's colors carried on into the empty pixels beside it: no dark line shows when the picture is scaled"""
    color, there = a[..., :3] * (a[..., 3:] > 0), (a[..., 3:] > 0).astype(F)
    for _ in range(far):
        c, n = np.zeros_like(color), np.zeros_like(there)
        for ax, by in ((0, 1), (0, -1), (1, 1), (1, -1)):
            c += np.roll(color * there, by, ax)
            n += np.roll(there, by, ax)
        new = (there == 0) & (n > 0)
        color = np.where(new, c / np.maximum(n, 1), color)
        there = np.where(new, F(1), there)
    return np.concatenate([color, a[..., 3:]], 2)


def figure(pack, body, pose=None, curl=None):
    """body and cannon in the pose, as meshes"""
    move, at, names = joints(POSE if pose is None else pose, CURL if curl is None else curl)
    parts = meshes(*pack.model(body), move)
    R, t = move[names.index('R_elbow')]
    return parts + meshes(*pack.model(GUN), (R, R @ (at['R_elbow'] + GUN_AT) + t))


CAMERA = dict(yaw=-18, pitch=-7, angle=15.9, at=(-.003, 1.175, 0), away=5.2)


def draw(package, out_png, size=(512, 768), body=None, camera=None, pose=None, curl=None, samples=SS):
    pack = Package(package)
    if not body:  # a costume is shown as its first suit, the game's own look is the Varia Suit
        body = next((h for h in (POWER, VARIA, GRAVITY, PHAZON) if remaster.find(h) in pack.own), VARIA)
    parts = figure(pack, body, pose, curl)
    solid = [p for p in parts if p.kind in (0, 2)]
    clear = [p for p in parts if p.kind in (1, 3)]
    c = dict(CAMERA, **(camera or {}))
    a, b = np.radians(c['yaw']), np.radians(c['pitch'])
    to = np.array([np.sin(a) * np.cos(b), np.sin(b), np.cos(a) * np.cos(b)])
    at = np.array(c['at'], float)
    w, h = size[0] * samples, size[1] * samples
    view = View(at + to * c['away'], at, (w, h), angle=c['angle'])
    whole = join(solid)
    scene = Scene(pack, view, Studio(whole, view), samples)
    x, y, z = view(whole.P.astype(float))
    seen = np.nonzero(facing(x, y, whole.T) | whole.both)[0]
    who, Z = visible(view, x, y, z, whole.T[seen])
    use = np.nonzero(who >= 0)[0]
    who[use] = seen[who[use]]
    light, glow = np.zeros((h * w, 3), F), np.zeros((h * w, 3), F)
    light[use], glow[use], _ = scene.layer(whole, solid, who, use)
    there = (who >= 0).astype(F)[:, None]  # how much of what is behind Samus each sample hides
    # see-through parts, from the farthest to the nearest: glass over the face, then its glow
    for p in sorted(clear, key=lambda p: (round(float(view(p.P)[2].mean()), 3), p.kind)):
        one = join([p])
        x, y, z = view(one.P.astype(float))
        seen = np.nonzero(facing(x, y, one.T) | one.both)[0]
        if not len(seen):
            continue
        who, _ = visible(view, x, y, z, one.T[seen], Z)
        use = np.nonzero(who >= 0)[0]
        if not len(use):
            continue
        who[use] = seen[who[use]]
        L, G, A = scene.layer(one, [p], who, use)
        if p.kind == 1:
            A = A[:, None]
            light[use] = light[use] * (1 - A) * F(.55) + L
            glow[use] = glow[use] * (1 - A) + G * A
            hides = np.clip(np.maximum(A, L.max(1, keepdims=True)), 0, 1)
        else:
            hides = np.clip(G.max(1, keepdims=True), 0, 1)
            glow[use] += G * F(2.2)
        there[use] = 1 - (1 - there[use]) * (1 - hides)
    # samples -> pixels; very bright ones count less, or edges would be jagged there
    seen = light + glow * F(1.4)
    weight = 1 / (1 + seen.max(1, keepdims=True))
    down = lambda v: v.reshape(size[1], samples, size[0], samples, -1).mean((1, 3))
    color = down(seen * weight) / np.maximum(down(there * weight), F(1e-6))
    halo = sum(blur(down(glow), s * size[1] / 768) * k for s, k in ((2.5, .16), (7, .09)))
    out = np.concatenate([film(color + halo), down(there)], 2)
    fade = np.clip((size[1] - .5 - np.arange(size[1])) / (size[1] * .13), 0, 1)  # the legs end softly
    out[..., 3] = close(out[..., 3]) * (fade * fade * (3 - 2 * fade))[:, None].astype(F)
    out = spread(out)
    out = np.clip(np.round(out * 255), 0, 255).astype(np.uint8)
    png(out_png, out)
    return out
