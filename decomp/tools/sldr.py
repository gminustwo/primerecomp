"""Writes the property structures (SLdr...): sldr.py [--read] [text]

Each kind of component and typedef in the game's files has a structure that loads it. The game has about 1,450 of
them, all made by one of Retro's own tools, so this makes ours the same way. It runs the game's loaders, constructors
and copy functions in the emulator, one property id at a time, and notes what each reads, calls and writes. From that
it writes include/ and src/MetroidPrime/ScriptLoader/SLdr*. tools/check.py then grades the result like any other unit.

  --read   run the game's functions again (else build/sldr.pickle from last time is used)
  text     only write structures with this in their name

The files don't say what a property is called: Retro's ids aren't checksums of names. A field is named after its type
where that is clear, or x10_ after its place. To name one, or to correct its type, add it to tools/sldr.json and run
this again: {"SLdrDamageInfo": {"0xc0": "mRadius", "0xc4": ["mCount", "int"]}}. Never edit the written files by hand.
"""
import argparse
import collections
import concurrent.futures as cf
import json
import os
import pickle
import re
import struct
import sys

import capstone
import unicorn as uc
from unicorn import arm64_const as A

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import ROOT, game  # noqa: E402
from worklist import demangled  # noqa: E402

SVC = struct.pack('<I', 0xD4000001)
X = [getattr(A, f'UC_ARM64_REG_X{i}') for i in range(31)]
# where things are in the emulator: two objects, the stream, its data, the context, the heap, the stack
THIS, OTHER, STREAM, DATA, CONTEXT, HEAP = 0x20000000, 0x20008000, 0x20100000, 0x20110000, 0x20120000, 0x21000000
CONTROL, STACK, STOP, IMPORTS = 0x20130000, 0x10000000, 0x30000000, 0x7800000
ROOM = 0x8000
SHARED = ', rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >'
STRING = 'rstl::basic_string<char, rstl::char_traits<char>, rstl::rmemory_allocator>'
VALUES = {'CObjectId': 16, 'CDataEnumValue': 4, 'CVector3f': 12, 'CColor4f': 16, 'CGuid': 16, 'CStringCRC32': 4,
          'CTimelineData': 16}


# ---- running the game's functions ------------------------------------------------------------------------------------
class Probe:
    """Runs one of the game's functions with every call answered here; `log` has what it did."""

    def __init__(self, g):
        self.g, self.names = g, demangled(g)
        code = bytearray(g.started)         # with the constants its startup functions write
        for a in g.entry:
            code[a:a + 4] = SVC
        for k, (at, _) in enumerate(g.imports):
            struct.pack_into('<Q', code, at, IMPORTS + 4 * k)
        u = self.u = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        for at, size in ((0, len(code)), (IMPORTS, 0x100000), (STACK, 0x40000), (THIS, 0x2000000), (STOP, 0x1000)):
            u.mem_map(at, size)
        u.mem_write(0, bytes(code))
        u.mem_write(IMPORTS, SVC * 0x40000)
        u.hook_add(uc.UC_HOOK_MEM_WRITE, self.on_write, None, THIS, THIS + ROOM - 1)
        u.hook_add(uc.UC_HOOK_INTR, self.on_trap)
        u.reg_write(A.UC_ARM64_REG_CPACR_EL1, 3 << 20)
        self.fresh = u.context_save()

    def on_write(self, _, __, at, size, value, ___):
        self.log.append(('write', at - THIS, size, value & (1 << 8 * size) - 1))

    def on_trap(self, u, _, __):
        self.trapped = True
        u.emu_stop()

    def patch(self, at, code):
        self.u.mem_write(at, code)
        self.u.ctl_remove_cache(at, at + 4)

    def text(self, at):
        return bytes(self.u.mem_read(at, 256)).split(b'\0')[0].decode('latin1')

    def alloc(self, size):
        at = self.next
        self.next = at + size + 31 & ~15
        return at

    @staticmethod
    def place(at):
        """An address in words: an offset in the object, or None for anything else."""
        return at - THIS if THIS <= at < THIS + ROOM else None

    def run(self, name, args, data=b'', objects=(), limit=600):
        """Call it; None when it returned, else what went wrong."""
        u, g, at = self.u, self.g, self.g.addr[name]
        u.context_restore(self.fresh)
        u.mem_write(THIS, bytes(2 * ROOM))
        for where, what in objects:
            u.mem_write(where, what)
        u.mem_write(DATA, data.ljust(0x800, b'\0'))
        u.mem_write(HEAP, bytes(0x4000))
        u.mem_write(CONTROL, struct.pack('<Qi', 0, 1 << 20))
        u.mem_write(STREAM, struct.pack('<QQQQQBBBxxxxxQI', 0, 0, 0x800, 0x800, DATA, 0, 1, 0, 0, 1))
        u.mem_write(CONTEXT, bytes(0x40))
        self.next, self.log, self.made = HEAP, [], []
        self.patch(at, g.image[at:at + 4])
        for r, v in zip(X, args):
            u.reg_write(r, v)
        u.reg_write(X[8], THIS + ROOM // 2)
        u.reg_write(A.UC_ARM64_REG_SP, STACK + 0x30000)
        u.reg_write(X[30], STOP)
        pc, err = at, 'too many calls'
        try:
            for k in range(limit):
                self.trapped = False
                u.emu_start(pc, STOP, count=400000)
                if not self.trapped:
                    err = None if u.reg_read(A.UC_ARM64_REG_PC) == STOP else 'endless'
                    break
                self.call(u.reg_read(A.UC_ARM64_REG_PC) - 4, k)
                pc = u.reg_read(X[30])
                if pc == STOP:
                    err = None
                    break
        except uc.UcError as e:
            err = str(e)
        self.patch(at, SVC)
        self.used, = struct.unpack('<Q', u.mem_read(STREAM + 8, 8))
        return err

    def call(self, at, k):
        """Answer a call, and note it."""
        u, g = self.u, self.g
        if at >= IMPORTS + 0xFF000:
            self.log.append(('virtual',))
            u.mem_write(u.reg_read(X[8]), struct.pack('<QQ', 0, CONTROL))
            return
        n = g.imports[(at - IMPORTS) // 4][1] if at >= IMPORTS else g.entry[at]
        name, x = self.names.get(n, n), [u.reg_read(r) for r in X[:9]]
        where, ret = self.place(x[0]), None
        maker = re.match(r'(C\w+)::\1\(CInputStream&\)$', name)
        if name.startswith('CInputStream::ValidateEndian'):
            return
        if name.startswith('CInputStream::SkipAhead'):
            self.log.append(('skip', x[1]))
        elif n.startswith(('_Znwm', '_Znam')):
            ret = self.alloc(x[0] & 0xFFFFF)
            self.made.append(ret)
            self.log.append(('new', x[0]))
        elif n in ('memset', 'memcpy', 'memmove'):
            raise ValueError(n)
        elif maker:
            self.log.append(('make', maker[1]))
            u.mem_write(x[0], bytes([0xA0 + k % 64]) * VALUES[maker[1]])
        elif name.startswith('LdrToEnum_'):
            self.log.append(('enum', name.split('(')[0][10:]))
            ret = 0x7E000000 + k
        elif name.startswith('rstl::vector<') and '::reserve(' in name:
            self.log.append(('reserve', name[13:name.index(SHARED)], where))
            u.mem_write(x[0] + 0x1C, struct.pack('<iQ', x[1], self.alloc(x[1] * 0x400)))
        elif name.startswith(('CObjectId::Invalid', 'CDataEnumValue::Invalid')):
            ret = self.alloc(16)
            u.mem_write(ret, bytes([0xE1]) * 16)
        elif name.endswith('::Clone() const'):
            self.log.append(('call', name, where, x[1:4]))
            u.mem_write(x[8], struct.pack('<QQ', 0, CONTROL))
        elif name.startswith('NScriptLoader::LoadTypedefInterfaceSLdr('):
            self.log.append(('typedef',))
            u.mem_write(x[8], struct.pack('<QQ', HEAP, CONTROL))
        elif 'read_pooled_string' in name:
            self.log.append(('text',))
            u.mem_write(x[8], struct.pack('<QQQ', HEAP, 0, 7))
        elif name.startswith('rstl::string_l('):
            self.log.append(('string_l', self.text(x[0]), self.place(x[8])))
        elif name.endswith('::CalculateAllocatedMemorySize(CInputStream&)'):
            self.log.append(('call', name, where, x[1:4]))
            u.reg_write(X[1], 0)
            ret = 1
        else:
            self.log.append(('call', name, where, x[1:4]))
        if ret is not None:
            u.reg_write(X[0], ret)


def constants(g, name):
    """The 32-bit numbers a function builds, with their neighbors: compares may be off by one."""
    at, reg, out = g.addr[name], {}, set()
    md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    for i in md.disasm(g.image[at:at + g.size[name]], at):
        m = re.fullmatch(r'(w\d+), #(-?\w+)(, lsl #16)?', i.op_str)
        if not m or not i.mnemonic.startswith('mov'):
            continue
        v = int(m[2], 0) & 0xFFFFFFFF
        if i.mnemonic == 'movk':
            was = reg.get(m[1], 0)
            v = was & 0xFFFF | v << 16 if m[3] else was & 0xFFFF0000 | v
        reg[m[1]] = v
        out |= {v} if v > 0xFFFF else set()
    return sorted({v + d & 0xFFFFFFFF for v in out for d in (-1, 0, 1)})


def symbol(cls, rest):
    return f'_ZN{len(cls)}{cls}{rest}'


LOAD, COPY = '4LoadERS_R12CInputStreamR18CScriptLoadContext', '10DeepCopyToERKS_RS_'


def read(classes):
    """What a few structures' functions do."""
    p = Probe(game())
    g, out = p.g, {}
    for cls in classes:
        s = out[cls] = dict(properties={}, inline={})
        load = symbol(cls, LOAD)
        for i in constants(g, load):
            value = struct.pack('<I', 2) + bytes(range(0x11, 0x91))
            err = p.run(load, [THIS, STREAM, CONTEXT], struct.pack('<HIH', 1, i, 0x40) + value)
            if p.log != [('skip', 0x40)]:
                s['properties'][i] = err, p.used - 8, p.log
        s['ctor'] = []
        for fill in (0, 0xAA):
            err = p.run(symbol(cls, 'C1Ev'), [THIS], objects=[(THIS, bytes([fill]) * ROOM)])
            s['ctor'].append((err, p.log, bytes(p.u.mem_read(THIS, ROOM // 2))))
        p.run(symbol(cls, 'D1Ev'), [THIS])
        s['bases'] = [x[1].split('::')[0] for x in p.log if x[0] == 'call' and x[2] == 0]
        s['size'] = None
        for n, extra in ((f'_Z30ComputeComponentPropertiesSizeI{len(cls)}{cls}EKN4rstl18memory_descriptionER12CInputStreamS2_', 0),
                         (f'_ZN13NScriptLoader25SizeofAllocatedPropertiesI{len(cls)}{cls}EEKN4rstl18memory_descriptionE'
                          'R12CInputStream', 0x30)):
            if n in g.addr:
                p.run(n, [STREAM, 1, 0])
                s['size'] = p.u.reg_read(X[1]) - extra
        kind = f'_ZNK{len(cls)}{cls}23GetTypedefInterfaceTypeEv'
        if kind in g.addr:
            p.run(kind, [THIS])
            s['type'] = p.u.reg_read(A.UC_ARM64_REG_W0)
        s['copies'] = symbol(cls, COPY) in g.addr
        s['checksums'] = {x[2]: (x[3][0], p.text(x[3][1])) for x in s['ctor'][0][1] if x[0] == 'call' and 'CStringCRC32::' in x[1]}
    return out


def read_copies(model):
    """The lists a copy function copies as a whole name their elements' type."""
    p = Probe(game())
    blocks = {a + 16: m[1] for n, a in p.g.addr.items()
              for m in [re.match(r'_ZTVN4rstl14rc_ptr_private28rc_ptr_emplace_control_blockI\d+(SLdr\w+)EE$', n)] if m}
    for cls, s in model.items():
        single = [at for at, t in s['fields'].items() if t == 'typedef']
        pointers = [(at + where, struct.pack('<QQ', 0, CONTROL)) for where in (THIS, OTHER) for at in single]
        if symbol(cls, COPY) not in p.g.addr:
            continue
        for at in single:       # a pointer to one certain structure is copied without asking its table how
            there = [(OTHER + at, struct.pack('<Q', CONTROL + 0x100)), (CONTROL + 0x100, struct.pack('<Q', CONTROL + 0x200)),
                     (CONTROL + 0x200, struct.pack('<8Q', *[IMPORTS + 0xFF000] * 8))]
            p.run(symbol(cls, COPY), [OTHER, THIS], objects=pointers + there)
            made = {blocks.get(struct.unpack('<Q', p.u.mem_read(a, 8))[0]) for a in p.made} - {None}
            made |= {x[1].split('::')[0] for x in p.log if x[0] == 'call' and x[1].endswith('::Clone() const')}
            if ('virtual',) not in p.log and made:
                s['fields'][at], = {f'typedef:{x}' for x in made}
        for at in [at for at, t in s['fields'].items() if t == 'text']:     # is the text shared, or copied?
            there = [(OTHER + at, struct.pack('<QQQ', CONTROL + 0x100, CONTROL, 2)), (CONTROL + 0x100, b'ab')]
            err = p.run(symbol(cls, COPY), [OTHER, THIS], objects=pointers + there)
            texts = struct.unpack('<QQ', p.u.mem_read(THIS + at, 16))
            if not err and texts == (CONTROL + 0x100, CONTROL):
                s['shared'].add(at)
        p.run(symbol(cls, COPY), [OTHER, THIS], objects=pointers)
        for x in p.log:
            m = re.match(r'rstl::vector<(.*)' + re.escape(SHARED) + '::operator=', x[1]) if x[0] == 'call' else None
            if m and s['fields'].get(x[2], '').startswith('list:'):
                s['fields'][x[2]] = 'list:' + m[1].replace('unsigned int', 'uint').replace('unsigned char', 'uchar')
    return model


# ---- what that means -------------------------------------------------------------------------------------------------
def property_of(log):
    """(offset, type) of the field a property goes to."""
    kind, *rest = log[0]
    writes = [x for x in log if x[0] == 'write']
    places = [x[1] for x in writes] + [x[2] for x in log if x[0] in ('call', 'reserve') and x[2] is not None]
    at = min(places)
    if kind == 'make':
        return at, rest[0]
    if kind == 'enum':
        return at, f'enum:{rest[0]}:{writes[0][2]}'
    if kind in ('text', 'typedef'):
        return at, kind
    if kind == 'call':
        return at, rest[0].split('::')[0]
    if len(log) == 1:
        size, value = rest[1:]
        return at, 'bool' if size == 1 and value == 1 else f'number:{size}'
    held = next((x[1] for x in log if x[0] in ('reserve', 'make', 'enum')), 'number')
    if held in ('string', STRING):
        held = 'text'
    return at, 'list:' + held


def understand(cls, raw):
    s = dict(shared=set(), ids={}, fields={}, base='', size=raw['size'], type=raw.get('type'), defaults={}, empty=[])
    for base in raw['bases']:
        if base in ('SGOComponentProperties', 'STypedefInterfaceProperties'):
            s['base'] = base
    for i, (err, used, log) in raw['properties'].items():
        if [x[0] for x in log] == ['skip', 'skip']:
            s['empty'].append(i)            # a structure without properties, or with none this version knows
            continue
        at, t = property_of(log)
        assert at not in s['fields'], (cls, hex(at))
        s['ids'][i], s['fields'][at] = at, t
    (_, log, mem), (_, _, other) = raw['ctor']
    s['memory'] = mem
    s['set'] = {i for i in range(len(mem)) if not (mem[i] == 0 and other[i] == 0xAA)}
    s['inside'] = {x[2]: x[1].split('::')[0] for x in log if x[0] == 'call' and x[2] is not None}
    s['calls'] = {x[2]: x for x in log if x[0] == 'call' and x[2] is not None}
    s['texts'] = {x[2]: x[1] for x in log if x[0] == 'string_l'}
    s['checksums'] = raw['checksums']
    s['copies'] = raw['copies']
    return s


def model():
    g = game()
    classes = sorted({m[2][:int(m[1])] for n in g.entry.values() if n.endswith(LOAD)
                      for m in [re.match(r'_ZN(\d+)(SLdr\w+)', n)]})
    out = {}
    with cf.ProcessPoolExecutor(8) as ex:
        for part in ex.map(read, [classes[i::8] for i in range(8)]):
            out.update(part)
        out = {c: understand(c, out[c]) for c in classes}
        for part in ex.map(read_copies, [{c: out[c] for c in classes[i::8]} for i in range(8)]):
            out.update(part)
    return {c: out[c] for c in classes}



def enums():
    """The functions that turn a number in a file into a value of an enum, with their tables."""
    p = Probe(game())
    g, out = p.g, {}
    for n in g.entry.values():
        name = p.names.get(n, n)
        if not name.startswith('LdrToEnum_'):
            continue
        p.run(n, [STREAM], struct.pack('<I', 0x12345678))
        (_, _, _, (_, table, count)), = [x for x in p.log if x[0] == 'call' and 'LdrFindEnumEntry' in x[1]]
        default = p.u.reg_read(X[0]) + (1 << 31) & 0xFFFFFFFF       # what it returns when the table doesn't have the id
        default -= 1 << 31
        out[name.split('(')[0][10:]] = default, list(struct.iter_unpack('<Ii', g.image[table:table + 8 * count]))
    return out


def interfaces(classes):
    """Which interfaces a typedef has, the general one first: they are the last functions of its table."""
    g = game()
    names, out = demangled(g), {}
    at = {a: names.get(n, n) for a, n in g.entry.items()}
    for cls in classes:
        table = symbol(cls, '')[3:]
        a, size = g.addr['_ZTV' + table], g.size['_ZTV' + table]
        slots = [at.get(x, '') for x, in struct.iter_unpack('<Q', g.image[a + 16:a + size])]
        out[cls] = [re.search(r'rc_ptr<(\w+)>', x)[1] for x in slots if '::BuildTypedefInterface(' in x]
    return out


# ---- writing ---------------------------------------------------------------------------------------------------------
HEADERS, SOURCES = 'include/MetroidPrime/ScriptLoader', 'src/MetroidPrime/ScriptLoader'
MADE = '// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.\n'
LAYOUT = {'bool': (1, 1), 'uchar': (1, 1), 'int': (4, 4), 'uint': (4, 4), 'float': (4, 4), 'CObjectId': (16, 4),
          'CGuid': (16, 4), 'CDataEnumValue': (4, 4), 'CStringCRC32': (4, 4), 'CVector3f': (12, 4), 'CColor4f': (16, 4),
          'CMayaSpline': (56, 8), 'CColorGradient': (232, 8), 'CDataEnumBitField': (104, 8), 'CTimelineData': (16, 8),
          'rstl::string': (24, 8)}
STREAMED = ('CMayaSpline', 'CColorGradient', 'CDataEnumBitField')
SMALL = ('SLdr', 'rstl::rc_ptr<')


def real(v):
    """A float's shortest text that gives the same bits."""
    f, = struct.unpack('<f', struct.pack('<I', v))
    for digits in range(1, 10):
        t = f'{f:.{digits}g}'
        if struct.unpack('<I', struct.pack('<f', float(t)))[0] == v:
            break
    return (t if '.' in t or 'e' in t else t + '.0') + 'f'


def looks_real(v):
    """Whether 32 bits that aren't 0 are a float rather than a count or an id."""
    f, = struct.unpack('<f', struct.pack('<I', v))
    return f == f and 1e-6 < abs(f) < 4e38


class Field:
    def __init__(self, at, kind, s, given, seen=None):
        self.at, self.kind, self.name, self.type = at, kind, None, kind
        self.list, self.enum, self.width = kind.startswith('list:'), '', 0
        raw = s['memory'][at:at + 4]
        value = int.from_bytes(raw, 'little')
        self.value, self.shared = value, at in s['shared']
        if self.list:
            item = kind[5:]
            self.item = 'rstl::string' if item == 'text' else item
            self.read = {'NUITextPaneGOC::ETextPaneSourceType': 'LdrToEnum_TextPaneSourceTypes'}.get(item)      # the only one
            self.type = f'TSLdrVector< {self.item.replace("<", "< ").replace(">", " >")} >'
        elif kind.startswith('enum:'):
            _, self.enum, width = kind.split(':')
            self.type, self.width = 'ELdr' + self.enum, int(width)
        elif kind == 'number:4':
            # the code can't tell the two apart, only a value can: the default or the ones in the game's rooms
            self.type = ('float' if looks_real(value) else 'int') if value else seen or 'uint'
        elif kind == 'number:1':
            self.type = 'uchar'
        elif kind == 'text':
            self.type = 'rstl::string'
        elif kind.startswith('typedef'):
            self.type = f'rstl::rc_ptr< {kind[8:] or "STypedefInterfaceProperties"} >'
        given = [given] if isinstance(given, str) else given or []
        self.name = next((x for x in given if re.match(r'm[A-Z]|x[0-9a-f]+_$', x)), None)
        self.type = next((x for x in given if x != self.name), self.type)

    def layout(self, sizes):
        if self.list:
            return 0x28, 8
        if self.enum:
            return self.width, self.width
        if self.type.startswith('rstl::rc_ptr'):
            return 16, 8
        return LAYOUT.get(self.type) or sizes[self.type]

    def suggestion(self):
        """What to call it if it's the only one of its type."""
        if self.enum:
            return 'm' + self.enum.replace('_MP1Enum', '')
        if self.type.startswith('SLdr'):
            return 'm' + self.type[4:].replace('_MP1Typedef', '')
        return {'CMayaSpline': 'mSpline', 'CColorGradient': 'mColorGradient', 'CTimelineData': 'mTimeline'}.get(self.type)

    def start(self, s):
        """Its value in the constructor, or None when it takes care of itself."""
        t = self.type
        if t in ('CObjectId', 'CDataEnumValue'):
            return t + '::Invalid()'
        if t == 'bool':
            return 'true' if self.value & 0xFF else 'false'
        if t == 'uchar':
            return str(self.value & 0xFF)
        if self.enum:
            return f'{t}({self.value & 0xFF if self.width == 1 else self.value - (self.value >> 31 << 32)})'
        if t == 'float':
            return real(self.value)
        if t == 'int':
            return str(self.value - (self.value >> 31 << 32))
        if t == 'uint':
            return str(self.value) if self.value < 100000 else hex(self.value)
        if t in ('CVector3f', 'CColor4f'):
            v = struct.unpack_from(f'<{LAYOUT[t][0] // 4}I', s['memory'], self.at)
            return f'{t}({", ".join(map(real, v))})'
        if t in ('CGuid', 'CDataEnumBitField'):     # with (), all of it starts as 0
            return ''
        if t == 'CStringCRC32':
            value, text = s['checksums'][self.at]
            return f'CStringCRC32({value:#x}, {json.dumps(text)})'
        if self.at in s['texts']:
            return f'rstl::string_l({json.dumps(s["texts"][self.at])})'

    def load(self):
        t, to = self.type, f'to.{self.name}'
        if self.list and self.read:
            return f'NScriptLoader::LoadEnums({to}, in, context, {self.read})'
        if self.list:
            how = 'Typedefs' if 'rc_ptr' in t else 'Structures' if 'SLdr' in t.replace('TSLdrVector', '') else \
                'Texts' if 'string' in t else 'Values'
            return f'NScriptLoader::Load{how}({to}, in, context)'
        if t.startswith('SLdr'):
            return f'{t}::Load({to}, in, context)'
        if self.enum:
            return f'{to} = LdrToEnum_{self.enum}(in)'
        if t in STREAMED:
            return f'{to}.AssignFromStream(in, context.GetArena())'
        if t == 'CStringCRC32':
            return f'{to}.FromStream(in)'
        if t == 'rstl::string':
            return f'{to} = NScriptStringPool::read_pooled_string(in, context.GetStringPool())'
        if 'rc_ptr' in t:
            return f'{to} = NScriptLoader::LoadTypedef< {t[14:-2]} >(in, context)'
        read = {'bool': 'Bool', 'uchar': 'Uint8', 'int': 'Int32', 'uint': 'Uint32', 'float': 'Real32'}
        return f'{to} = in.Read{read[t]}()' if t in read else f'{to} = {t}(in)'

    def copy(self):
        t = self.type
        if t.startswith('SLdr'):
            return f'{t}::DeepCopyTo(from.{self.name}, to.{self.name})'
        if t == 'rstl::string' and not self.shared or 'rc_ptr' in t or self.list and ('SLdr' in self.item or 'string' in self.item):
            return f'NScriptLoader::DeepCopy(from.{self.name}, to.{self.name})'
        return f'to.{self.name} = from.{self.name}'

    def measure(self):
        t = self.type
        if self.list:
            if 'SLdr' in self.item or 'string' in self.item:
                return f'NScriptLoader::AddListSize< {t[13:-2]} >(size, in)'
            return f'NScriptLoader::AddValuesSize< {t[13:-2]} >(size, in);\n      in.SkipAhead(bytes)'
        if t.startswith('SLdr') or t in STREAMED:
            return f'size += {t}::CalculateAllocatedMemorySize(in)'
        if 'rc_ptr' in t:
            return 'size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in)'


class Struct:
    def __init__(self, name, s, kinds, given, seen=None):
        self.name, self.s, self.interfaces = name, s, kinds
        self.fields = [Field(at, t, s, given.get(hex(at)), (seen or {}).get(hex(at))) for at, t in sorted(s['fields'].items())]
        hints = collections.Counter(f.suggestion() for f in self.fields)
        taken = {f.name for f in self.fields}
        for f in self.fields:
            hint = f.suggestion()
            f.name = f.name or (hint if hint and hints[hint] == 1 and hint not in taken else f'x{f.at:x}_')
        self.ids = sorted((at, i) for i, at in s['ids'].items())

    def needs(self):
        return sorted({x for f in self.fields for x in re.findall(r'\bSLdr\w+', f.type)} - {self.name})

    def layout(self, sizes):
        at, most = (8, 8) if self.s['base'] else (0, 1)
        for f in self.fields:
            size, align = f.layout(sizes)
            at = at + align - 1 & -align
            assert at == f.at, f'{self.name}: {f.name} would be at {at:#x}, not {f.at:#x}'
            at, most = at + size, max(most, align)
        size = max(at + most - 1 & -most, 1)
        assert self.s['size'] in (None, size), f'{self.name}: {size:#x} bytes, not {self.s["size"]:#x}'
        return size, most

    def header(self, size, becomes):
        """The .hpp. `becomes` is the class a typedef makes at run time, if any."""
        n, typedef = self.name, self.s['base'].startswith('STypedef')
        base = self.interfaces[-1] if self.interfaces else self.s['base']
        lines = [x for f in self.fields for x in [f'  {f.type} {f.name};']]
        lines += [''] if lines else []
        if self.s['base']:
            lines += [f'  {n}();', f'  {n}({n}&& other) = default;', f'  ~{n}() override;',
                      f'  {n}& operator=({n}&& other) = default;', '']
            if typedef:
                lines += ['  ETypedefInterfaceType GetTypedefInterfaceType() const override;']
            lines += ['  void Load(CInputStream& in, CScriptLoadContext& context) override;']
            if typedef:
                lines += ['  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;']
            for i in self.interfaces:
                lines += [f'  rstl::auto_ptr< {i[4:]} > BuildTypedefInterface(const rstl::rc_ptr< {i} >& self) const override;']
            if becomes:
                lines += [f'  rstl::auto_ptr< {becomes} > BuildTypedef(const rstl::rc_ptr< {n} >& self) const;']
            lines += ['']
        else:
            lines += [f'  {n}();', f'  {n}({n}&& other) = default;', f'  ~{n}();', f'  {n}& operator=({n}&& other) = default;', '']
        lines += [f'  static void Load({n}& to, CInputStream& in, CScriptLoadContext& context);',
                  '  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);',
                  f'  static void DeepCopyTo(const {n}& from, {n}& to);' if self.s['copies'] else '',
                  f'  static {n} MakeCopy(const {n}& from);']
        includes = ['NScriptLoader', *([base] if self.interfaces else []), *(['LdrEnums'] if any(f.enum or f.list and f.read for f in self.fields) else []),
                    *self.needs()]
        text = '#pragma once\n\n' + MADE + '\n' + ''.join(f'#include "MetroidPrime/ScriptLoader/{x}.hpp"\n' for x in sorted(set(includes)))
        for t, h in (('CColorGradient', 'Kyoto/Math/CColorGradient.hpp'), ('CTimelineData', 'Kyoto/CTimelineData.hpp'),
                     ('NUITextPaneGOC', 'MetroidPrime/NUITextPaneGOC.hpp')):
            if any(t in f.type for f in self.fields):
                text = text.replace('\n#include', f'\n#include "{h}"\n#include', 1)
        text += f'\nclass {becomes};\n' if becomes else ''
        body = '\n'.join(x for x in lines if x is not None).replace('\n\n\n', '\n\n')
        return f'{text}\nstruct {n} final{" : " + base if base else ""} {{\n{body}\n}};\nCHECK_SIZEOF({n}, {size:#x});\n'

    def source(self):
        n, s, typedef = self.name, self.s, self.s['base'].startswith('STypedef')
        by_place = {f.at: f for f in self.fields}
        out = [MADE + f'\n#include "MetroidPrime/ScriptLoader/{n}.hpp"\n']
        starts = [f'{f.name}({v})' for f in self.fields for v in [f.start(s)] if v is not None]
        out.append(f'{n}::{n}()' + ''.join(f'\n{"," if k else ":"} {x}' for k, x in enumerate(starts)) + ' {}\n')
        out.append(f'{n}::~{n}() {{}}\n')
        if typedef:
            out.append(f'ETypedefInterfaceType {n}::GetTypedefInterfaceType() const {{ return ETypedefInterfaceType({s["type"]:#010x}); }}\n')
        if s['base']:
            out.append(f'void {n}::Load(CInputStream& in, CScriptLoadContext& context) {{ Load(*this, in, context); }}\n')
        if typedef:
            out.append(f'rstl::ncrc_ptr< STypedefInterfaceProperties > {n}::Clone() const {{\n  rstl::ncrc_ptr< {n} > copy = '
                       f'rstl::make_ncrc_ptr< {n} >();\n  DeepCopyTo(*this, *copy);\n  return copy;\n}}\n')

        def loop(cases):
            body = ''.join(f'    case {i:#010x}:\n      {x};\n      break;\n' for i, x in cases)
            skip = '      in.SkipAhead(bytes);\n      break;\n'
            switch = f'    switch (id) {{\n{body}    default:\n{skip}    }}\n' if cases else '    in.SkipAhead(bytes);\n'
            return ('  const int count = in.ReadUint16();\n  for (int i = 0; i < count; ++i) {\n    const uint id = in.ReadUint32();\n'
                    f'    const ushort bytes = in.ReadUint16();\n{switch}  }}\n')
        out.append(f'void {n}::Load({n}& to, CInputStream& in, CScriptLoadContext& context) {{\n'
                   + loop([(i, by_place[at].load()) for at, i in self.ids]) + '}\n')
        out.append(f'rstl::memory_description {n}::CalculateAllocatedMemorySize(CInputStream& in) {{\n  rstl::memory_description size;\n'
                   + loop([(i, x) for at, i in self.ids for x in [by_place[at].measure()] if x]) + '  return size;\n}\n')
        if s['copies']:
            out.append(f'void {n}::DeepCopyTo(const {n}& from, {n}& to) {{\n' + ''.join(f'  {f.copy()};\n' for f in self.fields) + '}\n')
        out.append(f'{n} {n}::MakeCopy(const {n}& from) {{\n  {n} copy;\n' + ('  DeepCopyTo(from, copy);\n' if s['copies'] else '')
                   + '  return copy;\n}\n')
        if s['size'] is not None:
            out.append(f'SLDR_{"TYPEDEF" if typedef else "COMPONENT"}({n});\n')
        return '\n'.join(out)


def write(path, text):
    """Only touches a file that changes. Long lines are wrapped the way the rest of the source is."""
    path = os.path.join(ROOT, path)
    if os.path.exists(path):
        with open(path, encoding='utf-8') as f:
            if f.read() == text:
                return 0
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)
    return 1


def write_keepers():
    """The two functions that call every structure's ..._return_true, in the game's order, so that nothing gets left out."""
    g, n = game(), 0
    for at in ('workaround_deadcode_clangissue', 'workaround_deadcode_clangissueMP1'):
        a = g.addr[f'_Z{len(at)}{at}v']
        same, calls = {}, []
        for i in range(a, a + g.size[f'_Z{len(at)}{at}v'], 4):
            w = struct.unpack_from('<I', g.image, i)[0]
            if w >> 26 == 0x25:
                to = i + ((w & 0x3FFFFFF ^ 0x2000000) - 0x2000000) * 4
                names = sorted(re.fullmatch(r'_Z\d+(\w+)v', x)[1] for x in g.names[to])
                calls.append(names[same.get(to, 0) % len(names)])       # equal ones share an address: which is which is lost
                same[to] = same.get(to, 0) + 1
        text = MADE + '\n#include "MetroidPrime/ScriptLoader/SComplexPropertyLoadEntry.hpp"\n\n'
        text += ''.join(f'bool {c}();\n' for c in sorted(set(calls)))
        text += f'\nbool {at}() {{\n  bool result = {calls[0]}();\n' + ''.join(f'  result &= {c}();\n' for c in calls[1:])
        n += write(f'{SOURCES}/{at}.cpp', text + '  return result;\n}\n')
    return n


def write_enums(tables, width):
    text = '#pragma once\n\n' + MADE + '\n#include "types.h"\n\nclass CInputStream;\n\n// Enums of the game\'s code that its files '
    text += 'name by a number. The names of their values aren\'t in the game.\n'
    text += ''.join(f'enum ELdr{n} : {"uchar" if width.get(n) == 1 else "int"} {{}};\n' for n in sorted(tables)) + '\n'
    text += ''.join(f'ELdr{n} LdrToEnum_{n}(CInputStream& in);\n' for n in sorted(tables))
    code = MADE + '\n#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"\n\n#include "Kyoto/Streams/CInputStream.hpp"\n'
    code += '#include "MetroidPrime/ScriptLoader/SLdrEnumEntry.hpp"\n'
    for n, (default, rows) in sorted(tables.items()):
        code += f'\nELdr{n} LdrToEnum_{n}(CInputStream& in) {{\n  static const SLdrEnumEntry sEntries[] = {{\n'
        code += ''.join(f'      {{{i:#010x}, {v}}},\n' for i, v in rows) + '  };\n'
        code += f'  int value;\n  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, {len(rows)})) {{\n'
        code += f'    return ELdr{n}({default});\n  }}\n  return ELdr{n}(value);\n}}\n'
    return write(f'{HEADERS}/LdrEnums.hpp', text) + write(f'{SOURCES}/LdrEnums.cpp', code)


def write_interfaces(kinds):
    """The interfaces only show in the tables of what derives from them."""
    n, base = 0, {}
    for ks in kinds.values():
        for k, i in enumerate(ks):
            base.setdefault(i, set()).add(ks[k - 1] if k else 'STypedefInterfaceProperties')
    for i, of in sorted(base.items()):
        of = max(of, key=lambda x: x != 'STypedefInterfaceProperties')
        text = f'#pragma once\n\n{MADE}\n#include "MetroidPrime/ScriptLoader/{of}.hpp"\n#include "rstl/auto_ptr.hpp"\n'
        text += f'#include "rstl/rc_ptr.hpp"\n\nclass {i[4:]};\n\nstruct {i} : {of} {{\n'
        text += f'  using {of}::BuildTypedefInterface;\n' if of in base else ''
        text += f'  virtual rstl::auto_ptr< {i[4:]} > BuildTypedefInterface(const rstl::rc_ptr< {i} >& self) const = 0;\n}};\n'
        n += write(f'{HEADERS}/{i}.hpp', text)
    return n


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('only', nargs='?', default='')
    ap.add_argument('--read', action='store_true')
    a = ap.parse_args()
    kept = os.path.join(ROOT, 'build', 'sldr.pickle')
    if a.read or not os.path.exists(kept):
        m, known = model(), game().addr
        for c, s in m.items():          # SLdrCircle makes a CCircle
            s['becomes'] = f'C{c[4:]}' if f'_ZNK{len(c)}{c}12BuildTypedefERKN4rstl6rc_ptrIS_EE' in known else ''
        data = m, enums(), interfaces([c for c in m if m[c]['base'].startswith('STypedef')])
        with open(kept, 'wb') as f:
            pickle.dump(data, f)
    with open(kept, 'rb') as f:
        m, tables, kinds = pickle.load(f)
    def table(name):
        with open(os.path.join(ROOT, 'tools', name), encoding='utf-8') as f:
            return json.load(f)
    given, seen = table('sldr.json'), table('sldr_types.json')
    structs = {c: Struct(c, s, kinds.get(c, []), given.get(c, {}), seen.get(c)) for c, s in m.items()}
    sizes, wrong = {}, []

    def size(c):
        if c not in sizes:
            for x in structs[c].needs():
                if x in structs:
                    size(x)
            sizes[c] = structs[c].layout(sizes)
    for c in structs:
        try:
            size(c)
        except (AssertionError, KeyError) as e:
            wrong.append(str(e))
            sizes[c] = 0, 8
    for x in wrong:
        print('LAYOUT', x)
    for d in (HEADERS, SOURCES):
        os.makedirs(os.path.join(ROOT, d), exist_ok=True)
    n = write_keepers() + write_interfaces(kinds) + write_enums(tables, {f.enum: f.width for s in structs.values() for f in s.fields if f.enum})
    for c, s in structs.items():
        if a.only in c:
            n += write(f'{HEADERS}/{c}.hpp', s.header(sizes[c][0], s.s['becomes'])) + write(f'{SOURCES}/{c}.cpp', s.source())
    print(f'{len(structs)} structures, {sum(len(s.fields) for s in structs.values())} fields, {len(tables)} enums; {n} files changed')


if __name__ == '__main__':
    main()
