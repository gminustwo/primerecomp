"""The files in a .nup: a Switch game that its owner has unpacked and packed again, not encrypted, updates and all
(https://github.com/a55uka/nup). Only what the costumes need: the romfs, by name."""

import hashlib
import os
import struct

from disc import DiscError

DAMAGED = 'This .nup file is damaged or incomplete. Copy it or make it again.'
NEWER = 'This .nup file is of a newer kind than this version knows.'
NONE = 0xFFFFFFFF
BASE, UPDATE = 0, 1


class Nup:
    def __init__(self, path, work):
        """work: a folder where files can be unpacked"""
        self.path, self.work, self.unpacked = path, work, {}
        self.length = os.path.getsize(path)
        with open(path, 'rb') as f:
            head = f.read(0x80)
            if len(head) < 0x80 or head[:3] != b'NUP':
                raise DiscError(DAMAGED)
            if head[3] != 1 or struct.unpack_from('<I', head, 0x4C)[0]:
                raise DiscError(NEWER)
            at, size = struct.unpack_from('<2Q', head, 8)
            blobs, length = struct.unpack_from('<2Q', head, 0x38)
            if length != self.length or at + size > blobs or blobs > length:
                raise DiscError(DAMAGED)
            f.seek(at)
            toc = f.read(size)
        if hashlib.sha256(toc).digest() != head[0x18:0x38] or toc[:4] != b'TOC\1':
            raise DiscError(DAMAGED)
        try:
            self.files = self._romfs(toc)
        except (struct.error, IndexError, UnicodeDecodeError):
            raise DiscError(DAMAGED)

    def _romfs(self, toc):
        """{name in the romfs: (size, where, packed size, codec, checksum)}, of the game with its newest update"""
        count = struct.unpack_from('<I', toc, 4)[0]
        dirs, files, words = struct.unpack_from('<3Q', toc, 8)
        d = 0x30 + 0x40 * count
        f = d + 0x18 * dirs
        c = f + 0x50 * files

        def node(at):
            o, n = struct.unpack_from('<2I', toc, at)
            return toc[words + o : words + o + n].decode('utf-8')

        packages = []
        for i in range(count):
            romfs, version, kind = struct.unpack_from('<IIB', toc, 0x40 + 0x40 * i)
            if kind in (BASE, UPDATE) and romfs != NONE:
                packages.append((kind, version, romfs))
        out = {}
        for _, _, root in sorted(packages):  # (an update holds all files; what an unusual one lacks, the game has)
            todo, seen = [(root, '')], set()
            while todo:
                i, name = todo.pop()
                if i in seen:
                    raise DiscError(DAMAGED)
                seen.add(i)
                first, n = struct.unpack_from('<2I', toc, d + 0x18 * i + 8)
                for k in struct.unpack_from(f'<{n}I', toc, c + 4 * first):
                    if k < dirs:
                        todo.append((k, name + node(d + 0x18 * k) + '/'))
                    else:
                        e = f + 0x50 * (k - dirs)
                        size, where, packed = struct.unpack_from('<3Q', toc, e + 8)
                        out[name + node(e)] = size, where, packed, toc[e + 0x40], toc[e + 0x20 : e + 0x40]
        return out

    def names(self):
        return list(self.files)

    def size(self, name):
        return self.files[name][0]

    def real(self, name, progress=None):
        """a file with what is in this one"""
        if name in self.unpacked:
            return self.unpacked[name]
        size, where, packed, codec, right = self.files[name]
        if codec > 1:
            raise DiscError(NEWER)
        if where + packed > self.length:
            raise DiscError(DAMAGED)
        os.makedirs(self.work, exist_ok=True)
        to = os.path.join(self.work, '%d.part' % len(self.unpacked))
        self.unpacked[name] = to
        done, check = 0, hashlib.sha256()
        with open(self.path, 'rb') as f, open(to, 'wb') as g:
            f.seek(where)
            if codec:
                try:
                    import zstandard

                    d = zstandard.ZstdDecompressor(max_window_size=1 << 31).decompressobj()
                    broken = zstandard.ZstdError
                except ImportError:  # (Python 3.14 has its own)
                    from compression import zstd

                    d, broken = zstd.ZstdDecompressor(), zstd.ZstdError
            while packed and done < size:
                b = f.read(min(1 << 20, packed))
                if not b:
                    break
                packed -= len(b)
                if codec:
                    try:
                        b = d.decompress(b)
                    except broken:
                        raise DiscError(DAMAGED)
                done += len(b)
                check.update(b)
                g.write(b)
                if progress:
                    progress(done / size)
        if done != size or check.digest() != right:
            raise DiscError(DAMAGED)
        return to

    def read(self, name, at, size):
        with open(self.real(name), 'rb') as f:
            f.seek(at)
            return f.read(size)
