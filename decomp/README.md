# Metroid Prime Remastered decompilation

C++ that does what the code of *Metroid Prime Remastered* (Nintendo Switch, v1.0.0) does, written function by function
and checked against the game. The PC port in this repo runs it ([README](../README.md)). It is a functional
decompilation, not a matching one: the results are meant to be the same, the instructions often aren't.

It includes no assets from the game and no assembly. What is here of its data are the constants its code works with, such
as the ids it asks for sounds and objects by. Checking it, as building the port, takes your own copy. The port's license
covers the port, not this folder: the game is Nintendo's and Retro Studios'. `src/zlib` is zlib, under its own license
(`zlib.h`).

What the port adds to the game's own code stands under `#ifdef REPRIMED` (`include/Reprimed.hpp`): higher frame rates,
skippable cutscenes, field of view, cheats. Without it the source is the game's as released. `../tools/decomp_main.py`
builds and links it, and takes the few data tables the source leaves out from your copy.

It draws on three things:

- the game's own symbol table: 82,761 functions, 96% of them, still have their full C++ names and parameter types;
- the decompilations of Prime 1 and Prime 2 (GameCube), which [PrimeDecomp](https://github.com/PrimeDecomp) and its
  contributors started, and ours of Prime 3 (Wii): a guide for about 8,700 of those functions by name, and for the
  classes around them. The rest is Retro's newer engine and has names but no source to
  start from;
- Reprimed, for what it already knows about the game at run time.

## Setup (to work on it)

- `orig/main`: the game's `main` from an extracted exefs (git-ignored).
- `python -m venv .venv`, then `pip install unicorn capstone lz4` in it.
- clang with the AArch64 target (`CLANG`), `c++filt` (`CXXFILT`) and the older games' source (`MP1_DECOMP`,
  `MP2_DECOMP`, `MP3_DECOMP`); the defaults are at the top of the tools.
- `tools/brief.py CLASS`: everything known about a class, to start a unit from.

## Working on it

`GUIDE.md` has the full method and rules. In short:

1. `tools/worklist.py [text]`: progress, and the older games' files that cover the most Remastered code. `tools/refs.py
   NAME` finds a class or function in them.
2. Write the unit in `src/` and its headers in `include/`, with an optional settings file next to it (`<unit>.json`).
   Names and parameter types must give the game's exact symbols; class sizes and offsets go in `CHECK_SIZEOF` and
   `CHECK_OFFSETOF`.
3. `tools/check.py [unit] [--diff function]`: grades every function.
   - **exact**: the same instructions, constants and call targets.
   - **equivalent**: other instructions, but the same results, memory and calls as the game's own code in 300 emulated
     runs (up to 1,200 when those miss part of it) that reach at least 3/4 of it. That is strong evidence, not proof.
   - **mocked**: the same, with the calls that both versions make logged and answered with made-up results.
   - **partial**, **untested**: not shown yet; read it against the original by hand.
   - **WRONG**: a run differed.
   Grades are kept in `build/grades` until something they depend on changes; `--fresh` checks everything again.
4. `tools/shapes.py`: how the checker builds containers whose fields must agree with each other.
5. After changing `check.py`, run `tools/selftest.py`: it breaks the C++ in 12 ways and fails if one goes unnoticed
   or if the unbroken function doesn't pass.

The original compiler is Nintendo's clang from SDK 12.3.1. Stock clang orders instructions differently, so most
functions end up equivalent, not exact. Settings the game's code points to: `-O3` without vectorizing, cortex-a57, no
fused multiply-add, no strict aliasing, no vector registers for copying, and stores in destructors are kept.

The 1,446 structures that script objects load from files (`src/MetroidPrime/ScriptLoader/SLdr*`, about 14,500 functions)
are written by `tools/sldr.py`, which runs the game's own loaders one property at a time. The player's files are only
needed for `tools/values.py`, which tells which of their numbers are floats.

Remastered builds a level's objects from about 660 kinds of components (`C...GOC`). What they have in common is written
by `tools/goc.py` into `src/MetroidPrime/Components`, again from what the game's functions do; the rest of each class is
written by hand.

## Found so far

- Remastered is Y-up in `CAABox`, and `GetPoint`'s bits are X, Z, Y; the GameCube game is Z-up.
- `CPlayerStateMP1` keeps the GameCube item list, capacities and combo costs, and adds callbacks for visor changes and
  death. `ResetVisor` takes the visor to go to.
- Classes from the original game end in `MP1`.
