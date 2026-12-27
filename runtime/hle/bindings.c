// Control remapping: tables runtime/hle/input.c reads on every input event (so a change applies at once), the
// capture used by the "click a binding, then press" UI, and their primerecomp.ini lines. See runtime/input_bind.h.
#include <SDL3/SDL.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#include "../hle.h"
#include "../input_bind.h"
#include "../settings.h"

_Static_assert(PADB_LTRIGGER == SDL_GAMEPAD_BUTTON_COUNT, "trigger pseudo-buttons follow SDL's buttons");
_Static_assert(BIND_MOUSE_LEFT == SDL_SCANCODE_COUNT, "mouse buttons follow SDL's scancodes");

// Defaults: by position, as on a Switch controller (east = A, south = B, north = X, west = Y: the bottom button
// jumps on every controller; the menus go by the labels, bind_face_label; Face buttons: Xbox swaps them), triggers =
// ZL / ZR;
// keyboard and mouse as a PC shooter, for the game's Dual Stick scheme: WASD move, the mouse aims (runtime/hle/game.c
// mouse aim; the arrows turn), left click shoots (ZR), right click locks on / scans (ZL), Space jumps (B), F fires a
// missile (R), Left Ctrl morphs (Y), Q / E / R / T the Combat / Scan / Thermal / X-Ray visors (d-pad up / right /
// down / left), 1-4 the beams, Tab the map (Plus), Esc the pause menu (Minus), Enter = A, X = X (beam select),
// Left Shift = L (jump). In menus Space accepts and Left Alt goes back (BIND_MENU_*: the user's choice, 2026-11-13).
#define DEF_PAD { \
    SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_WEST, \
    SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, \
    SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PADB_LTRIGGER, PADB_RTRIGGER, SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_BACK, \
    SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_DOWN}
#define DEF_KEY { \
    SDL_SCANCODE_RETURN, SDL_SCANCODE_SPACE, SDL_SCANCODE_X, SDL_SCANCODE_LCTRL, SDL_SCANCODE_H, SDL_SCANCODE_P, \
    SDL_SCANCODE_LSHIFT, SDL_SCANCODE_F, BIND_MOUSE_RIGHT, BIND_MOUSE_LEFT, SDL_SCANCODE_TAB, SDL_SCANCODE_ESCAPE, \
    SDL_SCANCODE_T, SDL_SCANCODE_Q, SDL_SCANCODE_E, SDL_SCANCODE_R, \
    SDL_SCANCODE_W, SDL_SCANCODE_S, SDL_SCANCODE_A, SDL_SCANCODE_D, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, \
    SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4, \
    BIND_WHEEL_DOWN, BIND_WHEEL_UP, BIND_MOUSE_X2, BIND_MOUSE_X1, 0, 0, 0, 0, 0, \
    SDL_SCANCODE_SPACE, SDL_SCANCODE_LALT}
// GameCube layout (g_settings.gamecube; issue #62): a GameCube controller's buttons where the game's Classic scheme
// (the GameCube's controls, on a Switch controller's buttons: Remastered's manual, pp. 10-11) has them, so each does
// what it did on the GameCube - GC_DEFAULTS:
//   A    fire (hold: charge)        -> Switch A        B     jump            -> B
//   Y    missile                    -> X (Classic's)   X     Morph Ball      -> Y (Classic's)
//   L    lock on / scan / grapple, pressed all the way (its click: a half press doesn't lock on) -> ZL and L
//   R    free look (held) / Spider Ball, from half way -> ZR and R
//   Z    map -> Plus                Start pause menu -> Minus
//   d-pad the visors, the C-stick the beams: Classic has them there (up Combat / Power, left Scan / Plasma, right
//   X-Ray / Wave, down Thermal / Ice, as on the GameCube).
// L and R are each two Switch buttons: Classic does the same with ZL and L (and ZR and R) in play, and the menus'
// prompts ask for L and R - the pause screen's Options / Log Book, the map's zoom, as the GameCube's L and R did.
// SDL names a GameCube controller's buttons by where they sit: A, the big one, is south; B, at its lower left, west;
// X east, Y north; Z the right shoulder; L / R the analog triggers, their clicks at the end of their travel misc3 /
// misc4 (on the Wii U adapter and Switch 2's GameCube controller; input.c makes them from a trigger pushed nearly all
// the way on a controller without them); Switch 2's also has ZL (the left shoulder), Home, Capture and C (misc2).
// (Switch input -> controller button, in BIND_* order: A B X Y LS RS L R ZL ZR + - Left Up Right Down; -1: none)
#define GC_DEFAULTS { \
    SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_EAST, -1, -1, \
    SDL_GAMEPAD_BUTTON_MISC3, PADB_RTRIGGER, SDL_GAMEPAD_BUTTON_MISC3, PADB_RTRIGGER, \
    SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_START, \
    SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_DOWN}
static const int16_t k_def_pad[BIND_PAD_COUNT] = DEF_PAD, k_def_key[BIND_KEY_COUNT] = DEF_KEY, k_def_gc[BIND_PAD_COUNT] = GC_DEFAULTS;
int16_t g_bind_pad[BIND_PAD_COUNT] = DEF_PAD, g_bind_key[BIND_KEY_COUNT] = DEF_KEY;
int16_t g_bind_key_mod[BIND_KEY_COUNT][BIND_MODS];  // (the defaults: single keys)
// The controller's bindings are two tables: the GameCube layout's and the other controllers'. g_bind_pad is the one in
// use (everything reads and edits it), g_bind_other the one waiting; bind_gamecube_set trades them.
static int16_t g_bind_other[BIND_PAD_COUNT] = GC_DEFAULTS;
static bool g_gc_on;  // g_bind_pad is the GameCube layout's
static int16_t *std_table(void) { return g_gc_on ? g_bind_other : g_bind_pad; }
static int16_t *gc_table(void) { return g_gc_on ? g_bind_pad : g_bind_other; }

// Keyboard only (g_settings.keyboard_only): the keyboard's own table for play without a mouse. As DEF_KEY, but the
// mouse buttons' jobs on keys: Left Shift locks on / scans (ZL, held: the left hand's little finger, with WASD; it was
// L, a second Jump beside Space), Right Ctrl shoots (ZR, held: charge - the key beside the Left arrow, for the hand on
// the arrows that turn and look; on a Mac's keyboard Right Option sits there). Enter still shoots too (A). Like the
// GameCube layout's table: g_bind_key is the one in use, g_kbo_other the one waiting; bind_keyboard_only_set trades them.
#ifdef __APPLE__
#define KBO_SHOOT SDL_SCANCODE_RALT
#else
#define KBO_SHOOT SDL_SCANCODE_RCTRL
#endif
#define KBO_KEY { \
    SDL_SCANCODE_RETURN, SDL_SCANCODE_SPACE, SDL_SCANCODE_X, SDL_SCANCODE_LCTRL, SDL_SCANCODE_H, SDL_SCANCODE_P, \
    0, SDL_SCANCODE_F, SDL_SCANCODE_LSHIFT, KBO_SHOOT, SDL_SCANCODE_TAB, SDL_SCANCODE_ESCAPE, \
    SDL_SCANCODE_T, SDL_SCANCODE_Q, SDL_SCANCODE_E, SDL_SCANCODE_R, \
    SDL_SCANCODE_W, SDL_SCANCODE_S, SDL_SCANCODE_A, SDL_SCANCODE_D, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, \
    SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4, \
    0, 0, 0, 0, 0, 0, 0, 0, 0, \
    SDL_SCANCODE_SPACE, SDL_SCANCODE_LALT}
static const int16_t k_def_kbo[BIND_KEY_COUNT] = KBO_KEY;
static int16_t g_kbo_other[BIND_KEY_COUNT] = KBO_KEY, g_kbo_other_mod[BIND_KEY_COUNT][BIND_MODS];
static bool g_kbo_on;  // g_bind_key is the keyboard-only layout's
static const int16_t *def_keys(void) { return g_kbo_on ? k_def_kbo : k_def_key; }  // (the table in use's defaults)
// the keyboard and mouse table and the keyboard-only one, wherever each is now (and their combos' other keys)
static int16_t *km_keys(void) { return g_kbo_on ? g_kbo_other : g_bind_key; }
static int16_t *kbo_keys(void) { return g_kbo_on ? g_bind_key : g_kbo_other; }
static int16_t (*km_mods(void))[BIND_MODS] { return g_kbo_on ? g_kbo_other_mod : g_bind_key_mod; }
static int16_t (*kbo_mods(void))[BIND_MODS] { return g_kbo_on ? g_bind_key_mod : g_kbo_other_mod; }

bool bind_keyboard_only_active(void) { return g_kbo_on; }
void bind_keyboard_only_set(bool on) {
    if (on == g_kbo_on) return;
    // (the bindings in play only: the menu keys - Menus: accept / back - are the same in both, and stay)
    int16_t t[BIND_PLAY_KEY_COUNT], m[BIND_PLAY_KEY_COUNT][BIND_MODS];
    memcpy(t, g_bind_key, sizeof t), memcpy(m, g_bind_key_mod, sizeof m);
    memcpy(g_bind_key, g_kbo_other, sizeof t), memcpy(g_bind_key_mod, g_kbo_other_mod, sizeof m);
    memcpy(g_kbo_other, t, sizeof t), memcpy(g_kbo_other_mod, m, sizeof m);
    g_kbo_on = on;
    LOG("[input] keyboard only %s\n", on ? "on: the mouse isn't captured, the keyboard-only layout's bindings"
                                         : "off: the keyboard and mouse bindings");
}

bool bind_gamecube_active(void) { return g_gc_on; }
void bind_gamecube_set(bool on) {
    if (on == g_gc_on) return;
    int16_t t[BIND_PAD_COUNT];
    memcpy(t, g_bind_pad, sizeof t);
    memcpy(g_bind_pad, g_bind_other, sizeof t);
    memcpy(g_bind_other, t, sizeof t);
    g_gc_on = on;
    LOG("[input] GameCube layout %s\n", on ? "on: the controller's GameCube bindings, the game's Classic scheme"
                                          : "off: the controller's own bindings");
}

const char *const g_face_names[FACE_COUNT] = {"labels", "nintendo", "xbox"};

// The game's controller (runtime/hle/input.c: none in a scripted run) and its SDL_GamepadType (LARECOMP_PAD_TYPE's
// pretend one too)
extern SDL_Gamepad *input_gamepad(void);
extern int input_pad_type(void);

static int xbox_place(int host) {  // the Xbox controller's: A at the bottom, B on the right, X on the left, Y on top
    return host == SDL_GAMEPAD_BUTTON_SOUTH ? BIND_A : host == SDL_GAMEPAD_BUTTON_EAST ? BIND_B :
           host == SDL_GAMEPAD_BUTTON_WEST ? BIND_X : BIND_Y;
}

int bind_face_label(uint32_t which, int host) {
    if (host != SDL_GAMEPAD_BUTTON_SOUTH && host != SDL_GAMEPAD_BUTTON_EAST && host != SDL_GAMEPAD_BUTTON_WEST &&
        host != SDL_GAMEPAD_BUTTON_NORTH)
        return -1;
    // (the GameCube layout: by the labels, whatever the setting - its big A confirms, B goes back)
    if (g_settings.face_buttons == FACE_NINTENDO && !g_gc_on)  // by position on every controller, as on a Switch
        return host == SDL_GAMEPAD_BUTTON_EAST ? BIND_A : host == SDL_GAMEPAD_BUTTON_SOUTH ? BIND_B :
               host == SDL_GAMEPAD_BUTTON_NORTH ? BIND_X : BIND_Y;
    if (g_settings.face_buttons == FACE_XBOX && !g_gc_on) return xbox_place(host);
    // the controller's own labels (SDL knows them by its type, or its mapping's "face:" for look-alikes); a test's
    // events (no controller of their own) and LARECOMP_PAD_TYPE: the type's
    static int pretend = -1;
    if (pretend < 0) pretend = getenv("LARECOMP_PAD_TYPE") != NULL;
    // (the open controller's: as input.c noted them - the game's threads come here too, and mustn't wait for SDL's
    // joystick lock; another controller's event: SDL's, on the event thread)
    extern int input_pad_label(int host);
    SDL_Gamepad *p = pretend ? NULL : which ? SDL_GetGamepadFromID((SDL_JoystickID)which) : NULL;
    int t = input_pad_type();
    SDL_GamepadButtonLabel l = p ? SDL_GetGamepadButtonLabel(p, (SDL_GamepadButton)host)
                               : !pretend && !which && input_gamepad() ? (SDL_GamepadButtonLabel)input_pad_label(host)
                               : SDL_GetGamepadButtonLabelForType(t < 0 ? SDL_GAMEPAD_TYPE_UNKNOWN : (SDL_GamepadType)t,
                                                                  (SDL_GamepadButton)host);
    switch (l) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return BIND_A;
    case SDL_GAMEPAD_BUTTON_LABEL_B: case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return BIND_B;
    case SDL_GAMEPAD_BUTTON_LABEL_X: case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return BIND_X;
    case SDL_GAMEPAD_BUTTON_LABEL_Y: case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return BIND_Y;
    default: return xbox_place(host);  // (unlabelled: as an Xbox controller, as most PC controllers are)
    }
}

int bind_label_host(int slot) {
    static const int face[4] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST,
                                SDL_GAMEPAD_BUTTON_NORTH};
    for (int i = 0; i < 4; i++)
        if (bind_face_label(0, face[i]) == slot) return face[i];
    return k_def_pad[slot];
}

// Face buttons: Xbox swaps south <-> east and west <-> north, in the defaults and in whatever the player has bound, so
// A is the bottom button in play too (it shoots) and the menus confirm with it.
static int face_swap(int host) {
    switch (host) {
    case SDL_GAMEPAD_BUTTON_SOUTH: return SDL_GAMEPAD_BUTTON_EAST;
    case SDL_GAMEPAD_BUTTON_EAST: return SDL_GAMEPAD_BUTTON_SOUTH;
    case SDL_GAMEPAD_BUTTON_WEST: return SDL_GAMEPAD_BUTTON_NORTH;
    case SDL_GAMEPAD_BUTTON_NORTH: return SDL_GAMEPAD_BUTTON_WEST;
    default: return host;
    }
}

int16_t g_bind_pad_ball[BALL_ACTIONS] = {-1, -1, -1, -1, -1};
static bool ball_slot(int slot) { return slot >= BIND_BALL_BOMB && slot <= BIND_BALL_SPIDER; }
int16_t *bind_pad_ref(int slot) {
    return slot >= 0 && slot < BIND_PAD_COUNT ? &g_bind_pad[slot] : ball_slot(slot) ? &g_bind_pad_ball[slot - BIND_BALL_BOMB] : NULL;
}
static bool pad_slot(int slot) { return bind_pad_ref(slot) != NULL; }

static int16_t def_std(int slot) {
    return (int16_t)(g_settings.face_buttons == FACE_XBOX ? face_swap(k_def_pad[slot]) : k_def_pad[slot]);
}
static int16_t def_pad(int slot) { return ball_slot(slot) ? -1 : g_gc_on ? k_def_gc[slot] : def_std(slot); }  // (the table in use's)

// (the face buttons setting is the other controllers': the GameCube layout's table stays as it is)
void bind_set_face_buttons(int mode) {
    if (mode < 0 || mode >= FACE_COUNT || mode == g_settings.face_buttons) return;
    int16_t *t = std_table();
    if ((mode == FACE_XBOX) != (g_settings.face_buttons == FACE_XBOX))
        for (int i = 0; i < BIND_PAD_COUNT; i++) t[i] = (int16_t)face_swap(t[i]);
    g_settings.face_buttons = mode;
    LOG("[input] face buttons: %s\n", g_face_names[mode]);
}

void bind_load_face_buttons(int mode) {
    g_settings.face_buttons = mode >= 0 && mode < FACE_COUNT ? mode : FACE_LABELS;
    int16_t *t = std_table();
    for (int i = 0; i < BIND_PAD_COUNT; i++) t[i] = def_std(i);
}

static const char *const k_ini[BIND_KEY_COUNT] = {
    "a", "b", "x", "y", "lstick", "rstick", "l", "r", "zl", "zr", "plus", "minus", "left", "up", "right", "down",
    "ls_up", "ls_down", "ls_left", "ls_right", "rs_up", "rs_down", "rs_left", "rs_right",
    "beam_power", "beam_wave", "beam_ice", "beam_plasma", "beam_next", "beam_prev", "visor_next", "visor_prev",
    "ball_bomb", "ball_power_bomb", "ball_boost", "ball_spring", "ball_spider",
    "menu_accept", "menu_back",
};
static const char *const k_names[BIND_KEY_COUNT] = {
    "A", "B", "X", "Y", "Left stick press", "Right stick press", "L", "R", "ZL", "ZR", "Plus", "Minus",
    "D-pad Left", "D-pad Up", "D-pad Right", "D-pad Down", "Left stick Up", "Left stick Down", "Left stick Left",
    "Left stick Right", "Right stick Up", "Right stick Down", "Right stick Left", "Right stick Right",
    "X + D-pad Up", "X + D-pad Right", "X + D-pad Down", "X + D-pad Left", "Next beam", "Previous beam",
    "Next visor", "Previous visor", "Bomb", "Power Bomb", "Boost Ball", "Spring Ball", "Spider Ball", "Menus: accept",
    "Menus: back",
};
// (the Morph Ball's own keys, in every scheme)
#define BALL_ACTION_NAMES "Morph Ball: a bomb", "Morph Ball: a Power Bomb", "Morph Ball: hold, let go", \
    "Morph Ball: jump", "Morph Ball: hold on rails"
// What the game's Dual Stick scheme does with each (its Options -> Controls -> View Controls page; the game's "Swap
// Beam and Visor" option trades the d-pad's visors for the beams)
static const char *const k_actions[BIND_KEY_COUNT] = {
    "Shoot beam", "Jump", "Beam select (hold)", "Morph Ball", "Show a hint (Cheats tab)", "Phazon Beam (Cheats tab)", "Jump", "Missile", "Lock on / scan (hold)",
    "Shoot beam (hold: charge)", "Map", "Pause menu", "X-Ray Visor", "Combat Visor", "Scan Visor", "Thermal Visor",
    "Move forward", "Move back", "Strafe left", "Strafe right", "Look up", "Look down", "Turn left", "Turn right",
    "Power Beam", "Wave Beam", "Ice Beam", "Plasma Beam", "The next of your beams", "The previous of your beams",
    "The next of your visors", "The previous of your visors", BALL_ACTION_NAMES, "Confirm (A)", "Go back (B)",
};
// controller buttons by position (primerecomp.ini)
static const char *const k_pad_ini[PADB_HOST_COUNT] = {
    "south", "east", "west", "north", "back", "guide", "start", "lstick", "rstick", "lshoulder", "rshoulder",
    "dpad_up", "dpad_down", "dpad_left", "dpad_right", "misc1", "rpaddle1", "lpaddle1", "rpaddle2", "lpaddle2",
    "touchpad", "misc2", "misc3", "misc4", "misc5", "misc6", "ltrigger", "rtrigger",
};
static const char *pad_ini_name(int host) { return host >= 0 && host < PADB_HOST_COUNT ? k_pad_ini[host] : "none"; }

int bind_slot_from_name(const char *name) {
    for (int i = 0; i < BIND_KEY_COUNT; i++) if (!strcmp(name, k_ini[i])) return i;
    return -1;
}
int bind_pad_from_name(const char *name) {
    for (int i = 0; i < PADB_HOST_COUNT; i++) if (!strcmp(name, k_pad_ini[i])) return i;
    return -1;
}

const char *bind_input_name(int slot) {
    static const char *const rs[4] = {"Right stick Up", "Right stick Right", "Right stick Down", "Right stick Left"};
    if (g_gc_on && slot >= BIND_BEAM_POWER && slot <= BIND_BEAM_PLASMA) return rs[slot - BIND_BEAM_POWER];  // (Classic's beams)
    return slot >= 0 && slot < BIND_KEY_COUNT ? k_names[slot] : "?";
}
// The same in the game's Classic scheme, which the GameCube layout plays it with (Remastered's manual, pp. 10-11): the
// d-pad's visors as on the GameCube, the right stick the beams; the keyboard's beam keys are its right stick then
// (runtime/hle/input.c)
static const char *const k_actions_classic[BIND_KEY_COUNT] = {
    "Shoot beam (hold: charge)", "Jump", "Missile", "Morph Ball", "Show a hint (Cheats tab)", "Phazon Beam (Cheats tab)", "Lock on / scan (hold)",
    "Free look (hold)", "Lock on / scan (hold)", "Free look (hold)", "Map", "Pause menu", "Scan Visor", "Combat Visor",
    "X-Ray Visor", "Thermal Visor",
    "Move forward", "Move back", "Turn left", "Turn right", "Power Beam", "Ice Beam", "Plasma Beam", "Wave Beam",
    "Power Beam", "Wave Beam", "Ice Beam", "Plasma Beam", "The next of your beams", "The previous of your beams",
    "The next of your visors", "The previous of your visors", BALL_ACTION_NAMES, "Confirm (A)", "Go back (B)",
};
const char *bind_input_action(int slot) {
    return slot >= 0 && slot < BIND_KEY_COUNT ? (g_gc_on ? k_actions_classic : k_actions)[slot] : "";
}

// fam: 0 Nintendo (and pads SDL doesn't name), 1 Xbox, 2 PlayStation
const char *bind_pad_label(int host, int fam) {
    static const char *const nin[PADB_HOST_COUNT] = {
        "B", "A", "Y", "X", "Minus", "Home", "Plus", "Left stick press", "Right stick press", "L", "R",
        "D-pad Up", "D-pad Down", "D-pad Left", "D-pad Right", "Capture", "Right paddle 1", "Left paddle 1",
        "Right paddle 2", "Left paddle 2", "Touchpad", "Misc 2", "Misc 3", "Misc 4", "Misc 5", "Misc 6", "ZL", "ZR",
    };
    static const char *const xb[PADB_HOST_COUNT] = {
        "A", "B", "X", "Y", "View", "Xbox", "Menu", "LS (press)", "RS (press)", "LB", "RB",
        "D-pad Up", "D-pad Down", "D-pad Left", "D-pad Right", "Share", "Paddle P1", "Paddle P3",
        "Paddle P2", "Paddle P4", "Touchpad", "Misc 2", "Misc 3", "Misc 4", "Misc 5", "Misc 6", "LT", "RT",
    };
    static const char *const ps[PADB_HOST_COUNT] = {
        "Cross", "Circle", "Square", "Triangle", "Create", "PS", "Options", "L3", "R3", "L1", "R1",
        "D-pad Up", "D-pad Down", "D-pad Left", "D-pad Right", "Mute", "Right back button", "Left back button",
        "Right Fn", "Left Fn", "Touchpad", "Misc 2", "Misc 3", "Misc 4", "Misc 5", "Misc 6", "L2", "R2",
    };
    static const char *const gc[PADB_HOST_COUNT] = {  // (a GameCube controller: SDL's positions, its own labels)
        "A", "X", "B", "Y", "Back", "Home", "Start", "Left stick press", "Right stick press", "ZL", "Z",
        "D-pad Up", "D-pad Down", "D-pad Left", "D-pad Right", "Capture", "Right paddle 1", "Left paddle 1",
        "Right paddle 2", "Left paddle 2", "Touchpad", "C", "L (full press)", "R (full press)", "Misc 5", "Misc 6",
        "L (half press)", "R (half press)",
    };
    if (host < 0 || host >= PADB_HOST_COUNT) return "(none)";
    return fam == 3 ? gc[host] : fam == 1 ? xb[host] : fam == 2 ? ps[host] : nin[host];
}

static const char *const k_mouse_names[BIND_KEY_HOST_COUNT - BIND_MOUSE_LEFT] = {
    "Mouse Left", "Mouse Middle", "Mouse Right", "Mouse 4", "Mouse 5", "Wheel Up", "Wheel Down",
};

const char *bind_key_label(int sc) {
    if (sc >= BIND_MOUSE_LEFT && sc < BIND_KEY_HOST_COUNT) return k_mouse_names[sc - BIND_MOUSE_LEFT];
    if (sc <= 0 || sc >= SDL_SCANCODE_COUNT) return "(none)";
    const char *n = SDL_GetScancodeName((SDL_Scancode)sc);
    return n && *n ? n : "(unnamed key)";
}

int bind_key_combo(int slot, int keys[BIND_COMBO]) {
    if (slot < 0 || slot >= BIND_KEY_COUNT || g_bind_key[slot] <= 0) return 0;
    int n = 0;
    for (int m = 0; m < BIND_MODS; m++)
        if (g_bind_key_mod[slot][m] > 0) keys[n++] = g_bind_key_mod[slot][m];
    keys[n++] = g_bind_key[slot];
    return n;
}

static void combo_name(const int *keys, int n, char *buf, size_t size) {
    size_t at = 0;
    buf[0] = 0;
    for (int i = 0; i < n && at < size; i++)
        at += (size_t)snprintf(buf + at, size - at, "%s%s", i ? " + " : "", bind_key_label(keys[i]));
    if (!n) snprintf(buf, size, "(none)");
}

const char *bind_key_combo_name(int slot, char *buf, size_t size) {
    int k[BIND_COMBO], n = bind_key_combo(slot, k);
    combo_name(k, n, buf, size);
    return buf;
}

// the same keys, in any order
static bool same_keys(const int *a, int na, const int *b, int nb) {
    if (na != nb) return false;
    for (int i = 0; i < na; i++) {
        bool found = false;
        for (int j = 0; j < nb && !found; j++) found = a[i] == b[j];
        if (!found) return false;
    }
    return true;
}

int bind_key_from_name(const char *name) {
    for (int i = 0; i < BIND_KEY_HOST_COUNT - BIND_MOUSE_LEFT; i++)
        if (!SDL_strcasecmp(name, k_mouse_names[i])) return BIND_MOUSE_LEFT + i;
    return SDL_GetScancodeFromName(name);
}

int bind_label_family(void) {
    extern int input_pad_family(void);  // runtime/hle/input.c (the game's open pad, or LARECOMP_PAD_TYPE)
    if (g_gc_on) return 3;  // (the GameCube layout, whatever the controller: its names)
    int f = input_pad_family();
    if (f) return f;
    int n = 0, t = 0;  // start screen: input.c hasn't opened a pad yet
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    if (ids && n > 0) t = SDL_GetGamepadTypeForID(ids[0]);
    SDL_free(ids);
    if (n <= 0 && g_settings.face_buttons == FACE_XBOX) return 1;  // (no controller: the names the chosen layout uses)
    return t == SDL_GAMEPAD_TYPE_XBOX360 || t == SDL_GAMEPAD_TYPE_XBOXONE ? 1 :
           t == SDL_GAMEPAD_TYPE_PS3 || t == SDL_GAMEPAD_TYPE_PS4 || t == SDL_GAMEPAD_TYPE_PS5 ? 2 : 0;
}

static void result(int kind, int dev, int slot, int other);

void bind_reset(int dev) {  // (the controller's: those of the face buttons setting)
    if (dev == BIND_DEV_PAD) {
        for (int i = 0; i < BIND_PAD_COUNT; i++) g_bind_pad[i] = def_pad(i);
        for (int i = 0; i < BALL_ACTIONS; i++) g_bind_pad_ball[i] = -1;
    }
    else memcpy(g_bind_key, def_keys(), sizeof g_bind_key), memset(g_bind_key_mod, 0, sizeof g_bind_key_mod);
    LOG("[input] %s bindings reset to the defaults\n", dev == BIND_DEV_PAD ? "controller" : g_kbo_on ? "keyboard-only" : "keyboard");
    result(5, dev, -1, -1);
}

// a keyboard table's slot as its defaults have it (no combo keys)
static bool keys_default(const int16_t *t, int16_t (*mods)[BIND_MODS], const int16_t *def, int slot) {
    for (int m = 0; m < BIND_MODS; m++)
        if (mods[slot][m]) return false;
    return t[slot] == def[slot];
}

bool bind_is_default_slot(int dev, int slot) {
    if (dev == BIND_DEV_PAD) return !pad_slot(slot) || *bind_pad_ref(slot) == def_pad(slot);
    return keys_default(g_bind_key, g_bind_key_mod, def_keys(), slot);
}

bool bind_is_default(int dev) {
    for (int i = 0; i < BIND_KEY_COUNT; i++)
        if ((dev != BIND_DEV_PAD || pad_slot(i)) && !bind_is_default_slot(dev, i)) return false;
    return true;
}


// ------------------------------------------------------------------ capture
static _Atomic int cap_dev = -1, cap_slot = -1;
static _Atomic uint64_t cap_deadline;
static _Atomic int res_kind, res_dev, res_slot, res_other, res_serial;
// A keyboard capture's keys (cap_lock: the events' thread adds them, the UI's ends the countdown): held now, in the
// order pressed, and the most held at once since they were last all up
static SDL_SpinLock cap_lock;
static int cap_held[BIND_COMBO], cap_nheld, cap_best[BIND_COMBO], cap_nbest;

static void result(int kind, int dev, int slot, int other) {
    res_kind = kind, res_dev = dev, res_slot = slot, res_other = other;
    res_serial++;
}

void bind_capture_begin(int dev, int slot) {
    if (slot < 0 || (dev == BIND_DEV_PAD ? !pad_slot(slot) : slot >= BIND_KEY_COUNT)) return;
    SDL_LockSpinlock(&cap_lock);
    cap_nheld = cap_nbest = 0;
    SDL_UnlockSpinlock(&cap_lock);
    cap_deadline = SDL_GetTicks() + BIND_CAPTURE_MS;
    cap_slot = slot;
    cap_dev = dev;
}

void bind_capture_cancel(void) {
    int d = cap_dev;
    if (d < 0 || !atomic_compare_exchange_strong(&cap_dev, &d, -1)) return;
    result(3, d, cap_slot, -1);
}

static void cap_press(int key) {  // (cap_lock held)
    for (int i = 0; i < cap_nheld; i++)
        if (cap_held[i] == key) return;
    if (!cap_nheld) cap_nbest = 0;  // (a new press: the last one's keys are forgotten)
    if (cap_nheld == BIND_COMBO) return;  // (more than a combo takes: the first ones)
    cap_held[cap_nheld++] = key;
    if (cap_nheld >= cap_nbest) memcpy(cap_best, cap_held, sizeof cap_best), cap_nbest = cap_nheld;
}

static void cap_release(int key) {  // (cap_lock held)
    for (int i = 0; i < cap_nheld; i++)
        if (cap_held[i] == key) {
            memmove(cap_held + i, cap_held + i + 1, (size_t)(cap_nheld - i - 1) * sizeof *cap_held);
            cap_nheld--;
            return;
        }
}

int bind_capture_keys(int keys[BIND_COMBO]) {
    SDL_LockSpinlock(&cap_lock);
    int n = cap_nheld ? cap_nheld : cap_nbest;
    memcpy(keys, cap_nheld ? cap_held : cap_best, sizeof(int) * BIND_COMBO);
    SDL_UnlockSpinlock(&cap_lock);
    return n;
}

static void assign_keys(int slot, const int *keys, int n);

// A keyboard capture's end (its countdown, or a wheel notch): the keys held, or the last held together, become the
// binding; none pressed - nothing changes
static void key_capture_finish(void) {
    int d = BIND_DEV_KEY;
    if (!atomic_compare_exchange_strong(&cap_dev, &d, -1)) return;  // (the other thread ended it)
    int k[BIND_COMBO], n = bind_capture_keys(k);
    if (n) assign_keys(cap_slot, k, n);
    else result(4, BIND_DEV_KEY, cap_slot, -1);
}

bool bind_capture_active(int *dev, int *slot, int *ms_left) {
    int d = cap_dev;
    if (d >= 0 && SDL_GetTicks() >= cap_deadline) {
        if (d == BIND_DEV_KEY) key_capture_finish();
        else if (atomic_compare_exchange_strong(&cap_dev, &d, -1)) result(4, d, cap_slot, -1);
        d = cap_dev;
    }
    if (dev) *dev = d;
    if (slot) *slot = d >= 0 ? cap_slot : -1;
    if (ms_left) *ms_left = d >= 0 ? (int)(cap_deadline - SDL_GetTicks()) : 0;
    return d >= 0;
}

int bind_last_result(int *dev, int *slot, int *other, int *serial) {
    if (dev) *dev = res_dev;
    if (slot) *slot = res_slot;
    if (other) *other = res_other;
    if (serial) *serial = res_serial;
    return res_kind;
}

// Bind `host` to `slot`; an input already on `host` takes the slot's old binding (swap). On the controller the Morph
// Ball's actions are a set of their own: a button can be one of them and a Switch button too (its job on foot).
static void assign(int dev, int slot, int host) {
    int other = -1;
    if (dev == BIND_DEV_PAD) {
        bool ball = ball_slot(slot);
        for (int i = ball ? BIND_BALL_BOMB : 0; i < (ball ? BIND_BALL_SPIDER + 1 : BIND_PAD_COUNT); i++)
            if (i != slot && host >= 0 && *bind_pad_ref(i) == host) { other = i; *bind_pad_ref(i) = *bind_pad_ref(slot); }
        *bind_pad_ref(slot) = (int16_t)host;
    } else {
        for (int i = 0; i < BIND_KEY_COUNT; i++)
            if (i != slot && g_bind_key[i] == host) { other = i; g_bind_key[i] = g_bind_key[slot]; }
        g_bind_key[slot] = (int16_t)host;
    }
    LOG("[input] %s %s -> %s%s%s%s\n", dev == BIND_DEV_PAD ? "controller" : "keyboard", k_names[slot],
        dev == BIND_DEV_PAD ? pad_ini_name(host) : bind_key_label(host), other >= 0 ? " (swapped with " : "",
        other >= 0 ? k_names[other] : "", other >= 0 ? ")" : "");
    if (other >= 0)
        LOG("[input]   %s -> %s\n", k_names[other], dev == BIND_DEV_PAD ? pad_ini_name(*bind_pad_ref(other)) : bind_key_label(g_bind_key[other]));
    result(other >= 0 ? 2 : 1, dev, slot, other);
}

static void set_keys(int slot, const int *keys, int n) {  // (the held ones, then the one that completes the combo)
    memset(g_bind_key_mod[slot], 0, sizeof g_bind_key_mod[slot]);
    for (int i = 0; i + 1 < n && i < BIND_MODS; i++) g_bind_key_mod[slot][i] = (int16_t)keys[i];
    g_bind_key[slot] = (int16_t)(n ? keys[n - 1] : 0);
}

// Bind keys to keyboard `slot`; an input already on the same keys (in any order) takes the slot's old ones (swap).
// A combo sharing some of them (1, and E + 1) is no conflict: that's what combos are for. The menu keys (accept /
// back) are a set of their own - Space can jump in play and accept in menus - and a single key each: a combo's last.
static void assign_keys(int slot, const int *keys, int n) {
    bool menu = slot >= BIND_PLAY_KEY_COUNT;
    if (menu && n > 1) keys += n - 1, n = 1;
    int old[BIND_COMBO], nold = bind_key_combo(slot, old), other = -1;
    for (int i = menu ? BIND_PLAY_KEY_COUNT : 0; i < (menu ? BIND_KEY_COUNT : BIND_PLAY_KEY_COUNT) && other < 0 && n; i++) {
        int k[BIND_COMBO], nk = bind_key_combo(i, k);
        if (i != slot && same_keys(k, nk, keys, n)) other = i;
    }
    if (other >= 0) set_keys(other, old, nold);
    set_keys(slot, keys, n);
    char a[96], b[96];
    LOG("[input] keyboard %s -> %s%s%s%s\n", k_names[slot], bind_key_combo_name(slot, a, sizeof a),
        other >= 0 ? " (swapped with " : "", other >= 0 ? k_names[other] : "", other >= 0 ? ")" : "");
    if (other >= 0) LOG("[input]   %s -> %s\n", k_names[other], bind_key_combo_name(other, b, sizeof b));
    result(other >= 0 ? 2 : 1, BIND_DEV_KEY, slot, other);
}

void bind_reset_slot(int dev, int slot) {
    if (slot < 0 || (dev == BIND_DEV_PAD ? !pad_slot(slot) : slot >= BIND_KEY_COUNT) || bind_is_default_slot(dev, slot)) return;
    if (dev == BIND_DEV_PAD && ball_slot(slot)) {  // (none of its own again: the game's button)
        *bind_pad_ref(slot) = -1;
        LOG("[input] controller %s -> none (the game's button)\n", k_names[slot]);
        result(1, dev, slot, -1);
        return;
    }
    if (dev == BIND_DEV_PAD) { assign(dev, slot, def_pad(slot)); return; }
    int k = def_keys()[slot];
    if (k) { assign_keys(slot, &k, 1); return; }
    set_keys(slot, NULL, 0);  // (no key by default)
    LOG("[input] keyboard %s -> (none)\n", k_names[slot]);
    result(1, BIND_DEV_KEY, slot, -1);
}

bool bind_capture_event(const SDL_Event *e) {
    int dev = cap_dev;
    if (dev < 0) return false;
    switch (e->type) {
    case SDL_EVENT_KEY_DOWN:
        if (e->key.repeat) return true;
        if (e->key.scancode == SDL_SCANCODE_ESCAPE) { bind_capture_cancel(); return true; }
        // F1 (menu), F5 (save here), F8 (position note), F9 (frame dump), F11 (fullscreen) stay the overlay's; a
        // controller capture ignores keys
        if (dev != BIND_DEV_KEY || e->key.scancode == SDL_SCANCODE_F1 || e->key.scancode == SDL_SCANCODE_F5 ||
            e->key.scancode == SDL_SCANCODE_F8 ||
            e->key.scancode == SDL_SCANCODE_F9 ||
            e->key.scancode == SDL_SCANCODE_F11 || e->key.scancode >= SDL_SCANCODE_COUNT) return true;
        SDL_LockSpinlock(&cap_lock);
        cap_press(e->key.scancode);  // (the countdown's end takes them: bind_capture_active)
        SDL_UnlockSpinlock(&cap_lock);
        return true;
    case SDL_EVENT_KEY_UP:
        if (dev == BIND_DEV_KEY && e->key.scancode < SDL_SCANCODE_COUNT) {
            SDL_LockSpinlock(&cap_lock);
            cap_release(e->key.scancode);
            SDL_UnlockSpinlock(&cap_lock);
        }
        return true;
    case SDL_EVENT_TEXT_INPUT:
        return true;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        // Home / Guide opens the menu; a keyboard capture ignores the controller (it times out, or Esc)
        if (dev != BIND_DEV_PAD || e->gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE || e->gbutton.button >= SDL_GAMEPAD_BUTTON_COUNT) return true;
        cap_dev = -1;
        assign(dev, cap_slot, e->gbutton.button);
        return true;
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
        return true;
    case SDL_EVENT_MOUSE_BUTTON_DOWN: case SDL_EVENT_MOUSE_BUTTON_UP:
        // the keyboard column takes mouse buttons as keys (the click that began the capture came before)
        if (dev != BIND_DEV_KEY || e->button.button < 1 || e->button.button > 5) return true;
        SDL_LockSpinlock(&cap_lock);
        if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN) cap_press(BIND_MOUSE_LEFT + e->button.button - 1);
        else cap_release(BIND_MOUSE_LEFT + e->button.button - 1);
        SDL_UnlockSpinlock(&cap_lock);
        return true;
    case SDL_EVENT_MOUSE_WHEEL:  // and the wheel: a notch is pressed and let go at once, so it ends the capture
        if (dev != BIND_DEV_KEY || e->wheel.y == 0) return true;
        SDL_LockSpinlock(&cap_lock);
        cap_press(e->wheel.y > 0 ? BIND_WHEEL_UP : BIND_WHEEL_DOWN);
        SDL_UnlockSpinlock(&cap_lock);
        key_capture_finish();
        return true;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        if (dev == BIND_DEV_PAD && e->gaxis.value > 16000 &&
            (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || e->gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)) {
            cap_dev = -1;
            assign(dev, cap_slot, e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? PADB_LTRIGGER : PADB_RTRIGGER);
        }
        return true;  // (sticks: no menu movement while waiting)
    default:
        return false;
    }
}

// ------------------------------------------------------------------ primerecomp.ini
// "bind_keys = fps" comes before the bind_key_* lines: keyboard bindings saved before the shooter layout (Link's
// Awakening's K/J/L/I era) aren't loaded - those players start on the new defaults.
static bool keys_fps;

bool bind_settings_load(const char *key, const char *val) {
    if (!strcmp(key, "bind_keys")) {  // (the keyboard's lines follow: the defaults, then those)
        keys_fps = !strcmp(val, "fps");
        if (keys_fps) {  // (both keyboard tables: the keyboard and mouse one, the keyboard-only one)
            memcpy(km_keys(), k_def_key, sizeof g_bind_key), memset(km_mods(), 0, sizeof g_bind_key_mod);
            memcpy(kbo_keys(), k_def_kbo, sizeof g_bind_key), memset(kbo_mods(), 0, sizeof g_bind_key_mod);
            for (int i = BIND_PLAY_KEY_COUNT; i < BIND_KEY_COUNT; i++) g_bind_key[i] = k_def_key[i];  // (menu keys)
        }
        return true;
    }
    // (the menu keys are the same in both tables: they always live in g_bind_key - bind_keyboard_only_set leaves them)
    bool kbo = !strncmp(key, "bind_kbo", 8);
    int mod = !strncmp(key, kbo ? "bind_kbomod1_" : "bind_keymod1_", 13) ? 1
            : !strncmp(key, kbo ? "bind_kbomod2_" : "bind_keymod2_", 13) ? 2 : 0;
    if (mod) {  // a combo's other keys (BIND_MODS)
        int i = keys_fps ? bind_slot_from_name(key + 13) : -1;
        int16_t (*mods)[BIND_MODS] = i >= BIND_PLAY_KEY_COUNT ? g_bind_key_mod : kbo ? kbo_mods() : km_mods();
        if (i >= 0 && (!kbo || i < BIND_PLAY_KEY_COUNT))
            mods[i][mod - 1] = (int16_t)(strcmp(val, "none") ? bind_key_from_name(val) : 0);
        return true;
    }
    if (!strncmp(key, "bind_kbo_", 9)) {  // (the keyboard-only layout's table: play bindings only)
        int i = keys_fps ? bind_slot_from_name(key + 9) : -1, sc = strcmp(val, "none") ? bind_key_from_name(val) : 0;
        if (i >= 0 && i < BIND_PLAY_KEY_COUNT && (sc || !strcmp(val, "none"))) kbo_keys()[i] = (int16_t)sc;
        return true;
    }
    if (!strncmp(key, "bind_gc_", 8)) {  // (the GameCube layout's table)
        int i = bind_slot_from_name(key + 8), h = bind_pad_from_name(val);
        if (i >= 0 && i < BIND_PAD_COUNT && h >= 0) gc_table()[i] = (int16_t)h;
        return true;
    }
    bool pad = !strncmp(key, "bind_pad_", 9), kb = !strncmp(key, "bind_key_", 9);
    if (!pad && !kb) return false;
    if (kb && !keys_fps) {
        static int logged;
        if (!logged++) LOG("[input] keyboard bindings from before the shooter layout: the new defaults instead\n");
        return true;
    }
    for (int i = 0; i < BIND_KEY_COUNT; i++) {
        if (strcmp(key + 9, k_ini[i])) continue;
        if (pad) {
            if (!pad_slot(i)) continue;
            int16_t *t = ball_slot(i) ? bind_pad_ref(i) : &std_table()[i];  // (the Morph Ball's: one table for both)
            if (ball_slot(i) && !strcmp(val, "none")) *t = -1;
            for (int h = 0; h < PADB_HOST_COUNT; h++)
                if (!strcmp(val, k_pad_ini[h])) *t = (int16_t)h;
        } else {
            int sc = strcmp(val, "none") ? bind_key_from_name(val) : 0;
            if (sc || !strcmp(val, "none")) (i >= BIND_PLAY_KEY_COUNT ? g_bind_key : km_keys())[i] = (int16_t)sc;
        }
    }
    return true;
}

// After the settings file: an input added in a later version (Next / previous beam and visor: the mouse wheel and side
// buttons; Right stick press: P) keeps its default only where the player hasn't bound that key to something else already
void bind_settings_loaded(void) {
    static const int added[] = {BIND_BEAM_NEXT, BIND_BEAM_PREV, BIND_VISOR_NEXT, BIND_VISOR_PREV, BIND_RSTICK};
    for (int t = 0; t < 2; t++) {
        int16_t *keys = t ? kbo_keys() : km_keys(), (*mods)[BIND_MODS] = t ? kbo_mods() : km_mods();
        const int16_t *def = t ? k_def_kbo : k_def_key;
        for (size_t a = 0; a < sizeof added / sizeof *added; a++) {
            int s = added[a], key = keys[s];
            if (!key || key != def[s] || mods[s][0]) continue;  // (one the player set: theirs)
            for (int i = 0; i < BIND_PLAY_KEY_COUNT; i++) {
                bool used = i != s && keys[i] == key;
                for (int m = 0; m < BIND_MODS && i != s; m++) used |= mods[i][m] == key;
                if (!used) continue;
                LOG("[input] %s: unbound, as %s is already %s\n", k_names[s], bind_key_label(key), k_names[i]);
                keys[s] = 0;
                break;
            }
        }
    }
}

// One keyboard table's lines: bind_<prefix>_<input> and its combo's bind_<prefix>mod1_ / mod2_ (only those that differ
// from its defaults; from..to: its slots)
static void save_keys(void (*put)(void *ctx, const char *fmt, ...), void *ctx, const char *prefix, const int16_t *t,
                      int16_t (*mods)[BIND_MODS], const int16_t *def, int from, int to) {
    for (int i = from; i < to; i++) {
        if (keys_default(t, mods, def, i)) continue;
        put(ctx, "bind_%s_%s = %s\n", prefix, k_ini[i], t[i] ? bind_key_label(t[i]) : "none");
        for (int m = 0; m < BIND_MODS; m++)
            if (mods[i][m]) put(ctx, "bind_%smod%d_%s = %s\n", prefix, m + 1, k_ini[i], bind_key_label(mods[i][m]));
    }
}

void bind_settings_save(void (*put)(void *ctx, const char *fmt, ...), void *ctx) {
    const int16_t *s = std_table(), *g = gc_table();
    for (int i = 0; i < BIND_PAD_COUNT; i++)
        if (s[i] != def_std(i) && s[i] >= 0 && s[i] < PADB_HOST_COUNT)
            put(ctx, "bind_pad_%s = %s\n", k_ini[i], k_pad_ini[s[i]]);
    for (int i = 0; i < BIND_PAD_COUNT; i++)
        if (g[i] != k_def_gc[i] && g[i] >= 0 && g[i] < PADB_HOST_COUNT)
            put(ctx, "bind_gc_%s = %s\n", k_ini[i], k_pad_ini[g[i]]);
    for (int i = 0; i < BALL_ACTIONS; i++)
        if (g_bind_pad_ball[i] >= 0 && g_bind_pad_ball[i] < PADB_HOST_COUNT)
            put(ctx, "bind_pad_%s = %s\n", k_ini[BIND_BALL_BOMB + i], k_pad_ini[g_bind_pad_ball[i]]);
    put(ctx, "bind_keys = fps\n");
    save_keys(put, ctx, "key", km_keys(), km_mods(), k_def_key, 0, BIND_PLAY_KEY_COUNT);
    save_keys(put, ctx, "key", g_bind_key, g_bind_key_mod, k_def_key, BIND_PLAY_KEY_COUNT, BIND_KEY_COUNT);  // (menu keys)
    save_keys(put, ctx, "kbo", kbo_keys(), kbo_mods(), k_def_kbo, 0, BIND_PLAY_KEY_COUNT);
}
