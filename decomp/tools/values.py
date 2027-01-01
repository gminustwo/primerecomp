"""values.py [--show STRUCT]: tells floats from whole numbers in the script structures by the values in the game's rooms.

The loaders only show that a property takes four bytes. This reads the properties of every object in the player's extracted
files (config.json's "romfs", or --romfs) and writes tools/sldr_types.json: for each structure, the places of the fields whose
values settle it, "float" or "int". Only these answers are kept, never values. tools/sldr.py uses them.
"""
import argparse
import collections
import glob
import json
import os
import pickle
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))


def chunks(d, at, end):
    """The forms and chunks between two places: id, start, end."""
    while at < end:
        if d[at:at + 4] == b'RFRM':
            size, _, kind = struct.unpack_from('<QQ4s', d, at + 4)
            at += 32
        else:
            kind, size, _, skip = struct.unpack_from('<4sQIQ', d, at)
            at += 24 + skip
        yield kind, at, at + size
        at += size


def rooms(romfs):
    """The contents of every room, once each."""
    seen = set()
    for path in sorted(glob.glob(os.path.join(glob.escape(romfs), '**', '*.pak'), recursive=True)):
        with open(path, 'rb') as f:
            head = f.read(64)
            if head[20:24] != b'PACK' or head[52:56] != b'TOCC':
                continue
            toc = f.read(struct.unpack_from('<Q', head, 36)[0])
            for kind, a, _ in chunks(toc, 0, len(toc)):
                if kind != b'ADIR':
                    continue
                for i in range(struct.unpack_from('<I', toc, a)[0]):
                    k, name, _, _, at, full, size = struct.unpack_from('<4s16sIIQQQ', toc, a + 4 + 52 * i)
                    if k == b'ROOM' and name not in seen:
                        seen.add(name)
                        f.seek(at)
                        yield unpack(f.read(size), full)


def unpack(d, full):
    """Undoes the packages' LZSS, where a file has it."""
    if len(d) == full:
        return d
    mode, at, out = struct.unpack_from('<I', d)[0], 4, bytearray()
    if not mode:
        return d[4:]
    group, bits, left = 1 << mode - 1, 0, 0
    while at < len(d):
        if not left:
            bits, left, at = d[at], 8, at + 1
        if bits & 0x80:
            n, back = (d[at] >> 4) + 4 - mode, ((d[at] & 15) << 8 | d[at + 1]) << mode - 1
            for _ in range(n * group):
                out.append(out[-back])
            at += 2
        else:
            out += d[at:at + group]
            at += group
        bits, left = bits << 1, left - 1
    assert len(out) == full
    return bytes(out)


def properties(d, at):
    """The properties of a structure: id, start, end. Then where it ends."""
    n, out = struct.unpack_from('<H', d, at)[0], []
    at += 2
    for _ in range(n):
        i, size = struct.unpack_from('<IH', d, at)
        out.append((i, at + 6, at + 6 + size))
        at += 6 + size
        if at > len(d):
            raise ValueError('a property is longer than its file')
    return out, at


def is_list(d):
    """Whether an object is a list of properties: one kind has a fixed layout of its own."""
    try:
        return properties(d, 4)[1] == len(d)
    except (ValueError, struct.error):
        return False


WIDTH = {'number:4': 4, 'bool': 1, 'CObjectId': 16, 'CGuid': 16, 'CDataEnumValue': 40, 'CStringCRC32': 4, 'CVector3f': 12,
         'CColor4f': 16}


def fits(d, a, b, kind):
    """Whether a value can be of this kind."""
    if kind == 'typedef' or kind.startswith('rc_ptr'):
        return b - a == 4 or b - a > 6 and struct.unpack_from('<H', d, a + 4)[0] == b - a - 6
    return b - a == (4 if kind.startswith('enum:') else WIDTH.get(kind, b - a))


class Reader:
    def __init__(self, model):
        self.model = model
        self.values = collections.defaultdict(collections.Counter)      # (structure, place): value -> how often
        self.types, self.unknown, self.failed = {}, collections.Counter(), collections.Counter()

    def which(self, kind, d=b'', found=()):
        """The structure of a kind of component or typedef: the only one all the properties seen so far fit."""
        have = self.types.get(kind)
        if have is None:
            typedef = isinstance(kind, tuple)
            have = {c for c, s in self.model.items() if s['base'].startswith('STypedef') == typedef and s['ids']}
        for i, a, b in found:
            have = {c for c in have if i in self.model[c]['ids'] and
                    fits(d, a, b, self.model[c]['fields'].get(self.model[c]['ids'][i], ''))}
        self.types[kind] = have
        return next(iter(have)) if len(have) == 1 else None

    def structure(self, d, at, cls):
        found, end = properties(d, at)
        s = self.model[cls]
        for i, a, b in found:
            place = s['ids'].get(i)
            if place is None:
                self.unknown[cls, i] += 1
                continue
            try:
                self.value(d, a, b, cls, place, s['fields'].get(place, ''))
            except (struct.error, ValueError, IndexError) as e:
                self.failed[cls, place, s['fields'].get(place), str(e)] += 1
        return end

    def value(self, d, a, b, cls, place, kind):
        if kind == 'number:4':
            if b - a == 4:
                self.values[cls, place][struct.unpack_from('<I', d, a)[0]] += 1
            else:
                self.failed[cls, place, kind, f'{b - a} bytes'] += 1
        elif kind in self.model:
            self.structure(d, a, kind)
        elif kind == 'typedef' or kind.startswith('rc_ptr'):
            self.typedef(d, a)
        elif kind.startswith('list:'):
            item, n = kind[5:], struct.unpack_from('<I', d, a)[0]
            a += 4
            for _ in range(n if item in self.model or 'rc_ptr' in item or item == 'typedef' else 0):
                a = self.structure(d, a, item) if item in self.model else self.typedef(d, a)

    def typedef(self, d, a):
        kind, = struct.unpack_from('<I', d, a)
        if not kind:                    # none
            return a + 4
        size, = struct.unpack_from('<H', d, a + 4)
        if size:
            found, _ = properties(d, a + 6)
            cls = self.which(('typedef', kind), d, found)
            if cls:
                self.structure(d, a + 6, cls)
        return a + 6 + size


def verdict(values):
    """What the values that aren't 0 are, if they agree."""
    seen = [v for v in values if v & 0x7FFFFFFF]
    if not seen:
        return None
    small = sum(v < 1 << 23 or v >= 0xFF800000 for v in seen)       # as floats: too small to mean anything, or none
    reals = [struct.unpack('<f', struct.pack('<I', v))[0] for v in seen]
    fine = sum(v < 0xFF800000 and 1e-9 < abs(f) < 1e12 for v, f in zip(seen, reals))
    if small == len(seen):
        return 'int'
    return 'float' if fine == len(seen) else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--romfs')
    ap.add_argument('--show', help='count what was seen in one structure')
    a = ap.parse_args()
    conf = os.path.join(ROOT, 'config.json')
    romfs = a.romfs or (json.load(open(conf, encoding='utf-8')).get('romfs') if os.path.exists(conf) else None)
    if not romfs:
        sys.exit('where are the extracted files? --romfs FOLDER')
    with open(os.path.join(ROOT, 'build', 'sldr.pickle'), 'rb') as f:
        model = pickle.load(f)[0]
    r, objects = Reader(model), []
    for d in rooms(romfs):
        for kind, x, y in chunks(d, 32, 32 + struct.unpack_from('<Q', d, 4)[0]):
            if kind == b'SDTA':
                objects += [d[p:q] for k, p, q in chunks(d, x, y) if k == b'SDEN' and q - p > 4]    # some have no properties
    odd = {d[:4] for d in objects if not is_list(d)}
    objects = [d for d in objects if d[:4] not in odd]
    for turn in range(3):               # first which structure each kind is, then the values
        r.values.clear(), r.unknown.clear(), r.failed.clear()
        for d in objects:
            kind, = struct.unpack_from('<I', d)
            cls = r.which(kind, d, properties(d, 4)[0])
            if cls:
                r.structure(d, 4, cls)
    out, count = collections.defaultdict(dict), collections.Counter()
    for (cls, place), values in sorted(r.values.items()):
        v = verdict(values)
        count[v] += 1
        if v:
            out[cls][hex(place)] = v
        if a.show == cls:
            print(hex(place), v, len(values), 'different')
    whole = sum(k == 'number:4' for s in model.values() for k in s['fields'].values())
    kinds = [k for k, v in r.types.items() if v is not None]
    known = sum(r.which(k) is not None for k in kinds)
    for k in kinds:
        if len(r.types[k]) < 9 and not r.which(k):
            print('    open:', hex(k[1]) if isinstance(k, tuple) else hex(k), *sorted(r.types[k]))
    print(f'{len(odd)} kind of object skipped: not a list of properties')
    print(f'{len(objects)} objects; {known} of {len(kinds)} kinds of component and typedef known; {whole} number fields: '
          f'{count["float"]} float, {count["int"]} int, {count[None]} seen but open')
    print(f'{sum(r.unknown.values())} unknown properties, {sum(r.failed.values())} values that didn\'t fit')
    for k, n in r.failed.most_common(8):
        print('   ', n, *k)
    text = ',\n'.join(f'  "{c}": {json.dumps(v)}' for c, v in sorted(out.items()))
    with open(os.path.join(ROOT, 'tools', 'sldr_types.json'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('{\n' + text + '\n}\n')


if __name__ == '__main__':
    main()
