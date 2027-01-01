# Reprimed

[![release](https://img.shields.io/github/v/release/gminustwo/reprimed?filter=v%2A&sort=semver&display_name=tag&label=release&color=orange)](https://github.com/gminustwo/reprimed/releases/latest)
[![downloads](https://img.shields.io/github/downloads/gminustwo/reprimed/total?label=downloads&color=brightgreen)](https://github.com/gminustwo/reprimed/releases)
[![Discord](https://img.shields.io/discord/1563998517536760009?label=Discord&logo=discord&logoColor=white&color=5865F2)](https://discord.gg/CdwFjGCEGf)
[![Buy Me a Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-support-FFDD00?logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/rengar)

**Reprimed** is a PC port of *Metroid Prime Remastered* (Nintendo Switch, 2023), built on a decompilation of the game.
It runs on Windows, macOS (Apple Silicon) and Linux, including the Steam Deck. Until v1.0.0 it was called PrimeRecomp.

The game's code is in [`decomp/`](decomp) as C++, written from the original function by function. Version 1.0.0 of the
game is the only one supported. On Windows and Linux PCs with AVX2, that C++ runs as the processor's own code. On older
processors, Macs, ARM Linux and Android it is built for the Switch's processor first, then recompiled for yours. The
console's system library (the game's `sdk` file) is recompiled from your copy everywhere.

Chat and news: the project's Discord server, https://discord.gg/CdwFjGCEGf (also in the start screen's Settings,
Prelaunch tab; bug reports go on [Issues](https://github.com/gminustwo/reprimed/issues), below, and feature requests on
[Discussions](https://github.com/gminustwo/reprimed/discussions/categories/feature-requests)).
To support the project: [Buy Me a Coffee](https://buymeacoffee.com/rengar) (also in Settings,
Prelaunch tab).

> [!NOTE]
> **No game files are included.** You need your own copy of Metroid Prime Remastered for Nintendo Switch,
> version 1.0.0 (no updates), dumped from your own console. Reprimed does not include any copyrighted assets, in this
> repository or in the release downloads. Setup takes the game's data and the console library from your files.

> [!IMPORTANT]
> **Bug reports:**
>
> Use the **Bug report** form on [Issues](https://github.com/gminustwo/reprimed/issues/new/choose) and attach the
> log of the run where the problem happened: `reprimed.log`, or `reprimed.previous.log` if you've started
> Reprimed again since. [Reporting a problem](#reporting-a-problem) says where it is on each platform.

![The Reprimed start screen](docs/start_screen.jpg)

![Samus at the Landing Site on Tallon IV](docs/landing_site.jpg)

## Features

- Stereoscopic 3D, side by side at half or full width (F1 menu, Display tab), for 3D TVs, projectors and headsets that
  show the desktop: the world drawn once for each eye, with the depth and the screen's distance adjustable
- Mouse aim that turns and aims directly, as in a PC shooter; full keyboard, mouse and controller rebinding
- The mouse in the game's menus, the pause screens too: point at a row, click to open it, click a choice or drag a
  slider in Options, right-click to go back, the wheel to scroll
- Next and previous beam and visor keys, as in PrimeHack: the mouse wheel steps through the beams Samus has, the
  mouse's side buttons through her visors (F1 menu, Controls tab), in every control scheme
- Morph Ball buttons and keys of their own (F1 menu, Controls tab): Bomb, Power Bomb, Boost Ball, Spring Ball and
  Spider Ball, each on any controller button, key or mouse button, acting in the ball only (a controller button keeps
  its usual job on foot)
- Keyboard only (F1 menu, Input tab): play without a mouse - bindings of its own with keys for what the mouse did
  (Left Shift locks on, Right Ctrl shoots and charges; Right Option on a Mac), the arrows turn and look, and they
  ease in: a tap turns a little, a held key turns at full speed
- Any resolution up to 8K, or 150% / 200% of your display (supersampling); the image scaled to the window by the
  filter you pick - AMD FSR 1, bilinear, nearest neighbor, bicubic, zero tangent, Mitchell, B-spline, Lanczos,
  Gaussian or area (the best for supersampling by a whole ratio) - and sharpened at any resolution with AMD's RCAS (F1 menu, Graphics
  tab: Scaling filter, Sharpening); SMAA anti-aliasing, anisotropic texture filtering; on Windows also AMD FSR 3 (any
  graphics card) and AMD FSR 4 (AMD Radeon RX 6000 and newer), which build each frame from several rendered ones (F1
  menu, Graphics tab: Upscaler); at Match display they anti-alias only, smoother than SMAA, also in motion
- HDR on HDR displays (scRGB or HDR10): the sun on the snow, lights, beam shots and explosions go past the
  brightness of white, up to your display's peak, while the rest of the picture looks as it always has (F1 menu,
  Display tab: HDR, peak brightness, paper white, HUD brightness); Wide color takes the world's colors out past what an
  SDR screen can show, up to BT.2020 (off by default: the game's own colors)
- Gamma for the picture's dark and middle tones (F1 menu, Display tab: Gamma), in SDR and in HDR, where the highlights
  above paper white keep their brightness; the menus aren't changed
- Any screen shape filled, without stretching: ultrawide (21:9, 32:9) shows more of the world to the sides, 16:10 (the
  Steam Deck), 3:2 and 4:3 more above and below, the HUD out at the screen's edges (or a 21:9 frame's, or the 16:9 middle);
  adjustable field of view, and the arm cannon's apart from it (it keeps its size at a wide view)
- As many frames per second as your monitor or TV shows, whatever its refresh rate (F1 menu, Display tab: Frame rate -
  Match display), or a fixed 30, 60, 90, 120, 144 or 240 - the game's simulation runs that often too, with menus, map
  and HUD animations at their own speed - at full game speed even when the frame rate drops; V-Sync on or off
- Model detail: things far away keep their full detail (F1 menu, Graphics tab: Model detail - High swaps models for
  their simpler versions at twice the distance, Highest never does)
- Vulkan, or OpenGL 4.5 on Windows for graphics cards and drivers without Vulkan (F1 menu, Graphics tab: Graphics API;
  Auto uses Vulkan where it works, else OpenGL). OpenGL runs the same game without HDR, NVIDIA DLSS or AMD FSR 3 / 4
- Steam Deck presets
- 5.1 and 7.1 surround sound: the game's own 5.1 mix, as a Switch plays it to a surround TV, on as many speakers as
  your output has (F1 menu, Audio tab: Speakers; Auto follows your sound settings, stereo on headphones)
- Volume with a level meter under it while the game runs: each channel's loudness and peak as you hear them (F1 menu,
  Audio tab)
- Gyro aiming through the game's own motion controls (Pointer or Hybrid), with any controller that has a gyro:
  DualSense, DualShock 4, Switch Pro Controller, Joy-Con, Steam Controller, the Steam Deck's own - also played through
  Steam Input, whose stand-in controller has none: the real controller's gyro is read directly, and Steam keeps the
  buttons and sticks
- Wii Remote + Nunchuk: point at the screen to aim, with the buttons laid out like Metroid Prime: Trilogy (a Mayflash
  DolphinBar or the PC's Bluetooth; F1 menu, Input tab: Wii Remote)
- GameCube controllers (through an adapter, or Switch 2's GameCube controller) play as Metroid Prime did on the
  GameCube: the stick walks and turns, R looks around, L locks on, the C-stick picks beams, the d-pad visors, Z the
  map - the game's Classic controls with the GameCube's buttons and button icons (F1 menu, Controls tab: GameCube
  layout; on by itself for a controller SDL knows as a GameCube controller, or set it On; Start + Z opens the menu)
- Rumble with a strength setting, and HD rumble: the game's own two-tone vibration, as a Switch plays it, on a
  Switch Pro Controller or a single Joy-Con, and on a DualSense's haptics over USB (F1 menu, Input tab)
- Stick dead zones, with a picture of where each stick rests, and Invert map turning (left and right, up and down)
  (F1 menu, Input tab)
- The game's button prompts drawn for your controller - Xbox, PlayStation, Switch, GameCube, keyboard and mouse or Wii Remote,
  following your bindings - in the game's own style (F1 menu, Controls tab: Button icons; Auto follows what you used
  last)
- Any cutscene skippable
- Discord status: your Discord profile shows the world Samus is in, your item percentage and how long you've played,
  when the Discord app is running on the same computer (F1 menu, Gameplay tab: Discord status; on by default)
- Costumes: Samus in the suits of the other Metroid Prime games, chosen with pictures on the start screen (the arrows
  beside the logo, LB / RB, or Q / E) or in the F1 menu's Costumes tab. They are made on your computer from your own
  copies of Metroid Prime, Metroid Prime 2: Echoes, Metroid Prime 3: Corruption, the Metroid Prime Trilogy and Metroid
  Prime 4: Beyond. "Add a game" reads a disc image (ISO, GCM, CISO, RVZ; a Wii disc as RVZ, or extracted to a folder with
  Dolphin) or, for Metroid Prime 4, a [.nup package](https://github.com/a55uka/nup) or the folder with its extracted
  `romfs` once, in the background. None come with Reprimed. The GameCube game's doors can be made from a Metroid Prime disc too (the
  Original Doors mod). A choice counts from the game's next start; mods with suits of their own go before a costume
- Suit colors (F1 menu, Costumes tab): Samus' suit - all four of them, not a costume - in your own colors for the helmet, the
  armor and the rest, or a random set at the press of a button; recolored from your own game files as the suit
  loads, seen on the pause screen's Samus and in
  cutscenes
- No HUD (F1 menu, Gameplay tab: HUD): just the world and the arm cannon, for screenshots and a clean view
- Save here (F1 menu, Quit tab, or F5 on a keyboard): saves the game in the room you're in, not only at a save
  station; loading it puts you back where you stood (Back to the same spot, on by default) or at the room's
  start point. Not during a cutscene or the frigate's self-destruct countdown
- Mods (F1 menu, Mods tab): small downloads from the [mods site](https://gminustwo.github.io/mods/reprimed/), shown as
  cards with their pictures, installed, switched on and off and removed in the menu. Each switches on something the program can do, or brings
  replacement textures; none contains code:
  - Flick Stick: push the right stick out to face that way, turn it around to turn with it
  - Legacy Sticks: the left stick walks and turns, the right one looks up and down and strafes
  - Swap Map Sticks: the left stick moves the map, the right one turns it
  - Instant Scanning: a scan is done as it starts, and its text and pictures are there at once
  - Scan Dash: dash sideways off a scan target, as in the GameCube game's first version
  - Charge at Once: holding fire charges right away, as in the GameCube game, without the remaster's burst of shots first
  - Original Doors: the GameCube game's doors, made from your own disc
  - OG Door Texture, by Hunter388: the look of those doors as a replacement texture, without a disc
- Scan speed (F1 menu, Gameplay tab): the Scan Visor at 2x or 4x the game's own speed
- Cheats (F1 menu, Cheats tab): infinite energy, missiles and power bombs, moon jump (hold jump to keep rising),
  the Phazon Beam anywhere (click the right stick, or P on a keyboard, to switch to it and back),
  a hint timer that cuts the game's
  15-40 minute wait for a hint down to as little as a second, and L3 held (keyboard: H) to show the next hint at once;
  Samus' upgrades set as you like - missiles, power bombs, energy tanks, suit, beams, visors, morph ball upgrades,
  artifacts (the Artifact Temple counts them the next time you enter) - or all unlocked at once; Hard difficulty on the new-game Difficulty screen without finishing the game
  first
- Achievements (F1 menu, or Settings on the start screen: Achievements tab; off by default, turned on there): 62 of
  Metroid Prime's milestones - bosses, upgrades, map stations and every room of each world, the Log Book's scans, Hard
  mode, a frigate escape with time to spare, a run under 3:30, a challenge in each of five boss fights - earned as they happen in play, with a popup, and kept
  in `achievements.txt` next to the `save` folder. While they're off, nothing is earned and nothing pops up. They follow RetroAchievements' Metroid Prime set for the GameCube (by TheMysticalOne and
  Ghal416), in our own words; what a save already holds when it's loaded doesn't count, cheats don't stop them.
  Popups can be turned off on their own (still earned). Started by kryptalivian
- RetroAchievements (Achievements tab): log in with your retroachievements.org account and the achievements you earn go
  to it, to that GameCube set, in Casual mode (RetroAchievements lets ports use their sets that way): all 62 of its
  achievements. Ones earned before logging in, or offline, go when the server can be reached. While you're logged in,
  the tab and the popups show the set's own names and descriptions. Only a login token is kept, in
  `retroachievements.txt` next to the `save` folder, not your password. Or log in with your phone: the tab shows a QR
  code that opens a login page the game serves on your home network while the code is shown (the phone needs to be
  on the same network; Windows may ask once to let Reprimed use it). Not on Android yet
- Completion (F1 menu, or Settings on the start screen: Progress tab): your latest play's item collection as the
  game counts it, with missiles, Energy Tanks, Power Bombs, upgrades and Chozo Artifacts found of each, the Log Book's
  scans, and each area's rooms explored; "Hide the counts" at the top keeps them out of sight
- Shader pre-load (F1 menu, Graphics tab; on by default): the game's shaders built on the start screen - everything
  you've seen, and the shaders of the rest of the game that come with Reprimed as a list (hashes and render
  settings only: their code is read from your own game files) - so nothing pops in or hitches the first time it's
  drawn, on a first visit too. The first start takes longer (B / Esc plays at once; the rest loads while you play)
- Emulator mods (F1 menu, Mods tab): mods made for Ryujinx / yuzu or a modded Switch - game file (RomFS) mods - in
  the `mods` folder, a folder each, unpacked as they come (`romfs` right inside, or an SD card's
  `atmosphere/contents/010012101468C000/romfs`); switched on and off and put in order in the Mods tab (the higher
  mod's file is used when two have the same one). Atmosphere cheat files in a mod's `cheats` folder
  (`67C9CA1428222752.txt`) are switched one by one in the Cheats tab; cheats that change memory work, those that
  change the game's code (compiled ahead of time here) can't. Code patches (`.ips`, `.pchtxt`, in a mod's `exefs`
  folder) don't work: they change the console's own program, and the game here is built from its decompiled source
- Game memory (F1 menu, Graphics tab): the 6 GB or 8 GB memory layout emulators offer, for mods that load large files
  into the game (it otherwise plays the same with the Switch's 4 GB)
- Texture mods (F1 menu, Mods tab): image files in the `mods` folder drawn in place of the game's textures -
  PNG of any size, or DDS (BC1-BC7) for big packs. Turn on Dump textures to get the game's textures, named the way
  `mods` wants them (`dump\textures\tex_<size>_<name>.png`): edit one and put it in `mods`. Made for Remastered's own
  textures: GameCube / Wii (Dolphin) packs don't fit its models. To share yours, [send it
  in](https://github.com/gminustwo/mods#adding-a-mod) for the Mods tab
- Report bugs from inside Reprimed (F1 menu, or Settings on the start screen: Report bugs): your answers and
  the log go to the project's [Issues](https://github.com/gminustwo/reprimed/issues) under your own GitHub account,
  the log always with them

## Future work

- Adding VR support

## Requirements

- **Windows:** Windows 10 or 11, 64-bit
- **Linux:** a 64-bit x86 distribution with glibc 2.35 or newer (Ubuntu 22.04, Debian 12, Fedora 36, Arch, SteamOS
  on the Steam Deck, ...)
- **macOS:** a Mac with Apple Silicon (M1 or newer) and macOS 15 or newer
- **Android (experimental):** a 64-bit ARM phone with Android 13 or newer, Vulkan 1.3, 8 GB of memory and about 15 GB
  free during setup, and a controller
- Your own Metroid Prime Remastered v1.0.0 game files, **extracted**: a folder holding `exefs` and `romfs` (extract
  both from your own dump with your usual Switch tools), or the same files packed as a `.nup` package. Reprimed
  never asks for keys.

### Hardware

|  | Minimum | Recommended |
| --- | --- | --- |
| **CPU** (Windows, Linux) | 64-bit x86 with SSE4.2 (2008 or newer), 4 cores / 8 threads | AVX2 (Intel Haswell / 2013, AMD Zen or newer): the game runs as the processor's own code, which takes about half the time (without AVX2 it is recompiled, for older CPUs) |
| **GPU** (Windows, Linux) | A Vulkan 1.1 driver or newer (any current NVIDIA, AMD or Intel driver; on Linux, Mesa's RADV / ANV or NVIDIA's). GPUs whose last driver stops at Vulkan 1.1 or 1.2, such as the GeForce GTX 600 / 700 series and Radeon HD 7000 to R9 300, use a compatibility path. On Windows, a GPU without Vulkan runs on OpenGL 4.5 instead (64-bit integers in shaders needed: GL_ARB_gpu_shader_int64). 2 GB of video memory. Integrated graphics work | 4 GB of video memory or more, for 1440p, 4K and texture packs |
| **RAM** | 8 GB | 16 GB |
| **Mac** | Apple Silicon, 8 GB of memory | 16 GB of memory |
| **Disk** | About 8 GB once set up (the game files and the recompiled game), plus about 2 GB while the setup builds the game's code | |

What these are based on: in the first area, at 1440p and at 4K, the game uses 3.5-3.7 GB in all: about 1.7 GB of
game memory, 1.2-1.4 GB of textures and render targets on the GPU (video memory on a graphics card, shared memory on
integrated graphics and Macs) and about 0.6 GB for the rest. Later areas and texture packs use more. Players run it
on a Steam Deck (30 or 60 fps, at 900p scaled down to the screen), an AMD Ryzen 5 3400G with its integrated
graphics and 16 GB (60 fps with FSR 1), GeForce GTX 1080 Ti, RTX 4060 Ti and RTX 5070, Radeon RX 6700 XT, and an
8 GB MacBook Neo. On an 8 GB Mac macOS gives the GPU about 5.4 GB: if the game stops with "Insufficient Memory" or
"device lost", set Resolution to 75% and please report it with the log.

## Getting started

### Windows

1. Download `Reprimed-v1.0.1-windows-x64.zip` from [Releases](https://github.com/gminustwo/reprimed/releases) and
   extract it somewhere you can write to (e.g. Documents or a games folder - not Program Files).
2. Run `reprimed.exe`. The start screen asks for your game files: choose the folder that holds `exefs` and
   `romfs` (or your `.nup` package, the row below it), then **Set up**. It copies what it needs and builds the
   game on your PC. This happens once and takes a few minutes or less (under a minute on a 16-core CPU).
   **Use all processor cores**, above **Set up** (on by default), builds on every core of your CPU. If setup
   fails, or your PC freezes or restarts during it, turn it off: setup then uses half of the cores, which takes longer
   but is easier on the processor. It's also in Settings > Prelaunch.
3. Press **Play**.

Everything Reprimed writes - game files, saves, settings (`reprimed.ini`), logs - stays in its own folder, apart
from a short note of where that folder is (`%LOCALAPPDATA%\Reprimed\copies.txt`) so that newer versions find it
([Updating](#updating)).

### macOS (Apple Silicon)

1. Download `Reprimed-v1.0.1-macOS.dmg` from [Releases](https://github.com/gminustwo/reprimed/releases), open
   it and drag **Reprimed** onto **Applications**.
2. Reprimed isn't notarized by Apple, so macOS won't open it as downloaded. Open Terminal once and run:

   ```
   xattr -dr com.apple.quarantine /Applications/Reprimed.app
   ```

   This clears the "downloaded from the internet" mark from the app and from the tools inside it that build
   the game: without this, macOS stops them. Do it again if you download a new version by hand.
3. Open Reprimed. The start screen works as on Windows: choose the folder that holds `exefs` and `romfs`,
   **Set up**, then **Play**.

Everything it writes goes to `~/Library/Application Support/io.github.reprimed`. The first time each effect
appears, MoltenVK compiles its shader for Metal, which can show as a brief hitch. More in
[docs/macos.md](docs/macos.md).

### Linux

1. Download `Reprimed-v1.0.1-linux-x86_64.AppImage` from
   [Releases](https://github.com/gminustwo/reprimed/releases) and make it executable (`chmod +x`, or in your file
   manager: Properties -> Permissions -> executable).
2. Run it. The start screen works as on Windows: choose the folder that holds `exefs` and `romfs`, **Set up**,
   then **Play**.

Everything it writes goes to `~/.local/share/reprimed`. To keep it all next to the AppImage instead, put an empty
file named `portable.txt` beside it (the folder is then used as is: move what's in `~/.local/share/reprimed`
there first to keep your setup and saves). If the AppImage won't start with a FUSE error, install your
distribution's `fuse3` package. More in [docs/linux.md](docs/linux.md).

### Steam Deck

1. In Desktop Mode, put the AppImage in your home folder (e.g. `~/Games/Reprimed/`), right-click it ->
   Properties -> Permissions -> "Is executable", and copy your game files (the folder with `exefs` and `romfs`, or
   your `.nup` package) onto the Deck or its SD card.
2. Run the AppImage, choose the game folder and **Set up** (once; it takes a while on the Deck).
   Files and folders are chosen in Reprimed's own file browser, with the Deck's controls.
3. Add it to Steam: Games -> Add a Non-Steam Game to My Library -> Browse (set the file type to "All Files") -> the
   AppImage. It then starts from Game Mode.
4. The first start on a Deck picks Reprimed's **steady 30 fps** preset (900p scaled down to the screen, full game
   speed). Reprimed's menu (press both sticks in) has it on the Graphics tab and a **60 fps** preset (900p too)
   under "Steam Deck" (pick one there after updating from v0.0.2); turn on **Show FPS** to see which one holds where
   you play.

The setup puts about 8 GB in `~/.local/share/reprimed`; [docs/linux.md](docs/linux.md#steam-deck) shows how to
keep it on the SD card instead.

### Android (experimental)

1. Install `Reprimed-v1.0.1-android.apk` from [Releases](https://github.com/gminustwo/reprimed/releases), and copy your
   game files to the phone: the `exefs` and `romfs` folders together in a folder of their own (not loose in
   Download), or your `.nup` package.
2. Open Reprimed, choose that folder or package, **Set up game files** (about 3 minutes on a Galaxy S23+; it goes on
   with the screen off), then **Play**. No computer is needed. Play with a controller: there are no touch controls.

It runs on a Galaxy S23+ at 58 to 60 fps in the rooms tried; other phones haven't been tried yet. What doesn't work
yet: [docs/android.md](docs/android.md).

### Updating

The start screen checks for a new version and offers it: **UPDATE TO ...** next to PLAY. **Update now** downloads and
installs it in place - your shortcuts (Steam, Playnite) keep working - and Reprimed restarts by itself. That goes for
Windows, the AppImage (Linux, Steam Deck) and, from v1.0.0 on, macOS. The check only asks GitHub for the latest release;
turn it off in Settings > Prelaunch (Check for updates). On Android it opens the release page: install the new APK over the old one.

**From PrimeRecomp** (v0.0.8 to v0.2.4), the start screen's update works the same way. Your game files, saves, settings
and mods carry over:

- Windows: everything stays in the folder it is in. `primerecomp.exe` stays too and starts `reprimed.exe`, so your
  shortcuts keep working. `primerecomp.ini` becomes `reprimed.ini`, and the log is now `reprimed.log`.
- Linux: `~/.local/share/primerecomp` becomes `~/.local/share/reprimed` at the first start.
- macOS: PrimeRecomp opens the download page. Drag the new app to Applications and delete the old one. Your data folder
  is renamed at the first start.
- The game is built again once from the files already there. You don't choose them again.

### Saves from an emulator or a Switch

On the start screen, **Settings > Prelaunch > Import a save** lists the Metroid Prime Remastered saves that Ryujinx,
yuzu, suyu, Sudachi, Citron, Eden and torzu keep on this computer, latest first and with the emulator's profile name.
Choose one to play on from it. For a save backed up from a Switch (JKSV, Checkpoint) or a portable emulator, use
**Choose a folder...** and pick its folder. The save you had is kept: it's moved aside, and the same list shows it as
"Your save before an import" so you can go back to it.

### RecompLauncher

Release builds include a setup/settings/save profile for RecompLauncher: [`recomplauncher.json`](recomplauncher.json), a
plain file at the root of this repository. See [RecompLauncher integration](docs/recomplauncher.md) for the required launcher features, game inputs
and headless setup options. Linux keeps its standalone AppImage.

### Starting from a launcher (Playnite, Steam, ...)

Two arguments start Reprimed without its start screen, for a game launcher's shortcut (Playnite: the game's
Actions; Steam: Properties -> Launch Options; the AppImage takes them too):

- `--play` goes straight into the game. With **Pre-load shaders** on (Graphics tab), the shaders load beside the game
  instead of before it.
- `--preload-shaders` builds the game's shaders first, with a progress bar (B / Esc: play at once), then starts the
  game - whether Pre-load shaders is on or not. Use it instead of `--play` for a first visit anywhere without
  hitches.

Until the game files are set up, both open the start screen as usual.

**Reprimed's own menu** (graphics, controls, audio, quitting): **F1**, or on a controller both sticks pressed in
(or Back + Start; Start + Z on a GameCube controller). It fills the screen, up to 21:9 and wider: L1 / R1 (Q / E) switch
tabs, the panel on the right explains the selected row, and the bar at the bottom shows the buttons. Fullscreen: F11 or
Alt+Enter.

## Reporting a problem

The quickest way is from Reprimed itself: **Report bugs** in the F1 menu (or in Settings on the start screen) asks
the form's questions, fills in your setup, and sends the report to [Issues](https://github.com/gminustwo/reprimed/issues)
with the log of the run you pick - this run's, or the run before's after a crash. You sign in with your GitHub account
(a code to enter at github.com/login/device), so the report is yours: GitHub tells you of replies, and you can add
screenshots there. In the log it sends, your home folder is written as `~` (`%USERPROFILE%` on Windows).

Or open an issue on the [Issues](https://github.com/gminustwo/reprimed/issues/new/choose) page and pick **Bug report**:
the form asks for what helps. Please check the open issues first, and report one problem per issue. What to have at
hand:

- **The version**: in the lower right corner of the start screen, e.g. "Version 1.0.1". A newer version may already
  fix it: the start screen offers it (**UPDATE TO ...**).
- **What happened and where**: the room (the map names it) or the menu, cutscene or start screen, and the moment,
  whether it happens every time, and how to get there.
- **The log (required)**: a bug report needs the log of the run where the problem happened. Reprimed writes it to
  `reprimed.log`, and each start renames the last one to `reprimed.previous.log` and begins a new one. So if you
  started Reprimed again after the problem, attach `reprimed.previous.log`; after a second start the log of the
  problem is gone, so copy it somewhere before you play again. Drag it into the issue. Both are in Reprimed's
  folder (on the start screen, **Settings > Prelaunch > Game files**: Show in Explorer / Open folder / Show in Finder):
  - Windows: next to `reprimed.exe`
  - Linux and Steam Deck: `~/.local/share/reprimed`, or next to the AppImage with `portable.txt` beside it
  - macOS: `~/Library/Application Support/io.github.reprimed`
  - Android: `Android/data/io.github.primerecomp/files`
  - Started from RecompLauncher: the game's `recompdata` folder (the launcher's Log folder button opens it)

  It notes your build, your PC and graphics card, your settings and what you change, each room you enter and your
  items there, the frame rate, and how the run ended. Nothing leaves your PC unless you attach it; it shows the
  folders Reprimed uses, which can include your user name.
- **Your setup**: the controller (and whether you start Reprimed through Steam or another launcher), your display,
  aspect ratio and frame rate, HDR and the upscaler, mods or a texture pack, your CPU and graphics card.
- **A screenshot or a short video** for anything you can see. For a graphics problem, press **F9** at the spot: it
  saves a capture of that frame in `build/f9_<frame>/` in Reprimed's folder (zip it up). **F8** notes your position
  in `positions.txt` and the log.
- **Your save** can help too: zip up the `save` folder, in the same folder.

Ideas and feature requests go on
[Discussions > Feature Requests](https://github.com/gminustwo/reprimed/discussions/categories/feature-requests)
instead, where others can upvote them; if someone asked already, upvote theirs.

## Credits

### PrimeDecomp

The decompilations of Metroid Prime and Metroid Prime 2: Echoes (GameCube) by
[PrimeDecomp](https://github.com/PrimeDecomp) and its contributors were a guide for the code Remastered shares with them.

## Legal

Reprimed is a fan project. It is not affiliated with, endorsed by or sponsored by Nintendo or Retro Studios.
*Metroid* and *Metroid Prime* are trademarks of Nintendo. No game files, game code, assets or fonts are included -
not in this repository and not in release builds. You must provide your own legally obtained copy of the game.

## License

Reprimed's code is open source under the [MIT License](LICENSE), which names its copyright holders. It covers the port, not the
decompiled game code in [`decomp/`](decomp): that game is Nintendo's and Retro Studios'. Third-party
components keep their own licenses: Dear ImGui (MIT), Vulkan Memory Allocator (MIT), SMAA (MIT), AMD FSR 1 (MIT),
AMD's FSR API headers (MIT), SPIRV-Cross (Apache 2.0; the Windows release's OpenGL renderer), AMD's FSR 3 / 4 runtime in the Windows release (AMD's license, binary form only:
`AMD-FSR-LICENSE.md` next to the executable),
bcdec (MIT), miniz (MIT), zstd's decompressor (BSD), rcheevos' server API (MIT), Nayuki's QR Code generator (MIT), code ported from Ryujinx (MIT), the Baloo 2 font (SIL OFL 1.1), SDL 3 (zlib), FFmpeg (LGPL 2.1+, linked
dynamically), shaderc (Apache 2.0), the Zig compiler (MIT; its LLVM / Clang / LLD: Apache 2.0 with LLVM exceptions;
its C library headers keep their own licenses) and the game code generator helper's bundled libraries listed above
(Unicorn is under the GPL: the helper is a separate program the setup runs, and its sources are this repository plus
Unicorn's published sources). The license covers Reprimed's code only - it grants nothing for Nintendo's game,
which you must supply yourself.

### Source code of bundled third-party components

The Windows release includes these components; their source code for the exact versions shipped is available here:

| Component | Version | License | Source |
|---|---|---|---|
| FFmpeg (LGPL configuration: only the codecs the game's movies use) | 9.0.2 | LGPL 2.1+ | https://ffmpeg.org/releases/ |
| SDL 3 | 3.4.18 | zlib | https://github.com/libsdl-org/SDL/releases/tag/release-3.4.18 |
| shaderc (GLSL to SPIR-V) | 2026.4 | Apache 2.0 | https://github.com/google/shaderc |
| SPIRV-Cross (SPIR-V to GLSL for the OpenGL renderer, linked in) | 1.4.363.0 (Vulkan SDK tag) | Apache 2.0 | https://github.com/KhronosGroup/SPIRV-Cross/releases/tag/vulkan-sdk-1.4.363.0 |
| libiconv (used by SDL 3) | 1.19 | LGPL 2.1+ | https://ftp.gnu.org/pub/gnu/libiconv/libiconv-1.19.tar.gz |
| GCC runtime: libgcc, libstdc++ | 16.2.0 | GPL 3.0 with the GCC Runtime Library Exception | https://gcc.gnu.org/ |
| winpthreads (mingw-w64) | 14.0.0 | MIT / BSD | https://www.mingw-w64.org/ |
| Zig (builds the game code during setup; includes LLVM, Clang, LLD) | 0.17.0 | MIT; LLVM: Apache 2.0 with LLVM exceptions | https://ziglang.org/download/0.17.0/zig-0.17.0.tar.xz |
| PyInstaller (packs the game code generator) | 6.22.3 | GPL 2.0+ with bootloader exception | https://github.com/pyinstaller/pyinstaller/releases/tag/v6.22.3 |
| CPython (game code generator) | 3.12.10 | PSF | https://github.com/python/cpython/releases/tag/v3.12.10 |
| Capstone (game code generator) | 5.0.9 | BSD 3-clause | https://pypi.org/project/capstone/5.0.9/ |
| Unicorn (game code generator) | 2.1.4 | GPL 2.0 (Python bindings: BSD) | https://pypi.org/project/unicorn/2.1.4/, https://github.com/unicorn-engine/unicorn |
| python-lz4 (game code generator; includes LZ4) | 4.4.5 | BSD 3-clause; LZ4: BSD 2-clause | https://pypi.org/project/lz4/4.4.5/ |
| Baloo 2 font (SemiBold) | 1.640 | SIL OFL 1.1 | https://github.com/EkType/Baloo2 |
| SMAA (shader and lookup textures, built in) | 2013 (repository master) | MIT | https://github.com/iryoku/smaa |
| miniz (its inflater, built in) | 3.1.2 | MIT | https://github.com/richgel999/miniz |
| zstd (its decompressor, built in: `.nup` packages) | 1.5.7 | BSD 3-clause | https://github.com/facebook/zstd/releases/tag/v1.5.7 |
| rcheevos (its server API, built in: RetroAchievements) | 12.5.0 (commit 5a109c7) | MIT | https://github.com/RetroAchievements/rcheevos |
| QR Code generator, C version (built in: logging in from a phone) | commit 9a217d4 | MIT | https://github.com/nayuki/QR-Code-generator |
| AMD FSR SDK runtime: `amd_fidelityfx_loader_vk.dll`, `amd_fidelityfx_upscaler_vk.dll` (AMD's signed binaries; FSR 3 / 4) | 2.4.0 | AMD's license (binary redistribution; `AMD-FSR-LICENSE.md`) | https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases/tag/v2.4.0 (`tools/fetch_ffx.sh`) |

The build scripts that fetch and build these (with checksums) are in this repository: `tools/build_deps_windows.sh`
and `tools/primegen.spec`. The Windows build takes SDL 3, shaderc, SPIRV-Cross, libiconv and the compiler runtime from MSYS2's
UCRT64 packages (https://packages.msys2.org, which links each package's source).

The Android app's own setup brings Zig 0.15.2, CPython 3.14, Capstone and Unicorn, from pinned sources
(`tools/android/phone_tools.sh`, with checksums); their licenses are in the app, under `assets/licenses`.

The Linux AppImage bundles the same components, built from pinned sources (with checksums) in an Ubuntu 22.04
container by `tools/linux/build_deps.sh` and `tools/linux/gen_helper.sh`, in these versions: FFmpeg 9.0.2 (the same
LGPL configuration), SDL 3 3.4.16 (https://github.com/libsdl-org/SDL/releases/tag/release-3.4.16), shaderc 2026.3
(https://github.com/google/shaderc/releases/tag/v2026.3), Zig 0.17.0, PyInstaller 6.22.3, CPython 3.12.15
(https://github.com/python/cpython/releases/tag/v3.12.15), Capstone 5.0.9, Unicorn 2.1.4, python-lz4 4.4.5 and the
Baloo 2 font; the other sources are linked in the table above. The C / C++ runtime (glibc, libstdc++), the Vulkan
loader and the GPU drivers are the system's and are not bundled.
