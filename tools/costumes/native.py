"""The converter's slow parts, in C (native.c): beside this file, or packed into the helper program."""

import ctypes
import os
import sys

NAME = {'win32': 'costumes.dll', 'darwin': 'libcostumes.dylib'}.get(sys.platform, 'libcostumes.so')
HERE = os.path.dirname(os.path.abspath(__file__))
PLACES = (getattr(sys, '_MEIPASS', HERE), HERE, os.path.join(HERE, '..', '..', 'build', 'helper'))
_lib = ctypes.CDLL(next((os.path.join(p, NAME) for p in PLACES if os.path.exists(os.path.join(p, NAME))), NAME))
_lib.costume_lz.restype = ctypes.c_int64
_lib.costume_lz.argtypes = [ctypes.c_char_p, ctypes.c_int64, ctypes.c_char_p, ctypes.c_int64, ctypes.c_int]
_lib.costume_bc7.restype = None
_lib.costume_bc7.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_char_p]
_lib.costume_bc.restype = None
_lib.costume_bc.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_int, ctypes.c_char_p]
_lib.costume_astc.restype = None
_lib.costume_astc.argtypes = [ctypes.c_char_p] + [ctypes.c_uint32] * 4 + [ctypes.c_int, ctypes.c_char_p]


def lz(b, n, mode):
    """the package block b (its mode word first), n bytes unpacked"""
    out = ctypes.create_string_buffer(n)
    got = _lib.costume_lz(b[4:], len(b) - 4, out, n, mode)
    if got != n:
        raise ValueError('a damaged package: %d of %d bytes' % (got, n))
    return out.raw


def astc(blocks, w, h, bw, bh, srgb):
    out = ctypes.create_string_buffer(w * h * 4)
    _lib.costume_astc(blocks, w, h, bw, bh, srgb, out)
    return out.raw


def bc(blocks, w, h, kind):
    """BC3 (color and alpha), BC4 (gray), BC5 (red and green); padded as bc7()'s"""
    w, h = (w + 3) & ~3, (h + 3) & ~3
    out = ctypes.create_string_buffer(w * h * 4)
    _lib.costume_bc(blocks, w, h, kind, out)
    return out.raw


def bc7(blocks, w, h):
    """w x h pixels; the image is padded to whole blocks: (w + 3) & ~3 wide"""
    w, h = (w + 3) & ~3, (h + 3) & ~3
    out = ctypes.create_string_buffer(w * h * 4)
    _lib.costume_bc7(blocks, w, h, out)
    return out.raw
