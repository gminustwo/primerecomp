"""The files of a GameCube or Wii disc, out of what the player has of it: an image (.iso, .gcm, .rvz, .wia, .ciso) or the
folder Dolphin extracts a disc into. And those of Metroid Prime 4: a .nup file (nup.py) or the folder of its extracted
romfs.

A Wii disc's own data is encrypted, and this port has no keys and reads none. Dolphin's .rvz and .wia hold that data
already decrypted, so those work, and so does an extracted folder; a Wii .iso or .wbfs is refused with a message that says
what to do. A GameCube disc isn't encrypted. A Switch game's .xci or .nsp is refused in the same way.
"""

import bz2
import lzma
import os
import struct

GAMECUBE, WII = 1, 2
PRIME4 = 'Worlds/Suits/universeRoom.pak'  # Samus and what is always loaded with her
WII_MAGIC, GAMECUBE_MAGIC = 0x5D1C9EA3, 0xC2339F3D


class DiscError(Exception):
    """What is wrong with the disc, in words for the player."""


CUT_OFF = 'This disc image is incomplete: part of the file is missing. Copy it or make it again.'


def _exactly(f, at, size):
    f.seek(at)
    b = f.read(size)
    if len(b) != size:
        raise DiscError(CUT_OFF)
    return b


def _zstd(data):
    try:
        import zstandard
    except ImportError:
        from compression import zstd  # (Python 3.14 has its own)

        return zstd.decompress(data)
    return zstandard.ZstdDecompressor().decompressobj().decompress(data)


class _Plain:
    """An image as it is on the disc."""

    def __init__(self, f):
        self.f = f

    def read(self, at, size):
        return _exactly(self.f, at, size)


class _Ciso:
    """A CISO: a map of 2 MB blocks, the empty ones left out."""

    def __init__(self, f):
        self.f = f
        f.seek(0)
        head = f.read(0x8000)
        self.block = struct.unpack_from('<I', head, 4)[0]
        self.map, n = [], 0
        for used in head[8:]:
            self.map.append(n if used else None)
            n += bool(used)

    def read(self, at, size):
        out = bytearray()
        while size > 0:
            k, o = divmod(at, self.block)
            n = min(size, self.block - o)
            where = self.map[k] if k < len(self.map) else None
            if where is None:
                out += bytes(n)
            else:
                out += _exactly(self.f, 0x8000 + where * self.block + o, n)
            at += n
            size -= n
        return bytes(out)


class _Rvz:
    """Dolphin's .rvz and .wia (docs/WiaAndRvz.md in Dolphin's source)."""

    def __init__(self, f):
        self.f = f
        f.seek(0)
        magic, _, _, head2 = struct.unpack('>4s3I', f.read(16))
        self.rvz = magic == b'RVZ\1'
        whole = struct.unpack('>Q', _exactly(f, 0x2C, 8))[0]
        if f.seek(0, 2) < whole:
            raise DiscError(CUT_OFF)
        d = _exactly(f, 0x48, head2)
        self.kind, self.method, _, self.chunk = struct.unpack_from('>2IiI', d, 0)
        self.head = d[0x10:0x90]
        n_part, part_size, part_at = struct.unpack_from('>2IQ', d, 0x90)
        n_raw, raw_at, raw_size = struct.unpack_from('>IQI', d, 0xB4)
        n_group, group_at, group_size = struct.unpack_from('>IQI', d, 0xC4)
        self.lzma_props = d[0xD5 : 0xD5 + d[0xD4]]
        parts = _exactly(f, part_at, n_part * part_size)
        # (each partition: a key, not looked at, then two runs of sectors: first, count, first group, groups)
        self.parts = [
            [struct.unpack_from('>4I', parts, i * part_size + 16 + 16 * j) for j in range(2)] for i in range(n_part)
        ]
        raw = self._unpack(self._at(raw_at, raw_size), n_raw * 0x18)
        self.raw = []
        for i in range(n_raw):
            at, size, group, count = struct.unpack_from('>2Q2I', raw, 0x18 * i)
            self.raw.append((at - at % 0x8000, size + at % 0x8000, group, count))
        size = 12 if self.rvz else 8
        table = self._unpack(self._at(group_at, group_size), n_group * size)
        self.groups = [struct.unpack_from('>3I' if self.rvz else '>2I', table, size * i) for i in range(n_group)]
        self.last = {}

    def _at(self, at, size):
        return _exactly(self.f, at, size)

    def _unpack(self, data, size):
        m = self.method
        if m == 0:
            return data
        if m == 1:  # PURGE: runs of bytes between zeros, then a SHA-1
            out, o = bytearray(size), 0
            while o < len(data) - 20:
                at, n = struct.unpack_from('>2I', data, o)
                out[at : at + n] = data[o + 8 : o + 8 + n]
                o += 8 + n
            return bytes(out)
        if m == 2:
            return bz2.decompress(data)
        if m == 3:
            p = self.lzma_props
            f = {
                'id': lzma.FILTER_LZMA1,
                'dict_size': struct.unpack_from('<I', p, 1)[0],
                'lc': p[0] % 9,
                'lp': p[0] // 9 % 5,
                'pb': p[0] // 45,
            }
            return lzma.LZMADecompressor(lzma.FORMAT_RAW, filters=[f]).decompress(data)
        if m == 4:
            p = self.lzma_props[0]
            size = 0xFFFFFFFF if p == 40 else (2 | p & 1) << (p // 2 + 11)
            return lzma.LZMADecompressor(
                lzma.FORMAT_RAW, filters=[{'id': lzma.FILTER_LZMA2, 'dict_size': size}]
            ).decompress(data)
        if m == 5:
            return _zstd(data)
        raise DiscError(
            "This disc image is packed in a way that isn't known here. In Dolphin, convert it to RVZ again."
        )

    def _group(self, i, size, lists):
        """group i's data, size bytes; lists: how many lists of hash exceptions come first (Wii partitions)"""
        if (i, lists) in self.last:
            return self.last[i, lists]
        g = self.groups[i]
        n, packed = g[1], self.method > 0
        if self.rvz:
            packed, n = bool(n >> 31), n & 0x7FFFFFFF
        if not n:
            out = bytes(size)
        else:
            d = self._at(g[0] * 4, n)
            if packed:
                d = self._unpack(d, size + 0x10000)
            o = 0
            for _ in range(lists):
                o += 2 + 22 * struct.unpack_from('>H', d, o)[0]
            if lists and (not packed or self.method < 2):
                o = (o + 3) & ~3
            d = d[o:]
            if self.rvz and g[2]:  # runs of data, and of the disc's random filling: not needed here, left as zeros
                out, o = bytearray(), 0
                while o + 4 <= len(d) and len(out) < size:
                    n = struct.unpack_from('>I', d, o)[0]
                    o += 4
                    if n >> 31:
                        out += bytes(n & 0x7FFFFFFF)
                        o += 68
                    else:
                        out += d[o : o + n]
                        o += n
                d = bytes(out)
            out = d[:size] + bytes(max(0, size - len(d)))
        if len(self.last) > 24:
            self.last.pop(next(iter(self.last)))
        self.last[i, lists] = out
        return out

    def _run(self, at, size, group, chunk, lists, total):
        out = bytearray()
        while size > 0:
            k, o = divmod(at, chunk)
            whole = min(chunk, total - k * chunk)
            n = min(size, whole - o)
            if n <= 0:
                break
            out += self._group(group + k, whole, lists)[o : o + n]
            at += n
            size -= n
        return out

    def read(self, at, size):
        if at < 0x80:
            n = min(size, 0x80 - at)
            return self.head[at : at + n] + (self.read(at + n, size - n) if size > n else b'')
        for start, length, group, _ in self.raw:
            if start <= at < start + length:
                out = self._run(at - start, min(size, start + length - at), group, self.chunk, 0, length)
                return bytes(out) + (self.read(at + len(out), size - len(out)) if size > len(out) > 0 else b'')
        return bytes(size)

    def read_part(self, part, at, size):
        """decrypted data of a Wii partition: 0x7c00 bytes of each sector of 0x8000"""
        first, out, chunk = self.parts[part][0][0], bytearray(), self.chunk // 0x8000 * 0x7C00
        for start, count, group, _ in self.parts[part]:
            a, n = (start - first) * 0x7C00, count * 0x7C00
            if size > 0 and a <= at < a + n:
                d = self._run(at - a, min(size, a + n - at), group, chunk, max(1, self.chunk // 0x200000), n)
                out += d
                at += len(d)
                size -= len(d)
        return bytes(out)


class Folder:
    """An extracted disc: files/ beside sys/, or the files themselves."""

    def __init__(self, path):
        self.files = {}
        for part in ('romfs', ''):
            p = os.path.join(path, part, *PRIME4.split('/'))
            if os.path.isfile(p):
                self.files[PRIME4] = p
                return
        inside = [os.path.join(path, *p) for p in (('files',), ('DATA', 'files'), ())]
        root = next((p for p in inside if os.path.isdir(p)), path)
        # (only where the games have their packages: a folder picked by mistake may hold a whole drive)
        for part in ('', 'MP1/', 'MP2/', 'MP3/'):
            d = os.path.join(root, part)
            if os.path.isdir(d):
                self.files.update((part + e.name, e.path) for e in os.scandir(d) if e.is_file())
        if not any(n.lower().endswith('.pak') for n in self.files):
            raise DiscError("There's no Metroid Prime game in this folder. Pick the one with the disc's extracted files.")

    def names(self):
        return list(self.files)

    def read(self, name, at, size):
        with open(self.files[name], 'rb') as f:
            f.seek(at)
            return f.read(size)

    def real(self, name, progress=None):
        return self.files[name]

    def size(self, name):
        return os.path.getsize(self.files[name])


class Image:
    """A disc image's file system."""

    def __init__(self, path):
        f = open(path, 'rb')
        magic = f.read(4)
        if magic in (b'RVZ\1', b'WIA\1'):
            d = _Rvz(f)
        elif magic == b'CISO':
            d = _Ciso(f)
        elif magic == b'WBFS':
            raise DiscError(NEEDS_RVZ)
        elif magic in (b'PFS0', b'HFS0') or f.seek(0x100) and f.read(4) == b'HEAD':
            raise DiscError(NEEDS_NUP)
        else:
            d = _Plain(f)
        head = d.read(0, 0x20)
        wii, gamecube = struct.unpack_from('>2I', head, 0x18)
        self.id = head[:6].decode('latin1')
        if wii == WII_MAGIC:
            if not isinstance(d, _Rvz):
                raise DiscError(NEEDS_RVZ)
            if not d.parts:
                raise DiscError(NEEDS_RVZ)
            # (the game's partition is the one with the files: an update partition comes first)
            part = max(range(len(d.parts)), key=lambda i: sum(x[1] for x in d.parts[i]))
            self._read, shift = lambda at, size: d.read_part(part, at, size), 2
        elif gamecube == GAMECUBE_MAGIC:
            self._read, shift = d.read, 0
        else:
            raise DiscError("This isn't a GameCube or Wii disc image.")
        at, size = (x << shift for x in struct.unpack('>2I', self._read(0x424, 8)))
        fst = self._read(at, size)
        count = struct.unpack_from('>I', fst, 8)[0] if len(fst) >= 12 else 0
        if not 0 < count * 12 <= len(fst):
            raise DiscError('This disc image is damaged: its list of files is unreadable.')
        names, self.files, folders = count * 12, {}, [(count, '')]
        for i in range(1, count):
            while i >= folders[-1][0]:
                folders.pop()
            kind, where, n = struct.unpack_from('>3I', fst, 12 * i)
            s = names + (kind & 0xFFFFFF)
            name = folders[-1][1] + fst[s : fst.index(b'\0', s)].decode('latin1')
            if kind >> 24:
                folders.append((n, name + '/'))
            else:
                self.files[name] = (where << shift, n)

    def names(self):
        return list(self.files)

    def read(self, name, at, size):
        start, n = self.files[name]
        return self._read(start + at, max(0, min(size, n - at)))

    def size(self, name):
        return self.files[name][1]


NEEDS_RVZ = (
    "A Wii disc's .iso or .wbfs file is encrypted, and this port has no keys. In Dolphin, right-click the game, "
    "choose Convert File, pick RVZ, and choose the new file here. The folder Dolphin's Extract Entire Disc makes "
    "works too."
)


NEEDS_NUP = (
    "A Switch game's .xci or .nsp file is encrypted, and this port has no keys. Your copy of Metroid Prime 4 works as a "
    ".nup file or as a folder with the game's extracted romfs."
)


def open_disc(path, work=None):
    """work: a folder for what has to be unpacked"""
    if os.path.isdir(path):
        return Folder(path)
    with open(path, 'rb') as f:
        if f.read(3) == b'NUP':
            from nup import Nup

            return Nup(path, work or path + '.work')
    return Image(path)
