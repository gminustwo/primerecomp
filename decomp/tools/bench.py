"""Run a function of the game and our version of it on the same made-up world, and compare everything they do.

The world comes from the C++ types: objects are filled field by field, pointers lead to more filled objects, and a
virtual table's entries are stand-ins that log the call. Compared: what comes back, every write outside the stack, and
the calls made with their arguments. Two ways to run:
  real     calls run the game's own code; only imports, allocation and virtual calls are stand-ins
  mocked   the calls that both versions make are logged and answered with made-up results; what only one of them calls
           (the other has it inlined) runs
"""
import collections
import functools
import json
import math
import os
import random
import re
import struct
import time

import capstone
import unicorn as uc
from unicorn import arm64_const as A

from cxx import SCALARS, split_args, strip_cv
from shapes import CALLS, FIRST, SHAPES, template, there_from_the_start

PAGE = 0x1000
OURS = 0x6000000          # our object, within a branch's reach of the game's code
OURS_MAX = 0x4000000        # the file system has 37 MB of variables
LIBC_READ = 'strlen', 'strcmp', 'strncmp', 'memcmp', 'strchr', 'strrchr', 'strstr', 'isspace', 'isprint', 'toupper', 'sscanf'
ATEXIT = 0x250           # the game's own __cxa_atexit, which has no symbol
STUBS = 0xC000000         # stand-ins: imports, then virtual functions
STUBS_SIZE = 0x100000
# the only objects over 1 MB: CStateManager, CStateManagerObject, CSortedListManager, CSortedListManagerMP1, CTouchManager (+ 0x20: make_shared's control block)
LARGE = {0x4e06e8, 0x4e06e8 + 0x20, 0x4e0110, 0x57ff70, 0x57ff80, 0x5def00, 0x200000, 0x300000, 0x1401000}
STACK, STACK_SIZE = 0x10000000, 0x200000
SP = STACK + STACK_SIZE - 0x4000
HEAP, HEAP_SIZE, HUGE = 0x20000000, 0x5000000, 0x21000000
STOP = 0x30000000
LIMIT = 20000             # blocks of code in one run; a unit's settings can say more ('blocks')
SVC = struct.pack('<I', 0xD4000001)
X = [A.UC_ARM64_REG_X0 + i for i in range(29)]
Q = [A.UC_ARM64_REG_Q0 + i for i in range(32)]
D = [A.UC_ARM64_REG_D0 + i for i in range(8)]
FLOATS = [0.0, -0.0, 1.0, -1.0, 0.5, 2.0, 0.1, 0.2, 99.0, 100.0]
SMALL = [0, 0, 0, 1, 1, 2, 3, 4, 5, 8, 14, 31, -1, 100, -37, 250]
LIBC_WRITE = {'memset', 'memcpy', 'memmove', 'strcpy', 'strncpy'}
CHARS = {'char': 1, 'char16_t': 2, 'wchar_t': 4}
STRINGS = [b'', b'a', b'Samus', b'test_name', b'CMDL', b'a/b.c']
MATH1 = {'sinf': math.sin, 'cosf': math.cos, 'tanf': math.tan, 'acosf': math.acos, 'asinf': math.asin, 'atanf': math.atan,
         'expf': math.exp, 'exp2f': lambda x: 2.0 ** x, 'logf': math.log, 'log2f': math.log2, 'log10f': math.log10,
         'sqrtf': math.sqrt}
MATH2 = {'atan2f': math.atan2, 'powf': math.pow, 'fmodf': math.fmod}
DOUBLES = {'sin': math.sin, 'cos': math.cos, 'sqrt': math.sqrt, 'exp': math.exp, 'log': math.log, 'acos': math.acos,
           'asin': math.asin, 'atan': math.atan, 'pow': math.pow, 'atan2': math.atan2, 'fmod': math.fmod}
EXACT = ('sqrtf', 'fmodf')
TURNS = {struct.unpack('<I', struct.pack('<f', k * math.pi / 4))[0] for k in (1, 2, 3, 4)}
ALLOC = ('_Znwm', '_Znam', '_ZN7CMemory5AllocE')
ENDLESS = 'did not return'
FREE = ('_ZdlPv', '_ZdaPv', '_ZN7CMemory4FreeE')
POOLED = ('_ZN13CMemoryPooled11AllocPooledE',)      # its pools have no sizes before the game starts them: it would ask for 0 bytes


SCAN = re.compile(rb'%(\*?)(\d*)(hh|h|ll|l|z|j)?(\[\^?\]?[^]]*\]|[a-zA-Z%])')


def scan(text, form):
    """What sscanf reads from a text: the number it returns, and for each pointer it is given the bytes that go there."""
    out, at, i = [], 0, 0
    while i < len(form):
        if form[i:i + 1].isspace():
            while text[at:at + 1].isspace():
                at += 1
            i += 1
            continue
        m = SCAN.match(form, i)
        if not m or m[4] == b'%':
            if text[at:at + 1] != form[i:i + 1]:
                return (len(out) or -(at >= len(text))), out
            at, i = at + 1, i + (2 if m else 1)
            continue
        i, kind, most = m.end(), m[4][:1], int(m[2] or 0)
        while kind not in (b'[', b'c') and text[at:at + 1].isspace():
            at += 1
        if at >= len(text):
            return (len(out) or -1), out
        rest = text[at:at + most] if most else text[at:]
        if kind == b'[':
            found = re.match(rb'[^\0' + re.escape(m[4][2:-1]).replace(rb'\-', b'-') + b']+' if m[4][1:2] == b'^' else
                             b'[' + re.escape(m[4][1:-1]).replace(rb'\-', b'-') + b']+', rest)
        else:
            found = re.match({b's': rb'\S+', b'c': b'(?s).{%d}' % (most or 1), b'd': rb'[+-]?\d+', b'u': rb'[+-]?\d+', b'i': rb'[+-]?(?:0[xX][0-9a-fA-F]+|\d+)',
                              b'x': rb'[+-]?(?:0[xX])?[0-9a-fA-F]+', b'X': rb'[+-]?(?:0[xX])?[0-9a-fA-F]+'}.get(
                                  kind, rb'[+-]?(?:(?i:inf(?:inity)?|nan)|(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)'), rest)
        if not found:
            break
        at += found.end()
        if m[1]:
            continue
        word = found[0]
        if kind in b'[s':
            out.append(word + b'\0')
        elif kind == b'c':
            out.append(word)
        elif kind in b'duixX':
            n = int(word, 16 if kind in b'xX' else 10 if kind != b'i' or b'x' not in word.lower() and not re.match(rb'[+-]?0\d', word) else 16 if b'x' in word.lower() else 8)
            size = {b'hh': 1, b'h': 2, None: 4}.get(m[3], 8)
            out.append((max(min(n, (1 << 63) - 1), -1 << 63) & (1 << 8 * size) - 1).to_bytes(size, 'little'))
        elif kind in b'aefgAEFG':
            try:
                out.append(struct.pack('<d' if m[3] == b'l' else '<f', float(word)))
            except OverflowError:
                out.append(struct.pack('<f', math.copysign(math.inf, float(word))))
        else:
            raise TypeError(f'sscanf with {m[0]}')
    return len(out), out


WHOLE = re.compile(r'(?:const )?(?:(?:un)?signed )?(?:int|short|long|char|long long|short int|long int)|unsigned')


def isnan(w):
    return w & 0x7F800000 == 0x7F800000 and w & 0x7FFFFF != 0


def f32(v):
    try:
        return struct.unpack('<I', struct.pack('<f', v))[0]
    except (OverflowError, ValueError):
        return 0x7F800000


def float_math(name, v, x):
    """The bits of what a math function in float gives for x, whose exact result is v: beside the rounded value, so that sinf(x) and float(sin(x)) differ."""
    bits = f32(v)
    size = bits & 0x7FFFFFFF
    near = struct.unpack('<f', struct.pack('<I', bits))[0]
    if name in EXACT or size in (0, 0x3F800000) or size >= 0x7F800000 or size in TURNS or near in (v, x):
        return bits
    return bits - 1


# two pointers called xFirst and xLast (or begin and end) are the ends of one range
MD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
DETAIL = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
DETAIL.detail = True
# how much these can return: their callers have room for no more
AT_MOST = {'_ZNK25SDirectionalShadowMapData15GetCascadeCountEv': 4,
           **{f'_ZNK13NGuiMapFormat17CGuiMapRenderData12Get{x}CountEv': 40 for x in ('Area', 'Door', 'Icon')},
           '_ZNK22CGraphicsDeviceContext19GetDepthRangesCountEv': 4}
ROOTS = {'_ZN5CMath14SolveQuadraticEfffPf': 2, '_ZN5CMath10SolveCubicEPKfPf': 3, '_ZN5CMath12SolveQuarticEPKfPf': 4}     # so many numbers go through the pointer
AT_MOST.update(ROOTS)
WAITS = {f'_ZN9CSpinLock{n}Ev' for n in ('9PauseLock', '9YieldLock', '9SleepLock')} | {'_ZN7CThread18SleepCurrentThreadEj'}
# what the system answers in a run for real: there is one thread, and no time passes
SYSTEM = {f'_ZN2nn2os{n}': v for n, v in {
    '16GetCurrentThreadEv': 0x21FF0000, '13GetSystemTickEv': 0x123456789, '22GetSystemTickFrequencyEv': 19200000,
    '15InitializeMutexEPNS0_9MutexTypeEbi': None, '9LockMutexEPNS0_9MutexTypeE': None, '11UnlockMutexEPNS0_9MutexTypeE': None,
    '13FinalizeMutexEPNS0_9MutexTypeE': None, '19InitializeBusyMutexEPNS0_13BusyMutexTypeE': None, '13LockBusyMutexEPNS0_13BusyMutexTypeE': None,
    '15UnlockBusyMutexEPNS0_13BusyMutexTypeE': None, '17FinalizeBusyMutexEPNS0_13BusyMutexTypeE': None,
    '11SignalEventEPNS0_9EventTypeE': None, '16SignalLightEventEPNS0_14LightEventTypeE': None, '23SignalConditionVariableEPNS0_21ConditionVariableTypeE': None, '26BroadcastConditionVariableEPNS0_21ConditionVariableTypeE': None,      # whoever waits is another thread
    **{f'{n}EPNS0_20ReaderWriterLockTypeE': v for n, v in {
        '26InitializeReaderWriterLock': None, '24FinalizeReaderWriterLock': None, '15AcquireReadLock': None, '15ReleaseReadLock': None,
        '16AcquireWriteLock': None, '16ReleaseWriteLock': None, '18TryAcquireReadLock': 1, '19TryAcquireWriteLock': 1}.items()}}.items()}
MOVE = re.compile(r'(w\d+), #(-?\w+)(, lsl #16)?')
RANGE = re.compile(r'(?i)(first|begin|last|end)$')
ROOM = re.compile(r'rstl::(?:growable_)?reserved_vector<(.*), *\d+\w*>$|'      # what an object has room for in itself, kept as bytes
                  r'rstl::optional_object<(.*?)(?:, (?:false|true|[01]))?>$')
INDEX = r'_ZNK9CVector[23]f\d+Get(?:Larg|Small)estMagnitudeDimEv$'       # what these return is used as an index
GROWS = re.compile(INDEX + r'|_ZN4rstl(?:6vector|24growable_reserved_vector|16key_value_vector)I.*E'
                   r'(?:6resize|7reserve|9push_back|11insert_into|14check_overflow|44reserve_by_double)')
# Fields that say nothing while a bool of the same object is false: the game itself leaves them unset then, and copies what was on the stack.
UNSET = {'CCollisionContact': ('x44_', 'x38_')}
# Unions behind a type tag, by the union's name: the class with the tag, the tag's field, and the member that each value of it stands for.
# The game stores a bool in one byte and leaves the other three as they were.
TAGGED = {'CRuleValue::UValue': ('CRuleValue', 'mType', {0: 'mBool', 1: 'mFloat', 2: 'mInt', 3: 'mFourCC', 4: 'mBool'})}
CONST = re.compile(r'const\b|.*\bconst$')         # of an argument's type, not of what a list in it holds
FILES_OWN = re.compile(r'_ZL|_ZN12_GLOBAL__N_1|_ZN\w*?L\d')


NUMBERS = struct.pack('<65536i', *random.Random(1).choices(SMALL, k=65536))


# Classes returned in registers whose other fields nobody sets when the first byte has this value.
EMPTY = {'CMIDIEvent': 0xFF}      # kT_None


# Padding that the game fills with what a slot of its stack held for another variable before: (class, the field before it) -> bytes behind the field.
PADDED = {('NAxal::SAudioBusCommand', 'mSeparateVolume'): 3, ('SAudioBusCommand', 'mSeparateVolume'): 3}
# The same in a row of structures within a new block whose class has no virtual table: function -> their size, from, to, where the first is in a
# block of that size; in other blocks, a multiple of the structures' size, they start at 0.
PADDED_ROWS = {'_ZN22CDecalContextSceneNode8AddDecalEjRK10SDecalDesc': (0x114, 0xc1, 0xc4, {0x9158: 0x4c})}     # NDecal::SGeometryDecalInfo, behind mPasses


@functools.lru_cache(None)
def table_name(cls):
    """The symbol of a class's virtual table; '' for a template or a type that isn't a class."""
    parts = cls.replace('(anonymous namespace)', '_GLOBAL__N_1').split('::')
    if not all(re.fullmatch(r'[A-Za-z_]\w*', p) for p in parts):
        return ''
    name = ''.join(f'{len(p)}{p}' for p in parts)
    return f'_ZTVN{name}E' if len(parts) > 1 else '_ZTV' + name


def outside_brackets(t):
    """A type without its templates' arguments."""
    n = 1
    while n:
        t, n = re.subn(r'<[^<>]*>', '', t)
    return t


class World:
    """One made-up set of objects. The same seed gives the same world, so both versions meet the same one."""

    def __init__(self, bench, r):
        self.b, self.r, self.cxx = bench, r, bench.cxx
        self.next, self.next_huge, self.sizes = HEAP + 0x100, HUGE, {}      # huge objects apart: most of one stays zero
        self.objects = {}
        self.turn = 0
        self.made = 0         # objects so far
        self.odd = False      # holds a value its enum doesn't have
        self.locks = []       # held by somebody else

    def others(self):
        """While this thread waits, whoever holds a lock lets go of it."""
        for at in self.locks:
            self.b.write(at, bytes(4))

    def state(self):
        """Everything it knows about its objects, builders' notes included, as it is now."""
        def copy(v):
            return {k: copy(x) for k, x in v.items()} if type(v) is dict else list(v) if type(v) is list else v
        return {k: v if k in ('b', 'r', 'cxx') else copy(v) for k, v in self.__dict__.items()}

    def alloc(self, size):
        huge = size >= 0x10000
        a = self.next_huge if huge else self.next
        self.sizes[a] = size
        end = (a + max(size, 8) + 31) & ~15
        if end > (HEAP + HEAP_SIZE if huge else HUGE):
            raise MemoryError
        if huge:
            self.next_huge = end
        else:
            self.next = end
        return a

    def float(self):
        r = self.r
        if r.ties:           # comparisons must meet equal values too
            return r.choice([-1.0, 0.0, 1.0, 2.0][:r.ties])
        x = r.random()
        if x < 0.3:
            return r.choice(FLOATS)
        return r.uniform(-50, 50) if x < 0.97 else r.choice([math.inf, -math.inf, math.nan])

    def scalar(self, t, owner='', field=''):
        """(bytes) for one scalar of type t."""
        return self.b.maker(t, owner, field)(self)

    def numbers(self, n):
        """n bytes of small numbers, for what no class explains."""
        at = 4 * self.r.randrange(len(NUMBERS) // 8)
        return NUMBERS[at:at + n] if n <= len(NUMBERS) // 2 else (NUMBERS * (n // len(NUMBERS) + 1))[:n]

    def pointer(self, t, depth, owner='', maybe_null=True, returned=False, another=False):
        """An address for a pointer or reference type. When a stand-in returns numbers (an id, a place), they are often others than those
        there are, also in a large world: CObjectId::Invalid() must not always be the one id the function was given."""
        r = self.r
        function, n, full = self.b.pointee(t, owner)
        if function:
            return function
        if maybe_null and r.random() < 0.12:
            return 0
        if n:
            texts = self.__dict__.setdefault('texts', [])
            if texts and r.random() < 0.7:          # a part of a text met before, so that searches succeed
                s = r.choice(texts)
                i = r.randrange(len(s) + 1)
                s = r.choice([s, s[:i], s[i:], s[i:i + 2]]).replace('\0', '')
            else:
                s = r.choice(STRINGS).decode()
            texts.append(s)
            data = b''.join((ord(c) & (1 << 8 * n) - 1 or 63).to_bytes(n, 'little') for c in s) + bytes(n)
            a = self.alloc(max(32, len(data)))
            self.b.write(a, data)
            return a
        have = self.objects.setdefault(full, [])
        if have and not another and (r.random() < 0.25 or depth > 3 or len(have) >= 4 or self.made > 80 and not
                     (returned and self.made < 200 and self.b.only_numbers(full) and r.random() < 0.6)):
            return r.choice(have)
        if depth > 3:
            return 0
        self.made += 1
        size = self.cxx.size(full)
        if size is None:     # only declared: a block of plain numbers
            a = self.alloc(0x400)
            self.b.write(a, self.numbers(0x400))
            if table_name(full) in self.b.g.addr:
                self.put(a, '<Q', self.b.vtable(full))
            have.append(a)
            return a
        many = 1 if any(x[1] == 'vptr' for x in self.cxx.flat(full)) or size > 0x400 else 3
        a = self.alloc(size * many)
        have.append(a)
        for i in range(many):
            self.fill(full, a + i * size, depth + 1, owner)
        return a

    def span(self, t, scope):
        """The first and last address of a few elements in a row, for the pointer type t."""
        item = strip_cv(strip_cv(t)[:-1])
        size = self.cxx.size(item, scope)
        if item in CHARS or not size:
            at = self.pointer(t, 1, scope, maybe_null=False)
            n = CHARS.get(item, 0)
            text = self.b.read(at, self.sizes.get(at, 0)) if n else b''
            length = next((i for i in range(0, len(text), n) if not any(text[i:i + n])), 0) // n if n else 0
            return at, at + n * self.r.randrange(length + 1)
        n = self.r.randrange(6 if size <= 0x400 else 2)
        at = self.alloc((n + 1) * size)
        for i in range(n + 1):
            self.fill(item, at + i * size, 1, scope)
        return at, at + n * size

    def field(self, cls, name):
        if name not in self.cxx.members[cls]:
            raise TypeError(f'{cls} has no field {name}')
        return self.cxx.members[cls][name]

    @staticmethod
    def args(cls):
        return split_args(cls)

    def put(self, at, fmt, *v):
        self.b.write(at, struct.pack(fmt, *v))

    def fill(self, t, at, depth=0, owner=''):
        """Made-up values for every field, then containers inside put in order."""
        full = self.cxx.resolve(t, owner)
        if full and template(full) in FIRST:
            FIRST[template(full)](self, full, at)
        self.values(t, at, depth, owner)
        for off, cls in self.cxx.shaped(t, owner):
            if off or cls != full:
                self.values(cls, at + off, depth, owner)
                if not off and full in self.cxx.classes and any(tuple(x[:2]) == (0, 'vptr') for x in self.cxx.flat(cls)[:1]):
                    self.put(at, '<Q', self.b.vtable(full))         # not the table of a base that has a builder
            self.b.filled.add(template(cls))
            SHAPES[template(cls)](self, cls, at + off, depth)

    def values(self, t, at, depth, owner):
        size, big, plan = self.b.plan(t, owner)
        if not size:
            return
        if big:
            for off, kind, x in plan:
                self.b.write(at + off, self.value(kind, x, depth, self.b.read(at + off, 1)[0] if kind == 'bits' else 0))
            return
        buf = bytearray(self.b.read(at, size))
        for off, kind, x in plan:
            v = x(self) if kind == 'scalar' else self.value(kind, x, depth, buf[off] if kind == 'bits' else 0)
            buf[off:off + len(v)] = v
        self.b.write(at, bytes(buf[:size]))

    def value(self, kind, x, depth, was):
        """The bytes for one entry of a plan."""
        if kind == 'scalar':
            return x(self)
        if kind == 'pointer':
            return struct.pack('<Q', self.pointer(x[0], depth, x[1], maybe_null=not x[0].rstrip().endswith('&')))
        if kind == 'same':
            return x
        if kind == 'bits':
            return bytes([was & ~x | self.r.getrandbits(8) & x])
        if kind == 'numbers':
            return self.numbers(x)
        make, n = x             # a long table of numbers: the same 64 over and over
        some = b''.join(make(self) for _ in range(64))
        return (some * (n // len(some) + 1))[:n]


@functools.lru_cache(None)
def readable():
    """The game's symbols as C++ names; worklist.py makes the file."""
    try:
        with open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'build', 'names.json')) as f:
            return json.load(f)
    except OSError:
        return {}


class Bench:
    putting_back = False
    junk = 0                    # what lies on the stack before a call
    loose = {}                  # bytes in the game's result that are only what lay on its stack: {place: the bytes that aren't}
    fired = frozenset()         # the branches that were made to go to the given place in the last run
    watched = None              # the branch at which states are taken: when it is forced, or each time when it waits forever
    late = 0                    # how many stretches with calls still had a likely partner when forced_runs ran out of time
    apart = ()                  # what forced_runs entered at the same point in both versions, with the same calls, and found different
    when = None                 # {branch: how many calls the function had made each time it came there}, while code is entered by force
    forced = {}                 # conditional branches that go to the given place once: {branch: (place, its instruction, how many times it waits)}
    strict = False              # every enum's value one that it has
    def __init__(self, game, obj, ours, cxx, rules):
        self.rooms = {}
        self.filled, self.ids = set(), []       # the containers met, and the property ids the function under test knows
        self.known = []                         # any other big numbers in it
        self.g, self.cxx, self.rules, self.mocked = game, cxx, rules, False
        self.stubs, self.stub_at, self.tables, self.tables_at = [], {}, {}, STUBS + STUBS_SIZE
        self.makers, self.pointees, self.plans = {}, {}, {}
        u = self.u = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        self.their_entry = {**game.entry, ATEXIT: '__cxa_atexit'}
        self.ours_entry = {obj.sec[sh]['addr'] + v: n for n, (sh, v, _) in obj.functions(game.addr).items() if n in game.addr}
        self.obj, self.ours_len, self.constants = obj, len(ours), {}
        img, our = bytearray(game.started), bytearray(ours)
        self.ours_at = {}
        for a, n in self.ours_entry.items():
            self.ours_at.setdefault(game.addr[n], []).append(a)
        self.special = {a: n for a, n in game.entry.items() if n.startswith(ALLOC + FREE + POOLED)}
        for a in (*self.special, ATEXIT):
            img[a:a + 4] = SVC
        for off, name in game.imports:
            struct.pack_into('<Q', img, off, self.stub(name, None))
        self.img, self.our = bytes(img), bytes(our)
        self.deeper = {}
        self.globals, self.guards = [], []      # the variables with a name the functions share
        self.clean_img, self.clean_our = game.started, ours
        u.mem_map(0, len(img))
        u.mem_write(0, self.img)
        u.mem_map(OURS, max(0x1000000, len(self.our) + 0xFFFFF & ~0xFFFFF))
        u.mem_write(OURS, self.our)
        u.mem_map(STUBS, STUBS_SIZE)
        u.mem_write(STUBS, SVC * (STUBS_SIZE // 4))
        u.mem_map(STACK, STACK_SIZE)
        u.mem_map(HEAP, HEAP_SIZE)
        u.mem_map(STOP, PAGE)
        self.old, self.undo, self.stage, self.staged = {}, {}, None, 0
        self.tracking, self.limit, self.most, self.unused = False, LIMIT, LIMIT, {}
        u.hook_add(uc.UC_HOOK_MEM_WRITE, self.on_write, None, 0, STACK - 1)       # the stack isn't compared
        u.hook_add(uc.UC_HOOK_MEM_WRITE, self.on_write, None, STACK + STACK_SIZE, (1 << 64) - 1)
        u.hook_add(uc.UC_HOOK_INTR, self.on_intr)
        u.reg_write(A.UC_ARM64_REG_CPACR_EL1, 3 << 20)
        u.reg_write(A.UC_ARM64_REG_TPIDR_EL0, STOP + 0x800)
        u.reg_write(A.UC_ARM64_REG_TPIDRRO_EL0, STOP + 0x800)
        self.ctx = u.context_save()
        self.trapped = False
        self.seen, self.range, self.blocks = set(), (0, 0), 0
        u.hook_add(uc.UC_HOOK_BLOCK, self.on_block)

    # -- what the worlds are made of: worked out once per type, used for every run
    def maker(self, t, owner, field):
        """What makes up the bytes of one scalar of type t; it gets the world."""
        key = t, owner, field
        if key not in self.makers:
            self.makers[key] = self.new_maker(strip_cv(t), owner, field)
        return self.makers[key]

    def new_maker(self, t, owner, field):
        rule = self.rules.get(owner, {}).get(field) or self.rules.get(t.split('::')[-1])
        n = self.cxx.size(t) or 4
        if isinstance(rule, list):
            return lambda w: (w.r.randint(*rule) & (1 << 8 * n) - 1).to_bytes(n, 'little')
        plain = self.new_plain_maker(t, field)
        if t not in CHARS or owner:
            return plain

        def argument(w):                # often a character of a text
            r = w.r
            if r.random() >= 0.8:
                return plain(w)
            texts = [s for s in w.__dict__.get('texts', ()) if s]
            s = r.choice(texts) if texts and r.random() < 0.6 else '"\'\\ a0{'
            c = ord(r.choice([s[0], s[-1], r.choice(s)]))
            return (c & (1 << 8 * CHARS[t]) - 1).to_bytes(CHARS[t], 'little')
        return argument

    def new_plain_maker(self, t, field):
        if t in ('float', 'double'):
            pack = struct.Struct('<f' if t == 'float' else '<d').pack
            return lambda w: pack(w.float())
        if t in ('bool', '_Bool'):
            return lambda w: (b'\0', b'\1')[w.r.randrange(2)]
        if t in self.cxx.enums and self.cxx.enums[t][0]:
            vals, size = self.cxx.enums[t]

            def enumerator(w):
                if w.r.random() < 0.97:
                    v = w.r.choice(vals)
                else:
                    v = w.r.randint(-1, 8)
                    if v not in vals and self.strict:
                        v = vals[v % len(vals)]
                    w.odd = w.odd or v not in vals
                return (v & (1 << 8 * size) - 1).to_bytes(size, 'little')
            return enumerator
        n = SCALARS.get(t) or self.cxx.size(t) or 4         # an enum may only be known by its size
        mask, unsigned = (1 << 8 * n) - 1, 'unsigned' in t
        counts = any(x in field.lower() for x in ('count', 'size', 'num', 'capacity', 'length'))

        def number(w):
            r = w.r
            if n == 4 and self.known and r.random() < 0.6:  # ids: a function that tells some apart has to meet them
                v = r.choice(self.known)
                return (v + (r.choice((-1, 1)) if r.random() < 0.1 else 0) & 0xFFFFFFFF).to_bytes(4, 'little')
            if counts:
                v = r.randrange(4)      # loops stay short, but limits a little higher get met too
            if not counts or r.random() < 0.2:
                v = r.choice([0, 0, 1, 1, 2, 3, 4, 5, 8, 14, 31, -1, r.randrange(-300, 300)])
                if unsigned and r.random() < 0.9:
                    v = abs(v)
            return (v & mask).to_bytes(n, 'little')
        return number

    def only_numbers(self, cls):
        """Whether a class is small and holds no pointers."""
        if (cls, 'numbers') not in self.pointees:
            self.pointees[cls, 'numbers'] = 0 < (self.cxx.size(cls) or 0) <= 0x100 and not any(
                t == 'vptr' or strip_cv(t).endswith(('*', '&', ')')) for _, t, *_ in self.cxx.flat(cls))
        return self.pointees[cls, 'numbers']

    def pointee(self, t, owner):
        """(the stand-in, if t points to a function; bytes per character, if to a text; the class it points to)"""
        key = t, owner
        if key not in self.pointees:
            if '(' in outside_brackets(t):
                return self.stub('fn:' + t, self.cxx.pointee_sig(t)), 0, None
            p = strip_cv(t)[:-1].removesuffix('&')
            n = CHARS.get(strip_cv(p), 0)
            self.pointees[key] = 0, n, None if n else self.cxx.pointed(p, owner)
        return self.pointees[key]

    def plan(self, t, owner):
        """(size, whether it's written piece by piece, [(offset, kind, what makes it)]) for a type."""
        key = t, owner
        if key not in self.plans:
            self.plans[key] = self.new_plan(t, owner)
        return self.plans[key]

    def new_plan(self, t, owner):
        cxx = self.cxx
        size = cxx.size(t, owner)
        if not size:
            return 0, False, ()
        out, full = [], cxx.resolve(t, owner)
        done = [(o, o + cxx.size(c)) for o, c in cxx.shaped(t, owner) if c != full]
        for off, typ, bits, field, own in cxx.flat(t, owner):
            if any(lo <= off < hi for lo, hi in done):
                continue            # the container's builder sets these
            if typ == 'vptr':       # the object's own class knows more of its table than the base that starts it
                v = 'same', struct.pack('<Q', self.vtable(full if not off and full in cxx.classes else field))
            elif bits:
                lo, hi = bits
                v = 'bits', ((1 << (min(hi, 7) - lo + 1)) - 1) << lo
            else:
                typ = cxx.resolve(typ, own)
                if '::*' in typ and typ.endswith(('*', '&', ')')):
                    v = 'same', struct.pack('<QQ', self.stub('fn:' + typ, cxx.pointee_sig(typ)), 0)
                elif typ.endswith(('*', '&', ')')):
                    v = 'pointer', (typ, own)
                elif '[' in typ:                    # raw bytes: what the class doesn't explain yet
                    n, item = cxx.size(typ, own), strip_cv(typ[:typ.index('[')])
                    if item in SCALARS and SCALARS[item] > 1:
                        v = 'table', (self.maker(item, own, field), n)
                    elif re.match(r'rstl::(growable_)?reserved_vector<(bool|_Bool),', own):     # also past its end no other byte than 0 or 1
                        v = 'table', (self.maker('bool', own, field), n)
                    else:
                        v = ('same', bytes(n)) if n > 0x400 else ('numbers', n)
                else:
                    v = 'scalar', self.maker(cxx.resolve(typ, own), own, field)
            out.append((off, *v))
        return size, size > 0x4000, out

    def set_ours(self, ours):
        self.our = self.clean_our = bytes(ours)
        self.u.mem_write(OURS, self.our)

    # -- stand-ins
    def stub(self, name, sig):
        key = name
        if key not in self.stub_at:
            self.stub_at[key] = STUBS + 4 * len(self.stubs)
            self.stubs.append((name, sig))
        return self.stub_at[key]

    def vtable(self, cls):
        """A table of stand-ins for a class, each knowing its signature when the class declares it."""
        if cls not in self.tables:
            sigs = self.cxx.vtable(self.cxx.resolve(cls))
            words = [self.stub(f'virtual:{cls}#{i}', sigs[i] if i < len(sigs) else None) for i in range(max(128, len(sigs)))]
            self.tables_at -= 8 * len(words)
            if self.tables_at < STUBS + 4 * len(self.stubs):
                raise MemoryError
            self.u.mem_write(self.tables_at, struct.pack(f'<{len(words)}Q', *words))
            self.tables[cls] = self.tables_at
        return self.tables[cls]

    # -- memory, with everything written put back after each run
    def on_write(self, u, _, addr, size, value, __):
        if self.tracking and (addr & -PAGE not in self.old or addr + size - 1 & -PAGE not in self.old):
            self.keep(addr, size)

    def keep(self, addr, size):
        for page in range(addr & -PAGE, addr + size, PAGE):
            if page not in self.old:
                try:
                    self.old[page] = bytes(self.u.mem_read(page, PAGE))
                except uc.UcError:
                    return          # nothing is there: the run is about to fail by itself

    def write(self, addr, data):
        if self.stage is not None and HEAP <= addr < HUGE:
            end = addr - HEAP + len(data)
            if end > len(self.stage):
                self.stage.extend(bytes(end - len(self.stage) + 0x20000))
            self.stage[addr - HEAP:end] = data
            self.staged = max(self.staged, end)
            return
        if not STACK <= addr < STACK + STACK_SIZE:
            if self.tracking:
                self.keep(addr, len(data))
            else:
                self.undo.setdefault(addr & ~0xFFF, None)
                self.undo.setdefault(addr + len(data) & ~0xFFF, None)
        self.u.mem_write(addr, data)

    def read(self, addr, n):
        if self.stage is not None and HEAP <= addr < HUGE:
            return bytes(self.stage[addr - HEAP:addr - HEAP + n]).ljust(n, b'\0')
        return bytes(self.u.mem_read(addr, n))

    def on_block(self, u, addr, size, _):
        self.blocks += 1
        if self.range[0] <= addr < self.range[1]:
            self.seen.add((addr, size))
            if self.when is not None:           # how many calls there had been each time: the same in both versions at the same place
                self.when.setdefault(addr + size - 4, []).append(len(self.trace))
        if self.junk and addr in self.their_entry:      # below the stack pointer nothing means anything when a function begins
            sp = u.reg_read(A.UC_ARM64_REG_SP)
            u.mem_write(sp - 0x1000, bytes([self.junk]) * 0x1000)
            size, at = self.result_size(self.their_entry[addr]), u.reg_read(X[8])
            if size and sp <= at < STACK + STACK_SIZE - size:       # nor does the place for its result
                u.mem_write(at, bytes([self.junk]) * size)
        if self.blocks > self.limit:
            u.emu_stop()

    def result_size(self, name):
        """How many bytes a function writes its result to where x8 points, 0 if it doesn't."""
        if (name, 'result') not in self.unused:
            try:
                kind = self.ret_kind(self.sig_of(name)) if not self.out_in_x0(name) else ('', 0)
            except Exception:       # a function of a library, or one with a type that isn't defined here
                kind = '', 0
            self.unused[name, 'result'] = kind[1] if kind[0] == 'sret' else 0
        return self.unused[name, 'result']

    def padded(self, at, run):
        """Whether a known object, or a new block whose virtual table names its class, has a place of PADDED there: a mask of the 32 bits that count."""
        mask = 0xFFFFFFFF
        there = [(o, full) for full, all_ in self.world.objects.items() for o in all_ if o <= at < o + (self.cxx.size(full) or 0)]
        for block, size in run.made.items():
            if block <= at < block + size:
                there += [(block, self.class_of_table(int.from_bytes(run.mem.get(block, (0, b''))[1], 'little')))]
                each, start, end, firsts = PADDED_ROWS.get(self.name, (0, 0, 0, {}))
                if each and (size in firsts or size % each == 0):
                    for k in range(4):
                        if at + k >= block + firsts.get(size, 0) and start <= (at + k - block - firsts.get(size, 0)) % each < end:
                            mask &= ~(0xFF << 8 * k)
        back = self.class_of_table(int.from_bytes(run.mem.get(run.x[0], (0, b''))[1], 'little'))
        there += [(run.x[0], back)] if back and run.x[0] <= at < run.x[0] + (self.cxx.size(back) or 0) else []
        for o, full in there:
            for off, _, _, field, owner in self.cxx.flat(full):
                n = PADDED.get((owner, field), 0)
                for b in range(4 if n else 0):
                    if o + off < at + b <= o + off + n:
                        mask &= ~(0xFF << 8 * b)
        return mask

    def class_of_table(self, at):
        """The class whose virtual table an object points to, '' if it has no name."""
        if (0, 'tables') not in self.unused:
            self.unused[0, 'tables'] = {a + 16: n[4:] for n, a in self.g.addr.items() if n.startswith('_ZTV')}
        n, parts = self.unused[0, 'tables'].get(at, ''), []
        n = n[1:-1] if n.startswith('N') else n
        while n:
            m = re.match(r'\d+', n)
            if not m:               # a template or the like
                return ''
            k = len(m[0]) + int(m[0])
            parts.append(n[len(m[0]):k])
            n = n[k:]
        return '::'.join(parts)

    def on_intr(self, u, no, _):
        self.trapped = True
        u.emu_stop()

    # -- one run
    def start(self, sig, r, turn):
        """Build the world, then the registers a call with this signature takes. A builder that follows a made-up number to memory that isn't
        there has made a world the game can't have: it is left out like one that got too big, and the unit goes on."""
        try:
            return self.begin(sig, r, turn)
        except uc.UcError as e:
            raise MemoryError('a builder met memory that is not there') from e

    def begin(self, sig, r, turn):
        w = self.world = World(self, r)
        w.turn, w.sig = turn, sig
        self.stage, self.staged = bytearray(0x20000), 0     # the heap, handed over in one piece when it's done
        there_from_the_start(w)
        for name, t, own in self.globals:
            at = self.g.addr[name]
            if t.endswith('*'):
                self.write(at, struct.pack('<Q', w.pointer(t, 1, maybe_null=own)))    # its own unit has to look
            elif at >= self.g.bss and not self.settled(t):
                w.fill(t, at, 1)
        for at in self.guards:      # of variables made at their first use: the start has mostly made them already
            if r.random() < 0.4:
                self.write(at, bytes(8))
        regs = Regs()
        scope = sig['cls']
        if scope and not sig['static']:
            regs.x.append(w.pointer(scope + '*', 0, maybe_null=False) + sig.get('adjust', 0))
        start, had = None, (0, 0)
        rules = self.rules.get(f'{scope}::{sig["name"]}' if scope else sig['name'], {})
        for t, field in zip(sig['params'], sig.get('names') or [''] * len(sig['params'])):
            start, was = None, start
            regs.placed(*had)
            had = len(regs.x), len(regs.d)
            if field in rules:
                regs.x.append(r.randint(*rules[field]))
                continue
            if t.endswith('*') and RANGE.search(field):
                if was and was[0] == t and RANGE.search(field)[1].lower() in ('last', 'end'):
                    regs.x.append(was[2])
                    continue
                if RANGE.search(field)[1].lower() in ('first', 'begin'):
                    start = t, *w.span(t, scope)
                    regs.x.append(start[1])
                    continue
            full = self.cxx.resolve(t, scope)
            vals = self.cxx.enums.get(full, ([],))[0]
            if len(vals) > 4 and r.random() < 0.9:      # every value gets its turn
                regs.x.append(vals[w.turn % len(vals)] & 0xFFFFFFFFFFFFFFFF)
            else:
                self.pass_value(regs, w, t, scope)
        regs.placed(*had)
        name = f"{scope}::{sig['name']}" if scope else sig['name']
        for x in (name + sig['type'], name):        # arguments that must fit together have a builder of their own
            if x in CALLS:
                self.filled.add('call ' + (x if dict.__contains__(CALLS, x) else CALLS.template(x)[0]))
                CALLS[x](w, regs.x, regs.d)
                break
        n = self.ret_kind(sig)
        self.result = 0, 0, '', ''
        if n[0] == 'sret':
            regs.x8 = w.alloc(n[1])
            self.result = regs.x8, n[1], strip_cv(sig['ret']), sig['cls']
            if self.out_in_x0(self.name):
                regs.x.insert(0, regs.x8)
        self.u.mem_write(HEAP, bytes(self.stage[:self.staged]))
        self.stage = None
        return regs

    def settled(self, t):
        """Whether a variable of this type keeps the value it has after the start: a constant without pointers."""
        if not re.search(r'(^|\s)const(\s|$)', t):
            return False
        t = strip_cv(t)         # flat() and size() keep their answers; a cache here would keep the whole emulator
        return not any(x == 'vptr' or strip_cv(x).endswith(('*', '&', ')')) for _, x, *_ in self.cxx.flat(t)) if self.cxx.size(t) else False

    def pass_value(self, regs, w, t, scope):
        s = strip_cv(t)
        if s.endswith(('*', '&')) or s.endswith(')'):
            a, given = w.pointer(t, 1, scope, maybe_null=not s.endswith('&')), w.__dict__.setdefault('given', set())
            if a and a in given and w.r.random() < 0.8:      # in a large world all arguments of a class would be one object, and mixing them up would show nowhere
                a = w.pointer(t, 1, scope, maybe_null=False, another=True)
            given.add(a)
            regs.x.append(a)
            return
        full = self.cxx.resolve(s, scope)
        if full in ('float', 'double'):
            regs.d.append(int.from_bytes(w.scalar(full), 'little'))
        elif full in SCALARS or full in self.cxx.enums:
            v = w.scalar(full)
            v = int.from_bytes(v, 'little', signed='unsigned' not in full and full not in ('bool', '_Bool'))
            regs.x.append(v & 0xFFFFFFFFFFFFFFFF)
        else:
            size = self.cxx.size(full)
            if not size:
                full = self.cxx.whole(s, scope)
                size = full and self.cxx.size(full)
            if not size:
                raise TypeError(f'{t} is not defined')
            a = w.alloc(size)
            w.fill(full, a, 1)
            data = self.read(a, size)
            trivial = self.cxx.trivial(full)
            n, real = self.cxx.floats(full)
            if trivial and n:
                regs.d += struct.unpack(f'<{n}{"Q" if real == "double" else "I"}', data)
            elif trivial and size <= 16:
                data += bytes(-len(data) % 8)
                if len(regs.x) < 8 < len(regs.x) + len(data) // 8:      # never split: the stack takes it whole
                    regs.x += [0] * (8 - len(regs.x))
                regs.x += struct.unpack(f'<{len(data) // 8}Q', data)
            else:
                regs.x.append(a)

    def out_in_x0(self, name):
        """Whether the place for the result comes as one more argument before the others, not in x8. The compiler does that with some
        functions of the file's own, which nobody else calls. Then x8 is written before anything reads it."""
        if (name, 'out') not in self.unused:
            self.unused[name, 'out'] = bool(FILES_OWN.match(name)) and name in self.g.addr and self.sets_x8(name)
        return self.unused[name, 'out']

    def sets_x8(self, name):
        at = self.g.addr[name]
        for i in MD.disasm(self.clean_img[at:at + 0x80], at):
            if i.mnemonic in ('bl', 'blr'):         # x8 doesn't outlive a call
                return True
            if i.mnemonic[0] == 'b' and i.mnemonic not in ('bic', 'bfi', 'bfxil') or i.mnemonic in ('ret', 'cbz', 'cbnz', 'tbz', 'tbnz'):
                return False
            if re.search(r'\b[xw]8\b', i.op_str):
                first, _, rest = i.op_str.partition(',')
                return first in ('x8', 'w8') and not i.mnemonic.startswith('st') and not re.search(r'\b[xw]8\b', rest)
        return False

    def ret_kind(self, sig):
        t = strip_cv(sig['ret'])
        if sig['ctor'] or t == 'void' or not t:
            return ('void', 0)
        full = t if t.endswith(('*', '&', ')')) else self.cxx.resolve(t, sig['cls'])
        if full.endswith(('*', '&', ')')):          # or a typedef of one
            return ('ptr', full)
        if full == 'float':
            return ('float', 1)
        if full == 'double':
            return ('double', 1)
        if full in SCALARS or full in self.cxx.enums:
            return ('int', self.cxx.size(full))
        size = self.cxx.size(full)
        if not size:
            full = self.cxx.whole(t, sig['cls'])
            size = full and self.cxx.size(full)
        if not size:
            raise TypeError(f'{t} is not defined')
        if self.cxx.trivial(full):
            n, real = self.cxx.floats(full)
            if n:
                return (real, n)
            if size <= 16:
                return ('int', size)
        return ('sret', size, full)

    def run(self, pc, regs, ours, seed):
        """One call, and then what it asked for at the program's end, on the state it left."""
        self.exits = []
        out = self.run_one(pc, regs, ours, seed)
        exits = self.exits if not out.err else []
        for k, (f, arg) in enumerate(reversed(exits)):
            for at, (_, now) in out.mem.items():
                self.write(at, now)
            last = Regs()
            last.x.append(arg)
            more = self.run_one(f, last, ours, f'{seed}:exit{k}')
            for at, (was, _) in out.mem.items():
                self.write(at, was)
            out.trace = out.trace + [('at exit', more.err, *more.trace)]
            for at, (was, now) in more.mem.items():
                out.mem[at] = out.mem.get(at, (was, 0))[0], now
        return out

    def run_one(self, pc, regs, ours, seed):
        u = self.u
        u.context_restore(self.ctx)
        u.mem_write(SP - 0x3000, bytes([self.junk]) * 0x3800)
        self.old, self.trace, self.tracking, self.blocks, self.gone, self.made = {}, [], True, 0, set(), {}
        self.handed = {}
        self.top = self.world.next
        world = self.world.state()
        for i, v in enumerate(regs.x[:8]):
            u.reg_write(X[i], v)
        stacked = [r[i] for r, i in regs.stack]
        if stacked:
            u.mem_write(SP, struct.pack(f'<{len(stacked)}Q', *stacked))
        for i, v in enumerate(regs.d[:8]):
            u.reg_write(Q[i], v)
        u.reg_write(X[8], regs.x8)
        u.reg_write(A.UC_ARM64_REG_SP, SP)
        u.reg_write(A.UC_ARM64_REG_X30, STOP)
        err = None
        try:
            calls = quiet = 0
            while calls < max(1000, self.limit // 20) and quiet < 20000:
                self.trapped = False
                u.emu_start(pc, STOP)
                if not self.trapped:
                    if u.reg_read(A.UC_ARM64_REG_PC) != STOP:
                        err = ENDLESS
                    break
                at = u.reg_read(A.UC_ARM64_REG_PC) - 4
                if at in self.forced:           # once: a loop has to end by itself
                    pc, was, wait = self.forced[at]
                    if at == self.watched and (not wait or wait > 1 << 20) and len(self.states) < 100:
                        self.states.append(self.state_now())
                    if not wait:
                        self.fired.add(at)
                    if wait:                    # not yet
                        self.forced[at] = pc, was, wait - 1
                        pc = self.branch(at, struct.unpack('<I', was)[0])
                    else:
                        self.patch(at, was)
                    continue
                known = self.constant(at)
                if known is not None:           # nothing to make up; the other version may have it built in
                    quiet += 1
                    u.reg_write(X[0], known)
                    pc = u.reg_read(A.UC_ARM64_REG_X30)
                    if pc == STOP:
                        break
                    continue
                nothing = not u.reg_read(X[0]) and (self.their_entry.get(at) or self.ours_entry.get(at) or '').startswith(FREE)
                if nothing or self.plain_library(at):   # sorting a list of names takes thousands of them, and a copy may be made without
                    quiet += 1
                else:
                    calls += 1
                self.stand_in(at, random.Random(f'{seed}:{calls - 1}'))
                if self.putting_back:
                    self.put_back(random.Random(f'{seed}:back:{calls}'))
                pc = u.reg_read(A.UC_ARM64_REG_X30)
                if pc == STOP:
                    break
            else:
                err = 'too many calls'
        except uc.UcError as e:
            err = str(e)
        except (MemoryError, TypeError, struct.error) as e:
            err = f'stand-in: {e}'
        out = Out()
        out.err, out.trace, out.gone, out.made, out.handed = err, self.trace, self.gone, self.made, self.handed
        out.x = u.reg_read(X[0]), u.reg_read(X[1])
        out.d = [u.reg_read(Q[i]) & 0xFFFFFFFFFFFFFFFF for i in range(4)]
        out.pointee = None
        out.mem = {}
        for page, was in self.old.items():
            now = self.read(page, PAGE)
            if now != was:
                for i, (x, y) in enumerate(zip(memoryview(was).cast('Q'), memoryview(now).cast('Q'))) if not err else ():
                    if x != y:
                        out.mem[page + 8 * i] = was[8 * i:8 * i + 8], now[8 * i:8 * i + 8]
                u.mem_write(page, was)
        self.tracking = False
        # what the stand-ins made up during this run must not be there for the other version's
        self.world.__dict__ = dict(world, odd=self.world.odd)
        return out

    def state_now(self):
        """In the middle of a run: how many calls there were, and what is in memory outside the stack that was not before."""
        out = {}
        for page, was in self.old.items():
            if page >= HEAP or page < len(self.img):
                now = self.read(page, PAGE)
                if now != was:
                    out.update((page + 8 * i, y) for i, (x, y) in enumerate(zip(memoryview(was).cast('Q'), memoryview(now).cast('Q'))) if x != y)
        return len(self.trace), out

    def way_off(self, a, b):
        """How far two such states are from the same point of a run: calls first, then places in memory."""
        return abs(a[0] - b[0]), sum((at >= HEAP or self.g.named(at)) and a[1].get(at) != b[1].get(at) and
                                     (at not in a[1] or at not in b[1] or self.normal(a[1][at]) != self.normal(b[1][at])) for at in a[1].keys() | b[1].keys())

    def put_back(self, r):
        """As if the function just called had changed something that was written before: the old value again, or a small number."""
        words = []
        for page, was in sorted(self.old.items()):
            if HEAP <= page < self.top:
                now = self.read(page, PAGE)
                if now != was:
                    words += [(page + 4 * i, was[4 * i:4 * i + 4]) for i, (x, y) in enumerate(zip(memoryview(was).cast('I'), memoryview(now).cast('I')))
                              if x != y and page + 4 * i < self.top]
        if words and r.randrange(3):
            at, value = r.choice(words)
            self.u.mem_write(at, value if r.randrange(3) else struct.pack('<i', r.randrange(1, 4)))

    def constant(self, at):
        """What a function returns that does nothing but return a number, or None for any other."""
        if at not in self.constants:
            there = self.g.addr.get(self.ours_entry.get(at)) if OURS <= at else at
            first, second = struct.unpack_from('<II', self.clean_img, there) if there and 0 <= there <= len(self.clean_img) - 8 else (0, 0)
            value = 0 if first == 0x2A1F03E0 else (first >> 5 & 0xFFFF) << 16 * (first >> 21 & 1) if first & 0xFFC0001F == 0x52800000 else None
            self.constants[at] = value if second == 0xD65F03C0 else None
        return self.constants[at]

    def plain_library(self, at):
        """A call of the C library for which nothing is made up."""
        if not STUBS <= at < STUBS + 4 * len(self.stubs):
            return False
        name = self.stubs[(at - STUBS) // 4][0]
        return any(name in x for x in (LIBC_READ, LIBC_WRITE, MATH1, MATH2, DOUBLES)) or name.startswith('__cxa_guard')

    def stand_in(self, at, r):
        u = self.u
        if STUBS + 4 * len(self.stubs) <= at < STUBS + STUBS_SIZE:
            raise TypeError('call into a virtual table')
        if STUBS <= at < STUBS + STUBS_SIZE:
            name, sig = self.stubs[(at - STUBS) // 4]
        else:
            name = self.their_entry.get(at) or self.ours_entry.get(at)
            if at in self.ours_entry:
                name = self.g.entry[self.g.addr[name]]
            sig = None
        if name is None:
            raise TypeError(f'trap at {at:#x}')
        x = [u.reg_read(X[i]) for i in range(8)]
        ret = None
        if name.startswith(ALLOC):
            size = x[0] & 0xFFFFFFFF
            if size > 0x100000 and size not in LARGE:       # a thread's stack is the largest other than those
                raise MemoryError
            self.trace.append(('alloc', size))
            ret = self.world.alloc(size)
            self.made[ret] = size
        elif name.startswith(POOLED):
            size = x[0] & 0xFFFFFFFF
            if size > 0x100000:
                raise MemoryError
            self.trace.append(('alloc pooled', size, x[1] & 1, x[2] & 0xFFFFFFFF, x[3] != 0))
            room = size + 15 & ~15 if x[3] else size        # a caller that asks may use all of the pool's piece
            ret = self.world.alloc(room)
            self.made[ret] = room
            if x[3]:
                u.mem_write(x[3], struct.pack('<i', room))
            if x[1] & 1:
                u.mem_write(ret, bytes(room))
        elif name.startswith(FREE):
            if x[0]:
                self.trace.append(('free', self.normal(x[0])))
                self.gone.add((x[0], self.world.sizes.get(x[0], 0)))
        elif name in LIBC_WRITE or name.startswith('__cxa_guard'):
            self.libc_write(name, x)
            ret = x[0] if not name.startswith('__cxa_guard') else int(self.read(x[0], 1)[0] == 0)
        elif name == '__cxa_atexit':
            self.trace.append((name, self.normal(x[1])))
            self.exits.append((x[0], x[1]))
            ret = 0
        elif name in LIBC_READ:
            ret = self.libc_read(name, x) & 0xFFFFFFFFFFFFFFFF
        elif name in MATH1 or name in MATH2:
            a = [struct.unpack('<f', struct.pack('<I', u.reg_read(Q[i]) & 0xFFFFFFFF))[0] for i in range(2)]
            try:
                v = MATH1[name](a[0]) if name in MATH1 else MATH2[name](*a)
            except (ValueError, ZeroDivisionError):
                v = math.nan
            except OverflowError:
                v = math.inf
            u.reg_write(Q[0], float_math(name, v, a[0]))
        elif name in DOUBLES or name == 'modf':
            a = [struct.unpack('<d', struct.pack('<Q', u.reg_read(Q[i]) & 0xFFFFFFFFFFFFFFFF))[0] for i in range(2)]
            try:
                if name == 'modf':
                    v, whole = math.modf(a[0])
                    self.write(x[0], struct.pack('<d', whole))
                else:
                    v = DOUBLES[name](*a[:2 if name in ('pow', 'atan2', 'fmod') else 1])
            except (ValueError, ZeroDivisionError):
                v = math.nan
            except OverflowError:
                v = math.inf
            u.reg_write(Q[0], int.from_bytes(struct.pack('<d', v), 'little'))
        elif name in ('_ZN2nn2os11YieldThreadEv', '_ZN2nn2os11SleepThreadENS_8TimeSpanE') and not self.mocked:
            self.world.others()
        elif name in SYSTEM and not self.mocked:         # nobody else runs here
            self.trace.append((name, *([self.normal(x[0])] if name.endswith(('TypeE', 'Ebi')) else [])))
            u.reg_write(X[0], SYSTEM[name] or 0)
        elif STUBS <= at and not name.startswith(('virtual:', 'fn:')) and not self.mocked:
            raise TypeError(f'{name} is imported')
        else:
            self.mock(name, sig or self.sig_of(name), x, r)
            return
        if ret is not None:
            u.reg_write(X[0], ret)

    def sig_of(self, name):
        if name.startswith('_GLOBAL__sub_I_'):          # sets up a file's global objects; it has no declaration
            return dict(name=name, kind='FunctionDecl', ret='void', type='()', params=[], names=[], virtual=False, static=True, ctor=False, cls='')
        thunk = re.match(r'_ZThn(\d+)_(.*)', name)     # the same function, called through a later base's table
        if thunk:
            sig = self.sig_of('_Z' + thunk[2])
            return sig and dict(sig, adjust=int(thunk[1]))
        for n in self.g.names[self.g.addr[name]] if name in self.g.addr else [name]:
            for alt in (n, n.replace('C2E', 'C1E'), n.replace('C2I', 'C1I'), n.replace('D2Ev', 'D1Ev'), n.replace('D0Ev', 'D1Ev')):
                if alt in self.cxx.fns:
                    return self.cxx.fns[alt]
        if re.search(r'D[012]Ev$', name):       # clang lists no destructor for a template's class nobody named one of
            cls = self.cxx.canon(readable().get(name, '').rpartition('::~')[0])
            if cls in self.cxx.records:
                return dict(name='~', kind='CXXDestructorDecl', ret='void', type='()', params=[], names=[], virtual=True,
                            static=False, ctor=True, cls=cls)
        return None

    def unread(self, name, reg, real=False):
        """Whether a function of the game never looks at an argument: a compiler that sees that may leave anything in its register."""
        if reg >= 8:                # on the stack: only a file that has the function itself may know, and leave anything there
            return name in self.g.addr and self.g.addr[name] in self.ours_at
        if (name, reg, real) not in self.unused:
            self.unused[name, reg, real] = name in self.g.addr and not self.looks_at(self.g.addr[name], reg, real, self.goes_out(name, reg, real))
        return self.unused[name, reg, real]

    def goes_out(self, name, reg, real=False):
        """Whether a function's result is in the register an argument came in: one that is only handed back isn't read, but it counts."""
        sig = self.sig_of(name)
        if not sig:
            return not reg
        kind, n = self.ret_kind(sig)[:2]
        return reg < n if real and kind in ('float', 'double') else not real and (
            not reg if kind == 'ptr' else kind == 'int' and reg < (2 if n > 8 else 1))

    def looks_at(self, start, reg, real=False, back=False):
        its = {f'{c}{reg}' for c in ('vqdshb' if real else 'xw')}
        end = start + self.g.size[self.g.entry[start]] if start in self.g.entry else 0
        todo, seen = [start], set()
        while todo:
            at = todo.pop()
            while at not in seen:
                seen.add(at)
                x = next(DETAIL.disasm(self.clean_img[at:at + 4], at), None) if start <= at < end else None
                if x is None or x.mnemonic in ('br', 'blr', 'svc'):
                    return True                         # who knows
                m, last = x.mnemonic, x.op_str.split('#')[-1]
                if m in ('bl', 'b') and not start <= int(last, 16) < end:       # does the other one take it?
                    sig = self.sig_of(self.g.entry.get(int(last, 16), ''))
                    if real:                                                # numbers can come in structures too
                        if not sig or sig['params'] and any(not strip_cv(t).endswith(('*', '&')) and strip_cv(t) not in SCALARS.keys() - {'float', 'double'} and
                                                                 self.cxx.resolve(t, sig['cls']) not in self.cxx.enums
                                                                 for t in sig['params']):
                            return True
                        break
                    if not sig or reg <= sum(strip_cv(t) not in ('float', 'double') for t in sig['params']) or any(not strip_cv(t).endswith(('*', '&')) and strip_cv(t) not in SCALARS
                                                                   for t in sig['params']):
                        return True
                    break
                read, wrote = x.regs_access()
                if its & {x.reg_name(r) for r in read}:
                    return True
                if m == 'ret' and back:
                    return True
                if m == 'ret' or its & {x.reg_name(r) for r in wrote}:
                    break
                if m == 'b' or m[:2] in ('b.', 'cb', 'tb'):
                    todo.append(int(last, 16))
                    if m == 'b':
                        break
                at += 4
        return False

    def from_stack(self, sig, s, x, d, xi, di, slots, sp):
        """What no longer fits in the registers is on the stack: put at the end of the lists for the next argument, a type s."""
        full = '' if s.endswith(('*', '&', ')')) else self.cxx.resolve(s, sig['cls'])
        size = self.cxx.size(full) or 8 if full else 8
        plain = not full or full in SCALARS or full in self.cxx.enums
        n, real = (1, full) if full in ('float', 'double') else (0, '') if plain or not self.cxx.trivial(full) else self.cxx.floats(full)
        if n:
            if di + n > 8:
                one = 8 if real == 'double' else 4
                held = self.read(sp + 8 * slots, n * one)
                d[8:] = [0] * (max(di, 8) - 8)
                di = max(di, 8)
                d += [int.from_bytes(held[one * i:one * i + one], 'little') for i in range(n)]
                slots += (n * one + 7) // 8
        else:
            many = 2 if not plain and self.cxx.trivial(full) and 8 < size <= 16 else 1
            if xi + many > 8:
                xi = max(xi, 8)
                x[8:] = [0] * (xi - 8)
                x += struct.unpack(f'<{many}Q', self.read(sp + 8 * slots, 8 * many))
                slots += many
        return xi, di, slots

    def mock(self, name, sig, x, r):
        """Log a call and make up its result."""
        u = self.u
        r.ties = 0
        w = self.world
        w.r = r
        if sig is None:
            self.trace.append((name, '?'))
            u.reg_write(X[0], r.choice([0, 1, w.pointer('int*', 1, maybe_null=False)]))
            for q in Q[:4]:                 # it may return a small structure of floats
                u.reg_write(q, f32(w.float()))
            return
        d = [u.reg_read(Q[i]) & 0xFFFFFFFFFFFFFFFF for i in range(8)]
        kind, out = self.ret_kind(sig), u.reg_read(X[8])
        xi, di, args, outs = 0, 0, [], []
        if kind[0] == 'sret' and self.out_in_x0(name):
            out, xi = x[0], 1
        params = list(sig['params'])
        if sig['cls'] and not sig['static']:
            params.insert(0, sig['cls'] + ('*' if sig['ctor'] or not sig['type'].rstrip().endswith('const') else ' const*'))
        x, slots, at_sp = list(x), 0, u.reg_read(A.UC_ARM64_REG_SP)
        for i, t in enumerate(params):
            s = strip_cv(t)
            xi, di, slots = self.from_stack(sig, s, x, d, xi, di, slots, at_sp)
            if s.endswith(('*', '&')) or s.endswith(')'):
                given = s.endswith('&&')
                full = (self.cxx.resolve if s[-1] == ')' else self.cxx.pointed)(s[:-2] if given else s[:-1], sig['cls'])
                if self.made and STACK <= x[xi] < STACK + STACK_SIZE and self.cxx.size(full):       # what its new blocks hold
                    for off, p, bits, _, own in self.cxx.flat(full):
                        if not bits and strip_cv(p).endswith('*'):
                            self.handed[int.from_bytes(self.read(x[xi] + off, 8), 'little')] = strip_cv(strip_cv(p)[:-1]), own
                if self.unread(name, xi):
                    args.append('unused')
                elif i == 0 and '(lambda at' in full and not self.cxx.flat(full):        # nobody needs the object of one that keeps nothing
                    args.append('empty')
                elif i == 0 and sig['ctor'] and sig['kind'] == 'CXXConstructorDecl' or \
                        STACK <= x[xi] < STACK + STACK_SIZE and not CONST.match(re.sub(r'<.*>', '<>', t.rstrip('&* '), flags=re.S)):
                    outs.append((x[xi], full))
                    args.append(self.normal(x[xi], full) if given else 'out' if STACK <= x[xi] < STACK + STACK_SIZE else self.normal(x[xi]))
                else:
                    args.append(self.normal(x[xi], full))
                xi += 1
                continue
            full = self.cxx.resolve(s, sig['cls'])
            size = self.cxx.size(full) or 8
            n, real = (1, full) if full in ('float', 'double') else self.cxx.floats(full) if \
                self.cxx.trivial(full) else (0, '')
            if n:
                m = 0xFFFFFFFFFFFFFFFF if real == 'double' else 0xFFFFFFFF
                args.append(tuple('unused' if self.unread(name, i, True) else 'nan' if m == 0xFFFFFFFF and isnan(d[i] & m) else d[i] & m
                                  for i in range(di, min(di + n, len(d)))))
                di += n
            elif full in SCALARS or full in self.cxx.enums:
                args.append('unused' if self.unread(name, xi) else x[xi] & (1 << 8 * size) - 1)
                xi += 1
            elif self.cxx.size(full) and not self.cxx.flat(full):       # a tag: whatever is in its register
                args.append('empty')
                xi += 1
            elif self.cxx.trivial(full) and size <= 16:
                args.append(self.in_registers(name, x, xi, full, size))
                xi += 1 + (size > 8)
            else:
                args.append(self.normal(x[xi], full))
                xi += 1
        self.trace.append((name, *args))
        if name in WAITS:
            w.others()
        for at, full in outs:
            size = self.cxx.size(full) or 0
            for k in range(ROOTS.get(name, 1)):
                self.write(at + k * size, bytes(size))              # padding too, or it's what each version had there
                w.fill(full, at + k * size, 3)
        for i in range(1, 8):       # a call leaves nothing useful behind in these
            u.reg_write(X[i], 0xDEAD0000 + i)
        if kind[0] == 'ptr':
            u.reg_write(X[0], w.pointer(sig['ret'], 2, sig['cls'], maybe_null=not kind[1].endswith('&'), returned=True))
        elif kind[0] in ('float', 'double'):
            for i in range(kind[1]):
                u.reg_write(Q[i], int.from_bytes(w.scalar(kind[0]), 'little'))
        elif kind[0] == 'int':
            t = self.cxx.resolve(sig['ret'], sig['cls'])
            if t in SCALARS or t in self.cxx.enums:
                v = int.from_bytes(w.scalar(t), 'little')
                u.reg_write(X[0], v % (AT_MOST[name] + 1) if name in AT_MOST else v)
            else:
                a = w.alloc(16)
                w.fill(t, a, 3)
                u.reg_write(X[0], int.from_bytes(self.read(a, 8), 'little'))
                u.reg_write(X[1], int.from_bytes(self.read(a + 8, 8), 'little'))
        elif kind[0] == 'sret':
            self.write(out, bytes(kind[1]))
            w.fill(kind[2], out, 3)

    def libc_write(self, name, x):
        if name == '__cxa_guard_release':
            self.write(x[0], b'\1')
        elif name == 'memset':
            if x[2] > 0x100000 and x[2] not in LARGE:
                raise MemoryError
            self.write(x[0], bytes([x[1] & 0xFF]) * x[2])
        elif name in ('memcpy', 'memmove'):
            if x[2] > 0x100000 and x[2] not in LARGE:
                raise MemoryError
            self.write(x[0], self.read(x[1], x[2]))
        elif name == 'strcpy':
            self.write(x[0], self.cstr(x[1]) + b'\0')
        elif name == 'strncpy':
            if x[2] > 0x10000:
                raise MemoryError
            self.write(x[0], self.cstr(x[1])[:x[2]].ljust(x[2], b'\0'))

    def cstr(self, a):
        out = b''
        while b'\0' not in out and len(out) < 0x1000:
            out += self.read(a + len(out), 16)
        return out.split(b'\0')[0]

    def libc_read(self, name, x):
        if name == 'strlen':
            return len(self.cstr(x[0]))
        if name in ('isspace', 'isprint', 'toupper'):
            c = x[0] & 0xFFFFFFFF
            return {'isspace': int(c == 32 or 9 <= c <= 13), 'isprint': int(32 <= c < 127),
                    'toupper': c - 32 if 97 <= c <= 122 else c}[name]
        if name == 'sscanf':
            n, found = scan(self.cstr(x[0]), self.cstr(x[1]))
            if len(found) > 6:
                raise TypeError('sscanf with pointers on the stack')
            for at, value in zip(x[2:], found):
                self.write(at, value)
            return n
        if name in ('strchr', 'strrchr', 'strstr'):
            text = self.cstr(x[0]) + b'\0' * (name != 'strstr')
            what = self.cstr(x[1]) if name == 'strstr' else bytes([x[1] & 0xFF])
            i = text.rfind(what) if name == 'strrchr' else text.find(what)
            return x[0] + i if i >= 0 else 0
        if name == 'memcmp':
            a, b = self.read(x[0], min(x[2], 0x10000)), self.read(x[1], min(x[2], 0x10000))
        else:
            a, b = self.cstr(x[0]) + b'\0', self.cstr(x[1]) + b'\0'
            if name == 'strncmp':
                a, b = a[:x[2]], b[:x[2]]
        return (a > b) - (a < b)

    def optionals(self, cls):
        """Where the optional objects in a class begin and where they say whether they hold something."""
        known = self.cxx.__dict__.setdefault('optional_in', {})
        if cls not in known:
            out = known[cls] = []
            for off, _, _, field, owner in self.cxx.flat(cls):
                if field == 'mValid' and (owner or '').startswith('rstl::optional_object<'):
                    out.append((off - next(o for o, _, _, f, w in reversed(self.cxx.flat(owner)) if f == 'mValid'), off))
        return known[cls]

    def tag_of(self, owner, field, off):
        """Where the tag of the union begins that a field at a place belongs to, or None: (place, size, the member each value stands for)."""
        if owner not in TAGGED:
            return None
        cls, tag, members = TAGGED[owner]
        union = next(o for o, t, _ in self.cxx.inside[cls] if t == owner)
        at = off - self.cxx.members[owner][field] - union + self.cxx.members[cls][tag]
        return at, next(self.cxx.size(t, own) for _, t, _, f, own in self.cxx.flat(cls) if f == tag), members

    def fields(self, cls, read):
        """Where a class's fields are and what they hold, in a form both versions share; read(offset, size) gives the bytes."""
        empty = [(low, at) for low, at in self.optionals(cls) if not read(at, 1)[0]]
        for off, t, bits, field, owner in self.cxx.flat(cls):
            tag = self.tag_of(owner, field, off)
            if tag and tag[2].get(int.from_bytes(read(*tag[:2]), 'little'), field) != field:
                continue
            n = self.cxx.size(t, owner) if t != 'vptr' else 8
            if bits or not n or n > 16 or any(low <= off < at for low, at in empty):    # nobody may look at a value that isn't there
                continue
            val = int.from_bytes(read(off, n), 'little')
            if t == 'float' and isnan(val):
                val = 'nan'
            elif n == 8 and (t == 'vptr' or strip_cv(t).endswith(('*', '&', ')')) or OURS <= val < OURS + OURS_MAX or
                             STACK <= val < STACK + STACK_SIZE):
                static = OURS <= val < OURS + OURS_MAX or 0 < val < len(self.clean_img)
                val = ('text', self.cstr(val)) if static and strip_cv(t).replace(' ', '') == 'char*' else self.normal(val)
            yield off, val

    def in_registers(self, name, x, xi, cls, size):
        """What a small class handed over in one or two registers holds, without what the function never looks at."""
        words = [x[i] if i < len(x) and not self.unread(name, i) else None for i in range(xi, xi + 1 + (size > 8))]
        if any(bits for _, _, bits, *_ in self.cxx.flat(cls)):
            return tuple('unused' if w is None else w & (1 << 8 * min(size - 8 * i, 8)) - 1 for i, w in enumerate(words))
        raw = struct.pack('<QQ', *[w or 0 for w in words], *[0] * (2 - len(words)))
        return tuple('unused' if words[off // 8] is None else val for off, val in self.fields(cls, lambda off, n: raw[off:off + n]))

    def normal(self, v, pointee=None):
        """An address in a form both versions share: ours by the game's name, the stack by what is there."""
        if STACK <= v < STACK + STACK_SIZE:
            if pointee is None or not self.cxx.size(pointee):
                return 'stack'
            return tuple(val for _, val in self.fields(pointee, lambda off, n: self.read(v + off, n)))
        if pointee == 'char' and (OURS <= v < OURS + OURS_MAX or 0 < v < len(self.clean_img)):
            return 'text', self.cstr(v)
        if pointee == 'char16_t' and (OURS <= v < OURS + OURS_MAX or 0 < v < len(self.clean_img)):
            out = b''
            while len(out) < 0x1000 and not any(out[i:i + 2] == b'\0\0' for i in range(max(0, len(out) - 32), len(out), 2)):
                out += self.read(v + len(out), 32)
            return 'text', out.decode('utf-16-le', 'replace').split('\0')[0]
        if OURS <= v < OURS + OURS_MAX:
            n = self.obj.name_at(v)
            if n in self.g.addr:
                return self.g.addr[n]
            return self.whole(v, pointee) or self.content(self.clean_our, v - OURS)
        if 0 < v < len(self.clean_img) and v not in self.g.names:
            return self.whole(v, pointee) or self.content(self.clean_img, v)
        return v

    def whole(self, v, pointee):
        """All fields of a variable without a name, when its type is known and more than a number."""
        size = pointee and pointee not in CHARS and self.cxx.size(pointee) or 0
        if size <= 8 or v & 3 or not self.cxx.flat(pointee):
            return None
        img, at = (self.clean_our, v - OURS) if v >= OURS else (self.clean_img, v)
        return ('data', *(val for _, val in self.fields(pointee, lambda off, n: img[at + off:at + off + n]))) if at + size <= len(img) else None

    def same_text(self, game, ours):
        """Whether both point to equal texts among the unnamed data: ours is known to be one by its section."""
        if not self.obj.is_text(ours) or not 0 < game < len(self.clean_img) or game in self.g.names:
            return False
        end = self.clean_our.index(b'\0', ours - OURS) + 1 - (ours - OURS)
        return self.clean_img[game:game + end] == self.clean_our[ours - OURS:ours - OURS + end]

    @staticmethod
    def content(img, at):
        s = img[at:at + 64].split(b'\0')[0]
        return 'text:' + s.decode('latin1') if s and all(32 <= c < 127 or c == 10 for c in s) else \
            'data:' + img[at:at + 8].hex()

    # -- comparison
    def same_place(self, a, b, sig):
        """Whether two returned pointers lead to the same; of unnamed data only as much counts as their type has."""
        x, y = a, b
        a, b = self.normal(a), self.normal(b)
        if strip_cv(sig['ret']) == 'char*' and 'const' in sig['ret'] and self.same_text(x, y):
            return True
        if a == b or not (isinstance(a, str) and isinstance(b, str) and 0 < x < len(self.clean_img) and OURS <= y < OURS + OURS_MAX):
            return a == b
        to = self.cxx.resolve(strip_cv(sig['ret'])[:-1], sig['cls'])
        n = self.cxx.size(to) or 8
        if n < 8:
            return to not in CHARS and self.clean_img[x:x + n] == self.clean_our[y - OURS:y - OURS + n]
        words = [struct.unpack_from(f'<{n // 8}Q', img, at) for img, at in ((self.clean_img, x), (self.clean_our, y - OURS))]
        return all(p == q or self.normal(p) == self.normal(q) or self.same_text(p, q) for p, q in zip(*words))

    def judge(self, sig, a, b, again):
        """differ(), but without what the game itself leaves to chance: a structure's padding, copied from a place on the stack that nobody wrote
        since the function began. again() runs the game's version once more, with something else there: what is different then meant nothing."""
        d = self.differ(sig, a, b)
        if d and d.startswith('memory'):
            self.junk = 0xA5
            try:
                c = again()
            finally:
                self.junk = 0
            if not c.err and c.trace == a.trace and c.x == a.x and c.d == a.d:
                loose = self.loose = {}
                for at in set(a.mem) | set(c.mem):
                    was = (a.mem.get(at) or c.mem.get(at))[0]
                    x, y = a.mem.get(at, (0, was))[1], c.mem.get(at, (0, was))[1]
                    if x != y:
                        loose[at] = bytes(255 * (p == q) for p, q in zip(x, y))
                if self.loose:
                    d = self.differ(sig, a, b)
                    self.loose = {}
        return d

    def differ(self, sig, a, b):
        kind = self.ret_kind(sig)
        for i, (x, y) in enumerate(zip(a.trace, b.trace)):
            if x != y:
                return f'call {i}: game {short(x)}, ours {short(y)}'
        if len(a.trace) != len(b.trace):
            longer = a.trace if len(a.trace) > len(b.trace) else b.trace
            return (f'{"game" if longer is a.trace else "ours"} also calls '
                    f'{short(longer[min(len(a.trace), len(b.trace))])}')
        if kind[0] == 'float':
            for i in range(kind[1]):
                x, y = a.d[i] & 0xFFFFFFFF, b.d[i] & 0xFFFFFFFF
                if x != y and not (isnan(x) and isnan(y)):
                    return f'returned s{i} {x:#x} / {y:#x}'
        elif kind[0] == 'double':
            for i in range(kind[1]):
                if a.d[i] != b.d[i]:
                    return f'returned d{i} {a.d[i]:#x} / {b.d[i]:#x}'
        elif kind[0] == 'int' and not self.both_empty(sig, a.x[0], b.x[0]):
            for i in range((kind[1] + 7) // 8):
                m = (1 << 8 * min(8, kind[1] - 8 * i)) - 1
                if a.x[i] & m != b.x[i] & m and self.normal(a.x[i]) != self.normal(b.x[i]):
                    return f'returned x{i} {a.x[i] & m:#x} / {b.x[i] & m:#x}'
        elif kind[0] == 'ptr' and not self.same_place(a.x[0], b.x[0], sig):
            return f'returned pointer {self.normal(a.x[0])} / {self.normal(b.x[0])}'
        gone = a.gone & b.gone                      # what both gave back, nobody looks at
        for at in sorted(set(a.mem) | set(b.mem)):
            if OURS <= at < OURS + OURS_MAX or at >= STOP or at < len(self.img) and not self.g.named(at):
                continue        # unnamed statics live elsewhere in our object
            if at in self.dead or any(lo <= at < lo + size for lo, size in gone):
                continue
            was = (a.mem.get(at) or b.mem.get(at))[0]
            x, y = a.mem.get(at, (0, was))[1], b.mem.get(at, (0, was))[1]
            if at in self.loose:
                x, y = (bytes(c & m for c, m in zip(v, self.loose[at])) for v in (x, y))
            if x == y:
                continue
            p, q = (int.from_bytes(v, 'little') for v in (x, y))
            if self.normal(p) == self.normal(q) or self.same_text(p, q):
                continue
            for h in (0, 4):
                if at + h in self.dead or at + h - 4 in self.dead:
                    continue
                p, q = (int.from_bytes(v[h:h + 4], 'little') for v in (x, y))
                if h and p != q and HEAP <= at < HEAP + HEAP_SIZE:      # a pointer that a packed class holds across two cells
                    then = (a.mem.get(at + 8) or b.mem.get(at + 8) or [self.read(at + 8, 8)])[0]
                    p8, q8 = (int.from_bytes(v[4:] + m.get(at + 8, (0, then))[1][:4], 'little') for v, m in ((x, a.mem), (y, b.mem)))
                    if self.normal(p8) == self.normal(q8) or self.same_text(p8, q8):
                        continue
                if p != q and not (isnan(p) and isnan(q) and not self.whole_number(at + h, a)) and (p ^ q) & self.named_bits(at + h, a) & self.padded(at + h, a):
                    return f'memory {self.where(at + h)} game {p:#x}, ours {q:#x}'
        return None

    def whole_number(self, at, run):
        """Whether the 4 bytes there belong to whole numbers or enums by the declared type: -1 and -2 look like NaN, too. False when the type isn't known."""
        self.kinds = None
        for full, all_ in self.world.objects.items():
            size = self.cxx.size(full) or 0
            for o in all_:
                if o <= at < o + size:
                    self.kinds = [(k, own) for off, k, _, _, own in self.cxx.flat(full) if off < at - o + 4 and at - o < off + (self.cxx.size(k, own) or 8)]
                    break
        if self.kinds is None:
            self.named_bits(at, run)                    # a new block: bits_of_item says what is there
        return bool(self.kinds) and all(WHOLE.fullmatch(k) or self.cxx.resolve(k, own) in self.cxx.enums or WHOLE.fullmatch(self.cxx.resolve(k, own) or '') for k, own in self.kinds)

    def tables_in(self, full):
        """Where an object, or what its optional members hold, has pointers to virtual tables."""
        out = [x[0] for x in self.cxx.flat(full) if x[1] == 'vptr']
        for off, t, _, _, owner in self.with_rooms(full):
            m = ROOM.match(owner) if 'char[' in t else None
            if m and self.cxx.size(m[1] or m[2]):
                out += [off + x[0] for x in self.cxx.flat(m[1] or m[2]) if x[1] == 'vptr']
        return out

    def both_empty(self, sig, x, y):
        """Whether two results are optional objects without a value: what is in the place for one doesn't matter."""
        full = self.cxx.resolve(strip_cv(sig['ret']), sig['cls'])
        if full in EMPTY:
            return x & 0xFF == y & 0xFF == EMPTY[full]
        at = [o for o, _, _, field, _ in self.cxx.flat(full) if field == 'mValid'] if full.startswith('rstl::optional_object<') else []
        return at and at[0] < 8 and not (x | y) >> 8 * at[0] & 0xFF

    def with_rooms(self, full):
        """The fields of a class, and behind them those of the objects that have their place in raw storage."""
        if full not in self.rooms:
            out = list(self.cxx.flat(full))
            for off, t, _, _, owner in out[:]:
                m = ROOM.match(owner) if t.startswith('char[') else None
                item = m and (m[1] or m[2])
                for at in range(off, off + int(t[5:-1]), self.cxx.size(item)) if m and self.cxx.size(item) else ():
                    out += [(at + o, *x) for o, *x in self.cxx.flat(item)]
            self.rooms[full] = out
        return self.rooms[full]

    def named_bits(self, at, run):
        """Which of the 32 bits at a place in a new block have a name, when a known object's pointer says what it holds.
        The others, padding and the unused end of bit fields, are whatever was in a register before. The same for the object it returns."""
        out, size, item, owner = self.result
        if out <= at < out + size and self.cxx.size(item, owner):       # the object it returns
            return self.bits_of_item(at, out, item, owner, run)
        for name, t, _ in self.globals if at < len(self.img) else ():       # a variable of the game with a type we know
            start = self.g.addr[name]
            if start <= at < start + (self.cxx.size(t) or 0):
                for off, kind, _, _, owner in self.with_rooms(t):
                    m = ROOM.match(owner) if kind.startswith('char[') else None
                    if m and self.cxx.size(m[1] or m[2]) and start + off <= at < start + off + int(kind[5:-1]):
                        return self.bits_of_item(at, start + off, m[1] or m[2], '', run)
                return self.bits_of_item(at, start, t, '', run)
        node = self.node_at(at, run) or self.queued_at(at, run)
        if node:
            return self.bits_of_item(at, *node, run)
        best = 0, None, ''              # the pointer stored in this run that is closest below: heap or arena, a block is new
        for block, (item, owner) in run.handed.items():
            if best[0] < block <= at < block + run.made.get(block, 0):
                best = block, item, owner
        for full, all_ in self.world.objects.items():
            for off, t, bits, field, owner in self.with_rooms(full):
                m = ROOM.match(owner) if t.startswith('char[') else None
                for o in all_ if m and self.cxx.size(m[1] or m[2]) else ():
                    if o + off <= at < o + off + int(t[5:-1]):
                        return self.bits_of_item(at, o + off, m[1] or m[2], '', run)
                item = strip_cv(strip_cv(t)[:-1]) if strip_cv(t).endswith('*') else ''
                for o in all_ if item and self.cxx.size(item, owner) else ():
                    block = int.from_bytes(run.mem.get(o + off, (0, b''))[1], 'little')
                    if best[0] < block <= at < block + run.made.get(block, 0x400):
                        best = block, item, owner
                    if block not in run.made and field == 'mItems' and o + off - 8 in run.mem:
                        had, room, now = (*struct.unpack('<ii', run.mem[o + off - 8][0]), struct.unpack('<i', run.mem[o + off - 8][1][:4])[0])
                        long, there = self.cxx.size(item, owner), int.from_bytes((run.mem.get(o + off) or (0, self.read(o + off, 8)))[1], 'little')
                        if 0 <= had < now <= room and there <= at < there + now * long:    # an element added in the room it had, and those behind it moved
                            return self.bits_of_item(at, there, item, owner, run)
                    if block not in run.made and field == 'mItems' and self.cxx.flat(item, owner):
                        room, block = struct.unpack('<4xiQ', b''.join((run.mem.get(x) or (0, self.read(x, 8)))[1] for x in (o + off - 8, o + off)))
                        if block <= at < block + room * self.cxx.size(item, owner):     # a vector's block that was there before
                            return self.bits_of_item(at, block, item, owner, run)
        return self.bits_of_item(at, *best, run) if best[0] else 0xFFFFFFFF

    def node_at(self, at, run):
        """The node of a known map or set that covers a place, as the run left them: (where it is, its type, the tree). Nodes also lie in
        an object's own storage, where nothing else says what they are."""
        def pointer(x):
            return int.from_bytes((run.mem.get(x) or (0, self.read(x, 8)))[1], 'little')

        for full, all_ in self.world.objects.items():
            for off, t, _, field, owner in self.with_rooms(full):
                if field != 'mRoot' or 'red_black_tree<' not in owner:
                    continue
                item = strip_cv(strip_cv(t)[:-1])
                size = self.cxx.size(item, owner)
                for o in all_ if size else ():
                    todo, met = [pointer(o + off)], set()
                    while todo and len(met) < 300:
                        x = todo.pop()
                        if not HEAP <= x < HEAP + HEAP_SIZE - size or x % 8 or x in met:
                            continue
                        met.add(x)
                        if x <= at < x + size:
                            for o, raw, _, f, own in self.cxx.flat(item, owner):    # the value's place is raw storage
                                value = split_args(owner)[1] if f == 'mValue' and raw.startswith('uchar[') else ''
                                if value and x + o <= at and self.cxx.size(value) == int(raw[6:-1]):
                                    return x + o, value, ''
                            return x, item, owner
                        todo += [pointer(x), pointer(x + 8)]
        return None

    def queued_at(self, at, run):
        """The elements in the block of a known object's blocked_queue that covers a place: (where the first is, their type, '')."""
        def pointer(x):
            return int.from_bytes((run.mem.get(x) or (0, self.read(x, 8)))[1], 'little')

        for full, all_ in self.world.objects.items():
            for off, _, _, field, owner in self.with_rooms(full):
                if field != 'mBlock' or not owner.startswith('rstl::blocked_queue<') or not owner.endswith('>::value_type_index'):
                    continue
                item, count = split_args(owner.rpartition('::')[0])[:2]
                long = (self.cxx.size(item) or 0) * int(re.match(r'\d+', count)[0])
                for o in all_ if long else ():          # the block of the first or the last element, and those before and after it
                    todo, met = [pointer(o + off)], set()
                    while todo:
                        x = todo.pop()
                        if not HEAP <= x < HEAP + HEAP_SIZE - long or x % 8 or x in met:
                            continue
                        met.add(x)
                        if x + 16 <= at < x + 16 + long:
                            return x + 16, item, ''
                        todo += [pointer(x), pointer(x + 8)]
        return None

    def bits_of_item(self, at, block, item, owner, run):
        size, names = self.cxx.size(item, owner), 0
        start, unset, self.is_unset = block + (at - block) // size * size, [], False
        self.kinds = [(k, own) for off, k, _, _, own in self.cxx.flat(item, owner) if start + off < at + 4 and at < start + off + (self.cxx.size(k, own) or 8)]
        for off, kind, _, field, own in self.cxx.flat(item, owner):
            if own in UNSET and field == UNSET[own][0]:
                flag, at_flag = start + off, self.cxx.members[own][field]
                value, long = next((o, self.cxx.size(t, own)) for o, t, f in self.cxx.inside[own] if f == UNSET[own][1])
                if not (run.mem.get(flag & ~7) or (0, self.read(flag & ~7, 8)))[1][flag & 7]:
                    unset.append(range(flag - at_flag + value, flag - at_flag + value + long))
                    self.is_unset |= at <= flag < at + 4        # behind it is padding, copied with the rest
        for off, kind, bits, field, own in self.cxx.flat(item, owner):
            if any(start + off in r for r in unset):
                self.is_unset |= at <= start + off < at + 4
                continue
            tag = self.tag_of(own, field, start + off)
            if tag:
                cell = (run.mem.get(tag[0] & ~7) or (0, self.read(tag[0] & ~7, 8)))[1]
                if tag[2].get(int.from_bytes(cell[tag[0] & 7:(tag[0] & 7) + tag[1]], 'little'), field) != field:
                    continue
            lo, hi = bits or (0, 8 * (8 if kind == 'vptr' else self.cxx.size(kind, own) or 8) - 1)
            place = 8 * (start + off - at)
            for i in range(max(lo + place, 0), min(hi + place, 31) + 1):
                names |= 1 << i
        return names

    def where(self, at):
        for full, all_ in self.world.objects.items():
            size = self.cxx.size(full) or 0x400
            for o in all_:
                if o <= at < o + size:
                    return f'{full}+{at - o:#x}'
        return f'{at:#x}'

    def calls(self, img, base, at, size):
        """The game's functions that a function calls directly."""
        out = set()
        for i, w in enumerate(struct.unpack_from(f'<{size // 4}I', img, at - base)):
            if w & 0x7C000000 == 0x14000000:
                t = at + 4 * i + ((w & 0x3FFFFFF) - ((w & 0x2000000) << 1)) * 4
                if not at <= t < at + size:
                    t = self.g.addr.get(self.ours_entry[t]) if t in self.ours_entry else t
                    if t in self.their_entry:
                        out.add(t)
        return out

    def deep(self, theirs, size, ours, our_size):
        """The functions that both versions call, also through one that only one of them has as a function, and so runs for real: what is
        inline in the game may be a function of ours, and the other way around."""
        if (theirs, ours) not in self.deeper:
            a, b = self.calls(self.clean_img, 0, theirs, size), self.calls(self.clean_our, OURS, ours, our_size)
            mine = {self.obj.sec[sh]['addr'] + v: long for _, i, sh, v, long in self.obj.sym if i & 15 == 2 and sh and 'addr' in self.obj.sec[sh]}

            def helpers(at, long):          # of ours that the game doesn't have
                to = {at + 4 * i + ((w & 0x3FFFFFF) - ((w & 0x2000000) << 1)) * 4
                      for i, w in enumerate(struct.unpack_from(f'<{long // 4}I', self.clean_our, at - OURS)) if w & 0x7C000000 == 0x14000000}
                return {t for t in to if t in mine and self.ours_entry.get(t) not in self.g.addr}

            todo, been = helpers(ours, our_size), set()
            while todo:
                t = todo.pop()
                been.add(t)
                b |= self.calls(self.clean_our, OURS, t, mine[t])
                todo |= helpers(t, mine[t]) - been
            first = a & b
            for _ in range(2):
                more = [{x for t in one - other - {theirs} for x in self.calls(self.clean_img, 0, t, self.g.size.get(self.g.entry.get(t), 0))}
                        for one, other in ((a, b), (b, a))]
                a, b = a | more[0], b | more[1]
            self.deeper[theirs, ours] = a & b, (a & b) - first or been and first
        return self.deeper[theirs, ours]

    def compare(self, name, sig, theirs, size, ours, our_size, runs, seconds, mocked=False, force=False):
        """(verdict, detail, coverage): verdict True, False, or None when too few runs finished."""
        u = self.u
        self.name = name
        self.mocked = mocked
        # the game's memory functions are stand-ins in every run, so ours are too where this file has them
        traps = [a for a, n in self.ours_entry.items() if n.startswith(ALLOC + FREE + POOLED) and a != ours]
        if mocked:
            both = self.calls(self.clean_img, 0, theirs, size) & self.calls(self.clean_our, OURS, ours, our_size)
            if mocked == 'deep':
                both = self.deep(theirs, size, ours, our_size)[0]
            if mocked != 'own':                 # a file's own functions run for real first: a compiler knows what they do
                both = {t for t in both if not FILES_OWN.match(self.their_entry.get(t) or '')}
            if mocked == 'grows':               # the elements that a vector gets there are written to afterward
                both = {t for t in both if not GROWS.match(self.their_entry.get(t) or '')}
            traps += [a for t in both - {theirs} for a in (t, *self.ours_at.get(t, ())) if a not in traps]
        for at in traps:
            self.patch(at, SVC)
        for at, img, base in ((theirs, self.clean_img, 0), (ours, self.clean_our, OURS)):
            self.patch(at, img[at - base:at - base + 4])
        self.seen = set()
        self.range = theirs, theirs + size
        self.ids = self.big_numbers(theirs, size) if any('CInputStream' in t for t in sig['params']) else []
        self.real_ids = len(self.big_numbers(theirs, size, False)) if self.ids else 0          # the rest of them are neighbors
        self.inner_ids = sorted({v for t in self.calls(self.clean_img, 0, theirs, size) if t != theirs and 'R12CInputStream' in (self.their_entry.get(t) or '')
                                 for v in self.big_numbers(t, self.g.size.get(self.their_entry[t], 0), False) if v >> 24}) if self.ids else []
        self.known = [v for v in self.big_numbers(theirs, size, False) if v >> 24]
        if any(w & 0xFFFFFC00 == 0x5AC00800 for w, in struct.iter_unpack('<I', self.clean_img[theirs:theirs + size])):     # rev: compares what is stored the other way around
            self.known += [int.from_bytes(v.to_bytes(4, 'little'), 'big') for v in self.known]
        if not self.ids and 'SLdr' in name:
            self.ids, self.real_ids = [0x5AFE1D], 1         # a structure without properties still reads the format
        runs = max(runs, 2 * len(self.ids))
        # nobody can look at a destroyed object's table pointer, and compilers differ in whether they still set it
        tables = self.tables_in(sig['cls']) if 'Destructor' in sig['kind'] else []
        came, forced, good, odds, errs, t0, k, endless = [], 0, 0, 0, {}, time.process_time(), 0, 0     # its own time, so that a busy PC gives the same grades
        verdict, alone, lonely = None, [], []
        try:
            for k in range(4 * runs):
                if time.process_time() - t0 > seconds and k > 20:
                    break
                if k >= runs and k % 50 == 0 and (not good or self.reached(theirs, size) > 0.9):
                    break                   # else more runs may get further
                r = random.Random(f'{name}:{k}')
                r.ties = [0, 0, 0, 2, 3, 4][k % 6]
                try:
                    regs = self.start(sig, r, k)
                    self.dead = {regs.x[0] - sig.get('adjust', 0) + o for o in tables}
                except MemoryError:
                    self.reset()
                    continue
                # a function that keeps running away does it less far each time
                self.limit = self.most if endless < 12 and not self.ids else self.most // 8
                seen, self.seen = self.seen, set()
                a = self.run(theirs, regs, False, f'{name}:{k}')
                b = self.run(ours, regs, True, f'{name}:{k}')
                if ENDLESS in (a.err, b.err):
                    endless += 1
                    if a.err != b.err:          # one may only need more steps than the other
                        self.limit = 20 * self.most
                        a = self.run(theirs, regs, False, f'{name}:{k}')
                        b = self.run(ours, regs, True, f'{name}:{k}')
                d = None
                if a.err and b.err:
                    errs[a.err] = errs.get(a.err, 0) + 1
                elif 'stand-in' in (a.err or b.err or '') or 'many calls' in (a.err or b.err or ''):
                    errs[a.err or b.err] = errs.get(a.err or b.err, 0) + 1
                    if 'many calls' not in (a.err or b.err):
                        lonely.append((k, 'game' if a.err else 'ours'))     # the other one had no trouble
                elif a.err and not b.err and a.err.startswith('Invalid memory') and b.trace[:len(a.trace)] == a.trace:
                    alone.append(k)         # an input that stops the game itself is none the game can have
                else:
                    d = f'game {a.err or "ok"}, ours {b.err or "ok"}' if a.err or b.err else \
                        self.judge(sig, a, b, lambda: self.run(theirs, regs, False, f'{name}:{k}')) or ''
                    if d and self.world.odd:    # says nothing: a compiler may do anything with a value outside its enum
                        d = self.inside_enums(name, sig, theirs, ours, k, tables)
                    if d is None:
                        odds += 1
                    elif not d:
                        good += 1
                        came.append((k, self.seen))
                        seen |= self.seen       # what a run that failed had reached was never compared
                self.seen = seen
                self.reset()
                if d:
                    return False, f'run {k}: {d}', 0
            plain = set(self.seen)
            back = self.put_back_runs(name, sig, theirs, size, ours, runs, seconds) if good >= max(8, (k + 1) // 8) else 0
            self.apart, self.late, steer = (), 0, None
            cover, ordinary = self.reached(theirs, size), set(self.seen)
            if good >= max(8, (k + 1) // 8, odds) and (force or cover >= 0.75):
                from steer import Steer
                steer = Steer(self, name, sig, theirs, size, ours)
                back += steer.go(seconds, came)
            if force and good >= max(8, (k + 1) // 8, odds) and 0.2 < self.reached(theirs, size) < 0.75:
                self.seen, more = ordinary, self.seen       # it starts from the ordinary runs, so it can't go on from what only a steered one reached
                forced = self.forced_runs(name, sig, theirs, size, ours, came, seconds)
                self.seen |= more
        finally:
            for at in (theirs, ours, *traps):
                self.patch(at, self.our[at - OURS:at - OURS + 4] if at >= OURS else self.img[at:at + 4])
        cover = self.reached(theirs, size)
        if len(alone) * 20 > max(good, 20):  # often enough to say that ours lacks something
            return False, f'run {alone[0]}: game Invalid memory access, ours ok (in {len(alone)} runs, {good} without a difference)', 0
        if len(lonely) * 20 > max(good, 20):
            return False, f'run {lonely[0][0]}: only {lonely[0][1]} asks for more memory than there is (in {len(lonely)} runs, {good} without a difference)', 0
        if good >= max(8, (k + 1) // 8, odds):
            verdict = True
        why = f'{good + back} runs, {cover:.0%} reached'
        never = set(getattr(self, 'never', {}).get(theirs, ()))
        if never:
            ran = any(a <= p < a + n for p in never for a, n in plain)
            why += f' ({4 * len(never)} bytes are dead code)' if not ran else ' (DEAD CODE OF THE SIDECAR RAN)'
        if back:
            why += f', {back - len(steer.found if steer else ())} of them with values put back' * (back > len(steer.found if steer else ()))
        if steer and steer.found:
            why += f', {len(steer.found)} of them steered'
        if forced:
            why += f', {forced} stretch{"es" * (forced > 1)} entered by force'
        if self.late:
            why += f', {self.late} not tried in time'
        if self.apart:
            sure = [v for v in self.apart if v[0][3]]
            why += f', {len(self.apart)} different when entered by force'
            if sure:                    # no proof of a mistake, but none of the opposite either. Without calls it is often only the wrong partner
                cover = min(cover, 0.74)
                why += f' ({len(sure)} with calls: +{sure[0][0][1] - theirs:x} in run {sure[0][2]}: {sure[0][3]})'
        if steer and steer.diffs:       # it may need a value that the game can't have: somebody has to read it
            cover = min(cover, 0.74)
            p, to, run, values, what = steer.diffs[0]
            odd = f', {len(steer.diffs)} different when steered ({p:x}>{to:x} in run {run}: {what}; with {steer.show(values)[:200]})'
            why, self.different = why + odd, [*getattr(self, 'different', ()), odd]     # check.py names it, too, when another way decides
        if alone:
            why += f', {len(alone)} where only the game reads or writes memory that is not there'
        if odds:
            why += f', {odds} undecided over a value outside its enum'
        if errs:
            e = max(errs, key=errs.get)
            why += f', {sum(errs.values())} failed alike ({e})'
        return verdict, why, cover

    def inside_enums(self, name, sig, theirs, ours, k, tables):
        """Run k again with every enum's value one that it has: what differs then, '' if nothing, None if that can't be told."""
        self.reset()
        self.seen, self.strict = set(), True
        try:
            r = random.Random(f'{name}:{k}')
            r.ties = [0, 0, 0, 2, 3, 4][k % 6]
            regs = self.start(sig, r, k)
            self.dead = {regs.x[0] - sig.get('adjust', 0) + o for o in tables}
            a = self.run(theirs, regs, False, f'{name}:{k}')
            b = self.run(ours, regs, True, f'{name}:{k}')
            if a.err or b.err:
                return None if a.err and b.err or any(x in (a.err or b.err) for x in ('stand-in', 'many calls', ENDLESS)) else \
                    f'game {a.err or "ok"}, ours {b.err or "ok"}'
            d = self.judge(sig, a, b, lambda: self.run(theirs, regs, False, f'{name}:{k}'))
            return f'{d} (every enum value one it has)' if d else ''
        except MemoryError:
            return None
        finally:
            self.strict = False

    def indexes(self, theirs, size):
        """Whether the game's function calls one that returns an index: one that is made up can lie outside the table."""
        return any(re.match(INDEX, self.their_entry.get(t) or '') for t in self.calls(self.clean_img, 0, theirs, size))

    def grows(self, theirs, size):
        """Whether a function of the game calls something that makes a vector larger."""
        return any(GROWS.match(self.their_entry.get(t) or '') for t in self.calls(self.clean_img, 0, theirs, size))

    def put_back_runs(self, name, sig, theirs, size, ours, runs, seconds):
        """A compiler keeps code that never runs, for all it knows is that a call may have changed memory (a vector's count that was just
        set to zero). More runs in which that happens, for functions with much unreached code. What the two reach there only counts when they
        agree; when they don't, that says nothing: one of them may know more about the call. Gives the number of runs that count."""
        good, t0 = 0, time.process_time()
        self.putting_back = True
        try:
            for k in range(2 * runs):
                if k % 10 == 0 and (time.process_time() - t0 > seconds / 2 or self.reached(theirs, size) >= 0.9 or k >= 100 and not good):
                    break
                r = random.Random(f'{name}:back:{k}')
                r.ties = [0, 0, 2, 3][k % 4]
                seen, self.seen = self.seen, set()
                try:
                    regs = self.start(sig, r, k)
                    a = self.run(theirs, regs, False, f'{name}:back:{k}')
                    b = self.run(ours, regs, True, f'{name}:back:{k}')
                    if not a.err and not b.err and not self.differ(sig, a, b):
                        good += 1
                        seen |= self.seen
                except (MemoryError, TypeError):
                    pass
                self.seen = seen
                self.reset()
        finally:
            self.putting_back = False
        return good

    def arms(self, img, base, at, size, hit, every=False):
        """The stretches of a function that no run entered, each with the conditional branch before it that did run:
        [(branch, first instruction, bytes, the functions it calls)], the largest first."""
        code = struct.unpack_from(f'<{size // 4}I', img, at - base)

        def far(v, bits):
            return 4 * ((v & (1 << bits) - 1 ^ 1 << bits - 1) - (1 << bits - 1))

        def after(a):
            w = code[(a - at) // 4]
            if w >> 26 == 0b000101:                                     # b
                to = a + far(w, 26)
                return ([to], None) if at <= to < at + size else ([], to)
            if w >> 26 == 0b100101:                                     # bl
                return [a + 4], a + far(w, 26)
            if w & 0xFFFFFC1F == 0xD63F0000:                            # blr
                return [a + 4], 'a pointer'
            if w & 0xFF9FFC1F == 0xD61F0000:                            # br, ret
                return [], None
            if w & 0xFF000010 == 0x54000000 or w & 0x7E000000 == 0x34000000:        # b.cond, cbz
                return [a + 4, a + far(w >> 5, 19)], None
            if w & 0x7E000000 == 0x36000000:                            # tbz
                return [a + 4, a + far(w >> 5, 14)], None
            return [a + 4], None

        def all_from(s, end):
            todo, there = [s], set()
            while todo:
                x = todo.pop()
                if x not in there and x != end and at <= x < at + size:
                    there.add(x)
                    todo += after(x)[0]
            return there

        out, came = [], hit
        for a in range(at, at + size, 4):
            to = after(a)[0] if a in came else ()
            for s in to if len(to) == 2 else ():
                if every:                   # as if only the other way had been taken
                    hit = all_from(sum(to) - s, a)
                if s in hit or not at <= s < at + size:
                    continue
                todo, there, calls = [s], set(), []
                while todo:
                    x = todo.pop()
                    if x in there or x in hit or not at <= x < at + size:
                        continue
                    there.add(x)
                    more, call = after(x)
                    todo += more
                    if call is not None:
                        same = self.ours_entry.get(call) if base else self.their_entry.get(call)
                        calls.append(call if call == 'a pointer' else self.g.addr.get(same, call) if same else call)
                out.append((a, s, 4 * len(there), sorted(map(str, calls))))
        return sorted(out, key=lambda x: -x[2])

    def branch(self, at, w):
        """Where a conditional branch goes with the registers as they are."""
        def far(v, bits):
            return 4 * ((v & (1 << bits) - 1 ^ 1 << bits - 1) - (1 << bits - 1))

        if w & 0xFF000010 == 0x54000000:                                # b.cond
            f = self.u.reg_read(A.UC_ARM64_REG_NZCV) >> 28
            n, z, c, v = f >> 3 & 1, f >> 2 & 1, f >> 1 & 1, f & 1
            yes = [z, c, n, v, c and not z, n == v, n == v and not z, True][w >> 1 & 7]
            return at + (far(w >> 5, 19) if bool(yes) != bool(w & 1 and w & 15 != 15) else 4)
        x = self.u.reg_read(X[w & 31]) if w & 31 != 31 else 0
        if w & 0x7E000000 == 0x34000000:                                # cbz, cbnz
            x = x if w >> 31 else x & 0xFFFFFFFF
            return at + (far(w >> 5, 19) if bool(x) == bool(w >> 24 & 1) else 4)
        return at + (far(w >> 5, 14) if x >> (w >> 31 << 5 | w >> 19 & 31) & 1 == w >> 24 & 1 else 4)       # tbz, tbnz

    def forced_runs(self, name, sig, theirs, size, ours, came, seconds):
        """Code that no run entered, such as a vector's growth right behind the reserve that rules it out: the branch before it goes there
        once, in both versions, and the runs are compared like any other. It counts when two runs or more agree, none differs, and the stretch
        did something that shows (calls, memory, results), the same in both. Only runs that come to the branch are used; it is taken late
        in a loop where possible, for then a vector has elements to move. The other version's stretch may be in a function of its own, or in a
        loop that is laid out differently, so it may be entered at another turn. A stretch of the function itself counts once.
        came: [(a run's number, the blocks of the game's function it entered)]. Gives the number of stretches."""
        t0, done, tried, used, turns, self.limit = time.process_time(), 0, set(), set(), collections.Counter(), self.most // 4
        spans = (theirs, theirs + size), (0, OURS + self.ours_len)
        own = sorted({(self.obj.sec[sh]['addr'] + v, long) for _, i, sh, v, long in self.obj.sym if i & 15 == 2 and sh and 'addr' in self.obj.sec[sh]})
        ours_size = max(long for at, long in own if at == ours)

        def each(seen):
            return {y for a, n in seen for y in range(a, a + n, 4)}

        def code(at):
            return self.clean_our[at - OURS:at - OURS + 4] if at >= OURS else self.clean_img[at:at + 4]

        direct = self.calls(self.clean_our, OURS, ours, ours_size) - self.calls(self.clean_img, 0, theirs, size) - {theirs}
        direct |= {t for f in direct if f < OURS and f in self.g.entry for t in self.calls(self.clean_img, 0, f, self.g.size[self.g.entry[f]])}
        own += [(f, self.g.size[self.g.entry[f]]) for f in sorted(direct) if f < OURS and f in self.g.entry and f != theirs
                and self.clean_img[f:f + 4] == bytes(self.u.mem_read(f, 4))]

        def one(mine, regs, k, changes, watched=None):
            self.seen, self.range, self.when, self.fired = set(), spans[mine], {}, set()
            self.watched, self.states = watched, []
            self.forced = {at: (there, was, wait) for at, there, was, wait in changes}
            for at in self.forced:
                self.patch(at, SVC)
            if changes:         # the game's code begins at 0: what follows a null pointer behind a test that was passed by force isn't data
                self.u.mem_protect(0, 16 * PAGE, uc.UC_PROT_EXEC)
            try:
                out = self.run(ours if mine else theirs, regs, mine, f'{name}:{k}')
            finally:
                if changes:
                    self.u.mem_protect(0, 16 * PAGE, uc.UC_PROT_ALL)
            for at, _, was, _ in changes:
                self.patch(at, was)
            self.forced = {}
            when, self.when = self.when, None
            return out, each(self.seen), self.seen, when, self.states, self.fired

        def other_calls(x, y):
            both = sum((collections.Counter(x[3]) & collections.Counter(y[3])).values())
            return 1 - both / max(len(x[3]), len(y[3])) if x[3] or y[3] else 0

        def alike(x, y):
            """Whether two stretches are meant to be the same: about as long, with as many calls, or with half of the calls in common."""
            both = sum((collections.Counter(x[3]) & collections.Counter(y[3])).values())
            return 0 < max(len(x[3]), len(y[3])) <= 2 * both or len(x[3]) == len(y[3]) and min(x[2], y[2]) > 0.8 * max(x[2], y[2])

        def both(k, before, x=None, y=None):
            """A pair of runs with these changes, and x and y on top: what they did when they agree, None when not, 0 when it says nothing.
            Ours goes there at the turn at which it stands where the game's does: an empty vector has no elements to move wrongly."""
            r = random.Random(f'{name}:{k}')
            r.ties = [0, 0, 0, 2, 3, 4][k % 6]
            keep = self.seen, self.range
            try:
                regs = self.start(sig, r, k)
                for wait in (9, 5, 3, 1, 0) if x else (0,):
                    g = before[0] + (((*x[:2], self.clean_img[x[0]:x[0] + 4], wait),) if x else ())
                    a = one(False, regs, k, g, x and x[0])
                    if not x or x[0] in a[5]:
                        break
                else:
                    return 0
                if a[0].err:
                    return 0
                off = [self.way_off(a[4][-1], s) for s in one(True, regs, k, before[1] + ((*y[:2], code(y[0]), 1 << 30),), y[0])[4]] if x else [0]
                both.off = min(off, default=(9, 9))
                for w in [w for w, far in enumerate(off) if far == both.off][:16]:
                    o = before[1] + (((*y[:2], code(y[0]), w),) if x else ())
                    b = one(True, regs, k, o)
                    both.why = ('not entered' if x and y[0] not in b[5] else '') or b[0].err or self.differ(sig, a[0], b[0])
                    if not both.why:
                        return a, b, (g, o)
                return None
            except (MemoryError, TypeError):
                return 0
            finally:
                self.seen, self.range = keep
                self.reset()

        every, plain = [each(self.seen), set()], {}

        def base(k):
            if k not in plain:
                plain[k] = both(k, ((), ()))
                if plain[k]:
                    every[1].update(plain[k][1][1])
            return plain[k]

        for k, _ in came[::max(1, len(came) // 8)]:
            base(k)
        ways = [plain]                          # what the runs with the same changes did
        apart, apart_at, fits, mine = {}, {}, set(), []
        # what one call of a function enters, another may not: all its stretches can be a partner
        shared = [y for at, long in own if at != ours and at in every[1] for y in
                  self.arms(*((self.clean_our, OURS) if at >= OURS else (self.clean_img, 0)), at, long, every[1], True)]
        again = collections.Counter()           # a stretch in one of the game's functions counts as often as our code calls that function

        def sites(f, inside=None):
            n = 0
            for at, long in own:
                for p in range(at, at + long, 4) if at == inside or inside is None and at >= OURS else ():
                    w = int.from_bytes(code(p), 'little')
                    n += w >> 26 in (5, 0x25) and p + ((w & 0x3ffffff ^ 0x2000000) - 0x2000000) * 4 == f
            return n

        def room(y):
            f = next((at for at, long in own if at != ours and at <= y[0] < at + long), None)
            if f is None:
                return 1 << 30
            if f not in room.of:
                room.of[f] = sites(f) or sum(sites(g) * sites(f, g) for g in direct if g < OURS and g in self.g.entry
                                             and f in self.calls(self.clean_img, 0, g, self.g.size[self.g.entry[g]]))
            return room.of[f] - again[y[:2]]
        room.of = {}

        def elsewhere(x, y):
            """How often the two branches are not at the same place, between the same calls. From 0 to 1."""
            best = 1
            for n, way in enumerate(ways):
                if (x, y, n) not in apart:
                    at = [(w[0][3].get(x), w[1][3].get(y)) for w in way.values() if w]
                    at = [((a and (a[0], a[-1])) != (b and (b[0], b[-1]))) if ours <= y < ours + ours_size else
                          0.1 + (not (a and b and set(a) & set(b)))
                          for a, b in at if a or b]
                    apart[x, y, n] = min(1, sum(at) / len(at)) if at else 1
                best = min(best, apart[x, y, n])
                if not n and any(w and x in w[0][3] for w in way.values()):
                    break                       # the runs without changes say it best
            return best
        while time.process_time() - t0 < 2 * seconds and self.reached(theirs, size) < 0.9:
            mine = [y for at, long in own if at in every[1] for y in
                    self.arms(*((self.clean_our, OURS) if at >= OURS else (self.clean_img, 0)), at, long, every[1]) if y[:2] not in used]
            mine += [y for y in shared if y not in mine]        # one that is called from several places is entered again
            mine = [y for y in mine if room(y) > 0]
            # the likeliest partner of each, the largest first, then everyone's second: the same calls, at about the same place, about as long
            pairs = [(turns[x[:2]], -x[2], 3 * elsewhere(x[0], y[0]) + other_calls(x, y) + abs(x[2] - y[2]) / max(x[2], y[2]) / 2
                      + (abs((x[0] - theirs) / size - (y[0] - ours) / ours_size) if ours <= y[0] < ours + ours_size else 0.3), x, y)
                     for x in self.arms(self.clean_img, 0, theirs, size, every[0]) if x[2] >= 8 for y in mine if (x[:2], y[:2]) not in tried]
            if not pairs:
                break
            x, y = min(pairs)[3:]
            turns[x[:2]] += 1
            tried.add((x[:2], y[:2]))
            for way in ways:
                if way is not plain and any(w and x[0] in w[0][1] and y[0] in w[1][1] for w in plain.values()):
                    break                       # they were compared without the other changes
                ks = [k for k, seen in came if any(a <= x[0] < a + n for a, n in seen)][:12] if way is plain else list(way)
                good, shows = {}, False
                for k in ks:
                    was = base(k) if way is plain else way[k]
                    if not was or x[0] not in was[0][1] or y[0] not in was[1][1]:
                        continue
                    now = both(k, was[2], x, y)
                    if now and both.off == (0, 0):
                        fits.add(x[1])
                    if now is None and both.off == (0, 0) and alike(x, y):
                        apart_at[x[:2]] = x, y, k, both.why
                    if now is None:
                        good = {}
                        break
                    if now:
                        good[k] = now
                        shows |= any(getattr(now[0][0], f) != getattr(was[0][0], f) for f in ('trace', 'mem', 'x', 'd'))
                    if len(good) == 4 or time.process_time() - t0 > 3 * seconds:
                        break
                if len(good) >= 2 and shows:
                    for a, b, _ in good.values():
                        every[0] |= a[1]
                        every[1] |= b[1]
                        self.seen |= a[2]
                    ways.append(good)
                    if ours <= y[0] < ours + ours_size:
                        used.add(y[:2])
                    else:
                        again[y[:2]] += 1
                    done += 1
                    for a, b, _ in good.values():
                        fits |= a[1]
                    break
        # without another partner that it could have been
        self.apart = [v for v in apart_at.values() if v[0][1] not in fits and
                      not any((v[0][:2], y[:2]) not in tried and alike(v[0], y) and elsewhere(v[0][0], y[0]) < 1 for y in mine)]
        if time.process_time() - t0 >= 2 * seconds:
            self.late = len({x[1] for x in self.arms(self.clean_img, 0, theirs, size, every[0]) if x[2] >= 8 and x[3] and x[1] not in fits and
                             any((x[:2], y[:2]) not in tried and alike(x, y) and elsewhere(x[0], y[0]) < 1 for y in mine)})
        return done

    def reached(self, at, size):
        """How much of the game's function has run, from 0 to 1."""
        hit, never = set(), set(getattr(self, 'never', {}).get(at, ()))
        for a, n in self.seen:
            hit.update(range(a, min(a + n, at + size), 4))
        never -= hit
        return 4 * len(hit) / max(size - 4 * len(never), 4)

    def big_numbers(self, at, size, near=True):
        """The 32-bit numbers a function builds: ids it knows. Then their neighbors, for a compare may be off by one."""
        reg, out = {}, []
        for i in MD.disasm(self.clean_img[at:at + size], at):
            m = MOVE.fullmatch(i.op_str) if i.mnemonic.startswith('mov') else None
            if not m:
                continue
            v = int(m[2], 0) & 0xFFFFFFFF
            if i.mnemonic == 'movk':
                was = reg.get(m[1], 0)
                v = was & 0xFFFF | v << 16 if m[3] else was & 0xFFFF0000 | v
            reg[m[1]] = v
            if v > 0xFFFF and v not in out:
                out.append(v)
        return out + [v for x in out for v in (x - 1, x + 1) if near and v not in out]

    def patch(self, at, code):
        """Change an instruction; the emulator keeps what it made of the old one unless told."""
        self.u.mem_write(at, code)
        self.u.ctl_remove_cache(at, at + 4)

    def reset(self):
        """Put the pages the world was built on back."""
        self.stage = None
        self.u.mem_write(HEAP, bytes(self.staged))
        for p in self.undo:
            if HEAP <= p < HEAP + HEAP_SIZE:
                self.u.mem_write(p, bytes(PAGE))
            elif p < len(self.img):
                self.u.mem_write(p, self.img[p:p + PAGE])
        self.undo = {}


class Regs:
    def __init__(self):
        self.x, self.d, self.x8, self.stack = [], [], 0, []

    def placed(self, x, d):
        """After each parameter: what didn't fit in the registers goes to the stack, floats and others in one row."""
        self.stack += [(self.x, i) for i in range(max(8, x), len(self.x))] + [(self.d, i) for i in range(max(8, d), len(self.d))]


class Out:
    pass


def short(call):
    s = ' '.join(f'{x:#x}' if isinstance(x, int) else str(x) for x in call)
    return s if len(s) < 160 else s[:157] + '...'
