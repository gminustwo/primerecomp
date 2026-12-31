# PyInstaller spec: the game code generator (tools/gen.py and its modules) as a standalone onedir helper, so the start
# screen's setup can build the game code on the player's machine without Python (runtime/gamebuild.c).
# `make gen-helper` -> build/helper/primegen/ (primegen[.exe] + _internal/). Same command line as gen.py. Inside the
import glob
import importlib.util
import os
import sys

from PyInstaller.utils.hooks import collect_dynamic_libs, collect_submodules

TOOLS = os.path.normpath(SPECPATH)
COSTUMES = os.path.join(TOOLS, 'costumes')  # "primegen costumes ...": its modules, and its C library (make gen-helper)
_costume_lib = {'win32': 'costumes.dll', 'darwin': 'libcostumes.dylib'}.get(sys.platform, 'libcostumes.so')
_costume_modules = [os.path.basename(p)[:-3] for p in glob.glob(os.path.join(COSTUMES, '*.py')) if '__' not in os.path.basename(p)]

# collect_dynamic_libs only picks unversioned names (libcapstone.so, ...): unicorn's library is versioned
# (libunicorn.so.2 on Linux, libunicorn.2.dylib on macOS, unicorn.dll on Windows), so add it by hand, where the
# package's loader looks for it (importlib.resources files('unicorn')/'lib'; LIBUNICORN_PATH overrides it)
_uc_lib_dir = os.path.join(os.path.dirname(importlib.util.find_spec('unicorn').origin), 'lib')
_uc_versioned = (glob.glob(os.path.join(_uc_lib_dir, 'libunicorn.so*'))  # (not libunicorn.a: static, unused)
                 + glob.glob(os.path.join(_uc_lib_dir, 'libunicorn.*.dylib'))
                 + glob.glob(os.path.join(_uc_lib_dir, 'unicorn.dll')))

a = Analysis(
    [os.path.join(TOOLS, 'gen.py')],
    pathex=[TOOLS, COSTUMES],
    binaries=collect_dynamic_libs('capstone') + collect_dynamic_libs('unicorn')
             + [(p, 'unicorn/lib') for p in _uc_versioned]
             + [(os.path.join(TOOLS, '..', 'build', 'helper', _costume_lib), '.')],
    datas=[],
    hiddenimports=collect_submodules('unicorn') + _costume_modules,  # (both imported by name at run time)
    excludes=['tkinter', 'pydoc', 'doctest', 'unittest', 'pdb', 'IPython', 'setuptools', '_distutils_hack',
              'pkg_resources', 'ssl', '_ssl', '_hashlib', '_multibytecodec', '_codecs_cn', '_codecs_hk',
              '_codecs_iso2022', '_codecs_jp', '_codecs_kr', '_codecs_tw', '_decimal'],
    noarchive=False,
)
pyz = PYZ(a.pure)
exe = EXE(
    pyz,
    a.scripts,
    [('hash_seed=0', None, 'OPTION')],  # (the same output every run)
    exclude_binaries=True,
    name='primegen',
    console=True,  # stderr = the progress lines the runtime reads (no window: CREATE_NO_WINDOW)
    strip=sys.platform == 'darwin',
    upx=False,
)
coll = COLLECT(exe, a.binaries, a.datas, strip=sys.platform == 'darwin', upx=False, name='primegen')
