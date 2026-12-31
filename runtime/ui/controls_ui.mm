// Control remapping editor (runtime/input_bind.h), the Controls tab of the in-game menu and the start screen's
// Settings (menu.mm): a row for each Switch input, with the controller button and the keys bound to it
// (option_rows.h opt_bind). Select a binding, then press the new button (5 s without one cancels), or hold the new key or
// keys (a combo: E + 1) until the 5 s countdown ends; Esc cancels; a button / keys already in use swap over; X, Delete or a
// right-click puts one back to its default. Drawn in whichever ImGui context is current.
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>
#include <string>

#include "imgui.h"
#include "option_rows.h"

extern "C" {
#include "../glyphs.h"
#include "../input_bind.h"
#include "../settings.h"
}

static const char *keys_name(const int *k, int n, char *buf, size_t size) {  // "E + 1"
    size_t at = 0;
    buf[0] = 0;
    for (int i = 0; i < n && at < size; i++) at += (size_t)snprintf(buf + at, size - at, "%s%s", i ? " + " : "", bind_key_label(k[i]));
    return buf;
}

static bool same_keys(int a, int b) {  // two keyboard bindings on the same keys, in any order
    int ka[BIND_COMBO], kb[BIND_COMBO], na = bind_key_combo(a, ka), nb = bind_key_combo(b, kb);
    if (!na || na != nb) return false;
    for (int i = 0; i < na; i++) {
        bool found = false;
        for (int j = 0; j < nb; j++) found |= ka[i] == kb[j];
        if (!found) return false;
    }
    return true;
}

// "" or the last change's words ("A is now RB."), and the slot they're about (-1: the whole table)
static char g_msg[400];
static int g_msg_slot = -1;

// A finished capture: say what happened, keep primerecomp.ini current
static void take_result(int fam) {
    static int seen_serial = -1;
    int rdev, rslot, rother, serial;
    int kind = bind_last_result(&rdev, &rslot, &rother, &serial);
    if (seen_serial < 0) seen_serial = serial;
    if (serial == seen_serial) return;
    seen_serial = serial;
    char now[96] = "", other[96] = "";
    auto name = [&](int slot, char *out, size_t size) {
        if (slot < 0) return;
        if (rdev == BIND_DEV_PAD) snprintf(out, size, "%s", *bind_pad_ref(slot) < 0 ? "the game's button" : bind_pad_label(*bind_pad_ref(slot), fam));
        else bind_key_combo_name(slot, out, size);
    };
    name(rslot, now, sizeof now), name(rother, other, sizeof other);
    g_msg_slot = kind == 5 ? -1 : rslot;
    if (kind == 5) snprintf(g_msg, sizeof g_msg, "%s bindings reset to the defaults.", rdev == BIND_DEV_PAD ? "Controller"
                            : bind_keyboard_only_active() ? "Keyboard-only" : "Keyboard");
    else if (kind == 1) snprintf(g_msg, sizeof g_msg, "%s is now %s.", bind_input_name(rslot), now);
    else if (kind == 2)
        snprintf(g_msg, sizeof g_msg, "%s is now %s; %s moved to %s (swapped).", bind_input_name(rslot), now,
                 bind_input_name(rother), other);
    else if (kind == 3) snprintf(g_msg, sizeof g_msg, "Canceled: %s unchanged.", bind_input_name(rslot));
    else if (kind == 4) snprintf(g_msg, sizeof g_msg, "Nothing pressed: %s unchanged.", bind_input_name(rslot));
    if ((kind == 1 || kind == 2) && rdev == BIND_DEV_KEY) {  // a combo's first keys bound by themselves too
        int k[BIND_COMBO], nk = bind_key_combo(rslot, k);
        for (int j = 0; j + 1 < nk; j++)
            for (int i = 0; i < BIND_PLAY_KEY_COUNT; i++) {  // (the menu keys don't act in play)
                int o[BIND_COMBO];
                if (i == rslot || bind_key_combo(i, o) != 1 || o[0] != k[j]) continue;
                size_t at = strlen(g_msg);
                snprintf(g_msg + at, sizeof g_msg - at, " Note: %s by itself is still %s%s%s%s, so that's pressed too as %s starts.",
                         bind_key_label(k[j]), bind_input_name(i), *bind_input_action(i) ? " (" : "",
                         bind_input_action(i), *bind_input_action(i) ? ")" : "", now);
            }
    }
    if (kind == 1 || kind == 2 || kind == 5) settings_save();
}

static bool is_ball(int slot) { return slot >= BIND_BALL_BOMB && slot <= BIND_BALL_SPIDER; }

// One of a row's two cells: what's bound, or the capture's countdown
static OptCell cell(int dev, int slot, int fam, int cap_dev, int cap_slot, int ms_left, char *buf, size_t size) {
    OptCell c = {buf, true, false, false, cap_dev == dev && cap_slot == slot};
    char keys[96];
    int secs = (ms_left + 999) / 1000;
    bool ball = is_ball(slot);
    if (dev == BIND_DEV_PAD && slot >= BIND_PAD_COUNT && !ball) {  // (none on the controller)
        c.on = false;
        c.text = slot < BIND_RS_UP ? "Left stick" : slot < BIND_BEAM_POWER ? "Right stick" :
                 slot < BIND_BEAM_NEXT ? "X held, then the d-pad" : slot < BIND_MENU_ACCEPT ? "Keyboard and mouse only" :
                 slot == BIND_MENU_ACCEPT ? "The button labeled A" : "The button labeled B";
        return c;
    }
    int16_t pv = dev == BIND_DEV_PAD ? *bind_pad_ref(slot) : -1;
    if (c.waiting && dev == BIND_DEV_PAD) snprintf(buf, size, "Press a button...  %d", secs);
    else if (c.waiting) {  // (the keys held so far: what the countdown's end takes)
        int k[BIND_COMBO], n = bind_capture_keys(k);
        if (n) snprintf(buf, size, "%s  ...  %d", keys_name(k, n, keys, sizeof keys), secs);
        else snprintf(buf, size, "Hold a key or keys...  %d", secs);
    } else if (dev == BIND_DEV_PAD && ball && pv < 0) {  // (none of its own: the button the game's scheme has for it)
        int swap, btn = input_ball_button(slot - BIND_BALL_BOMB, playlog_controls(&swap));
        if (btn >= 0) snprintf(buf, size, "As in the game (%s)", bind_pad_label(g_bind_pad[btn], fam));
        else snprintf(buf, size, "A flick (no button)");
    } else
        snprintf(buf, size, "%s", dev == BIND_DEV_PAD ? bind_pad_label(pv, fam) : bind_key_combo_name(slot, keys, sizeof keys));
    c.changed = !bind_is_default_slot(dev, slot);
    // the same button / keys on two inputs (a hand-edited primerecomp.ini): shown red
    // (the keyboard's menu keys are a set of their own: Space jumping in play and accepting in menus is no clash; so are
    // the controller's Morph Ball actions: a button can be one and a Switch button too)
    bool menu_slot = dev == BIND_DEV_KEY && slot >= BIND_PLAY_KEY_COUNT;
    int from = dev == BIND_DEV_PAD ? (ball ? BIND_BALL_BOMB : 0) : menu_slot ? BIND_PLAY_KEY_COUNT : 0;
    int n = dev == BIND_DEV_PAD ? (ball ? BIND_BALL_SPIDER + 1 : BIND_PAD_COUNT) : menu_slot ? BIND_KEY_COUNT : BIND_PLAY_KEY_COUNT;
    // (two defaults on one button aren't a clash: the GameCube layout's L is the Switch's ZL and L, its R ZR and R)
    for (int i = from; i < n; i++)
        c.clash |= i != slot && (dev == BIND_DEV_PAD ? *bind_pad_ref(i) == pv && pv > -1 &&
                                                           !(bind_is_default_slot(dev, i) && bind_is_default_slot(dev, slot))
                                                     : same_keys(i, slot));
    return c;
}

extern "C" void controls_bindings_draw(float scale) {
    int fam = bind_label_family();
    static const char *const fam_name[] = {"Nintendo", "Xbox", "PlayStation", "GameCube"};
    int n = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    const char *pad_name = ids && n > 0 ? SDL_GetGamepadNameForID(ids[0]) : NULL;
    std::string pad = n > 0 ? pad_name ? pad_name : "Connected" : "None connected";
    SDL_free(ids);
    char desc[1600];

    opt_begin("##controls", scale);
    opt_section("Controller");
    snprintf(desc, sizeof desc, "The controller PrimeRecomp plays with. The buttons below go by their %s names.", fam_name[fam % 4]);
    opt_action("Controller", pad.c_str(), desc);
    {   // (bind_set_face_buttons swaps the bindings below to or from Xbox)
        static const char *const lay[FACE_COUNT] = {"Labels", "Nintendo", "Xbox"};
        int v = g_settings.face_buttons;
        if (opt_choice("Face buttons", &v, lay, FACE_COUNT, FACE_LABELS,
                       "Labels: in menus the button marked A (Cross) confirms and B (Circle) goes back, on any controller. In "
                       "play they're the bindings below, by position as on a Switch controller: the bottom button jumps, the "
                       "right one shoots.\n\nNintendo: by position everywhere, as on a Switch. The right button is A in menus "
                       "too, the bottom one B.\n\nXbox: A is the bottom button everywhere. It confirms in menus and shoots in "
                       "play.")) {
            bind_capture_cancel();
            bind_set_face_buttons(v);
            settings_save();
        }
    }
    {   // GameCube layout (runtime/hle/bindings.c, input.c gamecube_update, game.c gamecube_frame)
        static const char *const gl[GC_LAYOUT_COUNT] = {"Off", "Auto", "On"};
        snprintf(desc, sizeof desc,
                 "Plays as Metroid Prime did on the GameCube%s: the game's Classic controls, the GameCube's button icons, and "
                 "bindings of its own below. The other controllers' stay as they are.\n\nThe stick walks and turns, R held looks "
                 "around, L pressed all the way locks on, A shoots, B jumps, X morphs, Y fires a missile, the C-stick picks "
                 "beams, the d-pad visors, Z the map, Start pauses, and Start + Z opens this menu.\n\nAuto: with a GameCube "
                 "controller (most adapters, Switch 2's). On: with any controller, for an adapter that shows up as an "
                 "ordinary one. A left stick straight ahead of 8 to 10 degrees (Input tab) suits its notches.",
                 bind_gamecube_active() ? " (on now)" : "");
        int v = g_settings.gamecube;
        if (opt_choice("GameCube layout", &v, gl, GC_LAYOUT_COUNT, GC_LAYOUT_AUTO, desc)) {
            bind_capture_cancel();
            g_settings.gamecube = v;
            settings_save();
        }
    }
    {   // the game's prompts drawn as this controller's (runtime/hle/glyphs.c)
        static const char *const set[ICONS_COUNT] = {"Auto", "Switch", "Xbox", "PlayStation", "Keyboard & mouse", "Wii Remote",
                                                     "GameCube"};
        snprintf(desc, sizeof desc, "The buttons the game's own prompts show, as you've bound them.\n\nAuto: those of whatever "
                 "you used last (now: %s).", set[glyphs_current() % ICONS_COUNT]);
        if (opt_choice("Button icons", &g_settings.button_icons, set, ICONS_COUNT, ICONS_AUTO, desc)) settings_save();
    }

    int cd, cs, ms;
    bind_capture_active(&cd, &cs, &ms);
    take_result(fam);
    // in the order a player thinks of them: face buttons, shoulders, Plus / Minus, d-pad, sticks, beams, the next /
    // previous beam and visor, the Morph Ball's own, the menu keys (-1: the next group)
    static const int order[] = {BIND_A, BIND_B, BIND_X, BIND_Y, BIND_L, BIND_R, BIND_ZL, BIND_ZR, BIND_PLUS, BIND_MINUS,
                                BIND_UP, BIND_DOWN, BIND_LEFT, BIND_RIGHT, BIND_LSTICK, BIND_RSTICK,
                                -1, BIND_LS_UP, BIND_LS_DOWN, BIND_LS_LEFT, BIND_LS_RIGHT, BIND_RS_UP, BIND_RS_DOWN,
                                BIND_RS_LEFT, BIND_RS_RIGHT,
                                -1, BIND_BEAM_POWER, BIND_BEAM_WAVE, BIND_BEAM_ICE, BIND_BEAM_PLASMA, BIND_BEAM_NEXT,
                                BIND_BEAM_PREV, BIND_VISOR_NEXT, BIND_VISOR_PREV,
                                -1, BIND_BALL_BOMB, BIND_BALL_POWER_BOMB, BIND_BALL_BOOST, BIND_BALL_SPRING, BIND_BALL_SPIDER,
                                -1, BIND_MENU_ACCEPT, BIND_MENU_BACK};
    static const char *const groups[] = {"Buttons", "Moving and looking", "Beams and visors", "Morph Ball", "Menus"};
    int group = 0;
    // (Keyboard only, Input tab: the keyboard-only layout's own bindings - bindings.c)
    const char *key_column = bind_keyboard_only_active() ? "Keyboard only" : "Keyboard and mouse";
    opt_section_columns(groups[0], "Controller", key_column);
    for (int slot : order) {
        if (slot < 0) {
            opt_section_columns(groups[++group], "Controller", key_column);
            continue;
        }
        char pb[160], kb[160];
        OptCell cells[2] = {cell(BIND_DEV_PAD, slot, fam, cd, cs, ms, pb, sizeof pb),
                            cell(BIND_DEV_KEY, slot, fam, cd, cs, ms, kb, sizeof kb)};
        std::string d;
        if (g_msg[0] && g_msg_slot == slot) d = std::string(g_msg) + "\n\n";
        if (cells[0].clash || cells[1].clash) d += "Red: another input has the same one.\n\n";
        if (slot >= BIND_PLAY_KEY_COUNT)
            d += "Confirms or goes back in every menu; Enter and Esc work there too. A single key. On a controller, menus go by "
                 "the buttons labeled A and B, as Face buttons places them.";
        else if (is_ball(slot))
            d += "Acts in the Morph Ball only. As in the game: the button the game's control scheme has for it. A controller "
                 "button bound here does this in the ball instead of its usual job, and its usual job on foot.";
        else if (slot >= BIND_BEAM_NEXT && slot <= BIND_VISOR_PREV) d += "Steps through the ones Samus has.";
        if (!d.empty() && d.back() != '\n') d += "\n\n";
        d += "Controller: select it, then press the new button.\n\nKeyboard: select it, then hold the new key, or up to three "
             "together (a combo, such as E + 1), until the 5-second countdown ends. Let go first, and the last keys you held "
             "together count. Esc cancels.\n\nA button or keys already in use swap with the old ones.";
        int r = opt_bind(bind_input_name(slot), bind_input_action(slot), cells, d.c_str());
        if (r > 0) {
            int dev = r == 1 ? BIND_DEV_PAD : BIND_DEV_KEY;
            if (cells[r - 1].waiting) bind_capture_cancel();
            else bind_capture_begin(dev, slot);
        } else if (r < 0) {  // (one binding back to its default)
            bind_capture_cancel();
            bind_reset_slot(r == -1 ? BIND_DEV_PAD : BIND_DEV_KEY, slot);
        }
    }

    opt_section("Defaults");
    std::string did = g_msg[0] && g_msg_slot < 0 ? std::string("\n\n") + g_msg : "";
    if (bind_is_default(BIND_DEV_PAD)) opt_disable_next();
    if (opt_action("Reset the controller", "", ("Puts all of the controller's buttons back to their defaults." + did).c_str())) {
        bind_capture_cancel();
        bind_reset(BIND_DEV_PAD);
    }
    if (bind_is_default(BIND_DEV_KEY)) opt_disable_next();
    if (opt_action(bind_keyboard_only_active() ? "Reset keyboard only" : "Reset the keyboard", "",
                   ("Puts all of the keyboard's and mouse's bindings back to their defaults." + did).c_str())) {
        bind_capture_cancel();
        bind_reset(BIND_DEV_KEY);
    }

    opt_section("This menu");
    opt_action("Open and close", "F1 or Back + Start",
               "Also both of the controller's sticks pressed in, or its Home / Guide button (Start + Z on a GameCube "
               "controller). These always work, so this page can't lock you out.");
    const char *acc = bind_key_label(g_bind_key[BIND_MENU_ACCEPT]), *back = bind_key_label(g_bind_key[BIND_MENU_BACK]);
    snprintf(desc, sizeof desc, "%s confirms, %s goes back, Q / E switch pages and Delete is the - button, in the game's menus too.\n\n"
             "The mouse: point at an item and click it (the title screen, save slots, difficulty and settings).", acc, back);
    opt_action("Keyboard in menus", (std::string(acc) + ", " + back).c_str(), desc);
    opt_end();
}
