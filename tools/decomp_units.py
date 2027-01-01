"""Compiles the decompiled game (decomp/src) for the console's processor: one object a unit, only what changed.

    decomp_units.py [--out DIR] [--jobs N] [--clang clang] [TEXT]

Each unit takes the settings of the .json next to it (opt, flags), as decomp/tools/check.py does; REPRIMED is defined: the
port's own changes to the game stand in #ifdef REPRIMED. TEXT: only units whose path contains it.
"""
import argparse
import concurrent.futures as cf
import hashlib
import json
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DECOMP = os.path.join(ROOT, 'decomp')
COMMON = ('--target=aarch64-none-elf -mcpu=cortex-a57 -ffreestanding -fno-exceptions -ffp-contract=off -fno-math-errno '
          '-fno-lifetime-dse -ffunction-sections -fno-stack-protector -fno-strict-aliasing -fno-slp-vectorize -fno-vectorize '
          '-fno-delete-null-pointer-checks -mno-implicit-float -w -DREPRIMED').split()
# the same source for the PC's own processor (--arch x86_64): what the console's compiler does without saying so has to be
# said here (char is unsigned, a float too big for an int becomes the biggest one), and what Windows needs: nothing below the
# stack pointer, big frames touch their pages in order. Each function starts with room for the port's hooks.
X86 = ('--target=x86_64-none-elf -march=x86-64-v3 -mtune=znver3 -funsigned-char -Xclang -fwchar-type=int -Xclang -fno-signed-wchar -fPIE -fdirect-access-external-data '
       '-fno-strict-float-cast-overflow -mno-red-zone -Xclang -fstack-clash-protection -fpatchable-function-entry=8,0 '
       '-fno-asynchronous-unwind-tables -fno-omit-frame-pointer').split()
CXX = '-std=c++17 -nostdinc++ -fno-rtti -fno-aligned-allocation'.split()
C = ['-std=gnu89']
# units that need something else in a program that is loaded anywhere: data of the console's library, tables that
# tools/decomp_main.py fills in from the player's copy
PORT = {'Kyoto/Input/CNXJoyCon_NPad.cpp': ['-fPIC'], 'Kyoto/Graphics/CGraphicsUtil.cpp': ['-fno-zero-initialized-in-bss'],
        'MetroidPrime/ScriptObjects/CScriptMazeNodeMP1.cpp': ['-fno-zero-initialized-in-bss']}


def object_name(unit):
    return os.path.splitext(unit)[0].replace('/', '~') + '.o'


def units(only=''):
    out = []
    for d, _, files in os.walk(os.path.join(DECOMP, 'src')):
        for f in files:
            if f.endswith(('.cpp', '.c')):
                unit = os.path.relpath(os.path.join(d, f), os.path.join(DECOMP, 'src')).replace(os.sep, '/')
                if only in unit:
                    side = os.path.join(d, os.path.splitext(f)[0] + '.json')
                    out.append((unit, json.load(open(side, encoding='utf-8')) if os.path.exists(side) else {}))
    return sorted(out, key=lambda x: x[0])


def current(obj, stamp):
    """Is the object newer than all it was made from, and made with these settings?"""
    try:
        made = os.stat(obj).st_mtime_ns
        lines = open(obj + '.d', encoding='utf-8').read().split('\n')
        return lines[0] == stamp and all(os.stat(p).st_mtime_ns <= made for p in lines[1:] if p)
    except OSError:
        return False


def known(clang, flags):
    """the flags without -fno-lifetime-dse for a clang too old to know it (up to 20 at least): those always keep a destructor's
    writes, which is what the flag asks of the newer ones"""
    f = '-fno-lifetime-dse'
    r = subprocess.run([clang, f, '-fsyntax-only', '-x', 'c', os.devnull], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return [x for x in flags if x != f or not r.returncode]


def build(job):
    unit, conf, out, clang = job
    obj = os.path.join(out, object_name(unit))
    flags = COMMON + (C if unit.endswith('.c') else CXX) + ['-I', os.path.join(DECOMP, 'include'), conf.get('opt', '-O3')] + \
        conf.get('flags', []) + PORT.get(unit, [])
    stamp = hashlib.md5(' '.join([clang] + flags).encode()).hexdigest()
    if current(obj, stamp):
        return unit, False, ''
    dep = obj + '.dep'
    r = subprocess.run([clang, *flags, '-MD', '-MF', dep, '-c', os.path.join(DECOMP, 'src', unit), '-o', obj + '.tmp'],
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
    if r.returncode:
        return unit, True, r.stdout
    text = open(dep, encoding='utf-8').read().replace('\\\r\n', ' ').replace('\\\n', ' ')
    names = [n.replace('\\ ', ' ').replace('\0', ' ') for n in text.split('.o.tmp:', 1)[-1].replace('\\ ', '\0').split()]
    with open(obj + '.d', 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join([stamp] + names))
    os.remove(dep)
    os.replace(obj + '.tmp', obj)
    return unit, True, ''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('only', nargs='?', default='')
    ap.add_argument('--out', default=os.path.join(ROOT, 'build', 'decomp', 'obj'))
    ap.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    ap.add_argument('--clang', default='clang')
    ap.add_argument('--arch', choices=['aarch64', 'x86_64'], default='aarch64')
    a = ap.parse_args()
    a.clang = shutil.which(a.clang) or a.clang
    if a.arch == 'x86_64':
        COMMON[:] = X86 + [f for f in COMMON if not f.startswith(('--target', '-mcpu', '-mno-implicit'))]
    os.makedirs(a.out, exist_ok=True)
    COMMON[:] = known(a.clang, COMMON)
    todo = units(a.only)
    if not a.only:  # units that are gone
        want = {object_name(u) for u, _ in todo}
        for f in os.listdir(a.out):
            if f.endswith('.o') and f not in want:
                os.remove(os.path.join(a.out, f))
    made = bad = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for i, (unit, new, err) in enumerate(ex.map(build, [(u, c, a.out, a.clang) for u, c in todo])):
            made += new
            if err:
                bad += 1
                print(unit, err[:2000], sep='\n', flush=True)
            if new and made % 500 == 0:
                print('decomp: %d of %d units' % (i + 1, len(todo)), flush=True)
    print('decomp: %d units, %d compiled, %d failed' % (len(todo), made, bad))
    sys.exit(bad > 0)


if __name__ == '__main__':
    main()
