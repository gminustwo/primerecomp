"""Samus' suits of Metroid Prime 2: Echoes, each one in the place of all four of the Remastered's: in play, in the
inventory, the cutscenes, the end cinema and the gallery. Prime 2 has whole models of each suit for its cutscenes, on
nearly the same skeleton as the Remastered's."""

import re

import numpy as np

import convert
import fusion
import prime2
from convert import (
    A,
    ARMOR,
    BLACK,
    CACHE,
    GLASS,
    GLOW,
    cmdlout,
    cut,
    find,
    flat,
    gct,
    hashes,
    lum,
    material,
    pattern,
    resize,
    smdl,
    tex,
)

COSTUMES = [
    ('echoes_varia', 'Varia Suit', 'Metroid Prime 2: Echoes'),
    ('echoes_dark', 'Dark Suit', 'Metroid Prime 2: Echoes'),
    ('echoes_light', 'Light Suit', 'Metroid Prime 2: Echoes'),
]

SKELETON, INVENTORY, LEFT = 0xA27AFE83, 0x34E73DEA, 0xD07D1BD9  # of the bodies, the inventory's, the left arm's
FACE = 0x94CC8E0E  # the texture of the face behind the visor


class Suit:
    """Prime 2's models of a suit, as (model, skin), and how the Remastered's lighting treats it"""

    def __init__(self, body, top, legs, arm, ball, metal, rough, most, low=None, roomy=1.0):
        self.body, self.top, self.legs, self.arm, self.ball = body, top, legs, arm, ball
        self.low = low  # color of the ball's low model, which Prime 2 only has in the Varia Suit's
        self.metal = metal  # how metallic: dull parts, parts that reflect most in Prime 2
        self.rough = rough  # the same for roughness
        self.most = most  # the brightest a color may be: whiter ones burn out in the Remastered's stronger light
        self.roomy = roomy  # how much larger the helmet is where the Remastered's head with its hair is in it


SUITS = {
    'echoes_varia': Suit(
        body=(0xCDF1C541, 0xA6DE6A97),
        top=(0xF909817E, 0x92262EA8),
        legs=(0xD84CFBC4, 0xB3635412),
        arm=(0x463D7A4E, 0x2D12D598),
        ball=0xF57D2B74,
        metal=(30, 170),
        rough=(125, 85),
        most=190,
    ),
    'echoes_dark': Suit(
        body=(0x379527C0, 0x5CBA8816),
        top=(0x5A73E14F, 0x315C4E99),
        legs=(0x7B369BF5, 0x10193423),
        arm=(0x078B71CB, 0x6CA4DE1D),
        ball=0x07C3C0E0,
        metal=(60, 200),
        rough=(130, 80),
        most=200,
        low=(150, 88, 72),
    ),
    'echoes_light': Suit(
        body=(0x17488EF5, 0x7C672123),
        top=(0xC4DC890F, 0xAFF326D9),
        legs=(0x9DC55810, 0xF6EAF7C6),
        arm=(0xBACC46C8, 0xD1E3E91E),
        ball=0x9BE5CFAD,
        metal=(20, 110),
        rough=(140, 70),
        most=185,
        low=(190, 188, 180),
        roomy=1.03,
    ),
}

# The Remastered's models that a suit replaces
BODIES = [x[0] for x in fusion.BODY.values()]
PARTS = {s: [h for (_, k), (h, _, _) in fusion.PARTS.items() if k == s] for s in ('', '_split_2', '_split_3', '_Boots')}
ARMS = [x[0] for x in fusion.ARMS.values()]
GUNARMS = list(fusion.GUNARM.values())
MORPHS = [x[0] for x in fusion.MORPH.values()]
STATUES = {n: x[0] for n, x in fusion.PAIR.items()}
VISORS = ('0000103df2d1', '00007f668b52', '000058a155a0')
FROZEN = 'da2ca5f49589'
BALLS = (
    '10e4b8b3b370',
    '39a4a8576bc4',
    '540b47502a32',
    'be8e5010e6e8',
    FROZEN,
    '529d6d510d06',
    'f46b53ababcc',
    '28c01e655d22',
    'bd67ef2a6154',
    'e2c1595ad097',
)
SHELLS = ('e4eca2bfea1d', '21f38f2e58f3', '98aec7a0b84b', 'd0ae686f6144', 'f92897cf01e6')
GLASSES = (('28ea0d5ab188', 3), ('0000e8acd4f3', 3), ('0000ae78bebe', 1))
SCENE_BALLS = (
    ('0000be57a2b2', ('a5183f65a0b6', 'edaa6dd329d0', '0ccedd23c831', '7519bdae7f26', '9cd992aa1da4')),
    ('00002d0fd5c9', ('a79d07da5a75', 'a4935ff865c2', '666e4c297ba0', 'e6f9ee604794')),
)
ENDING = (
    ('b99eb4915d47', 'helmet_SDK'),
    ('b0a46b2a76bc', 'Head_1'),
    ('42511ade433c', 'Head_1'),
)  # and the helmet's bone
HEAD = np.array([0, 1.69, 0.03])  # the middle of the helmet
POSES = {}  # of the statues; found once, they are the same for every suit
LOW = 0x180418E0  # Prime 2's low ball

suit = None  # the one that is being made


# --- materials

NEAR = 0.04  # how much of the light a color of an arm in first person may throw back
ADD = 0x0310F  # color inputs of a TEV stage that adds its texture
KEEP = (0x43DEF, 0x4254F)  # and of one that keeps it as the reflection's strength


def reads(m):
    """what a material of Prime 2 does with its textures: (color, glow, strength of its reflection), each may be None"""
    glow = shine = None
    for stage, order in list(zip(m['tev'], m['order']))[1:]:
        if order[1] < len(m['tex']):
            if stage[0] == ADD:
                glow = m['tex'][order[1]]
            elif stage[0] in KEEP:
                shine = m['tex'][order[1]]
    return m['tex'][0] if m['tex'] else None, glow, shine


def plain(m):
    """the picture of a material without a texture: its constant color"""
    return np.full((4, 4, 4), (*m['konst'][0][:3], 255), np.uint8)


def base(m, most):
    """the color; bright parts are pulled down softly to at most `most`, their hue kept"""
    t = m['tex'][0] if m['tex'] else None
    d = (gct(t) if t else plain(m)).copy()
    d[..., 3] = 255
    v = d[..., :3].max(-1).astype(float)
    knee = most * 0.6
    f = np.where(v > knee, (knee + (v - knee) * (most - knee) / (255 - knee)) / np.maximum(v, 1), 1.0)
    d[..., :3] = (d[..., :3] * f[..., None]).round().astype(np.uint8)
    return tex('echoes color %s %d' % (t or m['konst'], most), d, True)


def metl(m, metal, rough, near=False):
    """R: light that arrives (less in recesses), G: roughness, B: metal; the last two as it reflects in Prime 2. near:
    the arms in first person are lit far more strongly: so much metal that no color glows, little on dark fabric
    """
    t, _, shine = reads(m)
    if t == FACE or (shine is None and not m['tex']):
        return tex('echoes dull', np.full((4, 4, 4), (250, 150, 0, 255), np.uint8), False)
    d = lum(gct(t)) / 255
    s = np.zeros_like(d) if shine is None else lum(resize(gct(shine), d.shape[1], d.shape[0])) / 255
    s = np.clip(s * 1.6, 0, 1)
    out = [170 + 85 * np.clip(d * 4, 0, 1), rough[0] + (rough[1] - rough[0]) * s, metal[0] + (metal[1] - metal[0]) * s]
    if near:
        out[2] = 255 * np.clip(1 - NEAR / np.maximum((d * suit.most / 255) ** 2.2, 1e-4), 0.15, 0.9)
    out = np.stack([*out, np.full_like(d, 255)], -1).astype(np.uint8)
    return tex('echoes metl %s %s %s %s %s' % (t, shine, metal, rough, near and suit.most), out, False)


def solid(m, metal=None, near=False):
    """the textures of an opaque material"""
    glow = reads(m)[1]
    return dict(
        BCLR=base(m, suit.most),
        METL=metl(m, metal or suit.metal, suit.rough, near),
        NMAP=flat(),
        ICAN=tex('echoes glow %s' % glow, gct(glow), True) if glow else BLACK,
    )


def glass(m):
    """a see-through material: its strength is a constant, or in the texture"""
    d = gct(m['tex'][0]).copy()
    if m['konst']:
        d[..., 3] = (
            m['konst'][0][3] * 1.4
        )  # (as strong as the Remastered's glass, and Prime 2's reflection on top of it)
    return dict(
        NMAP=flat(),
        BCLR=tex('echoes glass %s' % m['tex'][0], d, True),
        METL=tex('echoes metl glass', np.full((4, 4, 4), (139, 35, 255, 255), np.uint8), False),
    )


def light(m):
    """a material that adds its texture to what is behind it"""
    t = m['tex'][0]
    return dict(
        ICAN=tex('echoes glow %s' % t, gct(t), True),
        NMAP=flat(),
        BCLR=tex('echoes glow %s' % t, gct(t), True),
        METL=tex('echoes dull', np.full((4, 4, 4), (250, 150, 0, 255), np.uint8), False),
    )


def kind(m):
    return {(4, 5): 1, (1, 1): 3}.get(m['blend'], 0)


def mats(cm):
    return convert.cmdl(convert.get('CMDL', cm))['mats']


def plan(cm, label, tid, T=None, use=(ARMOR, GLASS, GLOW)):
    """Prime 2's material number -> (mesh class, Remastered material); T, use: the pattern materials (model, numbers) if
    not the Varia body's"""
    H, out = hashes(tid), {}
    for i, m in enumerate(mats(cm)):
        k = kind(m)
        t = solid(m) if k == 0 else glass(m) if k == 1 else light(m)
        name = {0: 'MAT%d' % i, 1: 'Glass_MAT', 3: 'Visor_Add_MAT'}[k]
        out[i] = k, material(use[{0: 0, 1: 1, 3: 2}[k]], 'echoes_%s:%s' % (label, name), t, T=T, h=H.get(k))
    return out


# --- parts of models


def bone(x, B):
    """for each vertex the name of the bone that moves it most"""
    return np.array([B[max(w, key=lambda a: a[1])[0]]['name'] for w in x['W']])


def by_bone(parts, B, names, inside=True):
    """the triangles that hang on the bones named: at least two of their corners"""
    out = []
    for x in parts:
        on = np.isin(bone(x, B), names)
        t = x['T'][(on[x['T']].sum(1) >= 2) == inside]
        if len(t):
            out.append(cut(x, t))
    return out


def pieces(x):
    """for each triangle the number of the connected piece that it belongs to"""
    q = np.unique(x['P'].round(5), axis=0, return_inverse=True)[1].ravel()
    T, at = q[x['T']], np.arange(q.max() + 1)
    while True:
        new = at.copy()
        np.minimum.at(new, T.ravel(), np.repeat(at[T].min(1), 3))
        new = new[new]
        if (new == at).all():
            return at[T[:, 0]]
        at = new


def helmet(parts, M, B):
    """(helmet, all the rest) of a body, without Prime 2's face and eyes. A loose piece goes whole to where most of it
    belongs; where helmet and neck are one piece, the cut is where the Remastered's collar hides it"""
    on, off = [], []
    for x in parts:
        if M[x['mat']]['tex'][:1] == [FACE]:
            continue
        head, n = np.isin(bone(x, B), ('Head_1', 'helmet_SDK')), pieces(x)
        t = head[x['T']].all(1)
        for i in np.unique(n):
            k = np.unique(x['T'][n == i])
            if x['P'][k, 1].min() > 1.5:
                t[n == i] = head[k].mean() > 0.5
        on += [cut(x, x['T'][t])] if t.any() else []
        off += [cut(x, x['T'][~t])] if not t.all() else []
    return on, off


def rigid(parts, M, B):
    """the helmet without the bones of the face: a few corners of Prime 2's visor rims hang on the eyebrows"""
    head = next(i for i, b in B.items() if b['name'] == 'Head_1')

    def on_face(b):
        p = B[b]['parent']
        while p in B and p != head:
            p = B[p]['parent']
        return p == head

    face = {b for b in B if on_face(b)}
    return [
        (
            x
            if M[x['mat']]['tex'][:1] == [FACE]
            else dict(x, W=[[(head if b in face else b, f) for b, f in w] for w in x['W']])
        )
        for x in parts
    ]


def put(h, *model):
    A[bytes.fromhex(find(h, 'SMDL'))] = ('SMDL', (127, 133), *model)


# --- the steps


def bodies():
    B, S = convert.bonemap(SKELETON)
    log, M = {}, mats(suit.body[0])
    for h in BODIES:
        u = find(h, 'SMDL')
        put(h, *smdl(u, *suit.body, B, S, plan(suit.body[0], 'body', u), True, log, lambda parts: rigid(parts, M, B)))
    CACHE.clear()


def visor_parts(model, B, inside=True):
    """the visor's glass and glow (what is see-through on the head); not inside: all the rest"""
    M, parts = convert.gcmeshes(*model)
    parts = rigid(parts, M['mats'], B)
    glassy = [x for x in parts if kind(M['mats'][x['mat']])]
    if inside:
        return by_bone(glassy, B, ('Head_1',))
    return [x for x in parts if not kind(M['mats'][x['mat']])] + by_bone(glassy, B, ('Head_1',), False)


def inventory():
    B, S = convert.bonemap(INVENTORY, '72dcec67')
    log = {}
    legs = convert.gcmeshes(*suit.legs)[1]
    arms = (
        'L_shoulder',
        'L_elbow',
        'L_wrist',
        'R_shoulder',
        'R_elbow',
        'L_Index_1',
        'L_Pinky_1',
        'L_Ring_1',
        'L_middle_1',
        'L_thumb_1',
        'L_Index_2',
        'L_Pinky_2',
        'L_Ring_2',
        'L_middle_2',
        'L_thumb_2',
    )
    feet = ('L_ankle', 'R_ankle', 'L_ball', 'R_ball')

    M = mats(suit.top[0])

    def body(parts):
        """without the visor, which the inventory draws itself. Nothing else that is see-through is drawn there: lamps
        are solid ones that glow, and have no glass"""
        return [x for x in by_bone(visor_parts(suit.top, B, False), B, arms, False) if kind(M[x['mat']]) != 1]

    for s, model, pre in (
        ('', suit.top, body),
        ('_split_2', suit.top, lambda p: by_bone(p, B, arms)),
        ('_split_3', suit.legs, lambda p: by_bone(legs, B, feet, False)),
        ('_Boots', suit.legs, lambda p: by_bone(legs, B, feet)),
    ):
        for h in PARTS[s]:
            u = find(h, 'SMDL')
            p = plan(model[0], 'inventory' + s, u)
            if model is suit.top:
                for i, m in enumerate(M):
                    if kind(m) == 3:
                        p[i] = 0, material(
                            ARMOR, 'echoes_inventory:Lamp%d' % i, dict(light(m), BCLR=BLACK), h=hashes(u).get(0)
                        )
            put(h, *smdl(u, *model, B, S, p, False, log, pre))
    CACHE.clear()


def grapple():
    """the left arm in first person"""
    B, S = convert.bonemap(
        LEFT, next(x for x in convert.ALL if '5808eb6a' in x and convert.ALL[x][0][1][0] == 'CHPR')[-12:]
    )
    log = {}
    M = mats(suit.arm[0])
    # (the Remastered's arm has no see-through material: a lamp's glass, 1, becomes solid and takes the light on it, 3)
    lights = [m for m in M if kind(m) == 3]
    lamp = {i: dict(ICAN=light(lights[0])['ICAN']) for i, m in enumerate(M) if kind(m) == 1 and lights}
    for h in ARMS:
        u = find(h, 'SMDL')
        v = find('4e2d29310846') if h == ARMS[0] else u
        T = pattern(v)
        p = {
            i: (0, material(0, 'echoes_arm:MAT%d' % i, dict(solid(m, near=True), **lamp.get(i, {})), T))
            for i, m in enumerate(M)
            if kind(m) != 3
        }
        put(h, *smdl(u, *suit.arm, B, S, p, False, log, lambda parts: [x for x in parts if x['mat'] in p]))
    CACHE.clear()


def visor():
    parts = visor_parts(suit.top, convert.bonemap(INVENTORY, '72dcec67')[0])
    M = mats(suit.top[0])
    for x in parts:
        x['P'] = x['P'] - fusion.LOC
    for h in VISORS:
        u = find(h, 'CMDL')
        T = L, _ = pattern(u)
        at = {
            3: next(i for i, x in enumerate(L) if 'Visor_Add' in x['name']),
            1: next(i for i, x in enumerate(L) if 'Visor_Add' not in x['name']),
        }
        p = {}
        for i in {x['mat'] for x in parts}:
            k = kind(M[i])
            p[i] = k, material(
                at[k],
                'echoes_visor:%s_MAT' % ('Glass' if k == 1 else 'Visor_Add'),
                glass(M[i]) if k == 1 else light(M[i]),
                T,
                L[at[k]]['hash'],
            )
        A[bytes.fromhex(u)] = cmdlout(u, parts, p)


def gunarms():
    """the arm in the cannon: the body's right arm, cut off behind the elbow as the Remastered's is"""
    B, _ = convert.bonemap(SKELETON)
    on = {i for i, b in B.items() if b['name'] in ('R_shoulder', 'R_elbow')}
    M, parts = convert.gcmeshes(*suit.body)
    out = []
    for x in parts:
        if kind(M['mats'][x['mat']]):
            continue
        P = x['P'] @ fusion.ARMR.T + fusion.ARMT + [0, 0.0272, 0]
        w = np.array([sum(f for b, f in y if b in on) for y in x['W']])
        T = x['T']
        T = T[
            (w[T].max(1) > 0.2)
            & (P[T][:, :, 2].max(1) > fusion.BACK)
            & (P[T][:, :, 0] < 0.2).all(1)
            & (P[T][:, :, 2] < 0.08).all(1)
            & (np.linalg.norm(P[T][:, :, :2], axis=2) < 0.16).all(1)
        ]
        if len(T):
            i, inv = np.unique(T, return_inverse=True)
            x = fusion.clip(
                dict(mat=x['mat'], P=P[i], N=x['N'][i] @ fusion.ARMR.T, UV=x['UV'][i], T=inv.reshape(-1, 3)),
                fusion.BACK,
            )
            if len(x['T']):
                out.append(x)
    for hs in GUNARMS:
        u = find(hs[0], 'CMDL')
        T = pattern(u)
        p = {
            x['mat']: (
                0,
                material(
                    0,
                    'echoes_gunarm:MAT%d' % x['mat'],
                    solid(M['mats'][x['mat']], near=True),
                    T,
                    T[0][0]['hash'],
                ),
            )
            for x in out
        }
        model = cmdlout(u, out, p)
        for h in hs:  # X-ray and thermal: the same model, as the Remastered does for its own PowerArm
            A[bytes.fromhex(find(h, 'CMDL'))] = model


def ball_parts(bones=None):
    """Prime 2's ball; bones: (right, left) bone of a skin whose halves open, or one for all"""
    parts = convert.gcmeshes(suit.ball)[1]
    for x in parts:
        if bones:
            x['W'] = [[(bones[0] if p[0] < 0 else bones[-1], 1.0)] for p in x['P']]
    return parts


def ball_plan(T, name, frozen=False):
    L = T[0]
    i = next(
        i for i, x in enumerate(L) if any(n in x['name'].lower() for n in ('morphball', 'spiderball', 'spider_ball'))
    )
    out = {}
    for j, m in enumerate(mats(suit.ball)):
        t = solid(m)
        if frozen:  # (keeps its ice)
            del t['ICAN']
        out[j] = 0, material(i, 'echoes_ball:%s%d' % (name, j), t, T, L[i]['hash'])
    return out


def low(strength, name):
    """the low ball's picture in the suit's color"""
    d = gct(mats(LOW)[0]['tex'][0]).astype(float)
    if suit.low:
        d[..., :3] = np.clip(d[..., :1] / 200, 0, 1) * suit.low
    d[..., :3] *= strength
    d[..., 3] = 255
    return tex('echoes low %s %s' % (suit.low, strength), d.astype(np.uint8), True)


def one_bone(name, number=0):
    """a skeleton for a model of Prime 2 that has none: one bone, that of the Remastered's skin"""
    return {number: dict(name=name, pos=np.zeros(3), parent=None)}


def balls():
    S = convert.skeleton(convert.data(find('00009fe58f7a', 'CHPR')))
    log = {}
    for h in BALLS:
        u = find(h, 'SMDL')
        CACHE.clear()
        put(
            h,
            *smdl(
                u,
                suit.ball,
                None,
                one_bone('Skeleton_Root'),
                S,
                ball_plan(pattern(u), 'MAT', h == FROZEN),
                False,
                log,
                lambda p: ball_parts((0,)),
            )
        )
    parts = convert.gcmeshes(LOW)[1]
    for h in SHELLS:  # weak copies behind a boosted ball, and the flash of the change
        u = find(h, 'CMDL')
        T = pattern(u)
        A[bytes.fromhex(u)] = cmdlout(
            u, parts, {0: (3, material(0, 'echoes_ball:Low', dict(BCLR=low(0.45, h)), T, T[0][0]['hash']))}, False
        )
    u = find('b5c981469d1e', 'CMDL')
    T = pattern(u)
    t = dict(
        NMAP=flat(),
        BCLR=low(0.7, u),
        METL=tex('echoes low metl', np.full((4, 4, 4), (250, 110, 60, 255), np.uint8), False),
    )
    A[bytes.fromhex(u)] = cmdlout(u, parts, {0: (0, material(0, 'echoes_ball:Low', t, T, T[0][0]['hash']))})
    dot = dict(
        mat=0,
        P=np.array([[0, 0, 0], [0.001, 0, 0], [0, 0.001, 0]]),
        N=np.array([[0, 0, 1.0]] * 3),
        UV=np.array([[0, 0], [0.1, 0], [0, 0.1]]),
        T=np.array([[0, 1, 2]]),
    )
    for h, c in GLASSES:  # the Spider Ball's glass sides: Prime 2's ball is closed there, so nothing to see
        u = find(h, 'CMDL')
        T = pattern(u)
        A[bytes.fromhex(u)] = cmdlout(
            u, [dict(dot)], {0: (c, material(0, 'echoes_ball:NoGlass', {}, T, T[0][0]['hash']))}
        )
    CACHE.clear()


def morph():
    """the body shown while Samus changes into the ball and back: the cutscene body, a little more metallic, as the
    Remastered's armor is there"""
    B, S = convert.bonemap(SKELETON, '836c33b3')
    log = {}
    M = mats(suit.body[0])
    for h in MORPHS:
        u = find(h, 'SMDL')
        T = L, _ = pattern(u)
        i = next(i for i, x in enumerate(L) if 'Unlit' in x['name'])
        p = plan(suit.body[0], 'morph', u)  # (visor and its glow: as in the cutscenes)
        for j, m in enumerate(M):
            if not kind(m):
                p[j] = 0, material(
                    i,
                    'echoes_morph:MAT%d' % j,
                    solid(m, (suit.metal[0] + 60, min(suit.metal[1] + 60, 229))),
                    T,
                    L[i]['hash'],
                )
        put(h, *smdl(u, *suit.body, B, S, p, False, log, lambda parts: rigid(parts, M, B)))
    CACHE.clear()


def scene_balls():
    """the balls of the cutscenes (finding the Morph, Boost, Spider Ball and suits); one kind opens into two halves"""
    log = {}
    for chpr, hs in SCENE_BALLS:
        S = convert.skeleton(convert.data(find(chpr, 'CHPR')))
        B = (
            {**one_bone('rightside_SDK'), **one_bone('leftside_SDK', 1)}
            if len(hs) == 5
            else one_bone('MorphBall_Pickup_SDK')
        )
        CACHE.clear()
        for h in hs:
            u = find(h, 'SMDL')
            put(
                h,
                *smdl(
                    u, suit.ball, None, B, S, ball_plan(pattern(u), 'MAT'), False, log, lambda p: ball_parts(tuple(B))
                )
            )
    CACHE.clear()


def lose():
    """after the frigate: the outer skin dissolves (with the Remastered's own material for that) and leaves the
    inner one; here both are the same suit"""
    u = find('165ce6353469', 'SMDL')
    T = L, _ = pattern(u)
    at = {x['name'].split(':')[-1]: i for i, x in enumerate(L)}
    B, S = convert.bonemap(SKELETON, '000006b034e2')
    p, M = plan(suit.body[0], 'lose', u), mats(suit.body[0])
    outer = []
    for j, m in enumerate(M):
        if kind(m):
            continue
        t = solid(m)
        del t['ICAN']
        t['TCH0'] = BLACK
        i = at['MP1_Power_Suit_mat']
        p[j] = 0, material(i, 'echoes_lose:MAT%d' % j, t, T, L[i]['hash'])
        if m['tex'] and m['tex'][0] != FACE:
            i = at['MP1_Varia_Suit_mat8']
            p[j + 100] = 2, material(i, 'echoes_lose_outer:MAT%d' % j, t, T, L[i]['hash'])
            outer.append(j)

    def two(parts):
        parts = rigid(parts, M, B)
        return parts + [
            dict(
                x,
                mat=x['mat'] + 100,
                P=x['P'] + 0.0008 * x['N'] / np.maximum(np.linalg.norm(x['N'], axis=1, keepdims=True), 1e-9),
            )
            for x in parts
            if x['mat'] in outer
        ]

    CACHE.clear()
    put('165ce6353469', *smdl(u, *suit.body, B, S, p, False, {}, two))
    CACHE.clear()


def ending():
    """the end cinema, where the helmet comes off: a part that the scene switches. The Remastered's own head, hair
    and arm cannon stay"""
    B, S = convert.bonemap(SKELETON, '00007cb9d0aa')
    names = S['names'][: S['boneCount']]
    B = dict(B)
    B[900] = dict(name='helmet_SDK', pos=S['bind'][names.index('helmet_SDK')][:3, 3], parent=None)
    M = mats(suit.body[0])
    armor = re.compile(
        r'Gravity_Suit|Gravity_lights|HelmetBlowOut|Varia_Suit|VariaSuit|cracked_visor|Suit_Visor|'
        r'^default_black_mat[1246]$',
        re.I,
    )  # (the last: the light strips)
    for h, on in ENDING:
        u = find(h, 'SMDL')
        CACHE.clear()
        p = plan(suit.body[0], 'end', u)
        p.update({k + 50: v for k, v in p.items()})
        T = L, _ = pattern(u)
        i = next((i for i, x in enumerate(L) if x['name'].endswith('HelmetBlowOut_MAT')), None)
        if (
            i is not None
        ):  # lights up and goes in the long ending: the scene drives this material, so its name and values stay
            shine = next(
                d[2] for x in L if x['name'].endswith('rev1_Gravity_Suit') for d in x['data'] if d[0] == 'REFL'
            )
            for j, m in enumerate(M):
                if not kind(m):
                    t = solid(m)
                    del t['ICAN']
                    p[j + 50] = 0, material(i, L[i]['name'], dict(t, REFL=shine), T, L[i]['hash'])
        k = 900 if on == 'helmet_SDK' else next(i for i, b in B.items() if b['name'] == on)

        def two(parts):
            top, rest = helmet(rigid(parts, M, B), M, B)
            return rest + [
                dict(x, mat=x['mat'] + 50, P=(x['P'] - HEAD) * suit.roomy + HEAD, W=[[(k, 1.0)]] * len(x['P']))
                for x in top
            ]

        put(
            h,
            *smdl(u, *suit.body, B, S, p, True, {}, two, lambda name, e: not armor.search(name), lambda mat: mat >= 50)
        )
    CACHE.clear()


def statues():
    """the gallery's statues: the body without bones, in each statue's pose; the game's own head and arm cannon stay"""
    if not POSES:
        POSES.update(fusion.poses())
        # the Power Suit's flat shoulders stand tilted: round ones go on the chest as the Varia Suit's do
        power, varia = POSES['Fusion'], POSES['Fusion_Varia']
        (R0, t0), (R1, t1) = varia['spine_04_bind'][:2], power['spine_04_bind'][:2]
        for b in ('L_varia_SDK', 'R_varia_SDK'):
            R, t = varia[b][:2]
            power[b] = R1 @ R0.T @ R, R1 @ R0.T @ (t - t0) + t1
    B, S = convert.bonemap(SKELETON)
    names, M = S['names'], mats(suit.body[0])
    armor = re.compile(r'Suit.*(Armor|Glass|Visor|Light)|VarisSuit|Suit_light', re.I)
    between = {
        'spine_01_bind': ('pelvis_bind', 'spine_04_bind', 0.2),
        'spine_02_bind': ('pelvis_bind', 'spine_04_bind', 0.4),
        'spine_03_bind': ('pelvis_bind', 'spine_04_bind', 0.7),
        'Neck_1': ('spine_04_bind', 'Head_1', 0.5),
    }
    to = {b: convert.bonefor(b, B, S, {}) for b in B}
    for n, h in STATUES.items():
        pose = POSES[n]

        def turn(b):
            """bone -> (matrix, move); one without a pose of its own goes with its neighbors"""
            if b in between:
                (x, y), f = (pose[z] for z in between[b][:2]), between[b][2]
                return (1 - f) * x[0] + f * y[0], (1 - f) * x[1] + f * y[1]
            return pose.get(b) or pose['L_elbow' if b[:2] == 'L_' else 'R_elbow' if b[:2] == 'R_' else 'pelvis_bind']

        parts = []
        for x in rigid(convert.gcmeshes(*suit.body)[1], M, B):
            if M[x['mat']]['tex'][:1] == [FACE]:
                continue
            P, N = np.zeros_like(x['P']), np.zeros_like(x['P'])
            for v, w in enumerate(x['W']):
                t = sum(f for _, f in w)
                for b, f in w:
                    R, move = turn(names[to[b][0]])[:2]
                    P[v] += (R @ (x['P'][v] + to[b][1]) + move) * f / t
                    N[v] += R @ x['N'][v] * f / t
            parts.append({**{k: v for k, v in x.items() if k != 'W'}, 'P': P, 'N': N})
        u = find(h, 'CMDL')
        T = pattern(u)  # (the statue's own: a material for bones isn't drawn in a model without them)
        use = tuple(
            next(i for i, x in enumerate(T[0]) if re.search(w, x['name'], re.I))
            for w in (r'Sui[ts]*_Armor_mat|Suit_Armor', r'(Glass|Suit_Visor)_MAT', r'Visor_Add_MAT')
        )
        A[bytes.fromhex(u)] = cmdlout(
            u, parts, plan(suit.body[0], 'statue', u, T, use), True, lambda name, e: not armor.search(name)
        )


STEPS = (
    ('Suit', bodies),
    ('Inventory', inventory),
    ('Grapple Beam', grapple),
    ('Visor', visor),
    ('Arm cannon', gunarms),
    ('Morph Ball', balls),
    ('Morphing', morph),
    ('Cutscenes', scene_balls),
    ('Losing the suit', lose),
    ('Ending', ending),
    ('Gallery', statues),
)


def matches(disc):
    return prime2.matches(disc)


def make(id, disc, progress):
    global suit
    suit = SUITS[id]
    prime2.open_game(disc)
    with prime2.reading():
        for i, (name, step) in enumerate(STEPS):
            progress(i / len(STEPS), name)
            step()
