"""Writes the common part of the component classes (C...GOC): goc.py [--read] [text]

Remastered builds its objects from about 660 kinds of components. What they have in common is the same in all of them:
casts by type id, construction by the loader, and the way from a script action to the handler with its name. Most of the
161 that carry one of the GameCube game's entities have nothing else. This reads all of that from the game (its tables
of virtual functions, and what its functions do in the emulator) and writes include/ and src/MetroidPrime/Components/.

  --read   run the game's functions again (else build/goc.pickle from last time is used)
  text     only write classes with this in their name

A class somebody works on by hand is no longer this tool's: take the first line, MADE below, out of both of its files.
A file with lines added by hand is left alone and named in the output.
"""
import argparse, random
import collections
import concurrent.futures as cf
import hashlib
import json
import os
import pickle
import random
import re
import struct
import sys

import capstone  # noqa: E402

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import loaders  # noqa: E402
import sldr  # noqa: E402
from check import ROOT, game  # noqa: E402
from sldr import ROOM, THIS, A, Probe, X, constants  # noqa: E402

MADE = '// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.\n'
HEADERS, SOURCES = 'include/MetroidPrime/Components', 'src/MetroidPrime/Components'
MGR, MSG, ANY = 0x20200000, 0x20210000, 0x20300000
AREA_AT, ENTITY, SIGNAL, TABLE = 0x20400000, 0x20500000, 0x20600000, 0x20700000
AREA = 0x8000
HANDLER, ALONE = 'ER13CStateManagerRK10CScriptMsg', 'ER13CStateManager'        # what a handler takes
TAKES = r'%s(?:RK\d+(SLdr\w+))?|%s' % (HANDLER, ALONE)                             # and some the message's payload as well
MP1 = 'IMP1EntityBaseGOC'
# the signals of an area a component's slots listen to, by their place in it; see CGameArea.hpp
SIGNALS = {0xc0: 'BeginFrame', 0x1c0: 'BeforeThink', 0x2c0: 'Think', 0x3c0: 'AfterThink', 0x4c0: 'PrePhysicsUpdate',
           0x5c0: 'PostPhysicsUpdate', 0x6c0: 'AfterPhysics', 0x7c0: 'SpecialTouches', 0x9c0: 'AfterTouch', 0xdc0: 'UpdateEffects',
           0xfc0: 'BeforeRenderState', 0x10c0: 'RenderState', 0x11c0: 'InventoryAmount', 0x12c0: 'InventoryCapacity',
           0x13c0: 'SceneVisibility'}
# what a slot's method takes, and the type of its signal
LISTENERS = {
    'R13CStateManagerf': ('CStateManager& mgr, float dt', 'TFrameSignal'),
    'RK13CStateManagerf': ('const CStateManager& mgr, float dt', 'TRenderFrameSignal'),
    'R13CStateManager': ('CStateManager& mgr', 'TStateSignal'),
    'RK13CStateManager': ('const CStateManager& mgr', 'TRenderStateSignal'),
    'RK10CEntityGOC': ('const CEntityGOC& entity', 'TTransformSignal'),
    'R13CStateManagerb': ('CStateManager& mgr, bool visible', 'TVisibilitySignal'),
    'R13CStateManagerR24CSpecialCaseTouchVisitor': ('CStateManager& mgr, CSpecialCaseTouchVisitor& visitor', 'TTouchVisitorSignal'),
    'R13CStateManagerRK14CDataEnumValueff':
        ('CStateManager& mgr, const CDataEnumValue& item, float x, float y', 'TInventorySignal'),
}
# constants a constructor may copy: what they hold during these runs, to know them again
IDS = {0xC0DE0001: ('TUniqueId', 'kInvalidUniqueId', 'MetroidPrime/InvalidIds.hpp'),
       0xC0DE0002: ('TAreaId', 'kInvalidAreaUniqueId', 'MetroidPrime/InvalidIds.hpp'),
       0xC0DE0003: ('TPhysicsObjectId', 'kInvalidPhysicsObjectId', 'Collision/CCollidableObject.hpp')}
# the links of the lists that areas keep of some kinds; see CGameObjectSmallList.hpp
LINKS = {'COrbitTargetGOC': ('mLinkTargetable', 0xd0), 'CLiquidVolumeGOC': ('mLinkLiquidVolume', 0xa8),
         'CWaterRenderVolumeGOC': ('mLinkWaterRenderVolume', 0x120), 'CRoomControllerGOC': ('mLinkRoomController', 0x78),
         'CRoomPreloaderGOC': ('mLinkRoomPreloader', 0x88), 'CWanderPointGOC': ('mLinkWanderPoint', 0x48),
         'CFlowPathGOC': ('mLinkFlowPath', 0x48), 'CModConGOC': ('mLinkModCon', 0x150),
         'CPlayerEventListenerGOC': ('mLinkPlayerEventListener', 0x40),
         'CCreatureContextInteractionGOC': ('mLinkCreatureContextInteraction', 0xf8), 'CCoverPointGOC': ('mLinkCoverPoint', 0x1e0),
         'CFleePointGOC': ('mLinkFleePoint', 0x48), 'CSniperPointGOC': ('mLinkSniperPoint', 0xb0),
         'CAttackManagerGOC': ('mLinkAttackManager', 0x118), 'CPointOfInterestGOC': ('mLinkPointOfInterest', 0x48),
         'CDockDoorGOC': ('mLinkDockDoor', 0x48), 'CCollisionProbeGOC': ('mLinkCollisionProbe', 0xa0)}
BASES = ('CGameObjectComponent', MP1)       # written by hand, so what they declare is known
JOBS = 12
EVERY = range(-1, 90)        # more than there are of the GameCube game's messages and states


CODE = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)


def sym(cls, rest, const=False):
    return f'_ZN{"K" * const}{len(cls)}{cls}{rest}'


# ---- running the game's functions ------------------------------------------------------------------------------------
class Runner(Probe):
    """Notes every call with the object it was for, and answers with one of the world's own values. With `detail` also with
    the arguments it is sure to take, going by its name."""
    detail = False

    def __init__(self, g):
        super().__init__(g)
        for v, (_, name, _) in IDS.items():
            self.u.mem_write(g.addr[name], struct.pack('<I', v))
        self.wrote = {}
        self.u.hook_add(sldr.uc.UC_HOOK_MEM_WRITE, self.on_own, None, 1, len(g.started) - 1)

    def on_own(self, u, _, at, size, *__):
        self.wrote.setdefault((at, size), bytes(u.mem_read(at, size)))

    def run(self, *args, **more):
        """Each run finds the game's own variables and the stack as the first one did."""
        for (at, _), old in reversed(self.wrote.items()):
            self.u.mem_write(at, old)
        self.wrote.clear()
        self.u.mem_write(sldr.STACK + 0x2E000, bytes(0x2100))
        return super().run(*args, **more)

    def blocks(self, name, *args):
        """The parts of a function that a run goes through, in order."""
        out = {}
        self.u.ctl_remove_cache(self.g.addr[name], self.g.addr[name] + self.g.size[name])     # translated without the hook
        hook = self.u.hook_add(sldr.uc.UC_HOOK_BLOCK, lambda u, at, size, _: out.setdefault(at), None, self.g.addr[name], self.g.addr[name] + self.g.size[name] - 1)
        self.run(name, *args)
        self.u.hook_del(hook)
        return out

    def call(self, at, k):
        u, g = self.u, self.g
        if at < sldr.IMPORTS and at not in g.entry:      # a made-up pointer was called
            self.log.append(('lost',))
            u.reg_write(X[30], sldr.STOP)
            return
        n = g.entry[at] if at < sldr.IMPORTS else 'virtual' if at >= sldr.IMPORTS + 0xFF000 else \
            g.imports[(at - sldr.IMPORTS) // 4][1]
        x = [u.reg_read(X[i]) for i in range(4)]
        self.log.append(('call', n, x[0] if THIS <= x[0] < THIS + 0x2000000 else 0))
        if n == 'virtual':          # which function of the table, and its arguments
            self.log[-1] = 'call', f'virtual {(at - sldr.IMPORTS - 0xFF000) // 4}', x[0], x[1], x[2] & 0xFF
        self.args = x
        if self.detail and n != 'virtual':
            self.log.append(('with', self.arguments(n)))
        u.reg_write(X[0], self.rets[k % len(self.rets)])

    def arguments(self, n):
        """What the registers hold of a call's arguments, as far as the types in its name say where they are."""
        u, out = self.u, []
        ints, floats = int(n.startswith('_ZN')), 0
        for t in parameters(self.names.get(n, '')):
            if t in ('float', 'double'):
                out.append(u.reg_read(A.UC_ARM64_REG_D0 + floats) & (0xFFFFFFFF if t == 'float' else -1))
                floats += 1
            elif t.endswith(('*', '&')) or t in ('unsigned long', 'long') or ints > 7:
                v = u.reg_read(X[ints]) if ints < 8 else 0
                out.append(v if v < sldr.STACK or v >= sldr.STACK + 0x40000 else 'stack')
                ints += 1
            elif t == 'bool':
                out.append(u.reg_read(X[ints]) & 1)
                ints += 1
            elif t in ('int', 'unsigned int', 'CRC32') or re.fullmatch(r'E[A-Z]\w+', t.split('::')[-1]) or t.startswith('CValueVersionId<'):
                out.append(u.reg_read(X[ints]) & 0xFFFFFFFF)
                ints += 1
            else:           # a structure: where the next ones are depends on it
                break
        return tuple(out)


def worlds():
    """Twelve made-up worlds, the first one empty: any pointer leads to more of the same."""
    out = []
    for s in range(12):
        r = random.Random(s)
        few = (0, 1, 2, 3) if s < 8 else (0, 12, 24, 48)       # long lists tell numbered handlers apart

        def words(n):
            return b''.join(struct.pack('<Q', ANY + 16 * r.randrange(AREA // 16)) if r.random() < 0.75 else
                            struct.pack('<ii', r.choice(few), r.choice(few)) for _ in range(n // 8))
        out.append((words(ROOM) if s else bytes(ROOM), words(AREA) if s else bytes(AREA), words(0x1000),
                    [r.choice((0, ANY + 0x100, ANY + 0x800)) for _ in range(7)]))
    return out


WORLDS = worlds()


def parameters(text):
    """The types in a readable function name's last brackets."""
    end, depth, out = text.rfind(')'), 0, ['']
    for ch in reversed(text[:end]):
        depth += (ch in ')>') - (ch in '(<')
        if depth < 0:
            break
        if ch == ',' and not depth:
            out.append('')
        else:
            out[-1] = ch + out[-1]
    return [x.strip() for x in reversed(out) if x.strip()]


def payload(h):
    """The structure a handler takes besides the message."""
    m = re.search('(?:%s)$' % TAKES, h)
    return m and m[1]


def does(p, name, action, detail=False):
    """What a handler or dispatcher does in all the worlds, with the component active and not."""
    out = []
    for obj, area, msg, p.rets in WORLDS:
        for bits in (0xFF, 0):
            obj, msg = bytearray(obj), bytearray(msg)
            obj[0x28] = bits
            struct.pack_into('<I', msg, 0x40, action)
            p.detail = detail
            err = p.run(name, [THIS, MGR, MSG] + [struct.unpack_from('<Q', msg, 0x48)[0]] * bool(payload(name)), limit=60,
                        objects=[(THIS, bytes(obj)), (ANY, area), (MGR, area), (MSG, bytes(msg))])
            after = hashlib.md5(p.u.mem_read(ANY, AREA) + p.u.mem_read(MGR, AREA)).hexdigest()
            out.append((err and err[:12], tuple(p.log[:60]), after))
    return tuple(out)


def simply(p, name, *args):
    """Run a small function: (result, its one call or None), or None when it does more than that."""
    p.rets = [0]
    err = p.run(name, [THIS, *args], objects=[(THIS, bytes(64))])
    calls = [x for x in p.log if x[0] == 'call']
    if err or len(calls) > 1 or len(p.log) > len(calls):
        return None
    return p.u.reg_read(A.UC_ARM64_REG_W0), calls[0][1] if calls else None


class Reader:
    def __init__(self):
        self.p = Runner(game())
        self.g = g = self.p.g
        self.text = lambda n: self.p.names.get(n, n)
        self.at = {}
        for n, a in g.addr.items():
            if n not in self.at.get(a, ()):
                self.at.setdefault(a, []).append(n)

    def classes(self):
        return sorted(c for n in self.g.size if (m := re.fullmatch(r'_ZN(\d+)(\w+?)9CastToPtrEP20CGameObjectComponent', n))
                      and len(c := m[2]) == int(m[1]) and sym(c, '').replace('_ZN', '_ZTV') in self.g.addr)

    def table(self, c):
        """The symbols in a class's table of virtual functions, each as the names its address has."""
        g, n = self.g, sym(c, '').replace('_ZN', '_ZTV')
        if n not in g.addr:
            return []
        a = g.addr[n]
        return [self.at.get(q, []) for q, in struct.iter_unpack('<Q', g.image[a + 16:a + g.size[n]])]

    def actions(self, c):
        """{action: [the handlers that do the same]} of a class, and what it does with any other action."""
        p, g, n = self.p, self.g, sym(c, '15AcceptScriptMsg' + HANDLER)
        own = [h for h in g.size if h.startswith(sym(c, '')) and re.fullmatch(r'\d+OnAction_\w+?(?:%s)' % TAKES, h[len(sym(c, '')):])]
        if n not in g.size:
            return None, own, None
        none, out = does(p, n, 1), {}
        quiet = []
        for i in constants(g, n):
            r = does(p, n, i)
            if r == none:
                quiet.append(i)
                continue
            ran = [x[1] for x in r if x[1]]
            calls = {x[0][1] if len(x) == 1 and x[0][0] == 'call' else None for x in ran}
            direct = calls.pop() if len(calls) == 1 else None
            hits = [direct] if direct and re.search(r'OnAction_\w+?(?:%s)$' % TAKES, direct) else [h for h in own if does(p, h, i) == r]
            if len(hits) > 1 and not all(self.same_code(h, hits[0]) for h in hits[1:]):
                r = does(p, n, i, True)
                hits = [h for h in hits if does(p, h, i, True) == r]
            # two with different code that only looked alike here: which one it is isn't known
            out[i] = hits if all(self.same_code(h, hits[0]) for h in hits[1:]) else []
        self.quietly(n, own, out, quiet, none)
        self.by_code(n, own, out)
        first = {x[1][0][1] if x[1] and x[1][0][0] == 'call' else None for x in none}
        nothing = not any(x[0] or x[1] for x in none)
        return out, own, '' if nothing else first.pop() if len(first) == 1 else '?'

    def way(self, n, i):
        """The parts of a dispatcher that only this action goes through, in order."""
        def blocks(i):
            obj, area, msg, self.p.rets = WORLDS[1]
            obj, msg = bytearray(obj), bytearray(msg)
            obj[0x28] = 0xFF
            struct.pack_into('<I', msg, 0x40, i & 0xFFFFFFFF)
            return self.p.blocks(n, [THIS, MGR, MSG], b'', [(THIS, bytes(obj)), (ANY, area), (MGR, area), (MSG, bytes(msg))])
        others = {*blocks(i - 1), *blocks(i + 1), *blocks(1)}
        return [x for x in blocks(i) if x not in others]

    def words(self, n, start=None):
        """What a function's instructions do, without the registers: all of them, or those reached from one place on."""
        g, out, todo, seen = self.g, collections.Counter(), [start or self.g.addr[n]], set()
        end = g.addr[n] + g.size[n]
        while todo:
            at = todo.pop()
            while g.addr[n] <= at < end and at not in seen:
                seen.add(at)
                x = next(CODE.disasm(g.image[at:at + 4], at))
                to = re.search(r'#(0x[0-9a-f]+)$', x.op_str) if x.mnemonic[0] in 'bct' else None
                jump = to and int(to[1], 16)
                inside = jump and re.match(r'b(\.|$)|cb|tb', x.mnemonic) and g.addr[n] <= jump < end
                if not inside and x.mnemonic != 'ret' and 'sp' not in x.op_str and 'x29' not in x.op_str:
                    out[x.mnemonic.replace('bl', 'b') + ' ' + re.sub(r'\b[wx](\d+|zr)\b', 'r', x.op_str)] += 1
                if inside:
                    todo.append(jump)
                if x.mnemonic in ('b', 'ret', 'br'):
                    break
                at += 4
        return out

    def by_code(self, n, own, out):
        """For the actions still open: the handler left over whose code is most like the part of the dispatcher for the action."""
        used = {h for v in out.values() for h in v}
        left = {h: self.words(h) for h in own if h not in used and self.g.size[h] > 4}
        found = []
        for i, v in out.items():
            way = [] if v or not left else self.way(n, i)
            if way:
                mine = self.words(n, way[0])
                found += [(2 * (mine & w).total() / (mine.total() + w.total()), i, h) for h, w in left.items()]
        found.sort(reverse=True)
        while found:                    # each one that is settled leaves fewer for the others
            found = [x for x in found if not out[x[1]] and x[2] in left]
            for much, i, h in found:
                if much > 0.6 and not any(x[1] == i and x[2] != h and x[0] > much - 0.02 for x in found):
                    out[i] = [h]
                    del left[h]
                    break
            else:
                break

    def quietly(self, n, own, out, quiet, none):
        """The actions that are handled but did nothing in any of the worlds: their way leads through a part of their own."""
        used = {h for v in out.values() for h in v}
        for i in quiet:
            if self.way(n, i):
                left = [h for h in own if h not in used and self.g.size[h] > 4 and does(self.p, h, i) == none]
                out[i] = left if len(left) == 1 else []

    def translate(self, c, fn, const, values, args=()):
        """{value: result} of one of the translating functions where it doesn't ask its base; None if that's not all."""
        n = sym(c, fn, const)
        if n not in self.g.size:
            return None
        out = {}
        for v in values(n):
            got = {simply(self.p, n, v & 0xFFFFFFFF, *a) for a in args or ((),)}
            if len(got) != 1 or None in got:
                return None
            ret, call = got.pop()
            if call is None:
                out[v] = ret
            elif call != sym(MP1, fn, const):
                return None
        return out

    def read(self, c):
        p, g = self.p, self.g
        s = dict(table=self.table(c))
        s['actions'], s['handlers'], s['otherwise'] = self.actions(c)
        s['type'] = simply(p, sym(c, '16GetComponentTypeEv', True))[0] if sym(c, '16GetComponentTypeEv', True) in g.size else None
        kind = sym(c, '16GetInterfaceTypeEv', True)
        s['interface'] = simply(p, kind)[0] if kind in g.size else None
        size = f'_ZN13NScriptLoader23ComputeSizeForComponentI{len(c)}{c}EEKN4rstl18memory_descriptionES3_RK24SGOComponentInstanceDataRK22SGOComponentProperties'
        s['size'] = None
        if size in g.size:
            p.rets = [0]
            p.run(size, [1, 0, 0, 0])
            s['size'] = p.u.reg_read(X[1]), p.u.reg_read(X[0])
        s['construct'] = f'_ZN13NScriptLoader18ConstructComponentI{len(c)}{c}JEEEKP20CGameObjectComponentR12CInputStreamR16SGOComponentInfoDpOT0_' in g.size
        s['casts'] = [n for n in ('9CastToPtrER20CGameObjectComponent', '9CastToPtrEP20CGameObjectComponent',
                                  '14CastToConstPtrERK20CGameObjectComponent', '14CastToConstPtrEPK20CGameObjectComponent')
                      if sym(c, n) in g.size]

        def ids(n):
            return constants(g, n)
        s['a2m'] = self.translate(c, '30TranslateScriptActionToMessageEN10NScriptMsg13EScriptActionEb', True, ids, ((0,), (1,)))
        s['m2a'] = self.translate(c, '30TranslateScriptMessageToActionE20EScriptObjectMessageb', True,
                                  lambda n: EVERY, ((0,), (1,)))
        s['s2e'] = self.translate(c, '27TranslateScriptStateToEventE18EScriptObjectState', True, lambda n: EVERY)
        s['e2s'] = self.translate(c, '27TranslateScriptEventToStateEN10NScriptMsg12EScriptEventE', True, ids)
        s['can'] = self.translate(c, '30CanTranslateScriptStateToEventE18EScriptObjectState', True, lambda n: EVERY)
        s['does'] = {}
        for n in g.size:
            if n.startswith(sym(c, '')):
                k = self.known(c, n)
                if k:
                    s['does'][n] = k
        s['entity'] = self.entity(c)
        s['start'] = self.starts(c)
        s['slots'] = self.slots(c, s)
        s['signals'] = {}
        for n in g.size if s['slots'] else ():
            if n.startswith(sym(c, '')) and n.endswith((HANDLER, ALONE)):
                did = self.signals(n, s['slots'], 'ConnectAreaFunctors' in n)
                if did:
                    s['signals'][n] = did
        s['parent'] = self.parent(c)
        s['made'] = any(sym(c, x + 'ER16SGOComponentInfo') in g.size for x in ('C1', 'C2'))
        end = next((n for x in ('D1Ev', 'D2Ev') if (n := sym(c, x)) in g.size), None)
        s['end'] = (g.size[end], self.targets(end)) if end else None
        s['lets go'] = self.signals(end, s['slots'], False, s['parent']) if end and s['slots'] else None
        s['inline end'] = end == sym(c, 'D2Ev')     # one the compiler made or that is in the header has no other name
        return s

    def known(self, c, n):
        """What a small function does, if it is one of a few things: 'nothing', ('base', symbol), 'translate'..."""
        g, p = self.g, self.p
        a, size = g.addr[n], g.size[n]
        if g.image[a:a + size] == b'\xC0\x03\x5F\xD6':
            return 'nothing'
        if n.endswith('6CreateER13CStateManagerRKN20CGameObjectComponent11SCreateInfoE') and self.same_code(
                n, sym('CBombMP1GOC', '6CreateER13CStateManagerRKN20CGameObjectComponent11SCreateInfoE')):
            return 'create'
        if size > 80 or n.endswith(('C1ER16SGOComponentInfo', 'C2ER16SGOComponentInfo')):
            return None
        p.rets, seen = [0], []
        for fill in (0, 0xA0):
            err = p.run(n, [THIS, MGR, MSG], objects=[(THIS, bytes([fill]) * 0x100 + bytes(ROOM - 0x100)), (MGR, bytes(64)), (MSG, bytes(256))])
            seen.append((err, [x[1] if x[0] == 'call' else x for x in p.log], p.args[:3] if p.log and p.log[-1][0] == 'call' else None))
        if seen[0] != seen[1] or seen[0][0]:
            return None
        _, log, args = seen[0]
        ask, forget = sym(MP1, '31TranslateAndAcceptScriptMessageERK10CScriptMsgR13CStateManager'), sym(MP1, '12SetEntityMP1EP10CEntityMP1')
        if log == [ask] and args == [THIS, MSG, MGR]:
            return 'translate'
        if log == [ask, forget] and args[:2] == [THIS, 0] and size == 52:
            return 'translate and forget'
        if size <= 16 and len(log) == 1 and isinstance(log[0], str) and args[0] == THIS:
            return 'base', log[0]
        return None

    def entity(self, c):
        """The GameCube game's class a component carries, from what its Create makes, and the end of its room."""
        g, n = self.g, sym(c, '6CreateER13CStateManagerRKN20CGameObjectComponent11SCreateInfoE')
        made = set()
        if n in g.size:
            for t in self.targets(n):
                m = re.fullmatch(r'_ZN(\d+)(C\w+?)C[12]ERK14CEntityInfoMP1\w*', t)
                if m:
                    made.add(re.match(r'\d+(\w+)', t[3:])[1][:int(m[1])])
        if len(made) == 1:
            return made.pop()
        name = c.replace('RuntimeGOC', '').replace('GOC', '')
        return next((x for x in (name, 'CScript' + name[1:]) if sym(x, '').replace('_ZN', '_ZTV') in g.addr), None)

    def slots(self, c, s):
        """[(offset, method, what it takes)] of the slots the constructor makes; those writes are taken out of it."""
        if not s['start']:
            return []
        w, out = {x[1]: x for x in s['start'][1] if x[0] == 'write'}, []
        for o, x in w.items():
            if x[2:] != (8, THIS) or o + 8 not in w or not all(w.get(o - 0x28 + 8 * k, (0,))[-1] == 0 and o - 0x28 + 8 * k in w
                                                               for k in range(5)):
                continue
            m = re.fullmatch(re.escape(sym(c, '')) + r'(\d+)(\w+)', self.g.entry.get(w[o + 8][3], ''))
            name, takes = (m[2][:int(m[1])], m[2][int(m[1]) + 1:]) if m else (None, None)
            if takes in LISTENERS and w.get(o + 0x10, (0,))[-1] == 0:
                out.append((o - 0x28, name, takes))
        used = {o + 8 * k for o, _, _ in out for k in range(8)}
        s['start'] = s['start'][0], [x for x in s['start'][1] if x[0] != 'write' or x[1] not in used]
        return sorted(out)

    def signals(self, n, slots, fresh, parent=None):
        """What a function does with the slots, in order, when that is all it does: ('connect', slot, signal), ('switch',
        slot, 'IsReallyActive()', 'true' or 'false') and ('leave', slot). A destructor calls its parent's as well."""
        did, bits_of, kinds_of = [], (0xFF, 0, 0x78, 0x87, 0x70, 0x7B, 0x3F, 0xF8), (0, 2, *[1] * 14)
        at = {THIS + o for o, _, _ in slots}
        r = random.Random(1)        # everything else is zero, small numbers or garbage: it must not matter
        for bits, kind in ((b, k) for k in kinds_of for b in bits_of):
            obj, out = bytearray(ROOM), []
            if kind:
                obj[:] = r.randbytes(ROOM) if kind == 2 else struct.pack(f'<{ROOM // 4}i', *r.choices((-1, 0, 1, 2, 3, 0x101), k=ROOM // 4))
            obj[0x28] = bits
            struct.pack_into('<Q', obj, 0x20, ENTITY)
            for k, (o, _, _) in enumerate(slots):
                struct.pack_into('<Q', obj, o + 8, 0 if fresh else SIGNAL + 0x100 * k)
            entity = bytearray(struct.pack('<Q', TABLE) * 0x200)
            struct.pack_into('<Q', entity, 0x118, AREA_AT)
            self.p.rets = [0]
            table = b''.join(struct.pack('<Q', sldr.IMPORTS + 0xFF000 + 4 * k) for k in range(64))
            err = self.p.run(n, [THIS, MGR, MSG], limit=60, objects=[
                (THIS, bytes(obj)), (ENTITY, bytes(entity)), (AREA_AT, struct.pack('<Q', TABLE) * 0x400),
                (SIGNAL, struct.pack('<Q', TABLE) * 0x400), (TABLE, table), (MGR, r.randbytes(64)), (MSG, r.randbytes(256))])
            if err or ('lost',) in self.p.log:
                return None
            for x in self.p.log:
                if x[0] == 'write':
                    o = next((o for o, _, _ in slots if o <= x[1] < o + 0x28), None)
                    if o is None and not (parent and x[1] == 0):
                        return None
                    if x[1] == (o or 0) + 8 and AREA_AT <= x[3] < SIGNAL:
                        out.append(('connect', o, x[3]))
                elif x[1] == 'virtual 1' and x[3] in at:
                    out.append(('switch', x[3] - THIS, x[4]))
                elif x[1] == 'virtual 0' and x[3] in at:
                    out.append(('leave', x[3] - THIS))
                elif parent and re.match(re.escape(sym(parent, '')) + r'D[12]Ev', x[1]):
                    out.append(('parent',))
                else:
                    return None
            did.append(out)
        if any([x[:2] for x in d] != [x[:2] for x in did[0]] for d in did):
            return None
        out, n = [], len(kinds_of) * len(bits_of)
        kinds = {tuple(int(b & 0x78 == 0x78) for b in bits_of) * len(kinds_of): 'IsReallyActive()', (1,) * n: 'true', (0,) * n: 'false'}
        for k, x in enumerate(did[0]):
            out.append((*x[:2], kinds.get(tuple(d[k][2] for d in did), '?')) if x[0] == 'switch' else x)
        return out

    def parent(self, c):
        """The class whose constructor or destructor it calls for itself."""
        for n in (sym(c, 'C1ER16SGOComponentInfo'), sym(c, 'C2ER16SGOComponentInfo'), sym(c, 'D1Ev'), sym(c, 'D2Ev')):
            for t in self.targets(n) if n in self.g.size else ():
                m = re.fullmatch(r'_ZN(\d+)(\w+?)(C[12]ER16SGOComponentInfo|D[12]Ev)', t)
                if m and len(m[2]) == int(m[1]) and m[2] != c and m[2].endswith(('GOC', 'CGameObjectComponent', 'CGameCamera')):
                    return m[2]
        return None

    def same_code(self, n, like):
        g = self.g
        if g.size[n] != g.size.get(like):
            return False
        a, b = ([w for w, in struct.iter_unpack('<I', g.image[g.addr[x]:g.addr[x] + g.size[x]])] for x in (n, like))
        return all(v == w or v >> 26 == w >> 26 and v >> 26 in (5, 0x25) for v, w in zip(a, b)) and self.targets(n) == self.targets(like)

    def targets(self, n):
        g, out = self.g, []
        for a in range(g.addr[n], g.addr[n] + g.size[n], 4):
            w, = struct.unpack_from('<I', g.image, a)
            if w >> 26 in (5, 0x25):
                t = a + 4 * ((w & 0x3FFFFFF) - ((w & 0x2000000) << 1))
                out += self.at.get(t, [])[:1]
        return out

    def starts(self, c):
        """What a constructor does: (the base's constructor, [other writes and calls]), or None."""
        p, n = self.p, sym(c, 'C1ER16SGOComponentInfo')
        if n not in self.g.size:
            return None
        p.rets, logs = [THIS], []
        r = random.Random(1)
        for k in range(3):          # what the base left and the message hold must not matter, or it's more than plain values
            err = p.run(n, [THIS, MSG], objects=[(MSG, r.randbytes(256) if k else bytes(256)),
                                                 (THIS, r.randbytes(ROOM) if k else bytes(ROOM))])
            if err and not k:
                return None
            logs.append(p.log if not err else None)
        p.log = logs[0] if logs[0] == logs[1] == logs[2] else logs[0] + [('depends',)]
        table = self.g.addr.get(sym(c, '').replace('_ZN', '_ZTV'), -16) + 16
        rest = [x for x in p.log if x[0] != 'write' or x[1:] != (0, 8, table)]
        return (rest[0][1], rest[1:]) if rest and rest[0][0] == 'call' else None


def read(names):
    r = Reader()
    return {c: r.read(c) for c in names}


def model():
    r = Reader()
    names, out = r.classes(), {}
    between = {m[2] for c in names for n in r.table(c) for x in n[:1] if (m := re.match(r'_ZNK?(\d+)(\w+GOC)(?=\d+)', x))
               and len(m[2]) == int(m[1])}
    names = sorted({*names, *between} - set(BASES) - {'CEntityGOC'})
    with cf.ProcessPoolExecutor(JOBS) as ex:
        for part in ex.map(read, [names[i::JOBS] for i in range(JOBS)]):
            out.update(part)
    return dict(sorted(out.items()))


# ---- the text --------------------------------------------------------------------------------------------------------
def enum_names(kind):
    with open(os.path.join(ROOT, 'include/MetroidPrime/ScriptTypes.hpp'), encoding='utf-8') as f:
        body = re.search(r'enum %s\b.*?\{(.*?)\}' % kind, f.read(), re.S)[1]
    return {int(v): n for n, v in re.findall(r'(\w+) = (-?\d+)', body)}


MESSAGES, STATES = enum_names('EScriptObjectMessage'), enum_names('EScriptObjectState')


def message(v):
    v = (v & 0xFFFF) - ((v & 0x8000) << 1)
    return MESSAGES.get(v, f'EScriptObjectMessage({v})')


def state(v):
    v = (v & 0xFFFFFFFF) - ((v & 0x80000000) << 1)
    return STATES.get(v, f'EScriptObjectState({v})')


def number(v):
    """An action, event or type: four letters where it is that."""
    b = v.to_bytes(4, 'big')
    return f"'{b.decode()}'" if all(65 <= c <= 90 or 48 <= c <= 57 for c in b) else f'{v:#x}'


def grouped(cases, last):
    """The cases of a switch, those with the same result together."""
    by = collections.OrderedDict()
    for v, text in cases:
        by.setdefault(text, []).append(v)
    out = []
    for text, vs in by.items():
        out += [f'  case {v}:' for v in vs] + [f'    {text}']
    return '\n'.join(out + ['  default:', f'    {last}'])


# what the two bases written by hand declare, in the order of the table; {0} is for the arguments' names
SLOTS = [
    ('16GetComponentTypeEv', True, 'EGOComponentType GetComponentType() const', ''),
    ('16GetInterfaceTypeEv', True, 'EComponentInterfaceType GetInterfaceType() const', ''),
    ('10TypesMatchEi', True, 'void* TypesMatch(int type) const', 'type'),
    ('6CreateER13CStateManagerRKN20CGameObjectComponent11SCreateInfoE', False,
     'void Create(CStateManager& mgr, const SCreateInfo& info)', 'mgr, info'),
    ('12EntityLoadedER13CStateManagerRKN20CGameObjectComponent17SEntityLoadedInfoE', False,
     'void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info)', 'mgr, info'),
    ('18AreaEntitiesLoadedER13CStateManager', False, 'void AreaEntitiesLoaded(CStateManager& mgr)', 'mgr'),
    ('15AcceptScriptMsg' + HANDLER, False, 'void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg)', 'mgr, msg'),
    ('23OnActivationStateChange' + HANDLER, False,
     'void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg)', 'mgr, msg'),
    ('9AreaMovedER13CStateManagerRK9CVector3f', False, 'void AreaMoved(CStateManager& mgr, const CVector3f& offset)', 'mgr, offset'),
    ('13PostAreaMovedER13CStateManagerRK9CVector3f', False,
     'void PostAreaMoved(CStateManager& mgr, const CVector3f& offset)', 'mgr, offset'),
    ('18AreaLoadedCallbackER13CStateManager', False, 'void AreaLoadedCallback(CStateManager& mgr)', 'mgr'),
    ('18ResetForGenerationER13CStateManagerRKN11NGeneration16SGenerateOptionsE', False,
     'NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,\n' + ' ' * 47 +
     'const NGeneration::SGenerateOptions& options)', 'mgr, options'),
    ('27ConnectAreaFunctorsInternalER13CStateManager', False, 'void ConnectAreaFunctorsInternal(CStateManager& mgr)', 'mgr'),
    ('30TranslateScriptMessageToActionE20EScriptObjectMessageb', True,
     'NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const', 'msg, b'),
    ('30TranslateScriptActionToMessageEN10NScriptMsg13EScriptActionEb', True,
     'EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const', 'action, b'),
    ('27TranslateScriptStateToEventE18EScriptObjectState', True,
     'NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const', 'state'),
    ('27TranslateScriptEventToStateEN10NScriptMsg12EScriptEventE', True,
     'EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const', 'event'),
    ('30CanTranslateScriptStateToEventE18EScriptObjectState', True,
     'bool CanTranslateScriptStateToEvent(EScriptObjectState state) const', 'state'),
]


def short(h):
    return re.search(r'OnAction_\w+?(?=(?:%s)$)' % TAKES, h)[0]


def takes(h):
    """A handler's arguments: declared, and passed on."""
    if payload(h):
        return f'CStateManager& mgr, const CScriptMsg& msg, const {payload(h)}& payload', f'mgr, msg, PayloadOf< {payload(h)} >(msg)'
    return ('CStateManager& mgr, const CScriptMsg& msg', 'mgr, msg') if h.endswith(HANDLER) else ('CStateManager& mgr', 'mgr')


def owner(symbol):
    m = re.match(r'_ZNK?(\d+)(\w+)', symbol)
    return m and m[2][:int(m[1])]


def method(text):
    return re.search(r'(\w+)\(', text)[1]


class Component:
    def __init__(self, c, s, every):
        self.c, self.s = c, s
        self.start, self.after = s['start'] or (None, None)
        tables = [t['table'] for d, t in every.items() if d == c or c in ancestors(d, every)]
        # the functions of the table that are this class's own; a class nobody makes shows them in those derived from it
        self.slots = [x for i, x in enumerate(SLOTS) if any(
            len(t) > i + 2 and any(n.startswith(sym(c, x[0], x[1])) for n in t[i + 2]) for t in tables)]
        self.parent = ancestors(c, every)[0]
        known = 20 if self.parent == MP1 else 15
        self.more = [n[0] for n in s['table'][known:] if n]
        self.entity, self.fields = None, self.simple_fields()
        self.members, self.at = [], {'CGameObjectComponent': 0x40, MP1: 0x100}.get(self.parent, 0x40)
        size, targets = s['end'] or (0, [])
        if self.parent == MP1 and s['entity'] and self.after and len(self.after) == 1 and self.after[0][0] == 'write' \
                and self.after[0][2:] == (1, 0) and [owner(t) for t in targets] == [MP1]:
            self.entity = s['entity'], self.after[0][1] - 0x100
            self.members.append((0x100, self.after[0][1] - 0xff, f'rstl::optional_object< {s["entity"]} > mEntity;'))
            self.fields = []
        for o, name, takes in s['slots']:
            self.members.append((o, 0x40, f'{LISTENERS[takes][1]}::slot {self.slot(o)};'))
        self.link = LINKS.get(c)
        if self.link:
            at = self.link[1]
            self.members.append((at, 0x10, f'rstl::intrusive_list_hook< {c}, 0, true > {self.link[0]};'))
            if self.fields:         # the link sets itself to 0
                self.fields = [x for x in self.fields if not at <= x[0] < at + 0x10]
        self.members += [(o, n, f'{t} x{o:x}_;') for o, n, t, _ in self.fields or ()]
        self.members.sort()

    # -- pieces
    def simple_fields(self):
        """[(offset, size, type, value)] of the plain values the constructor writes; None if it does more than that."""
        out, end = [], 0
        if any(x[0] != 'write' for x in self.after or ()):
            return None
        for x in sorted(self.after or (), key=lambda x: x[1:2]):
            if x[1] < max(end, 0x40) or x[1] % x[2]:
                return None
            _, o, n, v = x
            end = o + n
            if n == 8 and v and v >> 32 != v & 0xFFFFFFFF and v >> 32 != 0:
                parts = [(o, 4, v & 0xFFFFFFFF), (o + 4, 4, v >> 32)]
            elif n == 8 and v and v >> 32 == v & 0xFFFFFFFF:
                parts = [(o, 4, v >> 32), (o + 4, 4, v >> 32)]
            else:
                parts = [(o, n, v)]
            for o, n, v in parts:
                f = struct.unpack('<f', struct.pack('<I', v & 0xFFFFFFFF))[0]
                if n == 4 and v in IDS:
                    out.append((o, n, *IDS[v][:2]))
                elif n == 4 and 0x38000000 <= v & 0x7FFFFFFF < 0x4B000000 and (v & 0xFFF == 0 or f == float(f'{f:.4g}')):
                    out.append((o, n, 'float', f'{f:.7g}' + ('f' if '.' in f'{f:.7g}' or 'e' in f'{f:.7g}' else '.0f')))
                elif n == 4 and v == 0xFFFFFFFF:
                    out.append((o, n, 'int', '-1'))
                elif n > 2 and v > 0xFFFF:          # an address, or something else that isn't plain
                    return None
                elif n == 1 and v < 2:
                    out.append((o, n, 'bool', 'true' if v else 'false'))
                else:
                    out.append((o, n, {1: 'uchar', 2: 'ushort', 4: 'uint', 8: 'ulong'}[n], str(v)))
        return out

    def slot(self, o):
        name = next(name for at, name, _ in self.s['slots'] if at == o)
        same = [at for at, x, _ in self.s['slots'] if x == name]        # one method may listen to several signals
        return f'm{name}Slot' + (str(same.index(o) + 1) if len(same) > 1 else '')

    def with_slots(self, did):
        out = []
        for x in did:
            if x[0] == 'connect':
                if x[2] >= ENTITY:
                    signal = 'EntityGOC()->TransformSignal()' if x[2] == ENTITY + 0x1c0 else None
                else:
                    signal = SIGNALS.get(x[2] - AREA_AT) and f'EntityGOC()->GetArea()->{SIGNALS[x[2] - AREA_AT]}()'
                if signal is None:
                    return None
                out.append(f'  {signal}.Connect({self.slot(x[1])});\n')
            elif x[0] == 'switch':
                if x[2] == '?':
                    return None
                out.append(f'  {self.slot(x[1])}.SetActive({x[2]});\n')
            elif x[0] == 'leave':
                out.append(f'  {self.slot(x[1])}.Disconnect();\n')
        return ''.join(out)

    def handler(self, i):
        """The handler of an action, and the others that do just the same."""
        hits = sorted(self.s['actions'][i])
        said = (self.s['a2m'] or {}).get(i)
        if len(hits) > 1 and said is not None:
            # the GameCube game's own messages all just get translated: the translation tells which is which
            for h in hits:
                if short(h)[9:].replace('_Legacy', '') == message(said)[4:]:
                    return h, []
        return (hits[0], hits[1:]) if hits else (None, [])

    def plain(self):
        """Whether nothing is left to know about the destructor."""
        size, targets = self.s['end'] or (0, [])
        if self.s['slots']:         # it lets go of all of them, the last one first
            return self.s['lets go'] == [('leave', o) for o, _, _ in reversed(self.s['slots'])] + [('parent',)] and not self.more
        return [owner(t) for t in targets] == [self.maker] and (size == 4 or self.entity) and not self.more

    def dispatch(self):
        acts = self.s['actions']
        if not acts or self.s['otherwise'] or any(self.handler(i)[0] is None for i in acts):
            return None
        by = collections.OrderedDict()
        for i in sorted(acts):
            h, same = self.handler(i)
            by.setdefault(h, []).append((i, same))
        out = []
        for h, those in by.items():
            for i, same in those:
                out.append(f'  case {number(i)}:' + (' // or ' + ', '.join(short(x)[9:] for x in same) + ': they do the same' if same else ''))
            out += [f'    {short(h)}({takes(h)[1]});', '    break;']
        return '  switch (msg.GetAction().mValue) {\n' + '\n'.join(out) + '\n  }\n'

    def translation(self, name, args):
        s = self.s
        table, on, cast, said = {
            'TranslateScriptMessageToAction': (s['m2a'], 'msg', message, lambda v: f'return NScriptMsg::EScriptAction{{{number(v)}}};'),
            'TranslateScriptActionToMessage': (s['a2m'], 'action.mValue', number, lambda v: f'return {message(v)};'),
            'TranslateScriptStateToEvent': (s['s2e'], 'state', state, lambda v: f'return NScriptMsg::EScriptEvent{{{number(v)}}};'),
            'TranslateScriptEventToState': (s['e2s'], 'event.mValue', number, lambda v: f'return {state(v)};'),
            'CanTranslateScriptStateToEvent': (s['can'], 'state', state, lambda v: f'return {"true" if v & 1 else "false"};'),
        }[name]
        if table is None:
            return None
        last = f'return {MP1}::{name}({args});'
        if on in ('msg', 'state') and len(table) == len(EVERY):         # it never asks its base
            usual = collections.Counter(table.values()).most_common(1)[0][0]
            last, table = said(usual), {k: v for k, v in table.items() if v != usual}
        if not table:
            return f'  {last}\n'
        return f'  switch ({on}) {{\n{grouped([(cast(k), said(v)) for k, v in sorted(table.items())], last)}\n  }}\n'

    def body(self, symbol, name, args, returns):
        """The text of a function that does one of the few common things, or None."""
        does = self.s['does'].get(symbol)
        if symbol in self.s['signals']:
            return self.with_slots(self.s['signals'][symbol])
        if name == 'AcceptScriptMsg':
            return self.dispatch()
        if name.startswith(('Translate', 'CanTranslate')):
            return self.translation(name, args)
        if does == 'nothing':
            return None if returns else ''
        if does == 'translate':
            return '  TranslateAndAcceptScriptMessage(msg, mgr);\n'
        if does == 'translate and forget':
            return '  TranslateAndAcceptScriptMessage(msg, mgr);\n  SetEntityMP1(nullptr);\n'
        if does == 'create' and self.entity:
            return '  CGameObjectComponent::Create(mgr, info);\n  mEntity->SetOwnerGOC(*this);\n'
        if does and does[0] == 'base' and re.search(r'\d+%s[EIR]' % name, does[1]) and owner(does[1]) in self.chain:
            return f'  {"return " * returns}{owner(does[1])}::{name}({args});\n'
        return None

    # -- files
    def header(self):
        s, c = self.s, self.c
        need = {'MetroidPrime/Components/Component.hpp'}
        if self.parent == MP1:
            need.add('MetroidPrime/IMP1EntityBaseGOC.hpp')
        elif self.parent == 'CEntityGOC':
            need.add('MetroidPrime/CEntityGOC.hpp')
        elif self.parent != 'CGameObjectComponent':
            need.add(f'MetroidPrime/Components/{self.parent}.hpp')
        if self.entity:
            need |= {entity_header(*self.entity), 'rstl/optional_object.hpp'}
        if s['slots']:
            need |= {'MetroidPrime/CEntityGOC.hpp', 'MetroidPrime/CGameArea.hpp', 'MetroidPrime/TGOCMemFunSignal.hpp'}
        if self.link:
            need.add('rstl/intrusive_list_hook.hpp')
        if any(t == 'TPhysicsObjectId' for _, _, t, _ in self.fields or ()):
            need.add('Collision/CCollidableObject.hpp')
        paid = sorted({payload(h) for h in s['handlers'] if payload(h)})
        out = [MADE, '#pragma once\n\n', *(f'#include "{n}"\n' for n in sorted(need)), '#include "types.h"\n\n',
               *(f'struct {x};\n' for x in paid), '\n' * bool(paid),
               f'class {c} : public {self.parent} {{\npublic:\n']
        if len(s['casts']) == 4:
            out.append(f'  COMPONENT_CASTS({c});\n\n')
        out.append(f'  {c}(SGOComponentInfo& info);\n' if s['made'] else
                   f'  inline {c}(SGOComponentInfo& info) : {self.parent}(info) {{}}\n')
        if self.more and not s['end']:
            out.append(f'  ~{c}() override; // inline in the game\n')
        elif not s['end'] or not s['inline end']:
            out.append(f'  ~{c}() override;\n' if s['end'] else f'  inline ~{c}() override {{}}\n')
        elif not self.plain():
            out.append(f'  ~{c}() override; // inline in the game\n')
        out += [f'  {x[2]} override;\n' for x in self.slots]
        if self.more:
            names = [re.search(r'\d+([A-Za-z_]+)', n[len(sym(owner(n), '')) - 1 if n[3] != 'K' else len(sym(owner(n), '', True)) - 1:])[1] for n in self.more if owner(n)]
            out.append('  // It has more virtual functions, not declared yet: ' + ', '.join(names) + '.\n')
        if s['handlers']:
            out.append('\n')
            out += [f'  void {short(h)}({takes(h)[0]});\n' for h in s['handlers']]
        methods = [(name, takes) for _, name, takes in s['slots'] if not any(method(x[2]) == name for x in self.slots)]
        if methods:
            out.append('\n')
            out += [f'  void {name}({LISTENERS[takes][0]});\n' for name, takes in sorted(set(methods))]
        size = (s['size'] or (0, 0))[0]
        members, at = [], self.at
        for o, n, text in self.members:
            if o > at:
                members.append(f'  char x{at:x}_[{o - at:#x}];\n')
            if self.link and o == self.link[1]:
                text = f'{text}\n\nprivate:'
                members.append(f'\npublic: // the lists of the objects name it\n')
            members.append(f'  {text}\n')
            at = o + n
        if size > at and (not self.members or size - at >= 64):         # else it's only what rounds the size up
            members.append(f'  char x{at:x}_[{size - at:#x}];\n')
        if members:
            text = ''.join(['\nprivate:\n', *members])
            out.append(text.removeprefix('\nprivate:\n\n' * text.startswith('\nprivate:\n\npublic')).removesuffix('\n\nprivate:\n'))
            if not out[-1].endswith('\n'):
                out[-1] += '\n'
        out.append('};\n')
        if size:
            out.append(f'CHECK_SIZEOF({c}, {size:#x});\n')
        return ''.join(out)

    def source(self):
        s, c, out = self.s, self.c, []
        kind = s['type'] is not None and f'{s["type"]:#x}'
        if kind and len(s['casts']) == 4:
            out.append(f'COMPONENT_CASTS_SOURCE({c}, {kind})\n')
        if self.start and owner(self.start) == self.maker and self.fields is not None:
            first = [f'{self.parent}(info)'] + [t for _, t in sorted(
                [(o, f'{self.slot(o)}(*this, &{c}::{name})') for o, name, _ in s['slots']] +
                [(o, f'x{o:x}_({v})') for o, _, _, v in self.fields])]
            out.append(f'{c}::{c}(SGOComponentInfo& info)' + (f' : {first[0]} {{}}\n' if len(first) == 1 else
                                                             '\n: ' + '\n, '.join(first) + ' {}\n'))
        if self.plain() and not s['inline end']:
            out.append(f'{c}::~{c}() {{}}\n')
        if kind:
            out.append(f'COMPONENT_TYPE_SOURCE({c}, {kind})\n')
        if s['interface'] is not None:
            out.append(f'COMPONENT_INTERFACE_SOURCE({c}, {s["interface"]:#x})\n')
        for rest, const, text, args in self.slots:
            b = self.body(sym(c, rest, const), method(text), args, not text.startswith('void '))
            if b is not None:
                out.append(self.function(text, b))
        for h in s['handlers']:
            b = self.body(h, short(h), takes(h)[1], False)
            if b is not None:
                out.append(self.function(f'void {short(h)}({takes(h)[0]})', b))
        last = ''
        if s['construct'] and s['size']:
            last += f'COMPONENT_CONSTRUCT({c})\n'
        if s['size']:
            last += f'COMPONENT_SIZE({c})\n'
        if last:
            out.append(last)
        load, need = loaders.loader(c) if s['size'] else ('', [])      # it has to know how much memory to take
        need = set(need)
        if load:
            out.append(load)
        if not out:
            return None
        need |= {f'MetroidPrime/ScriptLoader/{x}.hpp' for x in re.findall(r'PayloadOf< (\w+) >', ''.join(out))}
        ids = sorted({f'#include "{h}"\n' for h in need} | {f'#include "{h}"\n' for _, name, h in IDS.values() if any(f'({name})' in x for x in out)})
        return f'{MADE}#include "{HEADERS[8:]}/{c}.hpp"\n\n' + ''.join(ids) + '\n' * bool(ids) + '\n'.join(out)

    def function(self, text, body):
        head = re.sub(r'(?=\b%s\()' % method(text), f'{self.c}::', text)
        return f'{head} {{}}\n' if not body else f'{head} {{\n{body}}}\n'


def ancestors(c, every, seen={}):
    """The classes a class derives from, the nearest first."""
    if c not in seen:
        s = every.get(c)
        if s is None:
            seen[c] = ['CGameObjectComponent'] if c in (MP1, 'CEntityGOC') else []
            return seen[c]
        named = {owner(x) for n in s['table'] for x in n[:1]} - {c, 'CEntityGOC', 'CGameCamera', 'CGameObjectComponent', MP1, None}
        named = {x for x in named if x in every}
        parent = s['parent'] or 'CGameObjectComponent'
        chain = [parent] if parent != 'CGameObjectComponent' and parent in every else []
        chain += sorted(named - {parent})
        seen[c] = chain + ([parent] if parent in (MP1, 'CEntityGOC') else ['CGameObjectComponent'])
        for i, x in enumerate(chain):       # what is between is only seen in the tables of those derived from it
            seen.setdefault(x, seen[c][i + 1:])
    return seen[c]


STANDINS = 'include/MetroidPrime/Components/Entities'


def entity_header(name, size):
    """The header of an entity: the one written by hand when it's complete, else a stand-in of the right size."""
    for d, _, files in os.walk(os.path.join(ROOT, 'include/MetroidPrime')):
        if f'{name}.hpp' in files and not d.replace(os.sep, '/').endswith('/Entities'):
            path = os.path.join(d, f'{name}.hpp')
            with open(path, encoding='utf-8') as f:
                if f'CHECK_SIZEOF({name}, {size:#x})' in f.read():
                    return os.path.relpath(path, os.path.join(ROOT, 'include')).replace(os.sep, '/')
    write(f'{STANDINS}/{name}.hpp', f'''{MADE}#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Only its size is known here, until the class is written: then tools/goc.py uses its own header instead of this one.
class {name} : public CEntityMP1 {{
public:
  ~{name}() override;

private:
  char x20_[{size - 0x20:#x}];
}};
CHECK_SIZEOF({name}, {size:#x});
''')
    return f'{STANDINS[8:]}/{name}.hpp'


WRITTEN = {}        # what this tool wrote last: a file that is different now has something of somebody else in it


def write(path, text):
    """Write a file unless it's the same already, or not this tool's any more. Returns whether it did."""
    full = os.path.join(ROOT, path)
    old = open(full, encoding='utf-8').read() if os.path.exists(full) else None
    mark = hashlib.sha1((old or '').encode()).hexdigest()
    if old == text:
        WRITTEN[path] = mark
        return False
    if old is not None and (not old.startswith(MADE) or WRITTEN.get(path) != mark):
        if old.startswith(MADE):
            print(f'  kept, somebody added to it: {path}')
        return False
    WRITTEN[path] = hashlib.sha1(text.encode()).hexdigest()
    os.makedirs(os.path.dirname(full), exist_ok=True)
    with open(full, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('only', nargs='?', default='')
    ap.add_argument('--read', action='store_true')
    a = ap.parse_args()
    kept = os.path.join(ROOT, 'build', 'goc.pickle')
    if a.read or not os.path.exists(kept):
        data = model()
        with open(kept, 'wb') as f:
            pickle.dump(data, f)
    with open(kept, 'rb') as f:
        m = pickle.load(f)
    last = os.path.join(ROOT, 'build', 'goc_written.json')
    if os.path.exists(last):
        with open(last, encoding='utf-8') as f:
            WRITTEN.update(json.load(f))
    n = files = 0
    for c, s in m.items():
        ancestors(c, m)
    for c, s in m.items():
        if a.only not in c or c in ('CGameCamera', 'CCinematicCamera'):
            continue
        k = Component(c, s, m)
        k.chain = ancestors(c, m)
        k.maker = s['parent'] or k.parent
        n += write(f'{HEADERS}/{c}.hpp', k.header())
        text = k.source()
        if text:
            n += write(f'{SOURCES}/{c}.cpp', text)
            files += 1
    with open(last, 'w', encoding='utf-8') as f:
        json.dump(WRITTEN, f)
    print(f'{len(m)} components, {files} with code; {n} files changed')


if __name__ == '__main__':
    main()
