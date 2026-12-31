"""Samus' suits of Metroid Prime 3: Corruption, each one in the place of all four of the Remastered's: in play, in the
inventory, the cutscenes, the end cinema and the gallery. Prime 3 has whole models of each suit for its cutscenes, in
the same pose as the Remastered's but 1.8 times as large, on a skeleton whose bones mostly have the same names."""
import contextlib
import re

import numpy as np

import convert
import fusion
import prime1
import prime3
from convert import (A, ARMOR, BLACK, CACHE, GLASS, GLOW, cmdlout, cut, find, flat, hashes, lum, material, pattern,
                     resize, smdl, tex)

GAME = 'Metroid Prime 3: Corruption'
COSTUMES = [('corruption_varia', 'Varia Suit', GAME), ('corruption_ped', 'PED Suit', GAME),
            ('corruption_ped_late', 'Corrupted PED Suit', GAME)]

SKELETON = 0x083AFE2399604D17  # of the cutscene bodies
SCALE = 1.8  # their size, the Remastered's being 1
DULL = (0xA1F785DF11E41884, 0xEB1295C48CCE3A74)  # reflections of the rubber between the plates


class Suit:
    """Prime 3's models of a suit"""

    def __init__(self, body, arm, ball, low, face):
        self.body = body  # (model, skin)
        self.arm = arm  # the left arm in first person: name of its model, without the end
        self.ball = ball
        self.low = low  # (model, set of materials) of the ball's flash
        self.face = face  # the textures of the face behind the visor


SUITS = {
    'corruption_varia': Suit((0x795EE1E838A4A69C, 0xCB4286ACFB2B2E68), 'leftarm_varia', 'SamusBallCMDL',
                             ('SamusBallLowPolyCMDL', 1),
                             (0x52C8ABBB2B19612E, 0x56746DCCCE7A8384, 0x183D032159AFF9AF, 0xA4F474A3078A5583)),
    'corruption_ped': Suit((0x54E536DC6754FADD, 0xE8FCABBB145C8742), 'leftarm_ped_stage01', 'SamusBall_PED1_CMDL',
                           ('SamusBall_PED1_CMDL', 0),
                           (0x0DDB0329F0C7A352, 0x32A21A9905CC3B41, 0x6B3131E4BDFFD6E1)),
    'corruption_ped_late': Suit((0x101E45F3DCEE816C, 0x5E923C80CA070982), 'leftarm_ped_stage04', 'SamusBall_PED4_CMDL',
                                ('SamusBall_PED4_CMDL', 0),
                                (0xAAB8A66AB59ECCB0, 0x32A21A9905CC3B41, 0x6B3131E4BDFFD6E1))}

# The Remastered's models that a suit replaces
BODIES = [x[0] for x in fusion.BODY.values()]
PARTS = {s: [h for (_, k), (h, _, _) in fusion.PARTS.items() if k == s] for s in ('', '_split_2', '_split_3', '_Boots')}
ARMS = [x[0] for x in fusion.ARMS.values()]
GUNARMS = list(fusion.GUNARM.values())
MORPHS = [x[0] for x in fusion.MORPH.values()]
STATUES = [x[0] for x in fusion.PAIR.values()]
VISORS = ('0000103df2d1', '00007f668b52', '000058a155a0')
FROZEN = 'da2ca5f49589'
BALLS = ('10e4b8b3b370', '39a4a8576bc4', '540b47502a32', 'be8e5010e6e8', FROZEN, '529d6d510d06', 'f46b53ababcc',
         '28c01e655d22', 'bd67ef2a6154', 'e2c1595ad097')
SHELLS = ('e4eca2bfea1d', '21f38f2e58f3', '98aec7a0b84b', 'd0ae686f6144', 'f92897cf01e6')
GLASSES = (('28ea0d5ab188', 3), ('0000e8acd4f3', 3), ('0000ae78bebe', 1))
SCENE_BALLS = (('0000be57a2b2', ('a5183f65a0b6', 'edaa6dd329d0', '0ccedd23c831', '7519bdae7f26', '9cd992aa1da4')),
               ('00002d0fd5c9', ('a79d07da5a75', 'a4935ff865c2', '666e4c297ba0', 'e6f9ee604794')))
ENDS = ('b99eb4915d47', 'b0a46b2a76bc', '42511ade433c')

# Their materials that go: the suit's, not the head's and the arm cannon's
END_SUIT = re.compile(r'Gravity_Suit|Gravity_lights|HelmetBlowOut|Varia_Suit|VariaSuit|cracked_visor|Suit_Visor|'
                      r'^default_black_mat[1246]$', re.I)
STATUE_SUIT = re.compile(r'Suit.*(Armor|Glass|Visor|Light)|VarisSuit|Suit_light', re.I)

HELMET = 1000  # added to the number of a material on the helmet, which the end cinema takes off

suit = None  # the one that is being made
pose = None  # of the gallery's statues


# --- bones

# Prime 3's bones whose namesakes are called otherwise; bones that the Remastered doesn't have go with their parents
SAME = {'Skeleton_Root': 'pelvis_bind', 'Spine_1': 'spine_01_bind', 'Spine_2': 'spine_03_bind',
        'Collar': 'spine_04_bind'}
# How far the mesh moves with a bone. Mostly: as far as the bones lie apart. But in the torso and the toes they only
# bend at other places: there the mesh moves as much as what it is attached to.
MOVE = {'Skeleton_Root': (0, .001, -.015), 'Spine_1': (0, 0, -.010), 'Spine_2': (0, 0, -.004), 'Collar': (0, 0, 0),
        'L_ball': 'L_ankle', 'R_ball': 'R_ankle'}
# Plates over a joint, which Prime 3 turns by bones of their own: here half with the bone above, half with the one below
HALF = {s + '_' + a: s + '_' + b for s in 'LR' for a, b in (('knee_armor', 'hip'), ('ankle_armor', 'knee'))}


def bones(sk, S, scale):
    """{Prime 3's bone: ([(the Remastered's, share)], how far the mesh moves with it)}"""
    B = prime3.skeleton(sk)
    have = {n.lower(): i for i, n in enumerate(S['names'][:S['boneCount']])}
    root = next(have[n] for n in ('pelvis_bind', 'skeleton_root', 'l_shoulder') if n in have)
    by = {b.get('name'): b for b in B.values()}

    def apart(b, k):
        return S['bind'][k][:3, 3] - prime1.gcv(np.array(b['pos'])) / scale

    out = {}
    for i, b in B.items():
        half = HALF.get(b.get('name'), '').lower()
        while b and SAME.get(b.get('name'), b.get('name', '')).lower() not in have:
            b = B.get(b['parent'])
        if not b:
            out[i] = [(root, 1.)], np.zeros(3)
            continue
        k, m = have[SAME.get(b['name'], b['name']).lower()], MOVE.get(b['name'])
        if isinstance(m, str):
            m = apart(by[m], have[m.lower()])
        out[i] = ([(k, .5), (have[half], .5)] if half in have else [(k, 1.)],
                  apart(b, k) if m is None or 'pelvis_bind' not in have else np.array(m, float))
    return out


def fit(parts, sk, S, scale=SCALE):
    """the parts on the skeleton S of the Remastered: at its size, weights on its bones"""
    to, seen, out = bones(sk, S, scale), {}, []

    def turn(w):
        if id(w) not in seen:
            by, d = {}, np.zeros(3)
            for b, f in w:
                where, move = to[b]
                for k, share in where:
                    by[k] = by.get(k, 0) + f * share
                d += f * move
            seen[id(w)] = list(by.items()), d / sum(by.values())
        return seen[id(w)]

    for x in parts:
        t = [turn(w) for w in x['W']]
        out.append(dict(x, P=x['P'] / scale + np.array([d for _, d in t]), W=[w for w, _ in t]))
    return out


@contextlib.contextmanager
def given(parts):
    """within this, the converter takes these parts instead of reading a model"""
    old, convert.gcmeshes = convert.gcmeshes, lambda cm, sk=None: (None, [dict(x) for x in parts])
    CACHE.clear()
    try:
        yield
    finally:
        convert.gcmeshes = old
        CACHE.clear()


def joined(parts, p):
    """the parts, those with the same material as one (a skinned model of the Remastered has at most 32 meshes)"""
    by = {}
    for x in parts:
        if x['mat'] in p:
            by.setdefault((x['mat'] >= HELMET, *p[x['mat']]), []).append(x)
    out = []
    for same in by.values():
        at = np.cumsum([0] + [len(x['P']) for x in same])
        x = {k: np.concatenate([y[k] for y in same]) for k in ('P', 'N', 'UV')}
        x.update(mat=same[0]['mat'], T=np.concatenate([y['T'] + i for y, i in zip(same, at)]))
        if same[0].get('W'):
            x['W'] = [w for y in same for w in y['W']]
        out.append(x)
    return out


def put(h, parts, S, p, exact=False, keep=None, switch=None):
    """the parts (after fit) in the place of the Remastered's model h; p: material -> (class, bytes)"""
    u = find(h, 'SMDL')
    B = {i: dict(name=n, pos=S['bind'][i][:3, 3], parent=None) for i, n in enumerate(S['names'][:S['boneCount']])}
    with given(joined(parts, p)):
        A[bytes.fromhex(u)] = ('SMDL', (127, 133), *smdl(u, None, None, B, S, p, exact, {}, None, keep, switch))


def skeleton(h):
    return convert.skeleton(convert.data(find(h, 'CHPR')))


# --- materials

ATLAS = 90  # the number of the material atlas() makes
LIGHT = 100  # added to a see-through material's number: its glow, which the Remastered draws as a mesh of its own


def passes(m):
    return {p['kind']: p['tex'] for p in m['passes']}


def kind(m):
    """0 opaque, 1 see-through, 3 added to what is behind it, None: only there for the X-ray visor"""
    p = passes(m)
    if 'CLR' not in p:
        return 3 if 'INCA' in p else None
    return 1 if m['flags'] & 8 else 0


def called(m):
    return 'MAT_%08X' % (passes(m)['CLR'] >> 32)


def picture(t):
    return prime3.gctex(t)[0]


def once(name, draw, srgb):
    """the texture of that name; draw() makes its picture if the package doesn't have it yet"""
    name = 'corruption ' + name
    k = convert.newid(name)
    return k.hex() if k in A else tex(name, np.clip(draw(), 0, 255).astype(np.uint8), srgb)


def plainly(name, *color):
    return once(name, lambda: np.full((4, 4, 4), color), False)


def color(t, dim=1.):
    """a color picture; bright parts are pulled down softly (120 stays, 250 -> 185), hue kept: in the Remastered's
    stronger light they would burn out"""
    d = picture(t).astype(float)
    v = d[..., :3].max(-1)
    d[..., :3] *= (np.where(v > 120, (120 + (v - 120) * .5) / np.maximum(v, 1), 1.) * dim)[..., None]
    d[..., 3] = 255
    return d.round()


def base(t, dim=1.):
    return once('color %016x %s' % (t, dim), lambda: color(t, dim), True)


def is_dull(m):
    return any(t in DULL for t in passes(m).values())


def shine(m, metal=229, cloth=80):
    """how a material reflects, as the Remastered's METL picture: R light that arrives (less in recesses), G roughness,
    B metal; cloth: the metal of the rubber between the plates"""
    p = passes(m)
    if 'RFLV' not in p or p['CLR'] in suit.face:
        return np.full((4, 4, 4), (250, 130, 0, 255.))
    dull = is_dull(m)
    d, s = picture(p['CLR']), picture(p['RFLV'])
    if s.shape != d.shape:
        s = resize(s, d.shape[1], d.shape[0])
    d, s = lum(d) / 255, lum(s) / 255
    return np.stack([170 + 85 * np.clip(d * (6 if dull else 4), 0, 1), (130 if dull else 110) - 60 * s,
                     np.full_like(d, cloth if dull else metal), np.full_like(d, 255)], -1)


def metl(m, metal=229, cloth=80):
    p = passes(m)
    if is_dull(m):
        metal = 0
    else:
        cloth = 0
    return once('metl %x %x %d %d' % (p['CLR'], p.get('RFLV', 0), metal, cloth), lambda: shine(m, metal, cloth), False)


def lamp(t, dim=1.):
    d = picture(t)[..., :3] * dim
    return np.dstack([d, np.full(d.shape[:2], 255)])


def glow(t, dim=1.):
    return once('glow %016x %s' % (t, dim), lambda: lamp(t, dim), True)


def solid(m, metal=229, cloth=80, dim=1., lamps=1.):
    """the textures of an opaque material"""
    p = passes(m)
    return dict(BCLR=base(p['CLR'], dim), METL=metl(m, metal, cloth), NMAP=flat(),
                ICAN=glow(p['INCA'], lamps) if 'INCA' in p else BLACK)


def atlas(mats, parts, most=128):
    """(parts, textures): the opaque parts with small pictures as one, their pictures side by side in one; its number is
    ATLAS. For the end cinema's models, whose own head and hair already take half of the meshes a model may have."""
    size, edge, side = 256, 16, 4
    inner = size - 2 * edge
    sheet = {k: np.zeros((side * size, side * size, 4)) for k in ('BCLR', 'METL', 'ICAN')}
    rest, small, cells = [], [], {}
    for x in parts:
        i = x['mat'] % LIGHT
        m, y = mats[i], convert.unwrap(x)
        if (kind(m) == 3 or picture(passes(m)['CLR'])[..., 0].size > most * most or is_visor(mats, x)
                or abs(y['UV'] - .5).max() > .52):
            rest.append(x)
            continue
        if x['mat'] >= LIGHT:  # (its light is in the sheet)
            continue
        if i not in cells:
            cells[i] = r, c = divmod(len(cells), side)
            p = passes(m)
            for k, d in (('BCLR', color(p['CLR'])), ('METL', shine(m)), ('ICAN', 'INCA' in p and lamp(p['INCA']))):
                if d is not False:
                    d = np.pad(resize(np.clip(d, 0, 255), inner, inner), ((edge, edge), (edge, edge), (0, 0)), 'edge')
                    sheet[k][r * size:(r + 1) * size, c * size:(c + 1) * size] = d
        r, c = cells[i]
        small.append(dict(y, mat=ATLAS, UV=((c, r) + (edge + y['UV'] * inner) / size) / side))
    name = 'atlas %016x ' % suit.body[0]
    t = {k: once(name + k, lambda: sheet[k], k != 'METL') for k in sheet}
    return rest + small, dict(t, NMAP=flat())


def light(t, dim=1.):
    """the textures of a material that adds its light to what is behind it"""
    return dict(ICAN=glow(t, dim), BCLR=BLACK, NMAP=flat(), METL=plainly('dull', 250, 130, 0, 255))


def glass(m, rough=35, most=.6):
    """a see-through material: as strong as a constant says, or a picture (the lashes). The Remastered's glass reflects
    on top of its color, so the constant is lowered."""
    p = passes(m)

    def draw():
        d = picture(p['CLR'])
        if 'TRAN' not in p:
            return np.dstack([d[..., :3], np.full(d.shape[:2], m['ints'].get('OPAC', 255) * most)])
        a = picture(p['TRAN'])
        return np.dstack([resize(d, a.shape[1], a.shape[0])[..., :3], 255 - lum(a)])
    return dict(NMAP=flat(), BCLR=once('glass %016x %s' % (p['CLR'], most), draw, True),
                METL=plainly('dull', 250, 130, 0, 255) if 'TRAN' in p
                else plainly('metl glass %d' % rough, 139, rough, 255, 255))


def plan(mats, label, h, T=None, use=(ARMOR, GLASS, GLOW), **how):
    """Prime 3's material number -> (mesh class, Remastered material), and number + LIGHT for the glow of a see-through
    one; T, use: the pattern materials (model, numbers) if not the Varia body's"""
    H, out = hashes(find(h)), {}
    for i, m in enumerate(mats):
        k, p = kind(m), passes(m)
        if k is None:
            continue
        name = 'corruption_%s:%s' % (label, called(m) if k == 0 else 'Glass_MAT' if k == 1 else 'Visor_Add_MAT')
        if k == 0:
            out[i] = 0, material(use[0], name, solid(m, **how), T=T, h=H.get(0))
        elif k == 1:
            out[i] = 1, material(use[1], name, glass(m), T=T, h=H.get(1))
            if 'INCA' in p:
                out[i + LIGHT] = 3, material(use[2], name, light(p['INCA']), T=T, h=H.get(3))
        elif k == 3:
            out[i] = 3, material(use[2], name, light(p['INCA']), T=T, h=H.get(3))
    return out


def lit(mats, parts):
    """the parts, the see-through ones that glow twice"""
    return parts + [dict(x, mat=x['mat'] + LIGHT) for x in parts
                    if kind(mats[x['mat']]) == 1 and 'INCA' in passes(mats[x['mat']])]


# --- parts of models

def only(x, keep):
    """the part x with the triangles whose corners are all in keep (one flag per vertex); None if there are none"""
    t = x['T'][keep[x['T']].all(1)]
    return cut(x, t) if len(t) else None


def on(x, S, names):
    """for each vertex: is it moved most by one of the bones named?"""
    k = {i for i, n in enumerate(S['names'][:S['boneCount']]) if n in names}
    return np.array([max(w, key=lambda a: a[1])[0] in k for w in x['W']])


def by_bone(parts, S, names, inside=True):
    """the triangles that hang on the bones named: at least two of their corners"""
    out = []
    for x in parts:
        t = x['T'][(on(x, S, names)[x['T']].sum(1) >= 2) == inside]
        if len(t):
            out.append(cut(x, t))
    return out


def share(parts, S, names, low, high):
    """what hangs on the bones named with a share between low and high, cut along the lines of these shares: whole
    triangles would leave a jagged edge"""
    k, out = [i for i, n in enumerate(S['names'][:S['boneCount']]) if n in names], []
    for x in parts:
        W = np.zeros((len(x['P']), S['boneCount']))
        for i, w in enumerate(x['W']):
            for b, f in w:
                W[i, b] += f
        W /= W.sum(1, keepdims=True)
        # (fusion.clip cuts at a height, the third number: here that is the share)
        x = dict(x, P=np.hstack([np.zeros((len(W), 2)), W[:, k].sum(1)[:, None], x['P'], W]))
        for way, at in ((1, low), (-1, high)):
            if x:
                x['P'][:, 2] = abs(x['P'][:, 2]) * way
                x = fusion.clip(x, at * way) if x['P'][x['T'], 2].max() >= at * way else None
        if x:
            N = x['N'] / np.maximum(np.linalg.norm(x['N'], axis=1, keepdims=True), 1e-9)
            W = [[(int(b), float(w[b])) for b in np.argsort(-w)[:4] if w[b] > 0] for w in x['P'][:, 6:]]
            out.append(dict(x, P=x['P'][:, 3:6], N=N, W=W))
    return out


def lid(parts, S, names, dark):
    """closes the neck that share() cut off: the Remastered's neck in it is thinner, and the sky would show between
    them; dark(part, vertices): where its picture is dark"""
    k = {i for i, n in enumerate(S['names'][:S['boneCount']]) if n in names}
    edges = {}
    for x in parts:
        high = [sum(f for b, f in w if b in k) > .49 for w in x['W']]
        at = [tuple(p) for p in np.round(x['P'], 5)]
        for t in x['T']:
            for a, b in zip(t, np.roll(t, -1)):
                if high[a] and high[b] and at[a] != at[b]:
                    edges.setdefault(frozenset((at[a], at[b])), []).append((x, a, b))
    rim = [e[0] for e in edges.values() if len(e) == 1]
    x = max((e[0] for e in rim), key=lambda x: sum(e[0] is x for e in rim))  # (the neck, not the breathing tubes)
    rim = [e[1:] for e in rim if e[0] is x]
    i = np.array(rim)[:, 0]
    uv = dark(x, i)
    P = np.array([p for a, b in rim for p in (x['P'][b], x['P'][a], x['P'][i].mean(0))])
    W = [w for a, b in rim for w in (x['W'][b], x['W'][a], x['W'][i[0]])]
    n = len(P)
    return dict(mat=x['mat'], P=P, N=np.tile((0., 1, 0), (n, 1)), UV=np.tile(uv, (n, 1)), W=W,
                T=np.arange(n).reshape(-1, 3))


def darkest(mats):
    def dark(x, i):
        p = passes(mats[x['mat']])
        d = lum(picture(p['CLR']))
        if 'INCA' in p:
            d = d + lum(resize(picture(p['INCA']), *d.shape[::-1]))
        v = (x['UV'][i] % 1 * d.shape[::-1]).astype(int)
        return x['UV'][i][np.argmin(d[v[:, 1], v[:, 0]])]
    return dark


def body(S):
    """the suit's cutscene body on the skeleton S: its materials and parts"""
    M, parts = prime3.meshes(*suit.body)
    parts = [x for x in parts if kind(M['mats'][x['mat']]) is not None]
    # (materials that share a color but only partly its glow, which is black at the others: with it they become one)
    glows = {passes(m)['CLR']: q for m in M['mats'] if kind(m) == 0 for q in m['passes'] if q['kind'] == 'INCA'}
    for m in M['mats']:
        if kind(m) == 0 and 'INCA' not in passes(m) and passes(m)['CLR'] in glows:
            m['passes'].append(glows[passes(m)['CLR']])
    return M['mats'], lit(M['mats'], fit(parts, SKELETON, S))


def is_glass(mats, x):
    """the glass and glow of the visor and on the chest (not the lashes, nor the light on the hand)"""
    m = mats[x['mat'] % LIGHT]
    return kind(m) == 1 and 'TRAN' not in passes(m) and abs(x['P'][:, 0]).max() < .3


def is_visor(mats, x):
    return is_glass(mats, x) and x['P'][:, 1].min() > 1.5


# --- the steps

def bodies():
    S = skeleton('3b448d15')
    mats, parts = body(S)
    for h in BODIES:
        put(h, parts, S, plan(mats, 'body', h), True)


def inventory():
    S = skeleton('72dcec67')
    mats, parts = body(S)
    # (it draws the visor itself, and nothing that is see-through: the lights on chest and hand are opaque here)
    parts = [x for x in parts if not is_visor(mats, x) and x['mat'] < LIGHT]
    clear = [i for i, m in enumerate(mats) if kind(m) == 1 and 'TRAN' not in passes(m)]
    arms = [n for n in S['names'] if re.match(r'[LR]_(elbow|wrist)|L_(Index|middle|ring|pinky|thumb)', n, re.I)]
    legs = [n for n in S['names'] if re.match(r'[LR]_(hip|knee)', n)]
    feet = [n for n in S['names'] if re.match(r'[LR]_(ankle|ball|boot)', n)]
    for s, x in (('', by_bone(parts, S, arms + legs + feet, False)), ('_split_2', by_bone(parts, S, arms)),
                 ('_split_3', by_bone(parts, S, legs)), ('_Boots', by_bone(parts, S, feet))):
        for h in PARTS[s]:
            p = plan(mats, 'inventory' + s, h)
            p.update({i: (0, material(ARMOR, 'corruption_inventory:' + called(mats[i]), solid(mats[i]),
                                      h=hashes(find(h)).get(0))) for i in clear})
            put(h, x, S, p)


def grapple():
    """the left arm in first person"""
    S = skeleton(next(x for x in convert.ALL if '5808eb6a' in x and convert.ALL[x][0][1][0] == 'CHPR')[-12:])
    name = {n.lower(): i[1] for n, i in prime3.NAMES.items()}
    M, parts = prime3.meshes(name[suit.arm + '_cmdl'], name[suit.arm + '_cskr'])
    parts = fit(parts, prime3.char(name['leftarm_new_char'])['skeleton'], S, 1.)
    for h in ARMS:
        T = pattern(find('4e2d29310846') if h == ARMS[0] else find(h))
        # (more metal than elsewhere, as this arm is lit far more strongly; its lights would dazzle in dark places)
        put(h, parts, S, {i: (0, material(0, 'corruption_arm:' + called(m), solid(m, 205, 160, lamps=.6), T))
                          for i, m in enumerate(M['mats']) if kind(m) is not None})


def visor():
    mats, parts = body(skeleton('72dcec67'))
    parts = [dict(x, P=x['P'] - fusion.LOC) for x in parts if is_visor(mats, x)]
    for h in VISORS:
        u = find(h, 'CMDL')
        T = L, _ = pattern(u)
        add = next(i for i, x in enumerate(L) if 'Visor_Add' in x['name'])
        i, p = parts[0]['mat'] % LIGHT, {}
        p[i] = 1, material(1 - add, 'corruption_visor:Glass_MAT', glass(mats[i], 75), T, L[1 - add]['hash'])
        p[i + LIGHT] = 3, material(add, 'corruption_visor:Visor_Add_MAT', light(passes(mats[i])['INCA']), T,
                                   L[add]['hash'])
        A[bytes.fromhex(u)] = cmdlout(u, parts, p)


def gunarms():
    """the arm in the cannon: the body's right arm, cut off behind the elbow as the Remastered's is"""
    S = skeleton('3b448d15')
    mats, parts = body(S)
    out = []
    for x in parts:
        if x['mat'] >= LIGHT or kind(mats[x['mat']]) is None:
            continue
        P = x['P'] @ fusion.ARMR.T + fusion.ARMT + [0, .0272, 0]
        T = x['T']
        T = T[on(x, S, ('R_shoulder', 'R_elbow'))[T].any(1) & (P[T][:, :, 2].max(1) > fusion.BACK)
              & (P[T][:, :, 0] < .2).all(1) & (P[T][:, :, 2] < .08).all(1)
              & (np.linalg.norm(P[T][:, :, :2], axis=2) < .16).all(1)]
        if len(T):
            i, inv = np.unique(T, return_inverse=True)
            N = x['N'][i] @ fusion.ARMR.T
            x = fusion.clip(dict(mat=x['mat'], P=P[i], N=N, UV=x['UV'][i], T=inv.reshape(-1, 3)), fusion.BACK)
            if len(x['T']):
                out.append(x)
    for hs in GUNARMS:
        u = find(hs[0], 'CMDL')
        T = pattern(u)
        p = {}
        for i in {x['mat'] for x in out}:
            p[i] = 0, material(0, 'corruption_gunarm:' + called(mats[i]), solid(mats[i], 205, 160), T, T[0][0]['hash'])
        model = cmdlout(u, joined(out, p), p)
        for h in hs:  # X-ray and thermal: the same model, as the Remastered does for its own PowerArm
            A[bytes.fromhex(find(h, 'CMDL'))] = model


def ball_parts(right, left=None):
    """the ball on one bone, or its halves on two"""
    M, parts = prime3.meshes(prime3.NAMES[suit.ball][1])
    left = right if left is None else left
    return M['mats'], [dict(x, W=[[(right if p[0] < 0 else left, 1.)] for p in x['P']]) for x in parts]


def ball_plan(mats, h):
    T = L, _ = pattern(find(h, 'SMDL'))
    i = next(i for i, x in enumerate(L) if re.search('morphball|spider_?ball', x['name'], re.I))
    out = {}
    for j, m in enumerate(mats):
        if kind(m) == 3:
            out[j] = 3, material(GLOW, 'corruption_ball:Add', light(passes(m)['INCA']))
        elif kind(m) is not None:
            t = solid(m)
            if h == FROZEN:  # (keeps its ice)
                del t['ICAN']
            out[j] = 0, material(i, 'corruption_ball:' + called(m), t, T, L[i]['hash'])
    return out


def balls():
    S = skeleton('00009fe58f7a')
    mats, parts = ball_parts(S['names'].index('Skeleton_Root'))
    for h in BALLS:
        put(h, parts, S, ball_plan(mats, h))
    M, parts = prime3.meshes(prime3.NAMES[suit.low[0]][1])
    mats = M['sets'][suit.low[1]]
    parts = [x for x in parts if kind(mats[x['mat']]) == 0]
    def low(T, c, textures):
        return {i: (c, material(0, 'corruption_ball:Low%d' % i, textures(passes(mats[i])['CLR']), T, T[0][0]['hash']))
                for i in {x['mat'] for x in parts}}
    for h in SHELLS:  # weak copies behind a boosted ball, and the flash of the change
        u = find(h, 'CMDL')
        A[bytes.fromhex(u)] = cmdlout(u, parts, low(pattern(u), 3, lambda t: dict(BCLR=base(t, .5))), False)
    u = find('b5c981469d1e', 'CMDL')
    A[bytes.fromhex(u)] = cmdlout(u, parts, low(pattern(u), 0, lambda t: dict(
        NMAP=flat(), BCLR=base(t), METL=plainly('low', 250, 110, 60, 255))))
    dot = dict(mat=0, P=np.array([[0, 0, 0], [.001, 0, 0], [0, .001, 0]]), N=np.array([[0, 0, 1.]] * 3),
               UV=np.array([[0, 0], [.1, 0], [0, .1]]), T=np.array([[0, 1, 2]]))
    for h, c in GLASSES:  # the Spider Ball's glass sides, which this ball doesn't have: nothing to see
        u = find(h, 'CMDL')
        T = pattern(u)
        none = material(0, 'corruption_ball:NoGlass', {}, T, T[0][0]['hash'])
        A[bytes.fromhex(u)] = cmdlout(u, [dict(dot)], {0: (c, none)})


def morph():
    """the body shown while Samus changes into the ball and back: the cutscene body"""
    S = skeleton('836c33b3')
    mats, parts = body(S)
    for h in MORPHS:
        T = L, _ = pattern(find(h, 'SMDL'))
        i = next(i for i, x in enumerate(L) if 'Unlit' in x['name'])
        p = plan(mats, 'morph', h)  # (visor and its glow: as in the cutscenes)
        for j, m in enumerate(mats):
            if kind(m) == 0:
                p[j] = 0, material(i, 'corruption_morph:' + called(m), solid(m, 229, 185), T, L[i]['hash'])
        put(h, parts, S, p)


def scene_balls():
    """the balls of the cutscenes (finding the Morph Ball, Boost Ball, Spider Ball and suits); one kind opens into two
    halves"""
    for chpr, hs in SCENE_BALLS:
        S = skeleton(chpr)
        k = [S['names'].index(n) for n in ('rightside_SDK', 'leftside_SDK', 'MorphBall_Pickup_SDK') if n in S['names']]
        mats, parts = ball_parts(*k[:2])
        for h in hs:
            put(h, parts, S, ball_plan(mats, h))


def lose():
    """after the frigate: the outer skin dissolves (with the Remastered's own material for that) and leaves the inner
    one; here both are the same suit"""
    h = '165ce6353469'
    S = skeleton('000006b034e2')
    mats, parts = body(S)
    T = L, _ = pattern(find(h, 'SMDL'))
    at = {x['name'].split(':')[-1]: i for i, x in enumerate(L)}
    p, outer = plan(mats, 'lose', h), []
    for j, m in enumerate(mats):
        if kind(m) != 0:
            continue
        t = solid(m)
        del t['ICAN']
        t['TCH0'] = BLACK
        i = at['MP1_Power_Suit_mat']
        p[j] = 0, material(i, 'corruption_lose:' + called(m), t, T, L[i]['hash'])
        if passes(m).get('CLR') not in suit.face:
            i = at['MP1_Varia_Suit_mat8']
            p[j + 2 * LIGHT] = 2, material(i, 'corruption_lose_outer:' + called(m), t, T, L[i]['hash'])
            outer.append(j)
    over = [dict(x, mat=x['mat'] + 2 * LIGHT, P=x['P'] + .0008 * x['N']) for x in parts if x['mat'] in outer]
    put(h, parts + over, S, p)


def ending():
    """the end cinema: the body, and its helmet as meshes that the scene can take off; the Remastered's own head, hair,
    eyes, neck and arm cannon stay"""
    S = skeleton('00007cb9d0aa')
    mats, parts = body(S)
    names = S['names'][:S['boneCount']]
    head = [n for n in names if re.match(r'Head_1|helmet_SDK|[LR]_(top_|bottom_)?eye|[LR]_(inner|outer)_brow', n)]
    parts = [x for x in parts if passes(mats[x['mat'] % LIGHT]).get('CLR') not in suit.face]
    parts, sheet = atlas(mats, parts)
    # (Prime 3's neck has a ring at the share of one half; the helmet goes a bit further down: no gap when it turns)
    trunk, helm = share(parts, S, head, -1, .501), share(parts, S, head, .301, 2)
    trunk.append(lid(trunk, S, head, darkest(mats)))
    for h, bone in zip(ENDS, ('helmet_SDK', 'Head_1', 'Head_1')):
        k = names.index(bone)
        helmet = [dict(x, mat=x['mat'] + HELMET, W=[[(k, 1.)]] * len(x['P'])) for x in helm]
        p = plan(mats, 'end', h)
        p[ATLAS] = 0, material(ARMOR, 'corruption_end:MAT_small', sheet, h=hashes(find(h)).get(0))
        p.update({i + HELMET: v for i, v in p.items()})
        if h == ENDS[0]:  # its helmet lights up before it goes: a material that the scene drives by its name
            u = find(h, 'SMDL')
            T = L, _ = pattern(u)
            i = next(i for i, x in enumerate(L) if x['name'].endswith('HelmetBlowOut_MAT'))
            sky = next(d[2] for x in L if x['name'].endswith('rev1_Gravity_Suit') for d in x['data'] if d[0] == 'REFL')
            for j in {x['mat'] - HELMET for x in helmet}:
                if p[j][0] == 0:
                    t = dict(sheet if j == ATLAS else solid(mats[j]), REFL=sky)
                    del t['ICAN']  # (the light it turns into)
                    p[j + HELMET] = 0, material(i, L[i]['name'], t, T, L[i]['hash'])
        put(h, trunk + helmet, S, p, True, lambda name, e: not END_SUIT.search(name), lambda mat: mat >= HELMET)


def stand(parts, S):
    """the parts in the pose of the gallery's statues"""
    global pose
    pose = pose or fusion.pose('Fusion_Varia')[0]  # (all four stand the same way; the Power Suit's lacks the shoulders)
    # bones that the pose doesn't tell: between two others
    between = {'spine_0%d_bind' % i: ('pelvis_bind', 'spine_04_bind', f) for i, f in ((1, .2), (2, .4), (3, .7))}
    between['Neck_1'] = 'spine_04_bind', 'Head_1', .5
    at = []
    for b in S['names'][:S['boneCount']]:
        near = b if b in pose else {'L_': 'L_elbow', 'R_': 'R_elbow'}.get(b[:2], 'pelvis_bind')
        a, c, f = between.get(b, (near, near, 0))
        at.append([(1 - f) * pose[a][i] + f * pose[c][i] for i in (0, 1)])
    out = []
    for x in parts:
        P = np.array([sum(f * (at[k][0] @ p + at[k][1]) for k, f in w) / sum(f for _, f in w)
                      for p, w in zip(x['P'], x['W'])])
        N = np.array([sum(f * (at[k][0] @ n) for k, f in w) for n, w in zip(x['N'], x['W'])])
        out.append(dict(mat=x['mat'], P=P, N=N, UV=x['UV'], T=x['T']))
    return out


def statues():
    """the suits of the extras' gallery: the body in the statues' pose; the Remastered's head, eyes and arm cannon
    stay"""
    S = skeleton('3b448d15')
    mats, parts = body(S)
    out = stand([x for x in parts if passes(mats[x['mat'] % LIGHT]).get('CLR') not in suit.face], S)
    for h in STATUES:
        T = L, _ = pattern(find(h, 'CMDL'))  # (its own materials: the body's need bones)
        use = [next(i for i, x in enumerate(L) if re.search(w, x['name'], re.I))
               for w in (r'Sui[ts]*_Armor_mat', r'(Glass|Suit_Visor)_MAT', r'Visor_Add_MAT')]
        p = plan(mats, 'statue', h, T, use)
        A[bytes.fromhex(find(h, 'CMDL'))] = cmdlout(find(h, 'CMDL'), joined(out, p), p, True,
                                                    lambda name, e: not STATUE_SUIT.search(name))


STEPS = (('Suit', bodies), ('Inventory', inventory), ('Grapple Beam', grapple), ('Visor', visor),
         ('Arm cannon', gunarms), ('Morph Ball', balls), ('Morphing', morph), ('Cutscenes', scene_balls),
         ('Losing the suit', lose),
         ('Ending', ending), ('Gallery', statues))


def matches(disc):
    return bool(prime3.packages(disc))


def make(id, disc, progress):
    global suit
    suit = SUITS[id]
    prime3.open_game(disc, ['metroid1', 'samusgun', 'ingamedvd'])
    for i, (name, step) in enumerate(STEPS):
        progress(i / len(STEPS), name)
        step()
