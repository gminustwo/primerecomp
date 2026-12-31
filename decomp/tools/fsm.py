"""Writes what the state machine editor attaches to states, triggers and functions (SLdrFSMEditor...): fsm.py [--read]

The 97 structures were made by one of Retro's own tools, like the property structures of tools/sldr.py, whose emulator this
uses: it runs the game's loader once for each property id and notes where the value goes. tools/check.py grades the result.

  --read   run the game's functions again (else build/fsm.pickle from last time is used)

A field is named after its type where that is clear, or x10_ after its place. To name one, or to correct its type, add it to
tools/fsm.json and run this again: {"SLdrFSMEditorPASOneShot": {"0x54": "mLoop", "0x58": ["mTime", "float"]}}.
"""
import argparse
import collections
import json
import os
import pickle
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sldr  # noqa: E402
from check import ROOT, game  # noqa: E402
from sldr import CONTEXT, STREAM, THIS, Probe, constants, looks_real, property_of, real, write  # noqa: E402

HEADERS, SOURCES = 'include/MetroidPrime/FSM', 'src/MetroidPrime/FSM'
MADE = '// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.\n'
SIZES = {'bool': (1, 1), 'int': (4, 4), 'uint': (4, 4), 'float': (4, 4), 'CDataEnumValue': (4, 4), 'CObjectId': (16, 4),
         'CFSMParameterData': (0x48, 4), 'CFSMParameterEnum': (8, 4), 'rstl::string': (24, 8)}
INCLUDES = {'CDataEnumValue': 'Kyoto/CDataEnumValue.hpp', 'CObjectId': 'Kyoto/CObjectId.hpp', 'rstl::string': 'rstl/string.hpp',
            'CFSMParameterData': 'MetroidPrime/FSM/CFSMParameterData.hpp', 'CFSMParameterEnum': 'MetroidPrime/FSM/CFSMParameterEnum.hpp'}


class Placed(Probe):
    """The first block a loader asks for is its structure: put it where writes are noted."""

    def alloc(self, size):
        if self.first:
            self.first = False
            return THIS
        return super().alloc(size)

    def run(self, *args, **more):
        self.first = True
        return super().run(*args, **more)


def loader(cls):
    name = 'Load' + cls[4:]
    return f'_Z{len(name)}{name}R12CInputStreamRN4rstl29shared_owned_memory_allocatorINS1_17rmemory_allocatorEEE'


def read():
    """{class: its size, {id: (offset, type)}, and its memory after the constructor over zeros and over 0xAA}"""
    sldr.VALUES = collections.defaultdict(lambda: 4, sldr.VALUES)
    p, out = Placed(game()), {}
    for cls in sorted({m[2] for n in p.g.addr for m in [re.match(r'_ZN(\d+)(SLdrFSMEditor\w+)C1Ev$', n)] if m}):
        load, ids = loader(cls), {}
        assert p.run(load, [STREAM, CONTEXT], struct.pack('<H', 0)) is None, cls
        start, size = len(p.log), next(x[1] for x in p.log if x[0] == 'new')
        for i in constants(p.g, load):
            data = struct.pack('<HIHI', 1, i, 0x40, 2) + bytes(range(0x11, 0x91))
            err, log = p.run(load, [STREAM, CONTEXT], data), p.log[start:]
            if log and log[0][0] == 'call' and 'ReadBytes' in log[0][1]:
                continue            # not one it knows
            assert err is None and log, (cls, hex(i))
            ids[i] = (None, 'skipped') if log[0][0] == 'skip' else property_of(log)
        memory = []
        for fill in (0, 0xAA):
            p.run(f'_ZN{len(cls)}{cls}C1Ev', [THIS], objects=[(THIS, bytes([fill]) * 0x1000)])
            memory.append(bytes(p.u.mem_read(THIS, size)))
        out[cls] = size, ids, memory
    return out


class Structure:
    def __init__(self, name, made, given):
        self.name, (self.size, ids, (self.zeros, self.others)) = name, made
        self.fields = {}            # offset: [type, name, how to load it]
        for i, (at, kind) in ids.items():
            if kind != 'skipped':
                self.fields[at] = [self.type_of(at, kind), None]
        at = 12
        for next_, size in sorted((a, SIZES[f[0]][0]) for a, f in self.fields.items()) + [(self.size, 0)]:
            if next_ - (at + 7 & ~7) >= 24:         # a text, which the released game skips
                self.fields[at + 7 & ~7] = ['rstl::string', None]
                assert 'skipped' in {k for _, k in ids.values()}, name
            at = next_ + size
        self.ids = sorted((next(a for a, f in self.fields.items() if f[0] == 'rstl::string') if at is None else at, i)
                          for i, (at, _) in ids.items())
        hints = {'CFSMParameterData': 'mParameters', 'CFSMParameterEnum': 'mParameter', 'rstl::string': 'mMessage', 'CObjectId': 'mObjectId'}
        many = collections.Counter(f[0] for f in self.fields.values())
        for at, f in self.fields.items():
            own = given.get(hex(at), [])
            own = [own] if isinstance(own, str) else own
            f[1] = next((x for x in own if re.match(r'm[A-Z]', x)), hints[f[0]] if many[f[0]] == 1 and f[0] in hints else f'x{at:x}_')
            f[0] = next((x for x in own if x in SIZES), f[0])

    def type_of(self, at, kind):
        if kind != 'number:4':
            return kind
        value = struct.unpack_from('<I', self.zeros, at)[0]
        if value:
            return 'float' if looks_real(value) else 'int'
        return 'float' if re.search('Real32|Float', self.name) else 'int' if 'Integer' in self.name else 'uint'

    def start(self, at, t):
        """A field's value in the constructor, or None when it takes care of itself or isn't set."""
        size = SIZES[t][0]
        if t == 'CObjectId':
            return 'gkInvalidAssetId'
        if t not in ('bool', 'int', 'uint', 'float') or self.zeros[at:at + size] != self.others[at:at + size]:
            return None
        v = int.from_bytes(self.zeros[at:at + size], 'little')
        return ('true' if v else 'false') if t == 'bool' else real(v) if t == 'float' else str(v - (v >> 31 << 32) if t == 'int' else v)

    def load(self, t):
        read = {'bool': 'Bool', 'int': 'Int32', 'uint': 'Uint32', 'float': 'Real32'}.get(t)
        return f'in.Read{read}()' if read else f'{t}(in)'

    def header(self):
        n = self.name
        at = 12
        for a, (t, _) in sorted(self.fields.items()):
            size, align = SIZES[t]
            assert a == at + align - 1 & -align, f'{n}: {t} at {a:#x}, after {at:#x}'
            at = a + size
        assert self.size == at + 7 & ~7, f'{n}: {self.size:#x} bytes, not {at:#x}'
        needs = sorted({'MetroidPrime/FSM/CFSMProperties.hpp', *(INCLUDES[t] for t, _ in self.fields.values() if t in INCLUDES)})
        fields = ''.join(f'  {t} {f};\n' for _, (t, f) in sorted(self.fields.items()))
        return ('#pragma once\n\n' + MADE + '\n' + ''.join(f'#include "{x}"\n' for x in needs) +
                f'\nstruct {n} final : public SLdrFSMEditorData {{\n{fields}{chr(10) if fields else ""}'
                f'  {n}();\n  ~{n}() override;\n\n  static const {n}* GetProperties(const CFSMProperties& properties);\n}};\n'
                f'CHECK_SIZEOF({n}, {self.size:#x});\n\n{n}* {"Load" + n[4:]}(CInputStream& in, SLdrAllocator& allocator);\n')

    def source(self):
        n, crc = self.name, struct.unpack_from('<I', self.zeros, 8)[0]
        starts = [f'SLdrFSMEditorData({crc:#010x})'] + [f'{f}({v})' for a, (t, f) in sorted(self.fields.items()) for v in [self.start(a, t)] if v]
        cases = ''.join(f'    case {i:#010x}:\n      ' + ('in.SkipAhead(in.ReadInt32());' if self.fields[at][0] == 'rstl::string' else
                                                       f'to->{self.fields[at][1]} = {self.load(self.fields[at][0])};') + '\n      break;\n'
                        for at, i in self.ids)
        skip = 'in.ReadBytes(nullptr, bytes);\n'
        body = f'    switch (id) {{\n{cases}    default:\n      {skip}      break;\n    }}\n' if cases else f'    {skip}'
        return (f'{MADE}\n#include "MetroidPrime/FSM/{n}.hpp"\n\n#include "rstl/new.hpp"\n\n'
                f'{n}::{n}()\n: ' + '\n, '.join(starts) + f' {{}}\n\n{n}::~{n}() {{}}\n\n'
                f'const {n}* {n}::GetProperties(const CFSMProperties& properties) {{\n'
                f'  return static_cast< const {n}* >(properties.Find({crc:#010x}));\n}}\n\n'
                f'{n}* {"Load" + n[4:]}(CInputStream& in, SLdrAllocator& allocator) {{\n  {n}* to;\n  allocator.allocate(to, 1);\n'
                f'  ::new (static_cast< void* >(to)) {n}();\n  const int count = in.ReadUint16();\n  for (int i = 0; i < count; ++i) {{\n'
                f'    const uint id = in.ReadUint32();\n    const ushort bytes = in.ReadUint16();\n{body}  }}\n  return to;\n}}\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--read', action='store_true')
    a = ap.parse_args()
    kept = os.path.join(ROOT, 'build', 'fsm.pickle')
    if a.read or not os.path.exists(kept):
        data = read()
        with open(kept, 'wb') as f:
            pickle.dump(data, f)
    with open(kept, 'rb') as f:
        data = pickle.load(f)
    with open(os.path.join(ROOT, 'tools', 'fsm.json'), encoding='utf-8') as f:
        given = json.load(f)
    n = 0
    for name, made in data.items():
        s = Structure(name, made, given.get(name, {}))
        n += write(f'{HEADERS}/{name}.hpp', s.header()) + write(f'{SOURCES}/{name}.cpp', s.source())
    print(f'{len(data)} structures; {n} files changed')


if __name__ == '__main__':
    main()
