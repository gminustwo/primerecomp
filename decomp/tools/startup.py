"""What the variables hold once the program has started. Many of the game's constants are no data in the file: a startup function
writes them, one per source file. The checker runs those of the game once and those of each of our units, so that a function
that reads such a constant meets its real value in both versions.

  startup.py ADDRESS...    the game's startup function that writes there, and its instructions
"""
import os, pickle, random, struct, sys

from bench import Bench, HEAP, HEAP_SIZE, STUBS, STUBS_SIZE, OURS, X, Regs, World

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAGE = 0x1000


class NoUnit:
    """In place of our object and its types when only the game's code runs."""
    sec, fns, records, enums, classes, vars = [], {}, {}, {}, {}, {}

    def functions(self, own=()):
        return {}


def kept_word(v, b):
    """The value without a pointer to a block or a stand-in, which only exist during these runs. A number that only looks like one stays."""
    lead = lambda p: any(a <= p < a + max(n, 1) for a, n in b.world.sizes.items()) or STUBS <= p < STUBS + 4 * len(b.stubs) and p % 4 == 0
    return bytes(8) if lead(int.from_bytes(v, 'little')) else v


def run(b, fns, ours):
    """Run startup functions on a bench, one after another. Gives {address: the 8 bytes there now} and the functions that failed.
    Calls to the system do nothing here and return 0."""
    now, failed = {}, []
    limit, mocked = b.limit, b.mocked
    b.limit, b.mocked = 400000, True
    b.mock = lambda *_: b.u.reg_write(X[0], 0)
    for f in fns:
        b.world = World(b, random.Random(f))
        b.exits = []            # what they want done at the end: nothing here
        out = b.run_one(f, Regs(), ours, str(f))
        if out.err:
            failed.append((f, out.err))
        for at, (_, value) in out.mem.items():
            if at < HEAP:
                now[at] = kept_word(value, b)
                b.u.mem_write(at, now[at])
        b.u.mem_write(HEAP, bytes(b.world.next - HEAP))         # the next one finds an empty heap
    b.limit, b.mocked = limit, mocked
    del b.mock
    return now, failed


def functions_of_game(g):
    """The addresses in the game's table of startup functions."""
    u32, u64 = (lambda o, f=f, n=n: struct.unpack_from(f, g.image, o)[0] for f, n in (('<i', 4), ('<Q', 8)))
    at, tags = u32(4), {}
    at += u32(at + 4)
    while u64(at):
        tags[u64(at)] = u64(at + 8)
        at += 16
    return [u64(tags[25] + 8 * i) for i in range(tags[27] // 8)]


def of_game(g):
    """The game's variables after its start, as {address: 8 bytes}, kept in build/."""
    kept = os.path.join(ROOT, 'build', 'startup.pickle')
    st = os.stat(os.path.join(ROOT, 'orig', 'main'))
    with open(os.path.abspath(__file__), 'rb') as f:
        stamp = st.st_size, st.st_mtime_ns, f.read()
    try:
        with open(kept, 'rb') as f:
            was, now = pickle.load(f)
        if was == stamp:
            return now
    except (OSError, ValueError, EOFError, pickle.PickleError):
        pass
    b = Bench(g, NoUnit(), bytes(PAGE), NoUnit(), {})
    b.globals = []
    now, failed = run(b, functions_of_game(g), False)
    if __name__ == '__main__':
        print(f'{len(failed)} of {len(functions_of_game(g))} failed:', *failed[:20], sep='\n  ')
    tmp = f'{kept}.{os.getpid()}'
    with open(tmp, 'wb') as f:
        pickle.dump((stamp, now), f, pickle.HIGHEST_PROTOCOL)
    os.replace(tmp, kept)
    return now


def with_words(img, words):
    """An image with these words in it."""
    out = bytearray(img)
    for at, v in words.items():
        out[at:at + 8] = v
    return bytes(out)


def functions_of_unit(o, linked):
    """The addresses in our object's tables of startup functions."""
    return [struct.unpack_from('<Q', linked, s['addr'] - OURS + i)[0] for s in o.sec
            if 'addr' in s and s['name'].startswith('.init_array') for i in range(0, s['size'], 8)]


if __name__ == '__main__':
    from check import Game
    import capstone
    g = Game.load()
    now = of_game(g)
    print(len(now), 'words written by', len(functions_of_game(g)), 'functions')
    for a in sys.argv[1:]:
        a = int(a, 16)
        print(hex(a), now.get(a & ~7, bytes(8))[a & 7:].hex())
