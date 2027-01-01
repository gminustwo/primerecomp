"""Links the decompiled game (decomp/) into a program file laid out like the console's: extracted/exefs/main's stand-in.

    decomp_main.py --objs DIR [--port DIR] --game MAIN --out FILE [--order FILE] [--lld ld.lld] [--clang clang] [--work DIR]

--objs   the compiled units (*.o, AArch64); units in --port (the port's own versions of some) take their place
--game   the player's own main: a few tables of game data that the source leaves out are copied from it (GAME_DATA)
--order  the units' names in the game's link order, one a line (startup functions run in that order)
--arch   x86_64: the same program for the PC's own processor (units made with decomp_units.py --arch x86_64; runtime/native.c
         runs it). Its units in --port are the C library functions the game uses most (decomp/native).
--out    the program (NSO, uncompressed); next to it <out>.sym: "address size name" of every function and variable, and
         <out>.template: the same program without that game data, for a release (Setup fills it in on the player's
         machine: runtime/loader.c loader_fill_decomp)

The generator (gen.py) and the runtime's loader read the result as they read the game's own file: three segments, MOD0,
a dynamic symbol table with every public name, relocations, and a table of function starts where the unwind information's
index would be (.eh_frame_hdr: gen.py takes the starts from there).
"""
import argparse
import hashlib
import os
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from nso import Nso  # noqa: E402

# Game data that isn't in the source: symbol, address in the game's main (v1.0.0), size.
GAME_DATA = [
    ('_ZL11skMazeSeeds', 0x1d28f98, 0x4b0),     # CScriptMazeNodeMP1: the mazes
    ('sStartupArchive', 0x1d0e7a4, 0x2a04),     # NMaterialStartup: the startup materials, compressed
    ('_ZL15sReflectionBrdf', 0x1d0dbfc, 0x100),  # CGraphicsUtil's pictures
    ('_ZL7sNoise4', 0x20683b0, 0x10),
    ('_ZL7sNoise8', 0x20683c0, 0x40),
    ('_ZL8sNoise16', 0x2068400, 0x100),
    ('_ZL8sNoise32', 0x2068500, 0x400),
    ('_ZL8sNoise64', 0x2068900, 0x1000),
    ('skForces', 0x1d1fbe8, 0x800),              # NEnvFxSnowForces: the snow's drift
]
EH_ROOM = 0x100000


def run(cmd):
    r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
    return r.returncode, r.stdout


def write(path, data):
    with open(path + '.tmp', 'wb') as f:
        f.write(data)
    os.replace(path + '.tmp', path)


def start_object(clang, work, arch='aarch64'):
    src = os.path.join(work, 'start.s')
    with open(src, 'w', newline='\n') as f:
        text = '''.section .crt0,"ax"
.globl __main_start
.hidden __main_start
__main_start:
.word 0
.word 8
.Lmod0:
.ascii "MOD0"
.word _DYNAMIC - .Lmod0
.word __bss_start__ - .Lmod0
.word __bss_end__ - .Lmod0
.word __eh_start__ - .Lmod0
.word __eh_end__ - .Lmod0
.word __module_object__ - .Lmod0
.hidden _DYNAMIC
.hidden __bss_start__
.hidden __bss_end__
.hidden __eh_start__
.hidden __eh_end__
.hidden __module_object__
.section .text.startup_archive,"ax"
.globl _ZN16NMaterialStartup37get_startup_archive_compressed_bufferEv
.type _ZN16NMaterialStartup37get_startup_archive_compressed_bufferEv, %%function
_ZN16NMaterialStartup37get_startup_archive_compressed_bufferEv:
adrp x0, sStartupArchive
add x0, x0, :lo12:sStartupArchive
ret
.size _ZN16NMaterialStartup37get_startup_archive_compressed_bufferEv, 12
.section .rodata.game_data,"a"
.p2align 4
.type sStartupArchive, %%object
sStartupArchive:
.zero %d
.size sStartupArchive, %d
.p2align 4
.globl skForces
.globl _ZN16NEnvFxSnowForces8skForcesE
.type skForces, %%object
.type _ZN16NEnvFxSnowForces8skForcesE, %%object
skForces:
_ZN16NEnvFxSnowForces8skForcesE:
.zero 0x800
.size skForces, 0x800
.size _ZN16NEnvFxSnowForces8skForcesE, 0x800
.section .data.dso,"aw"
.hidden __dso_handle
.globl __dso_handle
.type __dso_handle, %%object
__dso_handle:
.quad 0
.size __dso_handle, 8
''' % (0x2a04, 0x2a04)
        if arch == 'x86_64':
            text = text.replace('.word', '.long').replace('''adrp x0, sStartupArchive
add x0, x0, :lo12:sStartupArchive
ret
''', '''.byte 0x0f, 0x1f, 0x84, 0, 0, 0, 0, 0
leaq sStartupArchive(%rip), %rax
ret
''').replace('bufferEv, 12', 'bufferEv, 16')
        f.write(text)
    obj = os.path.join(work, 'start.o')
    code, out = run([clang, '--target=%s-none-elf' % arch, '-c', src, '-o', obj])
    if code:
        sys.exit(out)
    return obj


SCRIPT = '''
PHDRS { text PT_LOAD FLAGS(5); ro PT_LOAD FLAGS(4); data PT_LOAD FLAGS(6); dyn PT_DYNAMIC FLAGS(6); }
SECTIONS {
  . = 0;
  .text : { KEEP(*(.crt0)) *(.text .text.*) } :text
  .plt : { *(.plt) } :text
  . = ALIGN(0x1000);
  .hash : { *(.hash) } :ro
  .dynsym : { *(.dynsym) } :ro
  .dynstr : { *(.dynstr) } :ro
  .rela.dyn : { *(.rela.dyn) } :ro
  .rela.plt : { *(.rela.plt) } :ro
  .rodata : { *(.rodata .rodata.*) } :ro
  .eh_index : { . = ALIGN(8); __eh_start__ = .; . += %d; __eh_end__ = .; } :ro
  . = ALIGN(0x1000);
  .data : { *(.data.rel.ro .data.rel.ro.*) *(.data .data.*) } :data
  .init_array : { *(SORT_BY_INIT_PRIORITY(.init_array.*)) *(.init_array) } :data
  .fini_array : { *(.fini_array .fini_array.*) } :data
  .dynamic : { *(.dynamic) } :data :dyn
  .got : { *(.got) } :data
  .got.plt : { *(.got.plt) } :data
  __module_object__ = .;
  .bss : { . = ALIGN(64); __bss_start__ = .; . += 0x100; *(.bss .bss.*) *(COMMON) . = ALIGN(64); __bss_end__ = .; } :data
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.ARM.*) *(.llvm*) }
}
'''


class Elf:
    def __init__(self, path):
        self.d = d = open(path, 'rb').read()
        shoff, = struct.unpack_from('<Q', d, 0x28)
        n, strndx = struct.unpack_from('<HH', d, 0x3C)
        self.sections = {}
        raw = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + 64 * i) for i in range(n)]
        for s in raw:
            self.sections[self.cstr(raw[strndx][4] + s[0])] = s
        self.raw = raw

    def cstr(self, o):
        return self.d[o:self.d.index(b'\0', o)].decode()

    def symbols(self):
        """(name, info, section, value, size) of the full symbol table"""
        s = self.sections['.symtab']
        base = self.raw[s[6]][4]
        for o in range(s[4], s[4] + s[5], 24):
            name, info, _, shndx, value, size = struct.unpack_from('<IBBHQQ', self.d, o)
            yield self.cstr(base + name), info, shndx, value, size


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--objs', required=True)
    ap.add_argument('--port')
    ap.add_argument('--game', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--order')
    ap.add_argument('--lld', default='ld.lld')
    ap.add_argument('--clang', default='clang')
    ap.add_argument('--work')
    ap.add_argument('--arch', choices=['aarch64', 'x86_64'], default='aarch64')
    a = ap.parse_args()
    a.clang, a.lld = (shutil.which(t) or t for t in (a.clang, a.lld))  # (Windows adds no .exe to a name with a dot)
    work = a.work or os.path.dirname(os.path.abspath(a.out))
    os.makedirs(work, exist_ok=True)

    mine = {f for f in os.listdir(a.port) if f.endswith('.o')} if a.port else set()
    objs = sorted({f for f in os.listdir(a.objs) if f.endswith('.o')} | mine)
    if a.order:
        rank = {line.strip(): i for i, line in enumerate(open(a.order))}
        objs.sort(key=lambda f: rank.get(f, 1 << 30))
    script = os.path.join(work, 'main.ld')
    open(script, 'w', newline='\n').write(SCRIPT % EH_ROOM)
    rsp = os.path.join(work, 'main.rsp')
    with open(rsp, 'w', newline='\n') as f:
        for o in [start_object(a.clang, work, a.arch)] + [os.path.join(a.port if o in mine else a.objs, o) for o in objs]:
            f.write('"%s"\n' % os.path.abspath(o).replace('\\', '/'))
    elf = os.path.join(work, 'main.elf')
    code, out = run([a.lld, '-m', 'aarch64elf' if a.arch == 'aarch64' else 'elf_x86_64', '-shared', '-Bsymbolic', '--hash-style=sysv', '-z', 'max-page-size=4096',
                     '-z', 'norelro', '-z', 'notext', '--no-demangle', '--error-limit=0', '--allow-shlib-undefined', '-T', script,
                     '-Map', os.path.join(work, 'main.map'), '-o', elf, '@' + rsp])
    open(os.path.join(work, 'link.log'), 'w', encoding='utf-8').write(out)
    if code:
        lines = out.splitlines()
        sys.exit('\n'.join(lines[:40] + ['... %d lines in %s' % (len(lines), os.path.join(work, 'link.log'))]))

    e = Elf(elf)
    seg = []
    phoff, = struct.unpack_from('<Q', e.d, 0x20)
    phnum, = struct.unpack_from('<H', e.d, 0x38)
    for i in range(phnum):
        t, _, off, va, _, fsz, msz, _ = struct.unpack_from('<IIQQQQQQ', e.d, phoff + 56 * i)
        if t == 1:
            seg.append([va, bytearray(e.d[off:off + fsz]), msz])
    assert len(seg) == 3, 'segments: %d' % len(seg)

    def put(addr, data):
        for va, b, _ in seg:
            if va <= addr and addr + len(data) <= va + len(b):
                b[addr - va:addr - va + len(data)] = data
                return
        sys.exit('no place at %#x' % addr)

    symbols = [s for s in e.symbols() if s[2] and s[0] and not s[0].startswith('$')]
    where = {}
    for name, info, shndx, value, size in symbols:
        if (info & 15) == 1:
            where.setdefault(name, []).append((value, size))

    # the data the source leaves out, from the player's own copy
    game = Nso(a.game)
    tables = []
    for name, at, size in GAME_DATA:
        places = where.get(name)
        if not places or len(places) != 1:
            sys.exit('%s: %d places' % (name, len(places or [])))
        assert places[0][1] == size, (name, places)
        put(places[0][0], bytes(size))
        tables.append((places[0][0], at, size))

    # the function starts, as .eh_frame_hdr's sorted table (relative to its own start)
    text = seg[0]
    starts = sorted({v for _, info, _, v, _ in symbols if (info & 15) == 2 and v < text[0] + len(text[1])})
    eh = e.sections['.eh_index'][3]
    table = struct.pack('<4BiI', 1, 0x1B, 0x03, 0x3B, 0, len(starts)) + \
        b''.join(struct.pack('<ii', v - eh, 0) for v in starts)
    assert len(table) <= EH_ROOM, len(table)
    put(eh, table)

    # NSO: a 0x100-byte header, then the three segments as they are
    head = bytearray(0x100)
    head[0:4] = b'NSO0'
    at = 0x100
    body = b''
    for i, (va, b, msz) in enumerate(seg):
        struct.pack_into('<III', head, 0x10 + i * 0x10, at + len(body), va, len(b))
        struct.pack_into('<I', head, 0x60 + i * 4, len(b))
        body += bytes(b)
    struct.pack_into('<I', head, 0x3C, (seg[2][2] - len(seg[2][1]) + 0xFFF) & ~0xFFF)
    head[0x40:0x48] = b'REPRIMED'
    head[0x48:0x50] = a.arch.encode().ljust(8, b'\0')
    if a.arch == 'x86_64':  # each build's own id: the start puts a new version's program in place of the old one by it
        head[0x50:0x60] = hashlib.sha256(bytes(head) + body).digest()[:16]
    program = head + body
    where_in_file = []
    for to, at, size in tables:
        i = next(i for i, (va, b, _) in enumerate(seg) if va <= to and to + size <= va + len(b))
        where_in_file.append((struct.unpack_from('<I', head, 0x10 + i * 0x10)[0] + to - seg[i][0], at, size))
    write(a.out + '.template', program + b''.join(struct.pack('<III', *t) for t in where_in_file) +
          struct.pack('<I', len(tables)) + b'REPRDATA')
    for to, at, size in where_in_file:
        program[to:to + size] = game.image[at:at + size]
    write(a.out, program)
    with open(a.out + '.sym', 'w', newline='\n', encoding='utf-8') as f:
        for name, info, shndx, value, size in sorted(symbols, key=lambda s: (s[3], s[0])):
            if (info & 15) in (1, 2):
                f.write('%x %x %s\n' % (value, size, name))

    n = Nso(a.out)  # (reads back: MOD0, the dynamic table, symbols)
    ours = {s[0] for s in n.imports()}
    theirs = {s[0] for s in game.imports()}
    print('%s: code %#x, constants %#x, data %#x, %d functions, %d public names, %d relocations' % (
        a.out, len(seg[0][1]), len(seg[1][1]), len(seg[2][1]), len(starts), len(n.exports()), len(n.relocs)))
    print('imports: %d, of them not among the game\'s: %s; the game\'s not used: %s' % (
        len(ours), sorted(ours - theirs), sorted(theirs - ours)))


if __name__ == '__main__':
    main()
