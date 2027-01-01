"""Writes src/nvn/nvn_loader.cpp: the function that asks the graphics API for each of its functions by name.

It's straight-line code: a name goes to the function it's given, the answer to a variable that belongs to the name. Both are
read from the game's image, the variables by their symbols. Types aren't in there, so the variables stay plain pointers.
tools/check.py grades the result.
"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import MD, ROOT, game  # noqa: E402

FUNCTION, SOURCE = 'nvnLoadCProcs', 'src/nvn/nvn_loader.cpp'
# one name: its address, the device, the call, then the variable's address out of a table
STEP = re.compile(r'adrp x1, #(\w+)\nadd x1, x1, #(\w+)\nmov x0, x20\nblr x19\nadrp x8, #(\w+)\nldr x8, \[x8(?:, #(\w+))?\]\nstr x0, \[x8\]\n')


def read(g):
    """[(variable, name)] in the function's order."""
    at, size = g.addr[FUNCTION], g.size[FUNCTION]
    code = [f'{i.mnemonic} {i.op_str}'.strip() for i in MD.disasm(g.image[at:at + size], at)]
    # the first step is mixed with the function's beginning
    moves = code.index('mov x20, x0'), code.index('mov x19, x1')
    text = '\n'.join(['mov x0, x20' if i == moves[0] else x for i, x in enumerate(code) if i != moves[1]][3:]) + '\n'
    steps = list(STEP.finditer(text))
    rest = STEP.sub('', text).split('\n')
    assert rest == ['ldp x20, x19, [sp, #0x10]', 'ldp x29, x30, [sp], #0x20', 'ret', ''], f'not understood: {rest[:9]}'
    out = []
    for m in steps:
        page, low, table, slot = (int(x or '0', 16) for x in m.groups())
        name = g.image[page + low:g.image.index(b'\0', page + low)].decode()
        variable, = g.names[struct.unpack_from('<Q', g.image, table + slot)[0]]
        assert re.fullmatch(r'\w+', name) and g.size[variable] == 8, name
        out.append((variable, name))
    return out


def write(g, steps):
    by_place = sorted(steps, key=lambda x: g.addr[x[0]])
    lines = [f'// Written by tools/{os.path.basename(__file__)}.', '#include "types.h"', '',
             '// What the names and variables show, not the API\'s own declarations.', 'struct NVNdevice;',
             'typedef void* (*GetProcAddress)(NVNdevice* device, const char* name);', '', 'extern "C" {']
    lines += [f'void* {v};' for v, _ in by_place]
    lines += ['', f'void {FUNCTION}(NVNdevice* device, GetProcAddress getProcAddress) {{']
    lines += [f'  {v} = getProcAddress(device, "{n}");' for v, n in steps]
    path = os.path.join(ROOT, SOURCE)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join([*lines, '}', '}', '']))


if __name__ == '__main__':
    found = read(game())
    write(game(), found)
    print(f'{len(found)} functions, {len({v for v, _ in found})} variables; '
          f'{sum(v != "pfnc_" + n for v, n in found)} with a variable of another name')
