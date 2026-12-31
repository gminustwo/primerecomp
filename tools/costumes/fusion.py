"""The Fusion Suit: the models Metroid Prime has for it on the GameCube, in the place of the Power, Varia, Gravity and
Phazon Suits' in Metroid Prime Remastered: in play, in the inventory, the cutscenes, the end cinema and the gallery."""

import re
from collections import defaultdict

import numpy as np

import convert
import prime1
from convert import *
from prime1 import *
from remaster import *

CLOTH = (0x7855641C, 0x6BF8BCAC, 0xDBE3111F)


HANDMETAL = {'Fusion': 160, 'Fusion_Gravity': 80, 'Fusion_Varia': 205, 'Fusion_Phazon': 205}


def metl(id, metal=None):
    """R: 255, less in recesses; G: roughness; B: metal (values read from the Varia Suit's own map)"""
    if id is None:
        return tex('metl skin B', np.full((4, 4, 4), (250, 130, 0, 255), np.uint8), False)
    m = lum(gct(id)) / 255
    cloth = id in CLOTH
    r = 170 + 85 * np.clip(m * (8 if cloth else 3), 0, 1)
    g = (125 if cloth else 110) - 60 * m
    b = np.full_like(m, (80 if metal is None else metal) if cloth else 229)
    return tex(
        f'metl {id} B' + ('' if metal is None else f' {metal}'),
        np.stack([r, g, b, np.full_like(m, 255)], -1).astype(np.uint8),
        False,
    )


SUN = (0x3FAAF7A9, 0x4445373A, 0x9DF3B473, 0xD033616E, 0x424EC5F7, 0xB1986E4B, 0xA092956F, 0xD1CD17F3)


def base(t):
    """a base color; for the bright suits the bright parts are pulled down softly (120 stays, 250 -> 185), hue kept"""
    d = gct(t).copy()
    d[..., 3] = 255
    if t not in SUN:
        return tex(f'diffuse {t}', d, True)
    m = d[..., :3].max(-1).astype(float)
    f = np.where(m > 120, (120 + (m - 120) * 0.5) / np.maximum(m, 1), 1.0)
    d[..., :3] = (d[..., :3] * f[..., None]).round().astype(np.uint8)
    return tex(f'fabric {t}', d, True)


def plan(cm, label, tid, T=None, use=(ARMOR, GLASS, GLOW)):
    """GameCube material number -> (mesh class, Remastered material); T, use: the pattern materials (model, numbers) if not the Varia body's: a model without bones needs patterns without bones"""
    GM = cmdl(get('CMDL', cm))
    out = {}
    H = hashes(tid)
    for i, m in enumerate(GM['mats']):
        t = m['tex']
        if not t:
            continue
        d = gct(t[0])
        if m['blend'] == (1, 1):
            out[i] = (
                3,
                material(
                    use[2],
                    f'fusion_{label}:Visor_Add_MAT',
                    dict(
                        ICAN=tex(f'glow {t[0]}', d, True),
                        NMAP=flat(),
                        BCLR=tex(f'diffuse {t[0]}', d, True),
                        METL=metl(None),
                    ),
                    T=T,
                    h=H.get(3),
                ),
            )
            continue
        if m['blend'] == (4, 5):
            g = d.copy()
            g[..., 3] = 99
            out[i] = (
                1,
                material(
                    use[1],
                    f'fusion_{label}:Glass_MAT',
                    dict(
                        NMAP=flat(),
                        BCLR=tex(f'glass {t[0]}', g, True),
                        METL=tex('metl glass', np.full((4, 4, 4), (139, 35, 255, 255), np.uint8), False),
                    ),
                    T=T,
                    h=H.get(1),
                ),
            )
            continue
        d = d.copy()
        d[..., 3] = 255
        rest = t[1:]
        glow = [x for x in rest if x == 0x9DC5CB22]
        mask = [x for x in rest if x not in (0x9DC5CB22, 0x1544D478, t[0])]
        ic = BLACK
        out[i] = (
            0,
            material(
                use[0],
                f'fusion_{label}:MAT{i}',
                dict(
                    ICAN=tex(f'glow {glow[0]}', gct(glow[0]), True) if glow else ic,
                    NMAP=flat(),
                    BCLR=base(t[0]),
                    METL=metl(mask[0] if mask else None),
                ),
                T=T,
                h=H.get(0),
            ),
        )
    return out


BODY = {
    'Fusion': ('1831715f5318', 865288169, 1488752703),
    'Fusion_Gravity': ('176da4cd3422', 1227643245, 570685115),
    'Fusion_Varia': ('d95990afc274', 250708850, 1709059236),
    'Fusion_Phazon': ('63e45f1660b8', 1816310657, 124591191),
}


def bodies():
    B, S = bonemap()
    LOG = {}
    for n, (h, cm, sk) in BODY.items():
        u = find(h, 'SMDL')
        f, m = smdl(u, cm, sk, B, S, plan(cm, n, u), True, LOG)
        A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, m)


PARTS = {
    ('Fusion', ''): ('9f02ce2cd3e2', 156288925, 1652516939),
    ('Fusion', '_split_2'): ('61376a8f0f05', 2412033331, 3840613093),
    ('Fusion', '_split_3'): ('5c7d18f52da3', 1150838422, 800573760),
    ('Fusion', '_Boots'): ('c815cb0fbdc0', 3521480404, 3133810946),
    ('Fusion_Gravity', ''): ('77861dafb705', 3103473808, 3553947462),
    ('Fusion_Gravity', '_split_2'): ('a65e730deb88', 1047474750, 1430298088),
    ('Fusion_Gravity', '_split_3'): ('0ad99149c6ce', 4113818011, 2652655181),
    ('Fusion_Gravity', '_Boots'): ('cb83076564bd', 1496156144, 839002150),
    ('Fusion_Varia', ''): ('99cfd8134ffb', 1278292381, 656318027),
    ('Fusion_Varia', '_split_2'): ('ef15dead7234', 3399828275, 2710236389),
    ('Fusion_Varia', '_split_3'): ('32ffd277aef9', 33132694, 1792425792),
    ('Fusion_Varia', '_Boots'): ('0b812cf4ed0a', 2247131889, 4007603495),
    ('Fusion_Phazon', ''): ('ce10c0626a4b', 3021385293, 3745055131),
    ('Fusion_Phazon', '_split_2'): ('a8d6664aa191', 847437027, 1504539445),
    ('Fusion_Phazon', '_split_3'): ('ea67f5ead42d', 4192079686, 2465308816),
    ('Fusion_Phazon', '_Boots'): ('9f2ddcaa50e4', 4169194538, 2477749244),
}


def inventory():
    B, S = bonemap(4151210150, '72dcec67')
    CACHE.clear()
    LOG = {}
    for (n, s), (h, cm, sk) in PARTS.items():
        u = find(h, 'SMDL')
        f, m = smdl(u, cm, sk, B, S, plan(cm, n + s, u), False, LOG)
        A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, m)


ARMS = {
    'Fusion': ('fd029c8a9d99', 497278187, 1988916029),
    'Fusion_Gravity': ('20bc2aebbc6d', 1349221856, 994366006),
    'Fusion_Varia': ('4e2d29310846', 2604117573, 4028105107),
    'Fusion_Phazon': ('164d2ea990ec', 2705182517, 3390202083),
}


def grapple():
    """the left arm in first person"""
    B, S = bonemap(1366246469, next(x for x in ALL if KIND[x] == 'CHPR' and '5808eb6a' in x)[-12:])
    CACHE.clear()
    LOG = {}
    for n, (h, cm, sk) in ARMS.items():
        u = find(h, 'SMDL')
        v = find('4e2d29310846' if n == 'Fusion' else h, 'SMDL')
        L, m, _ = materials(data(v), readmodel(v))
        p = {}
        for i, x in enumerate(cmdl(get('CMDL', cm))['mats']):
            d = gct(x['tex'][0]).copy()
            d[..., 3] = 255
            p[i] = (
                0,
                material(
                    0,
                    f'fusion_{n}_arm:MAT{i}',
                    dict(
                        ICAN=BLACK,
                        NMAP=flat(),
                        BCLR=tex(f"diffuse {x['tex'][0]}", d, True),
                        METL=metl(x['tex'][1], HANDMETAL[n]),
                    ),
                    (L, m),
                ),
            )
        f, mt = smdl(u, cm, sk, B, S, p, False, LOG)
        A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, mt)


def put(h, cm, mats, move=(0, 0, 0)):
    u = find(h, 'CMDL')
    GM, parts = gcmeshes(cm)
    for p in parts:
        p['P'] = p['P'] + np.array(move)
    A[bytes.fromhex(u)] = cmdlout(u, parts, mats(u, GM))
    return u


LOC = np.array([0, 1.71292, 0.14905])


GCLOC = np.array([0, 1.7068, 0.1758 - 0.0272])


def visormats(u, GM):
    L, m = T = pattern(u)
    g = gct(0x83BF93AA).copy()
    g[..., 3] = 99
    gl = lambda k: next(i for i, x in enumerate(L) if ('Visor_Add' in x['name']) == k)
    return {
        0: (
            1,
            material(
                gl(False),
                'fusion_inv:Glass_MAT',
                dict(
                    NMAP=flat(),
                    BCLR=tex(f'glass {0x83bf93aa}', g, True),
                    METL=tex('metl glass inventory', np.full((4, 4, 4), (139, 75, 255, 255), np.uint8), False),
                ),
                T,
                L[gl(False)]['hash'],
            ),
        ),
        1: (
            3,
            material(
                gl(True),
                'fusion_inv:Visor_Add_MAT',
                dict(
                    ICAN=tex(f'glow {0x9dc5cb22}', gct(0x9DC5CB22), True),
                    NMAP=flat(),
                    BCLR=tex(f'diffuse {0x9dc5cb22}', gct(0x9DC5CB22), True),
                    METL=metl(None),
                ),
                T,
                L[gl(True)]['hash'],
            ),
        ),
    }


def visor():
    for h in ('0000103df2d1', '00007f668b52', '000058a155a0'):
        print('visor', put(h, 0xF19E307B, visormats, GCLOC - LOC))


GUNARM = {
    'Fusion': ('e69ceb1571f1', '47682e0d4921', '4f400a419594'),
    'Fusion_Gravity': ('7f6fc76dec73', '66d18b225e6c', '1511acd32dcd'),
    'Fusion_Varia': ('a7b2e3f2adac', 'ab9597642767', '65f13f7839cb'),
    'Fusion_Phazon': ('b3ed840cfae2', 'fceed3b0b61d', 'd873dea1625e'),
}


ARMR = np.array([[0, -1, 0], [0, 0, 1], [-1, 0, 0]], float)


ARMT = np.array([1.4967, -0.0487, -0.5326])


BACK = -0.225


def clip(x, z):
    """the part of a mesh in front of the plane z, cut cleanly"""
    P, N, U = [list(x[k]) for k in ('P', 'N', 'UV')]
    T = []
    new = {}

    def mid(a, b):
        k = (min(a, b), max(a, b))
        if k not in new:
            f = (z - P[k[0]][2]) / (P[k[1]][2] - P[k[0]][2])
            new[k] = len(P)
            [L.append(L[k[0]] * (1 - f) + L[k[1]] * f) for L in (P, N, U)]
        return new[k]

    for t in x['T']:
        q = []
        for i in range(3):
            a, b = t[i], t[(i + 1) % 3]
            ia, ib = P[a][2] >= z, P[b][2] >= z
            if ia:
                q.append(a)
            if ia != ib:
                q.append(mid(a, b))
        T += [(q[0], q[i], q[i + 1]) for i in range(1, len(q) - 1)]
    T = np.array(T).reshape(-1, 3)
    i, inv = np.unique(T, return_inverse=True)
    return dict(x, P=np.array(P)[i], N=np.array(N)[i], UV=np.array(U)[i], T=inv.reshape(-1, 3))


def armparts(cm, sk, back=BACK):
    B, _ = bonemap()
    keep = {
        i for i, b in B.items() if b['name'] in ('R_shoulder', 'R_elbow', 'R_varia_SDK', 'R_varias2_SDK', 'R_wrist')
    }
    GM, parts = gcmeshes(cm, sk)
    out = []
    for x in parts:
        if x['mat'] not in (4, 5):
            continue
        P = x['P'] @ ARMR.T + ARMT
        w = np.array([sum(f for b, f in y if b in keep) for y in x['W']])
        T = x['T']
        T = T[
            (w[T].max(1) > 0.2)
            & (P[T][:, :, 2].max(1) > back)
            & (P[T][:, :, 0] < 0.2).all(1)
            & (P[T][:, :, 2] < 0.08).all(1)
            & (np.linalg.norm(P[T][:, :, :2], axis=2) < 0.16).all(1)
        ]
        if len(T):
            i, inv = np.unique(T, return_inverse=True)
            out.append(
                clip(dict(mat=x['mat'], P=P[i], N=x['N'][i] @ ARMR.T, UV=x['UV'][i], T=inv.reshape(-1, 3)), back)
            )
    return GM, out


def arms():
    for n, hs in GUNARM.items():
        GM, parts = armparts(*BODY[n][1:])
        u = find(hs[0], 'CMDL')
        T = pattern(u)
        m = {
            i: (
                0,
                material(
                    0,
                    f'fusion_{n}_gunarm:MAT{i}',
                    dict(
                        ICAN=BLACK,
                        NMAP=flat(),
                        BCLR=tex(
                            f"diffuse {GM['mats'][i]['tex'][0]}",
                            np.dstack(
                                [
                                    gct(GM['mats'][i]['tex'][0])[..., :3],
                                    np.full(gct(GM['mats'][i]['tex'][0]).shape[:2], 255, np.uint8),
                                ]
                            ),
                            True,
                        ),
                        METL=metl(GM['mats'][i]['tex'][1], HANDMETAL[n]),
                    ),
                    T,
                    T[0][0]['hash'],
                ),
            )
            for i in (4, 5)
        }
        x = cmdlout(u, parts, m)
        for h in hs:
            A[bytes.fromhex(find(h, 'CMDL'))] = (
                x  # X-ray and thermal: the same model, as Remastered does for its own PowerArm
            )
        print(
            'gun arm',
            n,
            sum(len(p['T']) for p in parts),
            'triangles',
            np.concatenate([p['P'] for p in parts]).min(0).round(3),
            np.concatenate([p['P'] for p in parts]).max(0).round(3),
        )


BALL, BALLSKIN, BALLLOW, BALLMASK = 1285619923, 663662341, 1040920155, 0xDBE3111F


BALLTEX = (0x917987E9, 0x424EC5F7, 0x62D5C2D0, 0xB1986E4B)


LOWTEX = (0xEC97CF37, 0xA092956F, 0x31E36774, 0xD1CD17F3)


def solid(t):
    return base(t)


def dim(t, f):
    d = gct(t).astype(float)
    d[..., :3] *= f
    d[..., 3] = 255
    return tex(f'dim {t} {f}', d.astype(np.uint8), True)


def balls():
    B, S = bonemap(1286185303, '00009fe58f7a')
    LOG = {}
    for h, k in (
        ('10e4b8b3b370', 0),
        ('39a4a8576bc4', 1),
        ('540b47502a32', 1),
        ('be8e5010e6e8', 1),
        ('da2ca5f49589', 1),
        ('529d6d510d06', 1),
        ('f46b53ababcc', 1),
        ('28c01e655d22', 2),
        ('bd67ef2a6154', 2),
        ('e2c1595ad097', 3),
    ):
        u = find(h, 'SMDL')
        L, m = T = pattern(u)
        i = next(i for i, x in enumerate(L) if any(n in x['name'].lower() for n in ('morphball', 'spiderball')))
        d = dict(NMAP=flat(), BCLR=solid(BALLTEX[k]), METL=metl(BALLMASK))
        if h != 'da2ca5f49589':
            d['ICAN'] = BLACK  # (the frozen skin keeps its ice)
        CACHE.clear()
        f, mt = smdl(u, BALL, BALLSKIN, B, S, {0: (0, material(i, 'fusion_ball:MAT', d, T, L[i]['hash']))}, False, LOG)
        A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, mt)
    for h, k in (
        ('e4eca2bfea1d', 0),
        ('21f38f2e58f3', 1),
        ('98aec7a0b84b', 1),
        ('d0ae686f6144', 2),
        ('f92897cf01e6', 3),
    ):  # its weak copies behind a boosted ball, and the flash of the change
        u = find(h, 'CMDL')
        T = pattern(u)
        A[bytes.fromhex(u)] = cmdlout(
            u,
            gcmeshes(BALLLOW)[1],
            {
                0: (
                    3,
                    material(
                        0, 'fusion_ball:Low', dict(BCLR=dim(LOWTEX[k], (0.5, 0.4, 0.75, 0.6)[k])), T, T[0][0]['hash']
                    ),
                )
            },
            False,
        )
    u = find('b5c981469d1e', 'CMDL')
    T = pattern(u)
    A[bytes.fromhex(u)] = cmdlout(
        u,
        gcmeshes(BALLLOW)[1],
        {
            0: (
                0,
                material(
                    0, 'fusion_ball:Low', dict(NMAP=flat(), BCLR=solid(LOWTEX[1]), METL=metl(None)), T, T[0][0]['hash']
                ),
            )
        },
    )
    dot = dict(
        mat=0,
        P=np.array([[0, 0, 0], [0.001, 0, 0], [0, 0.001, 0]]),
        N=np.array([[0, 0, 1.0]] * 3),
        UV=np.array([[0, 0], [0.1, 0], [0, 0.1]]),
        T=np.array([[0, 1, 2]]),
    )
    for h, c in (
        ('28ea0d5ab188', 3),
        ('0000e8acd4f3', 3),
        ('0000ae78bebe', 1),
    ):  # the Spider Ball's glass sides: the Fusion ball is closed, so nothing to see
        u = find(h, 'CMDL')
        L, m = pattern(u)
        A[bytes.fromhex(u)] = cmdlout(
            u, [dict(dot)], {0: (c, material(0, 'fusion_ball:NoGlass', {}, (L, m), L[0]['hash']))}
        )
    print('balls done', LOG)


MORPH = {
    'Fusion': ('8b96ee0706cb', 964697651, 1387246053),
    'Fusion_Gravity': ('5499acbfb891', 207743260, 1733183178),
    'Fusion_Varia': ('cc7fc9ff0772', 2935073476, 3319661842),
    'Fusion_Phazon': ('5417db577ddb', 460504525, 1885147675),
}


def morph():
    """the body shown while Samus changes into the ball and back: the cutscene body (same skeleton, finer than the GameCube's own low one: MORPH), fabric more metallic, as Remastered's armor is there"""
    B, S = bonemap(432355586, '836c33b3')
    LOG = {}
    CACHE.clear()

    def shine(id):
        m = lum(gct(id)) / 255
        r = 170 + 85 * np.clip(m * (8 if id in CLOTH else 3), 0, 1)
        g = (120 if id in CLOTH else 105) - 60 * m
        return tex(
            f'metl {id} change',
            np.stack([r, g, np.full_like(m, 185 if id in CLOTH else 229), np.full_like(m, 255)], -1).astype(np.uint8),
            False,
        )

    for n, (h, _, _) in MORPH.items():
        u = find(h, 'SMDL')
        cm, sk = BODY[n][1:]
        L, m = T = pattern(u)
        i = next(i for i, x in enumerate(L) if 'Unlit' in x['name'])
        p = plan(cm, n, u)
        for j, x in enumerate(cmdl(get('CMDL', cm))['mats']):
            if x['blend'] != (1, 0):
                continue  # visor and its glow: as in the cutscenes
            t = x['tex']
            glow = [y for y in t if y == 0x9DC5CB22]
            mask = [y for y in t[1:] if y not in (0x9DC5CB22, 0x1544D478, t[0])]
            p[j] = (
                0,
                material(
                    i,
                    f'fusion_{n}_morph:MAT{j}',
                    dict(
                        BCLR=solid(t[0]),
                        METL=shine(mask[0]) if mask else metl(None),
                        ICAN=tex(f'glow {glow[0]}', gct(glow[0]), True) if glow else BLACK,
                        NMAP=flat(),
                    ),
                    T,
                    L[i]['hash'],
                ),
            )
        f, mt = smdl(u, cm, sk, B, S, p, False, LOG)
        A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, mt)
    print('morph', {k: v for k, v in LOG.items() if 'soft' in k})


def cutballs():
    """the balls of the cutscenes (finding the Morph Ball, Boost Ball, Spider Ball and suits); one kind opens into two halves"""
    for chpr, gc, hs in (
        (
            '0000be57a2b2',
            9840522,
            (('a5183f65a0b6', 0), ('edaa6dd329d0', 1), ('0ccedd23c831', 1), ('7519bdae7f26', 1), ('9cd992aa1da4', 2)),
        ),
        (
            '00002d0fd5c9',
            86931577,
            (('a79d07da5a75', 0), ('a4935ff865c2', 1), ('666e4c297ba0', 1), ('e6f9ee604794', 2)),
        ),
    ):
        B, S = bonemap(gc, chpr)
        ids = {b['name']: i for i, b in B.items()}
        LOG = {}
        CACHE.clear()

        def halves(parts):
            for x in parts:
                x['W'] = [
                    (
                        ((ids['rightside_SDK'] if p[0] < 0 else ids['leftside_SDK']), 1.0)
                        if 'rightside_SDK' in ids
                        else (ids['MorphBall_Pickup_SDK'], 1.0)
                    )
                    for p in x['P']
                ]
                x['W'] = [[w] for w in x['W']]
            return parts

        for h, k in hs:
            u = find(h, 'SMDL')
            L, m = T = pattern(u)
            i = next(
                i
                for i, x in enumerate(L)
                if any(n in x['name'].lower() for n in ('morphball', 'spiderball', 'spider_ball'))
            )
            f, mt = smdl(
                u,
                BALL,
                BALLSKIN,
                B,
                S,
                {
                    0: (
                        0,
                        material(
                            i,
                            'fusion_ball:MAT',
                            dict(NMAP=flat(), BCLR=solid(BALLTEX[k]), METL=metl(BALLMASK), ICAN=BLACK),
                            T,
                            L[i]['hash'],
                        ),
                    )
                },
                False,
                LOG,
                halves,
            )
            A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, mt)
        print('cutscene balls', chpr, {k: v[0] for k, v in LOG.items() if 'soft' not in k})


def lose():
    """after the frigate: the Varia Suit's colors dissolve and leave the Power Suit's (two skins, the outer one with Remastered's own dissolve material)"""
    u = find('165ce6353469', 'SMDL')
    L, m = T = pattern(u)
    at = {x['name'].split(':')[-1]: i for i, x in enumerate(L)}
    B, S = bonemap(432355586, '000006b034e2')
    LOG = {}
    CACHE.clear()
    p = {}
    for n, off, name, c in (('Fusion', 0, 'MP1_Power_Suit_mat', 0), ('Fusion_Varia', 100, 'MP1_Varia_Suit_mat8', 2)):
        i = at[name]
        for j, x in enumerate(cmdl(get('CMDL', BODY[n][1]))['mats']):
            t = x['tex']
            mask = [y for y in t[1:] if y not in (0x9DC5CB22, 0x1544D478, t[0])]
            if x['blend'] == (1, 0):
                p[j + off] = (
                    c,
                    material(
                        i,
                        f'{n}_lose:MAT{j}',
                        dict(BCLR=solid(t[0]), METL=metl(mask[0] if mask else None), NMAP=flat(), TCH0=BLACK),
                        T,
                        L[i]['hash'],
                    ),
                )
            elif not off:
                p[j] = plan(BODY[n][1], n, u)[j]

    def two(parts):
        out = list(parts)
        for x in parts:
            if x['mat'] + 100 in p and x['mat'] in (0, 4, 5):
                out.append(
                    dict(
                        x,
                        mat=x['mat'] + 100,
                        P=x['P'] + 0.0008 * x['N'] / np.linalg.norm(x['N'], axis=1, keepdims=True),
                    )
                )
        return out

    f, mt = smdl(u, *BODY['Fusion'][1:], B, S, p, False, LOG, two)
    A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, mt)
    print('suit loss', len(f))


def ending():
    """the end cinema (Metroid8 / end_cinema): body of the GameCube's Fusion end model, helmet of the cutscene body; Remastered's own head, hair, eyes and arm cannon stay"""
    GCM, GCS, GCB = 1530525798, 806770608, 2670916450
    B, S = bonemap(GCB, '00007cb9d0aa')
    names = S['names'][: S['boneCount']]
    id = lambda n: next(i for i, b in B.items() if b['name'] == n)
    head = id('Head_1')
    off = S['bind'][names.index('Head_1')][:3, 3] - B[head]['pos']
    # helmet_SDK sits elsewhere on the GameCube: a bone of our own that moves with it but starts on the head
    B = dict(B)
    B[900] = dict(name='helmet_SDK', pos=S['bind'][names.index('helmet_SDK')][:3, 3] - off, parent=None)
    SUIT = re.compile(
        r'Gravity_Suit|Gravity_lights|HelmetBlowOut|Varia_Suit|VariaSuit|cracked_visor|Suit_Visor|Neck_piece|^default_black_mat[1246]$',
        re.I,
    )  # the last: the armor's light strips
    for h, n, bone in (
        ('b99eb4915d47', 'Fusion_Gravity', 900),
        ('b0a46b2a76bc', 'Fusion_Varia', head),
        ('42511ade433c', 'Fusion_Varia', head),
    ):
        u = find(h, 'SMDL')
        LOG = {}
        CACHE.clear()
        b = plan(BODY[n][1], n, u)
        b2 = gcmeshes(BODY[n][1], BODY[n][2])[1]
        B1 = cinf(get('CINF', 432355586))
        hid = next(i for i, x in B1.items() if x['name'] == 'Head_1')
        # GameCube material of the end model -> the cutscene body's of the same place (0 head and collar, 1 = 4, 2 = 5, 3 = 6; 11 and 12 are the neck ring)
        m = {k: b[v] for k, v in ((0, 0), (1, 4), (2, 5), (3, 6))}
        ring = plan(GCM, 'end', u)
        m[11] = ring[11]
        m[12] = ring[12]
        m.update({50 + k: v for k, v in b.items()})
        crack = cracks(u) if h == '42511ade433c' else None
        if crack:
            m[52] = crack[0]
        if (
            h == 'b99eb4915d47'
        ):  # the material with which the helmet lights up and goes (long ending): the scene drives it, so name, hash, glow and values stay the game's own
            T = materials(data(u), readmodel(u))[:2]
            L = T[0]
            i = next(j for j, x in enumerate(L) if x['name'].endswith('HelmetBlowOut_MAT'))
            G2 = cmdl(get('CMDL', BODY[n][1]))['mats']
            shine = next(
                d[2] for x in L if x['name'].endswith('rev1_Gravity_Suit') for d in x['data'] if d[0] == 'REFL'
            )
            for k in [k for k, v in b.items() if v[0] == 0]:
                t = G2[k]['tex']
                d = gct(t[0]).copy()
                d[..., 3] = 255
                mask = [x for x in t[1:] if x not in (0x9DC5CB22, 0x1544D478, t[0])]
                m[50 + k] = (
                    0,
                    material(
                        i,
                        L[i]['name'],
                        dict(NMAP=flat(), REFL=shine, BCLR=base(t[0]), METL=metl(mask[0] if mask else None)),
                        T,
                        L[i]['hash'],
                    ),
                )

        def pre(parts):
            out = []
            for x in parts:
                if x['mat'] not in (0, 1, 2, 3, 11, 12):
                    continue
                hs = id('helmet_SDK')
                ok = np.array([max(w, key=lambda a: a[1])[0] != hs for w in x['W']])
                t = x['T'][ok[x['T']].all(1)]
                if len(t):
                    out.append(cut(x, t))
            for x in b2:
                ok = np.array([max(w, key=lambda a: a[1])[0] == hid for w in x['W']])
                t = x['T'][ok[x['T']].all(1)]
                if x['mat'] == 1 or not len(t):
                    continue  # 1 is the face behind the visor: Remastered's own is better
                y = cut(x, t)
                y['UV'] = crack[1](y['P'] + off) if crack and x['mat'] == 2 else y['UV']
                y['mat'] += 50
                y['W'] = [[(bone, 1.0)] for _ in y['W']]
                out.append(y)
            return out

        f, mt = smdl(u, GCM, GCS, B, S, m, True, LOG, pre, lambda name, e: not SUIT.search(name), lambda mat: mat >= 50)
        A[bytes.fromhex(u)] = ('SMDL', (127, 133), f, mt)
        print('end cinema', h, len(f))


def statues():
    """the suits of the extras' gallery: the cutscene bodies in the statues' poses (pose.py); Remastered's head, eyes and arm cannon stay"""
    PO = poses()
    STAT = {
        'Fusion': '023d38f77bb7',
        'Fusion_Varia': 'bfe8034c962c',
        'Fusion_Gravity': 'ff810aa83b67',
        'Fusion_Phazon': '6533e09c6633',
    }
    B, S = bonemap(432355586, '3b448d15')
    up = {
        'spine_01_bind': ('pelvis_bind', 'spine_04_bind', 0.2),
        'spine_02_bind': ('pelvis_bind', 'spine_04_bind', 0.4),
        'spine_03_bind': ('pelvis_bind', 'spine_04_bind', 0.7),
        'Neck_1': ('spine_04_bind', 'Head_1', 0.5),
    }
    for n, h in STAT.items():
        u = find(h, 'CMDL')
        po = PO[n]
        parts = [x for x in gcmeshes(BODY[n][1], BODY[n][2])[1] if x['mat'] != 1]
        miss = set()
        R = {}

        def tf(b, p, d):
            if b in po:
                return po[b][0] @ p + po[b][1], po[b][0] @ d
            if b in up:
                x, y, f = up[b]
                x, y = po[x], po[y]
                return (1 - f) * (x[0] @ p + x[1]) + f * (y[0] @ p + y[1]), (1 - f) * x[0] @ d + f * y[0] @ d
            miss.add(b)
            f = next((z for a, z in (('L_', 'L_elbow'), ('R_', 'R_elbow')) if b.startswith(a)), 'pelvis_bind')
            return po[f][0] @ p + po[f][1], po[f][0] @ d

        names = S['names']
        log = {}
        for x in parts:
            P = np.zeros_like(x['P'])
            N = np.zeros_like(P)
            for v, w in enumerate(x['W']):
                t = sum(f for _, f in w)
                for b, f in w:
                    if b not in R:
                        R[b] = bonefor(b, B, S, log)
                    k, d = R[b]
                    a, c = tf(names[k], x['P'][v] + d, x['N'][v])
                    P[v] += a * f / t
                    N[v] += c * f / t
            x['P'] = P
            x['N'] = N
            del x['W']
        T = pattern(
            u
        )  # the statue's own materials: shaders for models without bones (with the body's the game draws nothing)
        SUIT = re.compile(r'Suit.*(Armor|Glass|Visor|Light)|VarisSuit|Suit_light', re.I)
        A[bytes.fromhex(u)] = cmdlout(
            u,
            parts,
            plan(
                BODY[n][1],
                n,
                u,
                T,
                tuple(
                    next(i for i, x in enumerate(T[0]) if re.search(w, x['name'], re.I))
                    for w in (r'Sui[ts]*_Armor_mat|Suit_Armor', r'(Glass|Suit_Visor)_MAT', r'Visor_Add_MAT')
                ),
            ),
            True,
            lambda name, e: not SUIT.search(name),
        )
        print('statue', n, h, 'bones without a pose', miss)


def cracks(u):
    """Remastered's cracked visor on the Fusion visor: its crack, in blue; (class and material, positions -> texture coordinates)"""
    M = readmodel(u)
    L, m, _ = materials(data(u), M)
    i = next(j for j, x in enumerate(L) if 'cracked_visor' in x['name'])
    e = next(e for e in M['mesh'] if e[0] == i)
    k = np.unique(indices(M, 0)[e[3] : e[3] + e[4]])
    V = vbuffers(M, 0)
    P = V[0][k][:, :3].astype(float)
    UV = V[5][k][:, :2].astype(float)
    t = {d[0]: d[2] for d in L[i]['data'] if d[1] == 'TXTR' and d[2]}
    lo, hi = (0.14, 0.50), (0.58, 0.70)
    im = {}
    for n in ('BCLR', 'NMAP', 'METL'):
        a = np.asarray(image(texture(t[n]), 0))
        h, w = a.shape[:2]
        im[n] = a[int(lo[1] * h) : int(hi[1] * h), int(lo[0] * w) : int(hi[0] * w)].copy()
    c = im['BCLR'].astype(float)
    g = c[..., 1:2] / 255
    c[..., :3] = np.clip(np.array([90, 170, 235]) * g + 255 * np.clip(c[..., :1] - 60, 0, 195) / 195, 0, 255)
    im['BCLR'] = c.astype(np.uint8)
    fit = np.linalg.lstsq(np.c_[P[:, :2], P[:, 0] ** 2, np.ones(len(P))], UV, rcond=None)[0]
    a0, a1 = P.min(0), P.max(0)
    print(
        'visor fit error',
        np.abs(np.c_[P[:, :2], P[:, 0] ** 2, np.ones(len(P))] @ fit - UV).max(0).round(3),
        'alpha',
        c[..., 3].min(),
        c[..., 3].max(),
    )

    def uv(Q):
        q0, q1 = Q.min(0), Q.max(0)
        q = a0 + (Q - q0) / (q1 - q0) * (a1 - a0)
        return np.clip((np.c_[q[:, :2], q[:, 0] ** 2, np.ones(len(q))] @ fit - lo) / (np.array(hi) - lo), 0.02, 0.98)

    f = lambda n: resize(im[n], 1024, 512)
    return (
        1,
        material(
            i,
            'fusion_cracked:Samus_cracked_visor_mat',
            dict(
                BCLR=tex('cracked visor', f('BCLR'), True),
                NMAP=tex('cracked visor normals', f('NMAP'), False),
                METL=tex('cracked visor metl', f('METL'), False),
            ),
            (L, m),
            L[i]['hash'],
        ),
    ), uv


PAIR = {
    'Fusion': ('023d38f77bb7', '1831715f5318'),
    'Fusion_Varia': ('bfe8034c962c', 'd95990afc274'),
    'Fusion_Gravity': ('ff810aa83b67', '176da4cd3422'),
    'Fusion_Phazon': ('6533e09c6633', '63e45f1660b8'),
}


def kabsch(A, B):
    a, b = A.mean(0), B.mean(0)
    U, s, Vt = np.linalg.svd((A - a).T @ (B - b))
    d = np.sign(np.linalg.det(Vt.T @ U.T))
    R = Vt.T @ np.diag([1, 1, d]) @ U.T
    return R, b - R @ a


def verts(u, pat):
    M = readmodel(u)
    L, _, _ = materials(data(u), M)
    V = [vbuffers(M, i) for i in range(len(M['vb']))]
    P = []
    U = []
    N = []
    B = []
    lod0 = len(M['mesh'])
    for m in M['mesh']:
        if not re.search(pat, L[m[0]]['name'], re.I):
            continue
        k = np.unique(indices(M, m[2])[m[3] : m[3] + m[4]])
        v = V[m[1]]
        P.append(v[0][k][:, :3].astype(float))
        U.append(v[5][k][:, :2].astype(float))
        N.append(v[1][k][:, :3].astype(float))
        if 10 in v:
            w = v[11][k].astype(float)
            b = v[10][k].astype(int)
            j = w.argmax(1)
            r = np.arange(len(k))
            B.append(np.where(w[r, j] > 0.98, b[r, j], -1))
    return np.concatenate(P), np.concatenate(U), np.concatenate(N), (np.concatenate(B) if B else None)


def pose(n, talk=False):
    st, sk = PAIR[n]
    S = skeleton(data(find('3b448d15', 'CHPR')))
    names = S['names'][: S['boneCount']]
    pat = 'armor|_suit_mat|Suit_mat|MP1_.*Suit|suit'
    P, U, N, B = verts(find(sk), pat)
    Q, V, _, _ = verts(find(st), 'armor|suit_light|suit_lights')
    from collections import defaultdict

    key = lambda u: (round(float(u[0]) * 4096), round(float(u[1]) * 4096))
    at = defaultdict(list)
    for i, u in enumerate(V):
        at[key(u)].append(i)
    rng = np.random.default_rng(1)
    out = {}
    free = np.ones(len(Q), bool)  # the right side first: what it takes isn't there for the mirrored left
    for b in sorted(range(len(names)), key=lambda b: names[b].startswith('L_')):
        k = np.nonzero(B == b)[0]
        k = [i for i in k if 0 < len([j for j in at.get(key(U[i]), ()) if free[j]]) <= 6]
        if len(k) < 8:
            continue
        k = np.array(k)
        full = len(k)
        k = rng.permutation(k)[:500]
        best = (0, None)
        C = [Q[[j for j in at[key(U[i])] if free[j]]] for i in k]
        D = np.full((len(k), 6, 3), np.inf)
        here = np.arange(len(k))
        for i, c in enumerate(C):
            D[i, : len(c)] = c
        for _ in range(250):
            s = rng.choice(len(k), 3, replace=False)
            A = P[k[s]]
            Z = np.array([C[j][rng.integers(len(C[j]))] for j in s])
            if (
                max(
                    abs(np.linalg.norm(A[i] - A[(i + 1) % 3]) - np.linalg.norm(Z[i] - Z[(i + 1) % 3])) for i in range(3)
                )
                > 0.004
                or np.linalg.norm(np.cross(A[1] - A[0], A[2] - A[0])) < 1e-4
            ):
                continue
            R, t = kabsch(A, Z)
            X = P[k] @ R.T + t
            e = np.linalg.norm(D - X[:, None], axis=2).min(1)
            h = (e < 0.006).sum()
            if h > best[0]:
                best = (h, (R, t))
        if best[1] is None:
            continue
        R, t = best[1]
        for _ in range(4):
            X = P[k] @ R.T + t
            Z = D[here, np.linalg.norm(D - X[:, None], axis=2).argmin(1)]
            e = np.linalg.norm(Z - X, axis=1)
            g = e < 0.006
            if g.sum() < 4:
                break
            R, t = kabsch(P[k][g], Z[g])
        out[names[b]] = (R, t, best[0] / len(k), len(k))
        if names[b].startswith('R_'):
            for i in np.nonzero(B == b)[0]:
                x = R @ P[i] + t
                for j in at.get(key(U[i]), ()):
                    if np.linalg.norm(Q[j] - x) < 0.006:
                        free[j] = False
        if talk:
            print(
                f"{names[b]:16} {best[0]:5} of {len(k):5}  turn {np.degrees(np.arccos(np.clip((np.trace(R)-1)/2,-1,1))):6.1f}  move {np.round(R@S['bind'][b][:3,3]+t-S['bind'][b][:3,3],3)}"
            )
    return out, S


def poses():
    return {n: pose(n)[0] for n in PAIR}


STEPS = (
    ('Suits', bodies),
    ('Inventory', inventory),
    ('Grapple Beam', grapple),
    ('Ending', ending),
    ('Gallery', statues),
    ('Visor', visor),
    ('Arm cannon', arms),
    ('Morph Ball', balls),
    ('Morphing', morph),
    ('Cutscenes', cutballs),
    ('Losing the suit', lose),
)


COSTUMES = [('fusion', 'Fusion Suit', 'Metroid Prime')]
DOORS = 'doors'


def matches(disc):
    names = {n.split('/')[-1].lower() for n in disc.names() if n.startswith('MP1/') or '/' not in n}
    return {'noaram.pak', 'samusgun.pak', 'metroid1.pak', 'metroid8.pak'} <= names and 'universearea.pak' not in names  # (Prime 3's)


def make(id, disc, progress):
    prime1.open_game(disc)
    for i, (name, step) in enumerate(STEPS):
        progress(i / len(STEPS), name)
        step()
