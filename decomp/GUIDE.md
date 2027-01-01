# How to decompile a unit

Goal: C++ that Retro could have written and that does exactly what the game's code does. Run everything from the repo
root with `.venv/Scripts/python`.

1. `tools/brief.py CLASS [CLASS...] --calls` collects the functions, annotated instructions, virtual tables, callers
   and the older games' files in `build/brief/<first class>/`. Read `asm.txt` in parts.
2. Read the older games' source for it: `refs.txt` in that folder gives file and line, `tools/refs.py NAME` finds more.
   - Prime 1 (GameCube, `mp1`) is the guide for classes that end in `MP1`.
   - Prime 3 (Wii, `mp3`) is fully decompiled and the closest to the engine: particles, animation, path finding, GUI,
     audio, containers. Prime 2 (`mp2`) is in between, and has script objects Prime 3 dropped.
   - They are read only. Ignore their `TARGET_PC` and `Port` code. Expect Remastered to differ: Y-up axes, new fields,
     new parameters, other constants, 64-bit pointers. The game's instructions always win over older source.
3. Write `include/<path>/<Class>.hpp` and `src/<path>/<Class>.cpp`, at the GameCube path when there is one (classes
   ending in `MP1` go under `MetroidPrime/`, engine code under `Kyoto/`, containers under `rstl/`).
4. `tools/check.py <unit> --jobs 4` until nothing is WRONG; `--fn NAME --diff NAME` writes both versions side by side
   to `build/diff/`. Grades are kept in `build/grades` by each function's own compiled code (with everything of
   the file it leads to), so only a function that compiles to something else is checked again, whatever headers changed.
   After correcting a declaration that leaves the code as it is, `--fresh` checks a unit's functions with it. Look into a
   function that takes seconds (`MPR_TIMES=1` prints each one's time).
   `--fn 'A|B'` takes either name; "NO FUNCTION was checked" means that nothing matched, which is not a pass.
   A difference "(every enum value one it has)" is a real one: a run in which a made-up value was outside its enum is
   repeated with a value inside.

## Rules

- Symbols decide the names: a function's name, parameter types, constness and namespace must give the game's exact
  symbol. Return types and static-ness are not in the symbol: work them out from the instructions and callers.
- Model the class: real fields with offsets checked by `CHECK_SIZEOF`/`CHECK_OFFSETOF`, real base classes, virtual
  functions in table order. Name fields `mLikeThis`; an unknown one is `x1c_` (its offset). Raw offset casts only
  where the class isn't known yet, with a comment.
- No inline assembly, no copied bytes or instruction listings, no `asm.txt` text in comments.
- Comments are short and say what the code can't: a guess, a difference from the GameCube game.
- The game was built without fused multiply-add and keeps NaN order: `!(a >= b)` is not `a < b`. SIMD goes through
  `Simd.hpp`.
- Don't typedef member function pointers inside templates (the checker can't see through it).
- `untested` and `partial` are honest results. Never bend code, types or a sidecar's rules to turn a grade green: the
  grade is evidence, not the goal. Leave a function out rather than write something you know is wrong.
- `tools/draft.py CLASS` writes first drafts of a class's functions, by Ghidra with the classes of our headers, into
  `build/draft/out/CLASS.c` (about 15 seconds): fields, tables and calls by name. Write the header first, the drafts get
  better with every field in it. A draft shows what the code does, not how it was written: inlined containers, signals and
  smart pointers are to be recognized and written as such.
- A sidecar `<unit>.json` next to the .cpp may hold `opt`, `flags`, `types` (`{"Class": {"mField": [low, high]}}`,
  only for values the game really keeps in that range), `blocks` (how many blocks of code one run may take, 20000 if not
  given, for functions that really loop that long), `seconds` (the most time for one function, 3 if not given, for those
  that tell a hundred cases apart; keep it below 60) and `skip` (`{"symbol": "reason"}`).
- A variable of the file itself (`static` or in an unnamed namespace) has no name in the game. Say where the game has it
  in the sidecar, `"statics": {"_ZL6sHints": "0x4530158"}`, and both versions share it. Take the address from the
  instructions that use it. The same for its functions when pointers to them are passed on, with their size:
  `"functions": {"_ZL8CallbackiPv": ["0x576e0", 68]}`; they are compared like any other.
  A unit with several such variables needs `"flags": ["-mno-global-merge"]` too, or the compiler puts them into one block
  and nearly every function comes out WRONG. A symbol that is spelled wrong is not bound, and nothing says so.
- An optional object without a value and a number that the called function never reads don't count as differences.
- Large functions: check them once with `--seconds 20`. The default 3 seconds have let real mistakes through.
- `partial` and `untested` are not done: find out why. Usually the made-up objects can't get far enough: a type the class
  leaves as raw bytes, a container without a builder, a count that never matches.
- Code that can't run, such as a vector's growth right behind the `reserve` that rules it out, is no reason for a `partial`:
  when less than 3/4 was reached, the checker changes one branch at a time in both versions so that they go there, and
  compares those runs. What agrees counts ("entered by force"); what differs proves nothing, so the function stays `partial`.
  A stretch that neither way reaches usually needs a builder in `tools/shapes.py`, or is written differently from the game.
- Containers that come out untested may need a builder in `tools/shapes.py`: add one, never change another's. Look first whether the name is taken:
  a second definition replaces the first for everyone who calls it. `tools/selftest.py` prints `TWICE` when that happened.
- Arguments that must fit together, or that the game only passes in a range, get a `@call` builder in `tools/shapes.py`
  that says why. It has to be a rule the callers show, never what makes the grade green.
- A builder that follows a list must stop at a node it has seen: `w.pointer` may give an object that is in the list
  already. Nodes of its own come from `w.alloc` and `w.fill`. Each worker of the checker fails from 3 GB of memory.
- The game's compiler turned `powf(x, 0.5f)` into a square root, ours calls `powf`: write `__builtin_sqrtf(x)` there when
  x can't be negative infinity.
- After changing anything in `tools/`, run `tools/selftest.py`.

## Property structures

- What a script object or typedef loads from a file is a `SLdr...` structure. All 1,446 are written by `tools/sldr.py`
  from what the game's loaders, constructors and copy functions do. Never edit `ScriptLoader/SLdr*` or `LdrEnums*`.
- To name a field or correct its type, add it to `tools/sldr.json` and run `tools/sldr.py`. Prime 1's names fit the
  `..._MP1Typedef` structures. A `uint` is a number that is 0 by default: the code can't tell whether it's a float.
- `tools/values.py --romfs FOLDER` settles that from the values in the player's extracted rooms and keeps only the
  answers, in `tools/sldr_types.json`.
- Helpers the loaders share are written by hand in `ScriptLoader/NScriptLoader.hpp`.

## Components

- The objects of a level are built from components (`C...GOC`). `tools/goc.py` writes what all of them have in common
  into `MetroidPrime/Components/`: casts, type ids, construction, the way from a script action to its `OnAction_...`
  handler, and the translations between Remastered's and the GameCube game's messages.
- To write a component's own functions, take the first line ("Written by tools/goc.py") out of its `.hpp` and `.cpp`:
  from then on they are yours and the tool leaves them alone. `x40_[...]` stands for the members nobody knows yet.
- A dispatcher (`AcceptScriptMsg`) is missing where a handler reads values out of the message: write that one by hand.
- `Components/Entities/` has stand-ins of the right size for entities nobody has written. Write the real class where
  it belongs, with its `CHECK_SIZEOF`, and tell whoever runs `tools/goc.py`: it takes the real one from then on.

## Working next to others

- Several people write units at the same time in this one folder. Create and edit only the files of your classes.
- A class you need but don't own: use its header if there is one. If a declaration is missing, re-read the header and
  add just that line. If there is no header, forward-declare, or create a small one with only what you verified.
- Never reformat, rename or reorder another's header. If one is wrong, say so in your report.
- Don't run git. Don't edit `check.py`, `bench.py`, `cxx.py`, `brief.py`, `refs.py`, `worklist.py`, `sldr.py`,
  `goc.py` or `values.py`: report problems in them.
- No scratch file may have the name of a Python module (`ast.py`, `dis.py`): Python would load it instead.
- Temporary files go in `build/scratch/<your unit>/`.
