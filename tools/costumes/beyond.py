"""Samus' suits of Metroid Prime 4: Beyond, each one in the place of all four of the Remastered's: in play, in the
inventory, the cutscenes, the end cinema and the gallery. Both games have the same engine: the materials mean the same
and the textures are taken as they are. But Prime 4's Samus is 1.65 times as large and lets her arms hang, so every bone
gets a place, a direction and a length anew."""
import re
import struct

import numpy as np

import convert
import corruption as c3
import fusion
import prime4
import remaster
from convert import A, ARMOR, BLACK, GLOW, chunk, cmdlout, find, flat, hashes, material, pattern, rfrm, tex
from corruption import ARMS, BALLS, BODIES, ENDS, GLASSES, GUNARMS, HELMET, MORPHS, PARTS, SCENE_BALLS, SHELLS, STATUES
from corruption import by_bone, joined, on, put, share, skeleton

GAME = 'Metroid Prime 4: Beyond'
COSTUMES = [('beyond_varia', 'Varia Suit', GAME), ('beyond_psychic', 'Varia Suit (Psychic)', GAME),
            ('beyond_viola', 'Vi-O-La Suit', GAME), ('beyond_viola_ic', 'Vi-O-La IC Suit', GAME),
            ('beyond_legacy', 'Legacy Suit', GAME)]

SCALE = 0.606  # the Remastered's size, Prime 4's being 1
FORWARD = 0.035  # how much further forward the Remastered's chest is
GREEN, VIOLET, BLUE = (0.35, 1.0, 0.25), (0.45, 0.25, 1.0), (0.2, 0.5, 1.0)


class Suit:
    """Prime 4's models of a suit; the finest of their levels come first, see-through meshes last"""

    def __init__(self, body, count, visor, arm, pieces, ball, count_ball, light):
        self.body = body, sorted({*range(count), visor})  # its name, meshes
        self.visor = visor
        self.arm = arm, pieces  # the left arm in first person: the end of its id, meshes
        self.ball = ball, count_ball
        self.light = np.array(light)  # in the ball


# (their other see-through mesh, a face behind the visor, stays out)
SUITS = {
    'beyond_varia': Suit('default', 7, 1, '5871586d', (0, 1), '10a9997d', 1, GREEN),
    'beyond_psychic': Suit('psychic', 8, 3, '099c159b', (0, 11, 12), '10a9997d', 1, VIOLET),
    'beyond_viola': Suit('violasuit', 10, 58, 'a6c93590', (0, 11, 12), '4f92bac1', 1, VIOLET),
    'beyond_viola_ic': Suit('violasuit_ic', 13, 70, 'a6c93590', (0, 11, 12), '4f92bac1', 1, VIOLET),
    'beyond_legacy': Suit('legacysuit', 9, 63, 'bb9a98de', (9, 10, 11, 12, 13), '975e2672', 2, BLUE)}

STATUE = re.compile(c3.STATUE_SUIT.pattern + r'|Head|eye', re.I)  # the statues' materials that go

suit = None  # the one that is being made


# --- bones

GUN = 85, 86  # the numbers of the arm cannon's bones: it stays the Remastered's


def fingers(first, names):
    return {first + i: n for i, n in enumerate(names)}


def finger(name, k):
    return ['L_wrist'] + ['L_%s_%d' % (name, i + k) for i in range(3)]


# The numbers in Prime 4's bodies -> the Remastered's bones (two of them: half and half, as c3.HALF)
BONES = {0: 'pelvis_bind', 17: 'spine_01_bind', 18: 'spine_03_bind', 23: 'Neck_1', 24: 'Neck_1', 79: 'spine_04_bind',
         1: 'R_hip', 2: 'R_knee', 3: ('R_knee', 'R_hip'), 4: 'R_ankle', 5: 'R_ball', 6: 'R_ankle',
         7: ('R_ankle', 'R_knee'), 8: 'R_hip', 9: 'L_hip', 10: 'L_knee', 11: ('L_knee', 'L_hip'), 12: 'L_ankle',
         13: ('L_ankle', 'L_knee'), 14: 'L_ball', 15: 'L_ankle', 16: 'L_hip',
         80: 'R_collar', 81: 'R_varia_SDK', 82: 'R_varia_SDK', 83: 'R_varia_SDK', 84: 'R_shoulder', 85: 'R_elbow',
         86: 'R_elbow', 87: 'R_shoulder', 89: 'L_collar', 90: 'L_varia_SDK', 91: 'L_shoulder', 92: 'L_shoulder',
         93: 'L_elbow', 94: 'L_elbow', 95: 'L_wrist', 115: 'L_varia_SDK', 116: 'L_varia_SDK',
         **{i: 'spine_04_bind' for i in (19, 20, 21, 22, 78, 88, 117)}, **{i: 'Head_1' for i in range(25, 78)},
         **fingers(96, finger('Pinky', 1)), **fingers(100, finger('Index', 1)), **fingers(104, finger('thumb', 0)[1:]),
         **fingers(107, finger('Ring', 1)), **fingers(111, finger('middle', 1))}
# ... and in its arms
ARM = {93: 'L_shoulder', 94: 'L_elbow', 95: 'L_elbow', 96: 'L_wrist',
       **{97 + i: 'L_middle_%d' % n for i, n in enumerate((1, 2, 3, 3))},
       **{101 + i: 'L_thumb_%d' % i for i in range(3)},
       **{104 + i: 'L_Ring_%d' % n for i, n in enumerate((1, 2, 3, 3))},
       **{108 + i: 'L_Pinky_%d' % n for i, n in enumerate((1, 2, 3, 3))},
       **{112 + i: 'L_Index_%d' % n for i, n in enumerate((1, 2, 3, 3))}}
FINGERS = (('Index', 'index', 1), ('middle', 'middle', 1), ('Ring', 'ring', 1), ('Pinky', 'pinky', 1),
           ('thumb', 'thumb', 0))


def unit(v):
    return v / np.linalg.norm(v)


def toward(a, b):
    """the smallest turn that brings the direction a to b"""
    a, b = unit(a), unit(b)
    v, c = np.cross(a, b), a @ b
    K = np.array([[0, -v[2], v[1]], [v[2], 0, -v[0]], [-v[1], v[0], 0]])
    return np.eye(3) + K + K @ K / (1 + c)


def frame(x, y):
    x = unit(x)
    y = unit(y - x * (x @ y))
    return np.stack([x, y, np.cross(x, y)], 1)


def places(S):
    """{the Remastered's bone: (turn and scale, how far it moves then)} for what hangs on it"""
    old = prime4.joints()
    to = {n: S['bind'][i][:3, 3] for i, n in enumerate(S['names'][:S['boneCount']])}
    old['elbow_r'] = old['gun_bind']
    old['elbow_l'] = old['gun_bind'] * (-1, 1, 1)
    out = {}

    def limb(name, a, b, new_a, new_b, turn=None):
        """from the joint a to b: new_a to new_b, as long as that"""
        a, b = old[a], old[b]
        R = np.eye(3) if turn is None else turn
        R = toward(R @ (b - a), new_b - new_a) @ R
        d = unit(new_b - new_a)
        long = np.linalg.norm(new_b - new_a) / np.linalg.norm(b - a) / SCALE
        M = SCALE * (np.eye(3) + (long - 1) * np.outer(d, d)) @ R
        out[name] = M, new_a - M @ a, R
        return R

    if 'pelvis_bind' in to:
        same = np.eye(3) * SCALE

        def still(name, forward, a='pelvis_bind', new=None):
            new = to['pelvis_bind'] * (1, 1, 0) if new is None else new
            out[name] = same, new + (0, 0, forward) - same @ old[a], np.eye(3)

        for n, f in (('pelvis_bind', 0), ('spine_01_bind', .2), ('spine_02_bind', .4), ('spine_03_bind', .6),
                     ('spine_04_bind', 1), ('L_collar', 1), ('R_collar', 1), ('Neck_1', 1), ('Head_1', 1)):
            if n in to:
                still(n, f * FORWARD)
        out['Skeleton_Root'] = out['pelvis_bind']
        for s, e in (('L', 'l'), ('R', 'r')):
            still(s + '_varia_SDK', 0, 'varia_%s_bind' % e, to[s + '_varia_SDK'])
            R = limb(s + '_hip', 'hip_%s_bind' % e, 'knee_%s_bind' % e, to[s + '_hip'], to[s + '_knee'])
            limb(s + '_knee', 'knee_%s_bind' % e, 'ankle_%s_bind' % e, to[s + '_knee'], to[s + '_ankle'], R)
            still(s + '_ankle', 0, 'ankle_%s_bind' % e, to[s + '_ankle'])
            out[s + '_ball'] = out[s + '_boot_flap'] = out[s + '_ankle']
    for s, e in (('L', 'l'), ('R', 'r')):
        if s + '_shoulder' not in to:
            continue
        # (the Remastered's shoulders are far wider: half of that by the upper arm's length)
        a, b, near = to[s + '_shoulder'], to[s + '_elbow'], 'arm_%s0_upper_twist_00_jnt' % s
        full = b + unit(a - b) * np.linalg.norm(old['elbow_' + e] - old[near]) * SCALE
        R = limb(s + '_shoulder', near, 'elbow_' + e, (a + full) / 2, b)
        if s == 'R':  # (the forearm is the cannon)
            out['R_elbow'] = out['R_shoulder']
            continue
        w = to['L_wrist']
        near = {x: '%s_L0_%%d_jnt' % y for x, y, _ in FINGERS}
        first = 0 if 'L_thumb_0' in to else 1  # (the arm in first person counts its thumb's bones from 1)
        hand = frame(w - to['L_middle_1'], to['L_Index_1'] - to['L_Pinky_1']) @ frame(
            old['wrist_l_bind'] - old['middle_L0_0_jnt'], old['index_L0_0_jnt'] - old['pinky_L0_0_jnt']).T
        # the forearm: turned about itself half as much as the hand is
        R = limb('L_elbow', 'elbow_l', 'wrist_l_bind', b, w, R)
        d, K = unit(w - b), hand @ R.T
        twist = np.arctan2(np.array([K[2, 1] - K[1, 2], K[0, 2] - K[2, 0], K[1, 0] - K[0, 1]]) @ d / 2,
                           (np.trace(K) - 1) / 2) / 2
        C = np.array([[0, -d[2], d[1]], [d[2], 0, -d[0]], [-d[1], d[0], 0]])
        R = (np.eye(3) + np.sin(twist) * C + (1 - np.cos(twist)) * C @ C) @ R
        limb('L_elbow', 'elbow_l', 'wrist_l_bind', b, w, R)
        out['L_wrist'] = SCALE * hand, w - SCALE * hand @ old['wrist_l_bind'], hand
        for x, y, k in FINGERS:
            new, R = [to['L_%s_%d' % (x, i + (first if x == 'thumb' else k))] for i in range(3)], hand
            for i in range(3):
                n = 'L_%s_%d' % (x, i + k)
                if i < 2:
                    R = limb(n, near[x] % i, near[x] % (i + 1), new[i], new[i + 1], R)
                else:
                    out[n] = SCALE * R, new[i] - SCALE * R @ old[near[x] % i], R
    return out


def fit(parts, S, bones):
    """the parts on the skeleton S of the Remastered: in its pose and size, weights on its bones"""
    at = places(S)
    have = {n: i for i, n in enumerate(S['names'][:S['boneCount']])}
    arm = 'L_thumb_0' not in have
    number, use = np.zeros((256, 2), int), np.zeros(256, int)
    names = sorted(at)
    M, d, R = (np.array([at[n][i] for n in names]) for i in range(3))
    # (a bone that this skeleton lacks: the one above it)
    own = []
    for n in names:
        if arm and 'thumb' in n:
            n = n[:-1] + str(int(n[-1]) + 1)
        n = n if n in have else {'Skeleton_Root': 'pelvis_bind'}.get(n, 'Skeleton_Root')
        own.append(have.get(n, 0))
    for j, n in bones.items():
        pair = (n, n) if isinstance(n, str) else n
        if all(x in at for x in pair):
            number[j], use[j] = [names.index(x) for x in pair], 1
    out = []
    for x in parts:
        J, W = x['J'], x['W'] * use[x['J']]
        W = W / np.maximum(W.sum(1, keepdims=True), 1e-9)
        k, w = np.concatenate([number[J][..., 0], number[J][..., 1]], 1), np.concatenate([W, W], 1) / 2
        P = np.einsum('ij,ijkl,il->ik', w, M[k], x['P']) + np.einsum('ij,ijk->ik', w, d[k])
        N = np.einsum('ij,ijkl,il->ik', w, R[k], x['N'])
        lists = []
        for a, b in zip(np.array(own)[k].tolist(), w.tolist()):
            by = {}
            for i, f in zip(a, b):
                if f > 0:
                    by[i] = by.get(i, 0) + f
            lists.append(list(by.items()) or [(0, 1.)])
        out.append(dict(x, P=P, N=N / np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9), W=lists))
    return out


# --- models and materials

def meshes(u, which):
    """Prime 4's model u: its materials and those of its meshes that are wanted"""
    M = prime4.model(u)
    mats, parts = [], []
    for a, _ in prime4.materials(M):
        t, v = prime4.material(a)
        mats.append(dict(id=a, tex=t, val=v))
    for k in which:
        m, v, i, start, count = M['mesh'][k][:5]
        T = M['ib'][i][start:start + count].reshape(-1, 3)
        q, inv = np.unique(T, return_inverse=True)
        V = {s: a[q].astype(float) for s, a in M['vb'][v].items()}
        # which of the texture coordinates the color takes: the others may lie anywhere
        uv = np.hstack([V[5], V.get(6, V[5])])
        c = mats[m]['tex'].get('BCLR', (0, 0))[1]
        parts.append(dict(mat=m, mesh=k, P=V[0][:, :3], N=V[1][:, :3], UV=uv[:, 2 * c:2 * c + 2], UV2=uv[:, 2:4],
                          J=M['vb'][v][10][q], W=V[11] / 65535, T=inv.reshape(-1, 3)))
    return mats, parts


def own(u):
    """Prime 4's texture u, as it is"""
    k = convert.newid('beyond ' + u)
    if k not in A:
        t = prime4.texture(u)
        w, h, c = t['w'], t['h'], t['mips']
        bw, bh, size = remaster.block(t['fmt'])
        sizes = [((max(1, w >> i) + bw - 1) // bw) * ((max(1, h >> i) + bh - 1) // bh) * size for i in range(c)]
        head = struct.pack('<8I', 1, t['fmt'], w, h, 1, 0, 0, c) + struct.pack(f'<{c}I', *sizes)
        head += bytes.fromhex('03000000010001010100')
        gpu = struct.pack('<I', 0) + t['data']
        f = rfrm('TXTR', (47, 51), chunk('HEAD', head) + chunk('GPU ', gpu))
        g, n = 0x38 + len(head), len(t['data'])
        meta = struct.pack('<7I', 5, 0, 0, g, 0x200, n, 1) + struct.pack('<BII', 0, 0, len(f))
        A[k] = 'TXTR', (47, 51), f, meta + struct.pack('<6I', 1, 0, g + 0x18, len(gpu), 0, n)
    return k.hex()


def once(name, draw, srgb):
    """the texture of that name; draw() makes its picture if the package doesn't have it yet"""
    name = 'beyond ' + name
    k = convert.newid(name)
    return k.hex() if k in A else tex(name, np.clip(draw(), 0, 255).astype(np.uint8), srgb)


def plainly(name, *color):
    return once(name, lambda: np.full((4, 4, 4), color), False)


def shown(color):
    """light as strong as Prime 4 has it (up to 75) as a color of a picture: brighter light comes closer to white"""
    m = np.maximum(color.max(-1, keepdims=True), 1e-6)
    return 255 * (color * (1 - np.exp(-m)) / m).clip(0, 1) ** (1 / 2.2)


def baked(m, parts, size=1024):
    """the light of a material whose colors lie on texture coordinates of their own: on those of the color texture,
    whose alpha says where it shines"""
    mask = prime4.picture(m['tex']['BCLR'][0], size)[..., 3] / 255.
    h, w = mask.shape
    strong = np.array(m['val'].get('ICNC', (1, 1, 1, 1))[:3])
    out = np.zeros((h, w, 3))
    if 'ICAN' in m['tex']:
        ramp = (prime4.picture(m['tex']['ICAN'][0], 256)[..., :3] / 255.) ** 2.2
        full = np.zeros((h, w), bool)
        for x in parts:
            for t in x['T']:
                a, b = x['UV'][t] * (w, h), x['UV2'][t]
                lo, hi = np.floor(a.min(0)).astype(int) - 1, np.ceil(a.max(0)).astype(int) + 1
                rows, columns = np.arange(lo[1], hi[1])[:, None] % h, np.arange(lo[0], hi[0]) % w
                if (hi - lo > (w, h)).any() or not mask[rows, columns].any():
                    continue
                X, Y = np.meshgrid(np.arange(lo[0], hi[0]), np.arange(lo[1], hi[1]))
                e, f = a[1] - a[0], a[2] - a[0]
                area = e[0] * f[1] - e[1] * f[0]
                if abs(area) < 1e-9:
                    continue
                px, py = X + .5 - a[0, 0], Y + .5 - a[0, 1]
                u, v = (px * f[1] - py * f[0]) / area, (py * e[0] - px * e[1]) / area
                # (a pixel and a half more than the triangle)
                near = 1.5 * max(np.linalg.norm(e), np.linalg.norm(f), np.linalg.norm(e - f)) / abs(area)
                k = (u > -near) & (v > -near) & (u + v < 1 + near)
                sure = (u >= 0) & (v >= 0) & (u + v <= 1)
                X, Y, u, v, sure = X[k] % w, Y[k] % h, u[k].clip(0, 1), v[k].clip(0, 1), sure[k]
                q = sure | ~full[Y, X]
                X, Y, u, v, sure = X[q], Y[q], u[q], v[q], sure[q]
                c = b[0] + u[:, None] * (b[1] - b[0]) + v[:, None] * (b[2] - b[0])
                c = (c % 1 * ramp.shape[1::-1]).astype(int)
                out[Y, X] = ramp[c[:, 1] % ramp.shape[0], c[:, 0] % ramp.shape[1]]
                full[Y[sure], X[sure]] = True
    else:
        out[:] = 1
    return np.dstack([shown(out * mask[..., None] * strong), np.full((h, w), 255)])


def solid(mats, i, parts):
    """the textures of a material: Prime 4's own"""
    m = mats[i]
    t = {k: v[0] for k, v in m['tex'].items()}
    if 'BCLR' not in t:
        return dict(BCLR=BLACK, NMAP=flat(), METL=plainly('dull', 255, 200, 0, 255), ICAN=BLACK)
    out = dict(BCLR=own(t['BCLR']), NMAP=own(t['NMAP']) if 'NMAP' in t else flat(),
               METL=own(t['METL']) if 'METL' in t else plainly('gem', 255, 30, 0, 255), ICAN=BLACK)
    if 'ICAN' in t and m['tex']['ICAN'][1] == 0:
        out['ICAN'] = own(t['ICAN'])
    elif 'METL' not in t:  # a gem
        out['ICAN'] = own(t['BCLR'])
    elif 'ICAN' in t and 'ICNC' in m['val'] and max(m['val']['ICNC'][:3]) > 0 or 'NMAP' not in t:
        same = [x for x in parts if x['mat'] < len(mats) and mats[x['mat']]['id'] == m['id']]
        out['ICAN'] = once('light %s %s' % (suit.body[0], m['id']), lambda: baked(m, same), True)
    return out


def plan(mats, parts, label, h, T=None, use=ARMOR):
    """Prime 4's material number -> (mesh class, Remastered material); T, use: the pattern material (model, number) if
    not the Varia body's"""
    H = hashes(find(h)).get(0) if T is None else T[0][use]['hash']
    return {i: (0, material(use, 'beyond_%s:MAT_%s' % (label, mats[i]['id'][-8:]), solid(mats, i, parts), T=T, h=H))
            for i in {x['mat'] for x in parts}}


def body(S):
    """the suit's body on the skeleton S: its materials and parts, without the arm cannon"""
    name, which = suit.body
    mats, parts = meshes(prime4.named(name, 'SMDL'), which)
    parts = [x for x in parts if not np.isin(x['J'][x['W'] > .3], GUN).all()]
    return mats, fit(parts, S, BONES)


# --- the steps

def bodies():
    S = skeleton('3b448d15')
    mats, parts = body(S)
    for h in BODIES:
        put(h, parts, S, plan(mats, parts, 'body', h), True)


def inventory():
    S = skeleton('72dcec67')
    mats, parts = body(S)
    arms = [n for n in S['names'] if re.match(r'[LR]_(elbow|wrist)|L_(Index|middle|ring|pinky|thumb)', n, re.I)]
    legs = [n for n in S['names'] if re.match(r'[LR]_(hip|knee)', n)]
    feet = [n for n in S['names'] if re.match(r'[LR]_(ankle|ball|boot)', n)]
    for s, x in (('', by_bone(parts, S, arms + legs + feet, False)), ('_split_2', by_bone(parts, S, arms)),
                 ('_split_3', by_bone(parts, S, legs)), ('_Boots', by_bone(parts, S, feet))):
        for h in PARTS[s]:
            put(h, x, S, plan(mats, parts, 'inventory' + s, h))


def grapple():
    """the left arm in first person"""
    S = skeleton(next(x for x in convert.ALL if '5808eb6a' in x and convert.ALL[x][0][1][0] == 'CHPR')[-12:])
    e, pieces = suit.arm
    mats, parts = meshes(prime4.ending(e, 'SMDL'), pieces)
    parts = fit(parts, S, ARM)
    for h in ARMS:
        T = pattern(find('4e2d29310846') if h == ARMS[0] else find(h))
        put(h, parts, S, plan(mats, parts, 'arm', h, T, 0))


def visor():
    """the visor by itself, lit up in the inventory: here a glow over the one that the body has"""
    mats, parts = body(skeleton('72dcec67'))
    parts = [dict(x, P=x['P'] - fusion.LOC + .0005 * x['N']) for x in parts if x['mesh'] == suit.visor]
    for h in c3.VISORS:
        u = find(h, 'CMDL')
        T = L, _ = pattern(u)
        add = next(i for i, x in enumerate(L) if 'Visor_Add' in x['name'])
        p = {}
        for i in {x['mat'] for x in parts}:
            t = solid(mats, i, parts)
            t = dict(ICAN=t['ICAN'], BCLR=BLACK, NMAP=flat(), METL=plainly('dull', 255, 200, 0, 255))
            p[i] = 3, material(add, 'beyond_visor:Visor_Add_MAT', t, T, L[add]['hash'])
        A[bytes.fromhex(u)] = cmdlout(u, parts, p)


def gunarms():
    """the arm in the cannon: the body's right arm, cut off behind the elbow as the Remastered's is"""
    S = skeleton('3b448d15')
    mats, parts = body(S)
    out = []
    for x in parts:
        P = x['P'] @ fusion.ARMR.T + fusion.ARMT + [0, .0272, 0]
        T = x['T']
        T = T[on(x, S, ('R_shoulder', 'R_elbow'))[T].any(1) & (P[T][:, :, 2].max(1) > fusion.BACK)
              & (P[T][:, :, 0] < .2).all(1) & (P[T][:, :, 2] < .08).all(1)
              & (np.linalg.norm(P[T][:, :, :2], axis=2) < .16).all(1)]
        if len(T):
            i, inv = np.unique(T, return_inverse=True)
            x = fusion.clip(dict(mat=x['mat'], P=P[i], N=x['N'][i] @ fusion.ARMR.T, UV=x['UV'][i],
                                 T=inv.reshape(-1, 3)), fusion.BACK)
            if len(x['T']):
                out.append(x)
    _, all_parts = mats, parts
    for hs in GUNARMS:
        u = find(hs[0], 'CMDL')
        T = pattern(u)
        p = plan(mats, all_parts, 'gunarm', hs[0], T, 0)
        model = cmdlout(u, joined(out, p), p)
        for h in hs:  # X-ray and thermal: the same model, as the Remastered does for its own PowerArm
            A[bytes.fromhex(find(h, 'CMDL'))] = model


# --- the ball

CORE = 900  # the number of the light inside the ball


def ball(right, left=None):
    """the ball on one bone, or its halves on two; between them its light"""
    left = right if left is None else left
    e, count = suit.ball
    mats, parts = meshes(prime4.ending(e, 'SMDL'), range(count))
    out = []
    for x in parts:
        P = x['P'] * .5 / .735
        out.append(dict(x, P=P, W=[[(right if p[0] < 0 else left, 1.)] for p in P]))
    a, b = np.meshgrid(np.linspace(0, np.pi / 2, 9), np.linspace(0, 2 * np.pi, 33))
    for side, bone in ((-1, right), (1, left)):
        N = np.stack([side * np.cos(a), np.sin(a) * np.cos(b), np.sin(a) * np.sin(b)], -1).reshape(-1, 3)
        i = (np.arange(32)[:, None] * 9 + np.arange(8)).ravel()
        T = np.concatenate([np.stack([i, i + 9, i + 1], 1), np.stack([i + 1, i + 9, i + 10], 1)])
        out.append(dict(mat=CORE, P=N * .4, N=N, UV=np.full((len(N), 2), .5), W=[[(bone, 1.)]] * len(N), T=T))
    return mats, out


def ball_plan(mats, parts, h):
    T = L, _ = pattern(find(h, 'SMDL'))
    i = next(i for i, x in enumerate(L) if re.search('morphball|spider_?ball', x['name'], re.I))
    out = {}
    for j in {x['mat'] for x in parts}:
        t = dict(BCLR=BLACK, NMAP=flat(), METL=plainly('dull', 255, 200, 0, 255), ICAN=plainly(
            'core %s' % suit.light, *shown(suit.light * 1.5), 255)) if j == CORE else solid(mats, j, parts)
        if h == c3.FROZEN:  # (keeps its ice)
            del t['ICAN']
        out[j] = 0, material(i, 'beyond_ball:MAT_%d' % j, t, T, L[i]['hash'])
    return out


def balls():
    S = skeleton('00009fe58f7a')
    mats, parts = ball(S['names'].index('Skeleton_Root'))
    for h in BALLS:
        put(h, parts, S, ball_plan(mats, parts, h))
    parts = [x for x in parts if x['mat'] != CORE]

    def low(T, c, textures):
        t = {i: textures(own(mats[i]['tex']['BCLR'][0])) for i in {x['mat'] for x in parts}}
        return {i: (c, material(0, 'beyond_ball:Low%d' % i, v, T, T[0][0]['hash'])) for i, v in t.items()}
    for h in SHELLS:  # weak copies behind a boosted ball, and the flash of the change
        u = find(h, 'CMDL')
        A[bytes.fromhex(u)] = cmdlout(u, parts, low(pattern(u), 3, lambda t: dict(BCLR=t)), False)
    u = find('b5c981469d1e', 'CMDL')
    A[bytes.fromhex(u)] = cmdlout(u, parts, low(pattern(u), 0, lambda t: dict(
        NMAP=flat(), BCLR=t, METL=plainly('low', 250, 110, 60, 255))))
    dot = dict(mat=0, P=np.array([[0, 0, 0], [.001, 0, 0], [0, .001, 0]]), N=np.array([[0, 0, 1.]] * 3),
               UV=np.array([[0, 0], [.1, 0], [0, .1]]), T=np.array([[0, 1, 2]]))
    for h, c in GLASSES:  # the Spider Ball's glass sides, which this ball doesn't have: nothing to see
        u = find(h, 'CMDL')
        T = pattern(u)
        glass = material(0, 'beyond_ball:NoGlass', {}, T, T[0][0]['hash'])
        A[bytes.fromhex(u)] = cmdlout(u, [dict(dot)], {0: (c, glass)})


def morph():
    """the body shown while Samus changes into the ball and back: the cutscene body"""
    S = skeleton('836c33b3')
    mats, parts = body(S)
    for h in MORPHS:
        T = L, _ = pattern(find(h, 'SMDL'))
        i = next(i for i, x in enumerate(L) if 'Unlit' in x['name'])
        put(h, parts, S, plan(mats, parts, 'morph', h, T, i))


def scene_balls():
    """the balls of the cutscenes (finding the Morph Ball, Boost Ball, Spider Ball and suits); one kind opens into two
    halves"""
    for chpr, hs in SCENE_BALLS:
        S = skeleton(chpr)
        k = [S['names'].index(n) for n in ('rightside_SDK', 'leftside_SDK', 'MorphBall_Pickup_SDK') if n in S['names']]
        mats, parts = ball(*k[:2])
        for h in hs:
            put(h, parts, S, ball_plan(mats, parts, h))


def lose():
    """after the frigate: the outer skin dissolves (with the Remastered's own material for that) and leaves the inner
    one; here both are the same suit"""
    h = '165ce6353469'
    S = skeleton('000006b034e2')
    mats, parts = body(S)
    T = L, _ = pattern(find(h, 'SMDL'))
    at = {x['name'].split(':')[-1]: i for i, x in enumerate(L)}
    p, outer = {}, 200
    for j in {x['mat'] for x in parts}:
        t = solid(mats, j, parts)
        del t['ICAN']
        t['TCH0'] = BLACK
        for add, c, n in ((0, 0, 'MP1_Power_Suit_mat'), (outer, 2, 'MP1_Varia_Suit_mat8')):
            i = at[n]
            p[j + add] = c, material(i, 'beyond_lose%d:MAT_%d' % (c, j), t, T, L[i]['hash'])
    put(h, parts + [dict(x, mat=x['mat'] + outer, P=x['P'] + .0008 * x['N']) for x in parts], S, p)


def ending():
    """the end cinema: the body, and its helmet as meshes that the scene can take off; the Remastered's own head, hair,
    eyes, neck and arm cannon stay"""
    S = skeleton('00007cb9d0aa')
    mats, parts = body(S)
    names = S['names'][:S['boneCount']]
    head = [n for n in names if re.match(r'Head_1|helmet_SDK|[LR]_(top_|bottom_)?eye|[LR]_(inner|outer)_brow', n)]
    trunk, helm = share(parts, S, head, -1, .501), share(parts, S, head, .301, 2)
    # (somewhat larger and lower than elsewhere: the Remastered's head is in it, and its chin is lower than these
    # helmets are)
    middle = S['bind'][names.index('Head_1')][:3, 3] + (0, .083, -.037)
    helm = [dict(x, P=middle + 1.08 * (x['P'] - middle) - (0, .012, 0)) for x in helm]
    dark = {'BCLR': BLACK, 'NMAP': flat(), 'METL': plainly('dull', 255, 200, 0, 255), 'ICAN': BLACK}
    trunk.append(dict(c3.lid(trunk, S, head, lambda x, i: x['UV'][i[0]]), mat=CORE))
    for h, bone in zip(ENDS, ('helmet_SDK', 'Head_1', 'Head_1')):
        k = names.index(bone)
        helmet = [dict(x, mat=x['mat'] + HELMET, W=[[(k, 1.)]] * len(x['P'])) for x in helm]
        p = plan(mats, parts, 'end', h)
        p.update({i + HELMET: v for i, v in p.items()})
        if h == ENDS[0]:  # its helmet lights up before it goes: a material that the scene drives by its name
            u = find(h, 'SMDL')
            T = L, _ = pattern(u)
            i = next(i for i, x in enumerate(L) if x['name'].endswith('HelmetBlowOut_MAT'))
            sky = next(d[2] for x in L if x['name'].endswith('rev1_Gravity_Suit') for d in x['data'] if d[0] == 'REFL')
            for j in {x['mat'] - HELMET for x in helmet}:
                t = dict(solid(mats, j, parts), REFL=sky)
                del t['ICAN']  # (the light it turns into)
                p[j + HELMET] = 0, material(i, L[i]['name'], t, T, L[i]['hash'])
        p[CORE] = 0, material(ARMOR, 'beyond_end:Neck', dark, h=hashes(find(h)).get(0))
        put(h, trunk + helmet, S, p, True, lambda name, e: not c3.END_SUIT.search(name), lambda mat: mat >= HELMET)


def statues():
    """the suits of the extras' gallery: the body in the statues' pose; the Remastered's arm cannon stays, but not its
    head: these visors can't be seen through, and lie so close to the face that it would come out of them"""
    S = skeleton('3b448d15')
    mats, parts = body(S)
    out = c3.stand(parts, S)
    for h in STATUES:
        T = L, _ = pattern(find(h, 'CMDL'))  # (its own materials: the body's need bones)
        use = next(i for i, x in enumerate(L) if re.search(r'Sui[ts]*_Armor_mat', x['name'], re.I))
        p = plan(mats, parts, 'statue', h, T, use)
        A[bytes.fromhex(find(h, 'CMDL'))] = cmdlout(find(h, 'CMDL'), joined(out, p), p, True,
                                                    lambda name, e: not STATUE.search(name))


STEPS = (('Suit', bodies), ('Inventory', inventory), ('Grapple Beam', grapple), ('Visor', visor),
         ('Arm cannon', gunarms), ('Morph Ball', balls), ('Morphing', morph), ('Cutscenes', scene_balls),
         ('Losing the suit', lose), ('Ending', ending), ('Gallery', statues))


def matches(disc):
    return prime4.UNIVERSE in disc.names()


def make(id, disc, progress):
    global suit
    suit = SUITS[id]
    convert.fine = True
    prime4.open_copy({prime4.UNIVERSE: disc.real(prime4.UNIVERSE)})
    for i, (name, step) in enumerate(STEPS):
        progress(i / len(STEPS), name)
        step()
