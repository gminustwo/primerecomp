"""What the Android app's game code generator begins with (main.c): Python's modules in C, then one of
    libprimegen.so --unpack KIT     the files the build needs, out of libprimegen_files.so into the folder KIT
    libprimegen.so KIT ARGS...      tools/gen_window.py ARGS
KIT is a folder of the app's own; Setup deletes it when the game code is built (runtime/gamebuild.c)."""
import importlib.machinery
import importlib.util
import os
import sys

FOLDER = os.path.dirname(sys.executable)   # the app's libraries


class Finder:
    """Python's modules in C: libprimepy.<name>.so beside the program."""

    @staticmethod
    def find_spec(name, path=None, target=None):
        file = os.path.join(FOLDER, 'libprimepy.%s.so' % name)
        if os.path.exists(file):
            return importlib.util.spec_from_file_location(
                name, file, loader=importlib.machinery.ExtensionFileLoader(name, file))
        return None


def unpack(kit):
    import zipfile
    with zipfile.ZipFile(os.path.join(FOLDER, 'libprimegen_files.so')) as z:
        names = [n for n in z.namelist() if n.startswith('kit/')]
        for i, name in enumerate(names):
            if i % 100 == 0:
                print('unpack %d/%d' % (i, len(names)), flush=True)
            to = os.path.join(kit, *name.split('/')[1:])
            os.makedirs(os.path.dirname(to), exist_ok=True)
            with open(to, 'wb') as f:
                f.write(z.read(name))
    print('unpack %d/%d' % (len(names), len(names)), flush=True)


def start():
    sys.meta_path.insert(0, Finder)
    if sys.argv[1:2] == ['--unpack'] and len(sys.argv) == 3:
        unpack(sys.argv[2])
        return
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    tools = os.path.join(sys.argv[1], 'gen')
    os.environ.update(LIBCAPSTONE_PATH=FOLDER, LIBUNICORN_PATH=FOLDER)
    sys.path.insert(0, tools)
    script = os.path.join(tools, 'gen_window.py')
    sys.argv = [script] + sys.argv[2:]
    import runpy
    runpy.run_path(script, run_name='__main__')
