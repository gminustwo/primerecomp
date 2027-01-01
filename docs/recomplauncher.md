# RecompLauncher

Reprimed supplies its own setup and settings profile: [`recomplauncher.json`](../recomplauncher.json) at the
root of the repository, a plain file to edit by hand. All implementation changes are in
Reprimed: no additional RecompLauncher changes or Linux download-format changes are required.
The integration targets these RecompLauncher interfaces:

- [PR #12](https://github.com/elripalda/RecompLauncher/pull/12): discovery of the manifest embedded
  in a standalone AppImage. Full Linux integration needs this feature.
- [PR #22](https://github.com/elripalda/RecompLauncher/pull/22): named game inputs. The manifest's
  Easy Setup flow needs this feature on Windows and Linux.

Both PRs were open when this integration was prepared. Older launcher builds do not provide the
complete flow. They can still launch Reprimed manually after setup in its own start screen.
A future launcher release containing both interfaces is the compatibility requirement; no version
number is guessed before those features ship.

## Setup

Choose your own **Metroid Prime Remastered v1.0.0, without updates**, extracted: a folder holding
`exefs` and `romfs`. The launcher reads the build ID of `exefs/main` when the folder is picked
(`check.nup_build_id`) and refuses another version right away; Reprimed validates the same build
ID and the required game files again before building its code. It takes only that extracted folder,
and no keys.

The extracted files are copied/linked into Reprimed's data folder. Setups and compilation can take
several minutes; the launcher sets no time limit on the step. Cancelling preserves saves, and
retrying can reuse validated staged files. An interrupted code build restarts compilation from those files.

Started from RecompLauncher, Reprimed keeps its settings, saves, log, caches and prepared game files
in the launcher's folder for the game, `{data}` (`RECOMPLAUNCHER_DATA`, which the launcher always sets,
Skip Easy Setup too), on every system. The profile doesn't pass the path: the game takes it
from `RECOMPLAUNCHER_DATA` itself (`runtime/main.c`), and the profile lists only `{data}`. `--data-root`
and `LARECOMP_DATA_ROOT` still win over it. Without the launcher nothing changes: Windows uses its
installation folder, Linux `$XDG_DATA_HOME/reprimed` (normally `~/.local/share/reprimed`).
Launcher players from before this had everything in the old place: their first start with `{data}`
moves it there once (`runtime/paths.c` launcher_move) - the prepared game files, saves, settings,
caches, mods, achievements - by renaming, and leaves `reprimed-data-moved.txt` in the old place. It
moves only while `{data}` holds none of it yet. If the game files can't be moved (another drive), the
game keeps using the old place, as before, and logs why. On Linux, a RecompLauncher backup made before
this doesn't restore into the new place: copy its `save` folder into `recompdata` by hand.
Preparation creates a full default INI only when none exists, including the Steam Deck's first-run
preset. Existing settings are retained. RecompLauncher edits the same INI that F1 edits.

Play goes directly into the game. Big Picture initially opens fullscreen without saving that
session default over the user's window preference. F11 or the in-game Fullscreen control still
changes and saves an explicitly chosen preference. Controller prompts continue to follow the
controller through Reprimed's existing Auto setting.

Only the `save` folder is declared for backups/cloud saves. Game files, caches and generated code
are excluded.

## Command line

```text
reprimed --prepare --game=<folder or .nup> [--done=<file>]
reprimed --play [--done=<file>]
reprimed --preload-shaders
```

The Windows executable and Linux AppImage accept the same options. Both `--game=PATH` and
`--game PATH` forms work. Quote an entire argument when a path has spaces. Input paths are made
absolute before changing to the data folder. `--data-root=PATH` selects an explicit data folder for
both setup and play; existing `LARECOMP_DATA_ROOT` development/test overrides still work when no
CLI override is provided.

`--game` takes the folder with the extracted `exefs` and `romfs`, or a `.nup` package of them (the same files
packed, nothing encrypted; runtime/nup.c unpacks the title whose `exefs/main` is v1.0.0's). `--prepare` opens no
window and returns 0 only when the prepared game is ready. It prints flushed
`progress <0..1> <message>` lines on stdout and writes detailed English diagnostics to
`reprimed-setup.log` in the data folder. Invalid arguments (also a file for `--game` that isn't a `.nup`)
return 2; setup failures return 1.
A closed progress pipe cancels the operation and ends compiler subprocesses. No game content or
compilation output is downloaded by this command beyond the project's existing toolchain. The
selected folder's path and file metadata are recorded locally to identify repeat setup.

`--done=<file>` is for the profile's `prepare.done` (issue #113): `--prepare` writes the file once
the game is ready, and `--play` removes it when the game isn't set up any more, so the launcher sets
it up again instead of starting it. The profile names `{data}/primerecomp.prepared`, in the
launcher's own folder for the game, which is Reprimed's data folder under the launcher (the file keeps
its name from before v1.0.0, so a game set up then stays set up). With it, players can delete their
extracted copy once it's set up (the launcher's Free Up Space).

## Packaging and validation

`recomplauncher.json` at the repository root is the one profile for Windows and Linux: edit it directly,
there is no generator. `make dist` copies it beside `reprimed.exe`. Linux packaging copies it as a regular
`/recomplauncher.json` at the AppDir root and disables extended attributes in SquashFS for compatibility with the reader
in PR #12. AppImage program entries name the release image; that reader rebinds them when renamed.
The Linux download remains a standalone AppImage and its updater format is unchanged.

Run `python tools/test_recomplauncher.py` for manifest contracts, optionally passing `--schema`
with the published schema (https://recomplauncher.com/schema/recomplauncher.json). Compile `tools/test_launcher_cli.c` together with
`runtime/launcher_cli.c` and pass the result with `--parser`; pass the runtime or AppImage with
`--exe` for headless smoke tests using only synthetic files and an isolated data/save folder.
The RecompLauncher integration workflow builds Windows and Linux in GitHub Actions and uploads
review artifacts. Its Windows artifact is a runtime smoke-test folder, without the setup generator
or compiler; it is not a replacement for the complete `make dist` release.

Tests without real game content do not prove successful import, live game launch,
controller behavior or save synchronization. Those require a user's own game and supported
hardware. No verified-dump badge or clean-content claim is supplied.

## What the profile gives players

- Easy Setup: pick the extracted game folder, the launcher runs `--prepare` and then Play starts `--play`.
- The settings of the in-game F1 menu on the game's page and in Big Picture, grouped (Video, Audio, Controls,
  Gameplay, Suit, Cheats, Mods, Updates), including the crosshair, the left stick's straight-ahead snap and
  the suit colors. The Cheats group stays under Show Advanced Options.
- Samus' costumes aren't among them: which ones there are depends on the discs the player added, so they are chosen on
  the game's own start screen or in its F1 menu (`costume` in `reprimed.ini` holds the folder's name in `costumes/`).
- Save backups and cloud saves for the `save` folder only, on Windows and Linux.
- The log folder, so a crash report carries the newest `reprimed.log`, and buttons to open the save and log
  folders and to clear the shader cache (`cache/`; it is built again on the next start). All of them are in
  `{data}`. On Windows the game writes `reprimed.log` even though the launcher gives it a file for its output
  (`RECOMPLAUNCHER` is set): otherwise the launcher's report took the newest of the code build's logs, an empty one
  (issues #93, #94).
- Looks (ReShade filters) are told the game draws with Vulkan.

To change something, edit `recomplauncher.json` and run `python tools/test_recomplauncher.py --schema <schema>`. A
new setting needs the same key the game writes to `reprimed.ini` (`runtime/settings.c`); the test checks that.
