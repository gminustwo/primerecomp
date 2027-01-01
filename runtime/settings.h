// User settings (reprimed.ini in the data folder; larecomp.ini before 2026-10-25), edited from the in-game menu.
#pragma once
#include <stdbool.h>

enum { ASPECT_UNLOCKED = 0, ASPECT_ORIGINAL = 1 };
// Where the HUD's side pieces go in a window wider than 16:9 (runtime/nvn/vulkan/exec.c hud_side): the window's
// edges, a 21:9 frame's (on 32:9: nearer the middle), or the middle 16:9 as the game draws them
enum { HUD_EDGES = 0, HUD_21_9 = 1, HUD_MIDDLE = 2 };
// The pause screens (map, inventory, log book, options) in a window wider than 16:9 (runtime/nvn/vulkan/exec.c
// pause_fill): stretched across it, or in the middle 16:9
enum { PAUSE_FILL = 0, PAUSE_MIDDLE = 1 };
enum { FRAME_RATE_DISPLAY = 0 };  // (frame_rate; "display" in the settings file)
enum { RES_MATCH = 0, /* 1..8: LAS's 1x..8x, now RES_FIXED */ RES_DYNAMIC = 9, RES_Q75 = 10, RES_Q25 = 11, RES_Q50 = 12,
       RES_FIXED = 13 /* g_settings.res_lines lines */, RES_Q150 = 14, RES_Q200 = 15 /* supersampling */ };
// (11 was 67% of the display: "67%" in the settings file now loads as RES_Q75)
// The fixed render heights the Video tab offers (lines; 900 = the Switch's docked image) and their names
enum { N_RES_LINES = 5 };
extern const int g_res_lines[N_RES_LINES];
extern const char *const g_res_names[N_RES_LINES];
// (1: LAS Recomp's MetalFX.) AMD FSR 3 / FSR 4 (runtime/nvn/fsr.h): temporal, where AMD's runtime runs them (else FSR 4
// -> FSR 3 -> FSR 1); FSR 1 also scales the frames they can't take (menus, movies)
// (UPSCALE_BILINEAR and UPSCALE_FSR1: no temporal upscaler; Scaling filter below says how the image is scaled)
enum { UPSCALE_BILINEAR = 0, UPSCALE_FSR1 = 2 /* AMD FSR 1 */, UPSCALE_FSR3 = 3, UPSCALE_FSR4 = 4 };
// Video tab "Scaling filter" (runtime/nvn/vulkan/exec.c post_process, shaders.c resample.frag): how the game image
// reaches its size in the window when the two differ and no temporal upscaler does it (also menus and movies). AMD
// FSR 1 only scales up: an image bigger than its place (supersampling) is scaled down by Area then.
enum { FILTER_FSR1 = 0, FILTER_BILINEAR = 1, FILTER_NEAREST = 2, FILTER_BICUBIC = 3, FILTER_ZERO_TANGENT = 4,
       FILTER_MITCHELL = 5, FILTER_BSPLINE = 6, FILTER_LANCZOS = 7, FILTER_GAUSSIAN = 8, FILTER_AREA = 9, FILTER_COUNT };
extern const char *const g_filter_names[FILTER_COUNT];  // (the menu's)
extern const char *const g_filter_keys[FILTER_COUNT];   // (reprimed.ini's)
#define SHARPNESS_MAX 100  // (Video tab "Sharpening", percent: AMD's RCAS at any size; 0 = only FSR 1's own)
enum { AA_OFF = 0, AA_SMAA = 1 };
enum { RENDERER_AUTO = 0, RENDERER_VULKAN = 1, RENDERER_OPENGL = 2 };
// Video tab "Model detail" (runtime/hle/game.c rt_lod_params): when the game swaps models for their simpler versions -
// as it does (Original), at twice the distance (High), or never (Highest: always the most detailed one)
enum { DETAIL_ORIGINAL = 0, DETAIL_HIGH = 1, DETAIL_HIGHEST = 2, DETAIL_COUNT };
// Face buttons (runtime/input_bind.h): Labels = menus by the controller's labels (A confirms on any controller), play
// by the bindings (by position); Nintendo = by position everywhere, as on a Switch; Xbox = A at the bottom everywhere
// (the bindings swapped: runtime/hle/bindings.c)
enum { FACE_LABELS = 0, FACE_NINTENDO = 1, FACE_XBOX = 2, FACE_COUNT };
// GameCube layout (Controls tab; runtime/hle/bindings.c, game.c): a GameCube controller plays as Metroid Prime did on
// the GameCube - bindings of its own, the game's Classic scheme, GameCube button icons. Auto: when the controller is one
// (SDL's GameCube type: the Wii U adapter, Switch 2's GameCube controller); On: whatever the controller
enum { GC_LAYOUT_OFF = 0, GC_LAYOUT_AUTO = 1, GC_LAYOUT_ON = 2, GC_LAYOUT_COUNT };
enum { FOV_GAME = 55, FOV_MIN = 45, FOV_MAX = 90 };
// Audio tab "Speakers" (runtime/services/audio.c out_channels): the game's 5.1 mix as the output device takes it
// (Auto), folded to stereo, as it is, or spread over 7.1
enum { SPEAKERS_AUTO = 0, SPEAKERS_STEREO = 1, SPEAKERS_51 = 2, SPEAKERS_71 = 3, SPEAKERS_COUNT };
// Cheats tab "Hint timer": the waits it offers, seconds (0 = the game's own timing; then 1 s, 30 s, 1..30 minutes)
enum { STEREO_OFF, STEREO_HALF, STEREO_FULL };  // (g_settings.stereo)
#define STEREO_DEPTH_MIN 10
#define STEREO_DEPTH_MAX 200
#define STEREO_SCREEN_MIN 1.0f
#define STEREO_SCREEN_MAX 10.0f
enum { N_HINT_WAITS = 33 };
extern const int g_hint_waits[N_HINT_WAITS];
int settings_hint_wait_index(int seconds);  // the offered wait nearest to it
enum { HDR_PEAK_MIN = 400, HDR_PEAK_MAX = 4000, HDR_PAPER_MIN = 80, HDR_PAPER_MAX = 500 };  // (nits: Video tab "HDR")
enum { HDR_WIDE_MAX = 100 };  // (percent: Video tab "Wide color")
enum { HDR_HUD_MIN = 10, HDR_HUD_MAX = 200 };  // (percent of paper white: Video tab "HUD brightness")
// Gameplay tab "Suit colors" (runtime/nvn/vulkan/suitmods.c): Samus' suit as the game made it or in the player's own
// colors, from a palette
enum { SUIT_ORIGINAL = 0, SUIT_CUSTOM = 1, SUIT_STYLES };
enum { N_SUIT_COLORS = 20 };
extern const char *const g_suit_style_names[SUIT_STYLES];   // "original", "custom" (reprimed.ini; "patriot" and
                                                             // "american", from branch suit-patriot-image: custom)
extern const char *const g_suit_color_names[N_SUIT_COLORS];  // "Red", "Crimson", ... (the menu; lower case in the ini)
extern const float g_suit_colors[N_SUIT_COLORS][3];       // sRGB, 0..1
enum { SUIT_COLOR_RED = 0, SUIT_COLOR_BLUE = 10, SUIT_COLOR_WHITE = 15 };
#define DEADZONE_MAX 0.30f  // (a stick's dead zone, 0..this: Controls tab)
#define STRAIGHT_MAX 20     // (the left stick's straight-ahead snap, degrees: Controls tab)
#define RUMBLE_STRENGTH_MAX 2.0f  // (rumble strength, 0..this = 200%: Audio tab)
#define MOUSE_SENS_MIN 0.1f  // (mouse aim sensitivity range: Controls tab)
#define MOUSE_SENS_MAX 10.0f
#define GAMMA_MIN 0.5f      // (Display tab "Gamma": the picture's gamma on the way to the screen, 1 = the game's own)
#define GAMMA_MAX 2.0f
#define KEY_EASE_MAX 0.5f  // (keyboard only: the turning keys' ease-in, seconds: Controls tab)
// System language served to the game (runtime/services/am.c GetDesiredLanguage, services/hid_set.c GetLanguageCode):
// the game picks its text language from it, as it would from the Switch's own system setting. LANG_AUTO follows the
// host locale ($LC_ALL / $LC_MESSAGES / $LANG); the rest are the codes of the languages the game has text for.
enum { LANG_AUTO = 0, N_LANGUAGES = 11 };  // (an ini's language not among them - an older version's "ru" - is Auto)
extern const char *const g_language_codes[N_LANGUAGES];  // what the game is told: "ja", "en-US", "es", ...
extern const char *const g_language_names[N_LANGUAGES];  // for the menu ("Auto", "Japanese", ..., "Spanish")

typedef struct {
    int aspect;          // ASPECT_*: unlocked = fill the window (wider/taller views), original = 16:9 with bars
    int hud;             // HUD_*: unlocked aspect, wider than 16:9: where the HUD's side pieces go
    int pause;           // PAUSE_*: unlocked aspect, wider than 16:9: the pause screens stretched or in the middle
    bool crosshair;      // the visor's aiming crosshair is drawn (off: lock-on and scan markers only; runtime/hle/game.c)
    bool show_hud;       // the HUD is drawn in play (off: none of it, the helmet's frame too; runtime/nvn/vulkan/exec.c)
    bool fullscreen;
    int res_mode;        // RES_MATCH, RES_FIXED (res_lines), RES_DYNAMIC, RES_Q75/50/25 (share of the display)
    int res_lines;       // RES_FIXED: render height in lines, one of g_res_lines (2160 = 4K)
    int upscaler;        // UPSCALE_*: AMD FSR 3 or 4 takes the frames (the others: none, the scaling filter does it)
    int scale_filter;    // FILTER_*: how the image is scaled to the window otherwise
    int sharpness;       // 0..SHARPNESS_MAX: sharpening of the final image, at any size (0: FSR 1's own only)
    bool dlss;           // NVIDIA DLSS in place of the upscaler and anti-aliasing where it runs (runtime/nvn/dlss.h);
                         // elsewhere, or when it can't, the upscaler and anti-aliasing above
    int antialias;       // AA_*: anti-aliasing of the game image before it is scaled to the window
    int aniso;           // texture filtering: anisotropic level forced on the game's mipmapped samplers (2..16), 0 =
                         // the game's own (runtime/nvn/vulkan/textures.c vk_sampler)
    int model_detail;    // DETAIL_*: the models' level of detail (runtime/hle/game.c rt_lod_params)
    int game_memory;     // 4, 6 or 8: the Switch memory layout (GB) the game is told, from the next start (runtime/kernel.c)
    float volume;        // master volume, 1 = 100%
    bool reverb;         // room reverb effect
    int speakers;        // SPEAKERS_*: the output's channels (runtime/services/audio.c), applied live
    bool rumble;         // controller rumble (runtime/hle/rumble.c)
    float rumble_strength;  // rumble: 1 = 100%, 0..RUMBLE_STRENGTH_MAX (rumble.c)
    bool hd_rumble;      // HD rumble: the game's own vibration on a Switch Pro Controller / Joy-Con, a wired DualSense's
                         // haptics (rumble.c); off: the plain two motors on every controller
    float deadzone[2];   // the left / right stick's dead zone, a share of full tilt (0..DEADZONE_MAX): runtime/hle/input.c
    int straight_deg;    // the left stick within this many degrees of straight up or down reads straight (0..STRAIGHT_MAX;
                         // 0 off): walking straight in the Classic scheme, where sideways turns (issue #59)
    bool movie_audio;
    bool show_fps;
    int frame_rate;      // frames per second: 60 (the Switch's), 90, 120, 144 or 240 (the simulation too), 30 (two 60 Hz steps a
                         // frame) or FRAME_RATE_DISPLAY (as many as the display shows)
                         // (runtime/hle/game.c); LARECOMP_FPS overrides it
    bool vsync;          // no tearing (runtime/nvn/vulkan/device.c present_mode)
    int renderer;        // RENDERER_*: the graphics API, from the next start (device.c choose_api; Auto: Vulkan where it
                         // works, else OpenGL through runtime/nvn/gl)
    bool preload_shaders;  // the start screen builds every shader recorded so far before PLAY (runtime/nvn/vulkan/exec.c
                           // vk_preload_start): nothing seen before pops in when it's first drawn in a session
    bool texture_mods;   // the game's textures replaced by the files in mods/ (runtime/nvn/vulkan/texmods.c), from start
    bool dump_textures;  // each texture the game loads written to dump/textures/, named for mods/ (texmods.c)
    int mods_format;     // the port's own mods (runtime/modstore.c): 0 until the settings they replaced were taken over
    char mods_order[2048];     // emulator mods (runtime/mods.c): their folder names, highest priority first, '|' between
    char mods_disabled[2048];  // ... and those switched off, '|' between (a mod in neither: on, below the ordered ones)
    char store_mods_off[2048]; // the mods page's mods that are textures (runtime/modstore.c): the ids of those switched off, '|' between
    char cheats_on[4096];      // the mods' Atmosphere cheats switched on (runtime/hle/atmocheats.c): "<mod>/<cheat>", '|'
    bool hdr;            // HDR output when the display takes it (runtime/nvn/vulkan/hdr.c): the game's highlights
                         // past paper white, up to hdr_peak
    int hdr_peak;        // HDR: the display's peak brightness, nits (HDR_PEAK_MIN..MAX)
    int hdr_paper;       // HDR: paper white - the menus, the HUD, a white wall in daylight - nits (HDR_PAPER_MIN..MAX)
    int hdr_wide;        // HDR: Wide color, percent (0..HDR_WIDE_MAX; 0 = the game's colors): the scene's colors pushed
                         // past BT.709, up to BT.2020 (runtime/nvn/vulkan/hdr.c pr_widen)
    int hdr_hud;         // HDR: HUD brightness, percent of paper white (HDR_HUD_MIN..MAX; 100 = paper white): the HUD,
                         // visor and menus next to the world, which keeps its brightness (hdr.c vk_hdr_ui_nits, #92)
    float gamma;         // the picture's gamma (GAMMA_MIN..MAX; 1 = the game's own, more = brighter middle tones):
                         // exec.c vk_present_draw, in SDR and in HDR up to paper white; not this menu
    int fov;             // first-person vertical field of view in degrees, FOV_MIN..FOV_MAX (55: the game's): game.c
    int weapon_fov;      // the arm cannon's, drawn as at this field of view whatever the view's (FOV_MIN..FOV_MAX;
                         // 55: as the game draws it; = fov: as before 2026-11, wider with the view): game.c, exec.c
    bool skippable_cutscenes;  // every cutscene can be skipped, seen before or not (runtime/hle/game.c)
    int stereo;          // Video: stereoscopic 3D, side by side (STEREO_*; discussion #171, runtime/nvn/vulkan/exec.c sv):
                         // half - each eye's picture squeezed into half the window (3D TVs), full - at its own shape
    int stereo_depth;    // the eyes' distance, percent of a person's
    float stereo_screen; // how far away the screen is in the game's world, meters: what's there is seen at the screen
    bool stereo_swap;    // the right eye's picture at the left
    bool charge_at_once;  // (a mod: runtime/modstore.c, as the five others said to be so) fire held down charges the beam at once, as in the GameCube game, not after a burst
                          // of shots (reprimed_charge_at_once: decomp/ CPlayerGunMP1::UpdateChargeState)
    char costume[64];    // Costumes: Samus' costume, its folder in costumes/ ("": the game's own look), and the original
    bool original_doors; // game's doors: from the game's next start (runtime/costumes.c)
    bool scan_dash;      // (a mod) dashing off a scan target, as the GameCube's first version let you (discussion #174;
                         // runtime/hle/cheats.c scan_dash_frame)
    bool instant_scan;   // (a mod) a scan is done at once and shown at once (discussion #224; runtime/hle/cheats.c)
    int scan_speed;      // Gameplay: how fast the Scan Visor scans, times the game's own (1, 2 or 4;
                         // discussion #170; runtime/hle/cheats.c scan_frame)
    int suit_style;      // SUIT_*: Samus' suit's colors (runtime/nvn/vulkan/suitmods.c)
    int suit_helmet, suit_armor, suit_body;  // SUIT_CUSTOM: g_suit_colors indices for the helmet, the armor (chest,
                                              // shoulders) and the rest of the suit
    int hint_seconds;    // Cheats: the game waits at most this long before a hint shows, and before it shows it again
                         // (0: the game's own waits; one of g_hint_waits; runtime/hle/cheats.c)
    bool hint_on_l3;     // Cheats: the left stick pressed in shows the next hint due at once (runtime/hle/cheats.c)
    bool inf_energy;     // Cheats: damage takes no energy, and the energy stays full
    bool inf_missiles;   // Cheats: missiles stay full
    bool inf_power_bombs;  // Cheats: power bombs stay full
    bool moon_jump;      // Cheats: holding jump (B) lifts Samus at a steady speed, however high (runtime/hle/cheats.c)
    bool phazon_beam;    // Cheats: the right stick pressed in turns the beam into the Phazon Beam and back, anywhere
                         // (discussion #168; runtime/hle/cheats.c phazon_frame)
    bool save_here_exact;  // Quit tab: a save made with Save here loads where Samus stood, not at the room's start
                           // point (runtime/hle/saveanywhere.c)
    bool unlock_hard;    // Cheats: the new-game Difficulty screen lists Hard without the game finished (issue #64;
                         // runtime/hle/cheats.c rt_frontend_think) - the game saves the unlock, as after a finish
    bool wiimote;        // a Wii Remote (+ Nunchuk) is used when one is found (runtime/hle/wiimote.c)
    float wiimote_mid[2];  // the pointer's middle: where the remote reads the screen's middle (calibrated)
    float wiimote_area;  // how much of the IR camera's view is the screen (0.2..1; smaller: less movement)
    float wiimote_smooth;  // pointer smoothing, 0 (none) .. 0.9
    bool gyro;           // the controller's gyro / accelerometer reach the game's motion controls (runtime/hle/motion.c)
    bool mouse_aim;      // the mouse turns and tilts the view itself (runtime/hle/game.c), captured while playing
    float mouse_sens;    // mouse aim: 1 = 0.044 degrees per mouse count (MOUSE_SENS_MIN..MAX)
    bool mouse_invert;   // mouse aim: moving the mouse forward looks down
    bool mouse_flick_jump;  // in the Morph Ball a quick push up of the mouse presses jump (the Spring Ball; issue #89):
                            // runtime/hle/game.c mouse_flick
    bool keyboard_only;  // play with the keyboard alone: the mouse isn't captured, and the keyboard's bindings are the
                         // keyboard-only layout's (runtime/hle/bindings.c bind_keyboard_only_set; Controls tab)
    float key_turn_ease; // keyboard only: seconds the turning keys take to reach full speed (0: at once; KEY_EASE_MAX)
    bool flick_stick;    // (a mod) the controller's right stick turns Samus to face where it points, then 1:1 as it goes round
                         // (looking up and down: gyro or mouse): runtime/hle/game.c flick_frame
    bool legacy_sticks;  // (a mod) the controller's left stick turns and the right one strafes, in play on foot (issue #68):
                         // runtime/hle/game.c legacy_frame
    bool swap_map_sticks;  // (a mod) on the map screen the controller's sticks trade places: the left pans, the right turns
                           // (issue #91): runtime/hle/input.c fill_state
    bool invert_map_x, invert_map_y;  // on the map screen the stick that turns the map turns it the other way: left
                                      // and right / up and down (issue #112): runtime/hle/input.c fill_state
    bool steam_controller_direct;  // (settings file only) SDL's own Steam Controller driver, for its gyro without
                                   // Steam Input (the window code sets SDL_HINT_JOYSTICK_HIDAPI_STEAM)
    int language;        // LANG_AUTO or an index into g_language_codes: the game's text language
    int face_buttons;    // FACE_*: what A / B / X / Y are in menus and in play (set through bind_set_face_buttons: it
                         // swaps the bindings going to or from Xbox)
    int button_icons;    // ICONS_* (runtime/glyphs.h): the game's button prompts drawn as this controller's, or Auto:
                         // whichever was used last (runtime/hle/glyphs.c)
    int gamecube;        // GC_LAYOUT_*: the GameCube layout's on (runtime/hle/bindings.c bind_gamecube_active)
    int gc_prev_scheme;  // the game's control scheme before the GameCube layout made it Classic (-1: none to restore)
    bool menu_tip_seen;  // the start screen's one-time "how to open the menu" note was shown (first PLAY ever)
    bool check_updates;  // the start screen asks GitHub for a newer release (runtime/update.c; Settings > Prelaunch)
    bool setup_all_cores;  // setup compiles the game code on every processor core (on by default); off: half of them,
                           // slower but easier on CPUs that fail under full load (launcher.mm build_game_code)
    bool discord;        // the Discord app on this computer shows the game on the player's profile: the world, the item
                         // percentage, the time played (runtime/discord.c; Gameplay tab "Discord status", issue #96)
    bool achievements;   // achievements are earned in play, each with its popup (runtime/hle/achievements.c; the
                         // Achievements tab). Off by default: nothing pops up over the game until it's turned on
    bool ach_popups;     // ... each with its popup over the game (on by default; off: still earned, and sent to
                         // RetroAchievements when logged in, without one - issue #156)
    bool completion_hidden;  // the Progress tab's completion counts hidden, for players who'd rather not see them (issue #101)
} Settings;

extern Settings g_settings;

void settings_load(void);
void settings_save(void);
// Running on a Steam Deck (Linux: Steam's SteamDeck=1, or Valve's Jupiter / Galileo board)
bool settings_on_steam_deck(void);
// The Video tab's Steam Deck presets (also a Deck's first start, with no settings file yet): 30 = a steady 30 fps,
// 60 = 60 fps; both render at 900p with SMAA, scaled down to the screen
void settings_steam_deck_preset(int fps);
// The language code to serve the game ("es", "en-US", ...): the setting, or the host locale for LANG_AUTO
const char *settings_language(void);
// That code's name for the menu ("Spanish")
const char *settings_language_name(void);
