"""NSO loader: decompress segments, build the memory image, parse MOD0/dynamic info."""
import struct
import sys
import lz4.block

DT_NULL, DT_NEEDED, DT_PLTRELSZ, DT_HASH, DT_STRTAB, DT_SYMTAB, DT_RELA, DT_RELASZ = 0, 1, 2, 4, 5, 6, 7, 8
DT_STRSZ, DT_JMPREL, DT_RELACOUNT = 10, 23, 0x6FFFFFF9
R_AARCH64_ABS64, R_AARCH64_GLOB_DAT, R_AARCH64_JUMP_SLOT, R_AARCH64_RELATIVE = 257, 1025, 1026, 1027


class Nso:
    def __init__(self, path):
        raw = open(path, 'rb').read()
        assert raw[:4] == b'NSO0', path
        flags = struct.unpack_from('<I', raw, 0xC)[0]
        self.build_id = raw[0x40:0x60].rstrip(b'\0').hex()
        segs = []
        for i in range(3):
            file_off, mem_off, dec_size = struct.unpack_from('<III', raw, 0x10 + i * 0x10)
            comp_size = struct.unpack_from('<I', raw, 0x60 + i * 4)[0]
            data = raw[file_off:file_off + comp_size]
            if flags & (1 << i):
                data = lz4.block.decompress(data, uncompressed_size=dec_size)
            segs.append((mem_off, data))
        self.bss_size = struct.unpack_from('<I', raw, 0x3C)[0]
        self.text = (segs[0][0], len(segs[0][1]))
        self.rodata = (segs[1][0], len(segs[1][1]))
        self.data = (segs[2][0], len(segs[2][1]))
        end = segs[2][0] + len(segs[2][1]) + self.bss_size
        self.size = (end + 0xFFF) & ~0xFFF
        img = bytearray(self.size)
        for off, d in segs:
            img[off:off + len(d)] = d
        self.image = img
        self._parse_mod0()

    def u32(self, off): return struct.unpack_from('<I', self.image, off)[0]
    def u64(self, off): return struct.unpack_from('<Q', self.image, off)[0]

    def _parse_mod0(self):
        mod0 = self.u32(4)
        assert self.image[mod0:mod0 + 4] == b'MOD0'
        rel = lambda i: mod0 + struct.unpack_from('<i', self.image, mod0 + 4 + i * 4)[0]
        self.dynamic, self.bss_start, self.bss_end = rel(0), rel(1), rel(2)
        self.eh_start, self.eh_end, self.module_obj = rel(3), rel(4), rel(5)
        dyn = {}
        needed = []
        off = self.dynamic
        while True:
            tag, val = self.u64(off), self.u64(off + 8)
            off += 16
            if tag == DT_NULL:
                break
            if tag == DT_NEEDED:
                needed.append(val)
            dyn.setdefault(tag, val)
        self.dyn = dyn
        strtab = dyn.get(DT_STRTAB, 0)
        self.strtab = strtab
        self.needed = [self.cstr(strtab + n) for n in needed]
        # dynsym count from DT_HASH nchain
        self.syms = []
        if DT_HASH in dyn and DT_SYMTAB in dyn:
            nchain = self.u32(dyn[DT_HASH] + 4)
            st = dyn[DT_SYMTAB]
            for i in range(nchain):
                o = st + i * 24
                name, info, other, shndx = struct.unpack_from('<IBBH', self.image, o)
                value, size = struct.unpack_from('<QQ', self.image, o + 8)
                self.syms.append((self.cstr(strtab + name), info, shndx, value, size))
        self.relocs = []
        for base_tag, size_tag in ((DT_RELA, DT_RELASZ), (DT_JMPREL, DT_PLTRELSZ)):
            if base_tag in dyn:
                b, n = dyn[base_tag], dyn[size_tag] // 24
                for i in range(n):
                    r_off, r_info, r_add = struct.unpack_from('<QQq', self.image, b + i * 24)
                    self.relocs.append((r_off, r_info & 0xFFFFFFFF, r_info >> 32, r_add))

    def cstr(self, off):
        end = self.image.index(b'\0', off)
        return self.image[off:end].decode('utf-8', 'replace')

    def imports(self):
        return [s for s in self.syms if s[0] and s[2] == 0]

    def exports(self):
        return [s for s in self.syms if s[0] and s[2] != 0]

    def for_build(self, build_id):
        """True when build_id (hex, from a patch's file name or @nsobid; trailing zeros may be left out) is this one's."""
        b = build_id.strip().lower()
        return bool(b) and all(c in '0123456789abcdef' for c in b) and \
            b.ljust(64, '0')[:64] == self.build_id.ljust(64, '0')[:64]

    def apply_patches(self, paths, log):
        """Code patches from mods (runtime/mods.c: the exefs folders of the mods switched on, lowest priority first, so
        a higher mod's bytes win), as Atmosphere and the emulators apply them: IPS / IPS32 (<build id>.ips) and
        IPSwitch's .pchtxt (@nsobid-<build id>). Their offsets count from the NSO's 0x100-byte header. Only those for
        this NSO's build id are used; each one (or why not) goes to log. Returns how many were applied; what each wrote
        is in self.patched ([(image offset, length)]: tools/gen.py compiles a mod's code past .text too)."""
        applied = 0
        self.patched = []
        for path in paths:
            name = path.replace('\\', '/').rsplit('/', 1)[-1]
            try:
                data = open(path, 'rb').read()
                if name.lower().endswith('.pchtxt'):
                    bid, recs = _pchtxt_records(data.decode('utf-8', 'replace'))
                else:
                    bid, recs = name.rsplit('.', 1)[0], _ips_records(data)
            except (OSError, ValueError) as e:
                log(f'code patch {path}: not read ({e})')
                continue
            if not self.for_build(bid):
                log(f'code patch {path}: for build {bid[:16].lower()}..., not this one ({self.build_id[:16]}...)')
                continue
            done = skipped = nbytes = 0
            for off, b in recs:
                at = off - 0x100
                if at < 0 or at + len(b) > len(self.image):
                    skipped += 1
                    continue
                self.image[at:at + len(b)] = b
                self.patched.append((at, len(b)))
                done += 1
                nbytes += len(b)
            log(f'code patch {path}: {done} change(s), {nbytes} bytes' +
                (f', {skipped} outside the image (left out)' if skipped else ''))
            applied += done > 0
        return applied


def _ips_records(data):
    """[(offset, bytes)] of an IPS ("PATCH" .. "EOF", 3-byte offsets) or IPS32 ("IPS32" .. "EEOF", 4-byte) file; a
    record of size 0 is a run (2-byte count, 1 byte)."""
    if data[:5] == b'PATCH':
        width, end = 3, b'EOF'
    elif data[:5] == b'IPS32':
        width, end = 4, b'EEOF'
    else:
        raise ValueError('not an IPS file')
    p, recs = 5, []
    while True:
        if data[p:p + width] == end:
            return recs
        if p + width + 2 > len(data):
            raise ValueError('cut short')
        off = int.from_bytes(data[p:p + width], 'big')
        size = int.from_bytes(data[p + width:p + width + 2], 'big')
        p += width + 2
        if size:
            if p + size > len(data):
                raise ValueError('cut short')
            recs.append((off, data[p:p + size]))
            p += size
        else:
            if p + 3 > len(data):
                raise ValueError('cut short')
            recs.append((off, bytes([data[p + 2]]) * int.from_bytes(data[p:p + 2], 'big')))
            p += 3


def _pchtxt_records(text):
    """(build id, [(offset, bytes)]) of an IPSwitch .pchtxt: @nsobid-<id>, @flag offset_shift <n> (added to each
    offset), @enabled / @disabled (the patches after it used or not; used until one says otherwise), @little-endian /
    @big-endian (a hex value's bytes reversed or as written), @stop (the rest left out); a patch line is an offset and a
    hex value or a "string"; # and // start comments."""
    bid, shift, on, little, recs = '', 0, True, False, []
    for raw in text.splitlines():
        line = (raw if '"' in raw else raw.split('//', 1)[0].split('#', 1)[0]).strip()  # (a "string" may hold #)
        if not line:
            continue
        low = line.lower()
        if low.startswith('@nsobid-'):
            bid = line[8:].strip()
        elif low.startswith('@flag offset_shift'):
            shift = int(line.split()[-1], 0)
        elif low.startswith('@enabled'):
            on = True
        elif low.startswith('@disabled'):
            on = False
        elif low.startswith('@little-endian'):
            little = True
        elif low.startswith('@big-endian'):
            little = False
        elif low.startswith('@stop'):
            break
        elif line.startswith('@'):
            continue
        elif on:
            parts = line.split(None, 1)
            if len(parts) != 2:
                continue
            off = int(parts[0], 16) + shift
            v = parts[1].strip()
            if v.startswith('"'):
                b = v[1:v.rindex('"')].encode('utf-8').decode('unicode_escape').encode('latin-1')
            else:
                b = bytes.fromhex(v.split()[0])
                if little:
                    b = b[::-1]
            recs.append((off, b))
    if not bid:
        raise ValueError('no @nsobid line')
    return bid, recs


if __name__ == '__main__':
    from collections import Counter
    for p in sys.argv[1:]:
        n = Nso(p)
        print(f'== {p}  build {n.build_id[:16]}  image 0x{n.size:x}')
        print(f'  text 0x{n.text[0]:x}+0x{n.text[1]:x}  ro 0x{n.rodata[0]:x}+0x{n.rodata[1]:x}  '
              f'data 0x{n.data[0]:x}+0x{n.data[1]:x}  bss 0x{n.bss_size:x}')
        print(f'  needed {n.needed}  syms {len(n.syms)}  imports {len(n.imports())}  exports {len(n.exports())}')
        print(f'  relocs {dict(Counter(r[1] for r in n.relocs))}')
