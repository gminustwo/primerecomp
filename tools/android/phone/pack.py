"""Puts the phone's build tools where the app's build takes them from (../phone_tools.sh):
    pack.py WORK OUT
WORK: the unpacked packages (zig/, python/, capstone/, unicorn/) and the libraries compiled already (lib/). OUT gets lib/
and licenses/."""
import pathlib
import shutil
import sys
import zipfile

HERE = pathlib.Path(__file__).resolve().parent
REPO = HERE.parents[2]
TOOLS = REPO / 'tools'
# Of Python's library, what the generator has no use for
WITHOUT = {'test', 'idlelib', 'tkinter', 'turtledemo', 'turtle.py', 'ensurepip', 'pydoc_data', 'pydoc.py', 'doctest.py',
           'pdb.py', 'sqlite3', 'asyncio', 'curses', 'dbm', 'venv', 'wsgiref', 'xmlrpc', 'xml', 'unittest', '_pyrepl',
           'site-packages', 'lib-dynload', '__pycache__', 'http', 'html', 'email', 'urllib', 'multiprocessing',
           'mailbox.py', 'smtplib.py', 'imaplib.py', 'ftplib.py', 'poplib.py', 'ssl.py', 'webbrowser.py', '__phello__'}
IN_C = ('_bisect', '_ctypes', '_heapq', '_posixsubprocess', '_random', '_struct', 'array', 'binascii', 'fcntl', 'math',
        'select', 'zlib')
# Of Zig's library, what compiling C for the phone doesn't need: the other systems' C libraries and headers, C++
ZIG_WITHOUT = ('lib/docs', 'lib/libcxx', 'lib/libcxxabi', 'lib/libtsan', 'lib/libunwind', 'lib/init', 'lib/libc/darwin',
               'lib/libc/glibc', 'lib/libc/mingw', 'lib/libc/wasi', 'lib/libc/freebsd', 'lib/libc/netbsd', 'lib/libc/musl')
ZIG_HEADERS = {'any-linux-any', 'generic-musl', 'aarch64-linux-any', 'aarch64-linux-musl'}
GEN = ('gen.py', 'gen_window.py', 'lifter.py', 'analyze.py', 'nso.py', 'passes.py', 'patches.py', 'simd_c.py')
SOURCE = ('runtime/cpu.h', 'runtime/simd.h', 'runtime/simd_fp.h', 'runtime/gamelib.h', 'tools/gamelib_entry.c',
          'runtime/hle/hle_symbols.txt')


def zig_files(zig):
    for path in sorted((zig / 'lib').rglob('*')):
        name = path.relative_to(zig).as_posix()
        if not path.is_file() or any(name.startswith(o + '/') for o in ZIG_WITHOUT):
            continue
        if name.startswith('lib/libc/include/') and name.split('/')[3] not in ZIG_HEADERS:
            continue
        yield 'zig/' + name, path


def kit_files(work):
    yield from zig_files(work / 'zig')
    for name in GEN:
        yield 'gen/' + name, TOOLS / name
    for path in sorted((HERE / 'lz4').glob('*.py')):
        yield 'gen/lz4/' + path.name, path
    for path in sorted((work / 'capstone' / 'capstone').glob('*.py')):
        yield 'gen/capstone/' + path.name, path
    unicorn = work / 'unicorn' / 'unicorn'
    for path in sorted(unicorn.rglob('*.py')):
        yield 'gen/unicorn/' + path.relative_to(unicorn).as_posix(), path
    for name in SOURCE:
        yield 'gamelib-src/' + name.rsplit('/', 1)[1], REPO / name


def main():
    work, out = (pathlib.Path(p) for p in sys.argv[1:])
    shutil.rmtree(out, ignore_errors=True)
    lib, licenses = out / 'lib', out / 'licenses'
    lib.mkdir(parents=True)
    licenses.mkdir()
    python, zig = work / 'python' / 'prefix', work / 'zig'
    standard = next((python / 'lib').glob('python3.*'))
    with zipfile.ZipFile(lib / 'libprimegen_files.so', 'w') as z:
        def put(name, data, packed):
            info = zipfile.ZipInfo(name)  # (without times: the same bytes each time)
            info.compress_type = zipfile.ZIP_DEFLATED if packed else zipfile.ZIP_STORED
            z.writestr(info, data, compresslevel=9 if packed else None)

        for path in sorted(standard.rglob('*.py')):
            name = path.relative_to(standard)
            if not WITHOUT & set(name.parts) and not name.parts[0].startswith('config-'):
                put(name.as_posix(), path.read_bytes(), False)
        put('start.py', (HERE / 'start.py').read_bytes(), False)
        for name, path in kit_files(work):  # (unpacked by start.py; packed here, as this stays on the phone)
            data = path.read_bytes()
            put('kit/' + name, data.replace(b'\r\n', b'\n') if not name.startswith('zig/') else data, True)
    for path in (work / 'lib').glob('*.so'):
        shutil.copy(path, lib)
    shutil.copy(python / 'lib' / 'libpython3.14.so', lib)
    for name in IN_C:
        found = list((standard / 'lib-dynload').glob(name + '.*.so'))
        if found:  # (else built into libpython)
            shutil.copy(found[0], lib / ('libprimepy.%s.so' % name))
    shutil.copy(zig / 'zig', lib / 'libprimezig.so')
    for name, path in (('Python', standard / 'LICENSE.txt'), ('Zig', zig / 'LICENSE'),
                       ('LLVM', zig / 'lib' / 'libcxx' / 'LICENSE.TXT'), ('Capstone', work / 'capstone' / 'LICENSE.TXT'),
                       ('Unicorn', work / 'unicorn' / 'src' / 'qemu' / 'COPYING')):
        if path.is_file():
            shutil.copy(path, licenses / ('LICENSE-%s.txt' % name))
        else:
            print('no license file for %s at %s' % (name, path))


main()
