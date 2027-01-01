// In-game overlay menu built with Dear ImGui (drawn by the Vulkan renderer; input fed from SDL events).
//
// Threads: SDL events arrive on the main thread and are queued; the menu is laid out and drawn on the
// render thread inside backend_present, after the game image, into the same drawable.
#include <SDL3/SDL.h>
#include <math.h>
#include <pthread.h>
#include <time.h>
#include <atomic>
#include <string>
#include <vector>

#include "imgui.h"
#include "costumes_ui.h"
#include "option_rows.h"
#include "theme.h"
#include "imgui_internal.h"  // (NavCursorVisible)
#include "osk.h"
#include "imgui_impl_vulkan.h"
extern "C" bool vk_imgui_backend_init(void);  // runtime/nvn/vulkan/imgui_glue.cpp

extern "C" {
#include "../hle.h"
#include "../settings.h"
#include "../nvn/dlss.h"
#include "../nvn/fsr.h"
#include "../hle/wiimote.h"
#include "menu.h"
#include "../game_art.h"
void input_reset(void);
int input_pad_family(void);    // (runtime/hle/input.c)
const char *rt_version(void);  // (launcher.mm)
void controls_bindings_draw(float scale);  // controls_ui.mm
#include "../input_bind.h"
#include "../paths.h"
#include "../mods.h"
#include "../hle/atmocheats.h"
#include "../discord.h"
#include "../report.h"
#include "../save_sync.h"
void save_here_request(void);        // runtime/hle/saveanywhere.c
const char *save_here_status(void);
const char *save_here_notice(void);
}
// (runtime/ui/achievements_ui.mm)
void progress_tab(float scale);      // (runtime/ui/achievements_ui.mm: completion)
void achievements_tab(float scale);  // (... the achievements and RetroAchievements)
bool achievements_popup_active(bool shown);
void achievements_popup_draw(ImVec2 disp, ImFont *font, ImFont *big, float scale);

// ------------------------------------------------------------------ state shared with the main thread
static std::atomic<bool> g_open{false};
static std::atomic<bool> g_text_busy{false};  // a text field / the on-screen keyboard has the keys (render thread: ui_text_busy)
static std::atomic<bool> g_want_fullscreen_apply{false};
static std::atomic<int> g_session_fullscreen{-1};
static bool window_fullscreen(void) {
    int fs = g_session_fullscreen.load();
    return fs < 0 ? g_settings.fullscreen : fs != 0;
}

struct QEvent {
    enum { KEY, ANALOG, MOUSE_POS, MOUSE_BUTTON, WHEEL, TEXT } kind;
    ImGuiKey key;
    bool down;
    float value, x, y;
    int button;
    char text[32];
};
static pthread_mutex_t q_lock = PTHREAD_MUTEX_INITIALIZER;
static std::vector<QEvent> q_events;
static float g_pixel_density = 1;

static void push(const QEvent &e) {
    pthread_mutex_lock(&q_lock);
    q_events.push_back(e);
    pthread_mutex_unlock(&q_lock);
}

static void set_open(bool open);
extern "C" void menu_test_open(void) {
    set_open(true);
    if (getenv("LARECOMP_MENU_TAB")) { extern int g_tab_request_ext; g_tab_request_ext = atoi(getenv("LARECOMP_MENU_TAB")); }
}

void menu_close(void) { set_open(false); }  // (render thread: costumes_ui.mm)
void menu_tabs_focus(bool first_tab);
static void set_open(bool open) {
    if (open == g_open.load()) return;
    g_open.store(open);
    input_reset();  // nothing held while the menu had focus leaks into the game
    bind_capture_cancel();
    if (open) {
        static bool opened;  // the controller's cursor: the first tab (Gameplay) the first time this session, later the
        menu_tabs_focus(!opened);  // selected one
        opened = true;
    }
    else { settings_save(); osk_cancel(); g_text_busy = false; }
}

static ImGuiKey key_from_scancode(SDL_Scancode sc) {
    switch (sc) {
    case SDL_SCANCODE_UP: return ImGuiKey_UpArrow;
    case SDL_SCANCODE_DOWN: return ImGuiKey_DownArrow;
    case SDL_SCANCODE_LEFT: return ImGuiKey_LeftArrow;
    case SDL_SCANCODE_RIGHT: return ImGuiKey_RightArrow;
    case SDL_SCANCODE_RETURN: return ImGuiKey_Enter;
    case SDL_SCANCODE_KP_ENTER: return ImGuiKey_KeypadEnter;
    case SDL_SCANCODE_SPACE: return ImGuiKey_Space;
    case SDL_SCANCODE_TAB: return ImGuiKey_Tab;
    case SDL_SCANCODE_BACKSPACE: return ImGuiKey_Backspace;
    case SDL_SCANCODE_DELETE: return ImGuiKey_Delete;
    case SDL_SCANCODE_HOME: return ImGuiKey_Home;
    case SDL_SCANCODE_END: return ImGuiKey_End;
    case SDL_SCANCODE_PAGEUP: return ImGuiKey_PageUp;
    case SDL_SCANCODE_PAGEDOWN: return ImGuiKey_PageDown;
    case SDL_SCANCODE_LSHIFT: return ImGuiKey_LeftShift;
    case SDL_SCANCODE_RSHIFT: return ImGuiKey_RightShift;
    case SDL_SCANCODE_LCTRL: return ImGuiKey_LeftCtrl;
    case SDL_SCANCODE_RCTRL: return ImGuiKey_RightCtrl;
    case SDL_SCANCODE_LGUI: return ImGuiKey_LeftSuper;
    case SDL_SCANCODE_RGUI: return ImGuiKey_RightSuper;
    case SDL_SCANCODE_A: return ImGuiKey_A;
    case SDL_SCANCODE_C: return ImGuiKey_C;
    case SDL_SCANCODE_V: return ImGuiKey_V;
    case SDL_SCANCODE_X: return ImGuiKey_X;
    case SDL_SCANCODE_Z: return ImGuiKey_Z;
    case SDL_SCANCODE_Q: return ImGuiKey_Q;  // previous tab
    case SDL_SCANCODE_E: return ImGuiKey_E;  // next tab
    default: return ImGuiKey_None;
    }
}

// A confirms, B goes back: the face buttons as the Face buttons setting has them (bind_face_label; by default the
// controller's own labels - bottom / right on an Xbox or PlayStation controller, right / bottom on a Switch one).
// Y isn't ImGui's GamepadFaceLeft: that's ImGui's window-switching key (NavGamepadMenu), which it reads whoever owns
// it - a press armed its menu-layer toggle, and the next keyboard key then failed an assert in NavUpdateWindowing
// (IsKeyDown(ImGuiKey_None)): Y in the menu and then a key on the keyboard ended the game. R3, which ImGui's navigation
// doesn't use, stands for it (the Mods tab reads it).
static ImGuiKey key_from_pad(SDL_JoystickID which, Uint8 b) {
    extern void menu_note_pad(SDL_JoystickID which);
    menu_note_pad(which);
    switch (bind_face_label(which, b)) {
    case BIND_A: return ImGuiKey_GamepadFaceDown;   // activate
    case BIND_B: return ImGuiKey_GamepadFaceRight;  // cancel / back
    case BIND_X: return ImGuiKey_GamepadFaceUp;
    case BIND_Y: return ImGuiKey_GamepadR3;
    default: break;
    }
    switch (b) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return ImGuiKey_GamepadDpadUp;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return ImGuiKey_GamepadDpadDown;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return ImGuiKey_GamepadDpadLeft;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return ImGuiKey_GamepadDpadRight;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return ImGuiKey_GamepadL1;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return ImGuiKey_GamepadR1;
    case SDL_GAMEPAD_BUTTON_START: return ImGuiKey_GamepadStart;
    case SDL_GAMEPAD_BUTTON_BACK: return ImGuiKey_GamepadBack;
    default: return ImGuiKey_None;
    }
}

// ---- software keyboard (runtime/hle/swkbd.c: the game's name entry etc.) --------------------------------------
// The game thread waits in menu_keyboard_run (re-presenting the last frame); this dialog takes the text: typed
// directly when the player last used a keyboard, an on-screen keyboard (d-pad + A, B deletes, Start / + OK) when
// they last used a controller.
static std::atomic<int> g_kbd{0};  // 1 open, 2 confirmed, 3 cancelled
static std::atomic<bool> g_last_pad{false};
static std::atomic<SDL_JoystickID> g_last_pad_id{0};  // (the controller used last: menu_face_name)
void menu_note_pad(SDL_JoystickID which) { g_last_pad_id = which; }
static char g_kbd_text[96];
static int g_kbd_max = 8;
static bool capturing() { return g_open.load() || g_kbd.load() == 1; }
// The game gets no input while this is true (runtime/hle/input.c): menu or name entry up.
extern "C" bool menu_input_captured(void) { return capturing(); }
extern "C" float vk_stereo_x(float x, float *shape);  // runtime/nvn/vulkan/device.c

// The keyboard's menu keys (Controls: Menus: accept / back - Space and Left Alt by default) in ImGui's terms, here and
// on the start screen (launcher.mm): accept as Space (activates), back as Escape. A modifier as back (Left Alt) acts as
// it's let go by itself, so Alt+Tab / Alt+Enter aren't also back (and ImGui never sees it: Alt alone would move its
// cursor to a window's menu layer). True: the event is taken - emit got what it means.
bool menu_key_event(const SDL_Event *e, void (*emit)(ImGuiKey key, bool down, void *ctx), void *ctx) {
    static bool back_pending;
    if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN) back_pending = false;
    if (e->type != SDL_EVENT_KEY_DOWN && e->type != SDL_EVENT_KEY_UP) return false;
    int sc = e->key.scancode, acc = g_bind_key[BIND_MENU_ACCEPT], back = g_bind_key[BIND_MENU_BACK];
    bool down = e->type == SDL_EVENT_KEY_DOWN;
    if (down && !e->key.repeat && sc != back) back_pending = false;
    if (back > 0 && sc == back) {
        if (sc >= SDL_SCANCODE_LCTRL && sc <= SDL_SCANCODE_RGUI) {
            if (down && !e->key.repeat) back_pending = true;
            else if (!down && back_pending) back_pending = false, emit(ImGuiKey_Escape, true, ctx), emit(ImGuiKey_Escape, false, ctx);
            return true;
        }
        if (sc == SDL_SCANCODE_ESCAPE) return false;  // (Escape itself: as it is)
        emit(ImGuiKey_Escape, down, ctx);
        return true;
    }
    if (acc > 0 && sc == acc && sc != SDL_SCANCODE_SPACE) {
        emit(ImGuiKey_Space, down, ctx);
        return true;
    }
    return false;
}
static void overlay_key(ImGuiKey k, bool down, void *) {
    QEvent q = {};
    q.kind = QEvent::KEY, q.key = k, q.down = down;
    push(q);
}

bool menu_handle_event(const SDL_Event *e) {
    static bool back_down, start_down, ls_down, rs_down, z_down;
    if (g_open.load() && bind_capture_event(e)) return true;  // Controls tab waiting for a new binding: it takes the press
    if (e->type == SDL_EVENT_KEY_DOWN) g_last_pad = false;
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) g_last_pad = true;
    if (g_kbd.load() == 1 && e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat) {  // Enter confirms, Esc cancels
        if (e->key.scancode == SDL_SCANCODE_RETURN || e->key.scancode == SDL_SCANCODE_KP_ENTER) { g_kbd = 2; return true; }
        if (e->key.scancode == SDL_SCANCODE_ESCAPE) { g_kbd = 3; return true; }
    }
    if (g_kbd.load() == 1 && e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e->gbutton.button == SDL_GAMEPAD_BUTTON_START) {
        g_kbd = 2;
        return true;
    }
    // typing (a text field, the on-screen keyboard, the name entry): keys are text, not menu shortcuts
    bool typing = g_kbd.load() == 1 || (g_open.load() && g_text_busy.load());
    if (g_open.load() && !typing && menu_key_event(e, overlay_key, NULL)) return true;  // (the menu keys as bound)
    switch (e->type) {
    case SDL_EVENT_KEY_DOWN:
        // F1 only: Esc is the game's pause menu, as in a PC shooter (runtime/hle/bindings.c; it also closes this menu,
        // below)
        if (!e->key.repeat && e->key.scancode == SDL_SCANCODE_F1) {
            if (!typing) {
                LOG("[menu] %s by key %s\n", g_open.load() ? "closed" : "opened", SDL_GetScancodeName(e->key.scancode));
                set_open(!g_open.load());  // (Esc with the menu open goes to ImGui below: it cancels a field)
            }
            return true;
        }
        if (!e->key.repeat && e->key.scancode == SDL_SCANCODE_F5) {  // Save here (runtime/hle/saveanywhere.c)
            if (!typing) save_here_request();
            return true;
        }
        if (!e->key.repeat && (e->key.scancode == SDL_SCANCODE_F11 ||
                               (e->key.scancode == SDL_SCANCODE_RETURN && (e->key.mod & (SDL_KMOD_ALT | SDL_KMOD_GUI))) ||
                               (e->key.scancode == SDL_SCANCODE_F && (e->key.mod & SDL_KMOD_GUI) && (e->key.mod & SDL_KMOD_CTRL)))) {
            g_settings.fullscreen = !window_fullscreen();
            g_session_fullscreen = -1;
            g_want_fullscreen_apply.store(true);
            settings_save();
            return true;
        }
        /* fallthrough */
    case SDL_EVENT_KEY_UP: {
        if (!capturing()) return false;
        bool down = e->type == SDL_EVENT_KEY_DOWN;
        if (down && e->key.scancode == SDL_SCANCODE_ESCAPE) {  // Esc: back out of popups, else close
            QEvent q = {};
            q.kind = QEvent::KEY; q.key = ImGuiKey_Escape; q.down = true; push(q);
            q.down = false; push(q);
            return true;
        }
        ImGuiKey k = key_from_scancode(e->key.scancode);
        if (k != ImGuiKey_None) { QEvent q = {}; q.kind = QEvent::KEY; q.key = k; q.down = down; push(q); }
        // (and the modifier: ImGui's io.KeyCtrl / KeyShift come from these, not from the keys - the Mods tab's
        // Ctrl+Up / Down, shift-selecting in a text field)
        ImGuiKey mod = k == ImGuiKey_LeftCtrl || k == ImGuiKey_RightCtrl ? ImGuiMod_Ctrl
                     : k == ImGuiKey_LeftShift || k == ImGuiKey_RightShift ? ImGuiMod_Shift : ImGuiKey_None;
        if (mod != ImGuiKey_None) { QEvent q = {}; q.kind = QEvent::KEY; q.key = mod; q.down = down; push(q); }
        return true;
    }
    case SDL_EVENT_TEXT_INPUT:
        if (!capturing()) return false;
        { QEvent q = {}; q.kind = QEvent::TEXT; strlcpy(q.text, e->text.text, sizeof q.text); push(q); }
        return true;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN: case SDL_EVENT_GAMEPAD_BUTTON_UP: {
        bool down = e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
        if (e->gbutton.button == SDL_GAMEPAD_BUTTON_BACK) back_down = down;
        if (e->gbutton.button == SDL_GAMEPAD_BUTTON_START) start_down = down;
        if (e->gbutton.button == SDL_GAMEPAD_BUTTON_LEFT_STICK) ls_down = down;
        if (e->gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_STICK) rs_down = down;
        if (e->gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) z_down = down;
        // (Steam keeps the Guide button for its own overlay: both stick presses together are the chord players try; a
        // GameCube controller has neither those nor Back: Start + Z with the GameCube layout on)
        bool chord = (back_down && start_down) || (ls_down && rs_down) || (bind_gamecube_active() && start_down && z_down);
        if (down && !typing && (chord || e->gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE)) {
            LOG("[menu] %s by controller %s\n", g_open.load() ? "closed" : "opened",
                e->gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE ? "Guide" : ls_down && rs_down ? "L3+R3" :
                back_down && start_down ? "Minus+Plus" : "Start+Z");
            set_open(!g_open.load());
            return true;
        }
        if (!capturing()) return false;
        ImGuiKey k = key_from_pad(e->gbutton.which, e->gbutton.button);
        if (k != ImGuiKey_None) { QEvent q = {}; q.kind = QEvent::KEY; q.key = k; q.down = down; push(q); }
        return true;
    }
    case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
        if (!capturing()) return false;
        float v = e->gaxis.value / 32767.0f;
        QEvent q = {};
        q.kind = QEvent::ANALOG;
        switch (e->gaxis.axis) {
        case SDL_GAMEPAD_AXIS_LEFTX:
            q.key = ImGuiKey_GamepadLStickLeft; q.value = v < -0.3f ? -v : 0; push(q);
            q.key = ImGuiKey_GamepadLStickRight; q.value = v > 0.3f ? v : 0; push(q);
            break;
        case SDL_GAMEPAD_AXIS_LEFTY:
            q.key = ImGuiKey_GamepadLStickUp; q.value = v < -0.3f ? -v : 0; push(q);
            q.key = ImGuiKey_GamepadLStickDown; q.value = v > 0.3f ? v : 0; push(q);
            break;
        case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: q.key = ImGuiKey_GamepadL2; q.value = v; push(q); break;
        case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: q.key = ImGuiKey_GamepadR2; q.value = v; push(q); break;
        default: break;
        }
        return true;
    }
    case SDL_EVENT_MOUSE_MOTION:
        if (!capturing()) return false;
        {
            QEvent q = {};
            int ww = 0, wh = 0;
            q.kind = QEvent::MOUSE_POS; q.x = e->motion.x; q.y = e->motion.y * g_pixel_density;
            if (SDL_GetWindowSize(SDL_GetWindowFromID(e->motion.windowID), &ww, &wh) && ww > 0) {  // (stereoscopic 3D: in either eye's)
                float shape;
                q.x = vk_stereo_x(q.x / ww, &shape) * ww;
                q.x *= shape;
            }
            q.x *= g_pixel_density;
            push(q);
        }
        return true;
    case SDL_EVENT_MOUSE_BUTTON_DOWN: case SDL_EVENT_MOUSE_BUTTON_UP:
        if (!capturing()) return false;
        {
            QEvent q = {};
            q.kind = QEvent::MOUSE_BUTTON;
            q.button = e->button.button == SDL_BUTTON_LEFT ? 0 : e->button.button == SDL_BUTTON_RIGHT ? 1 : 2;
            q.down = e->type == SDL_EVENT_MOUSE_BUTTON_DOWN;
            push(q);
        }
        return true;
    case SDL_EVENT_MOUSE_WHEEL:
        if (!capturing()) return false;
        { QEvent q = {}; q.kind = QEvent::WHEEL; q.x = e->wheel.x; q.y = e->wheel.y; push(q); }
        return true;
    default:
        return false;
    }
}

void menu_apply_window_requests(void *win) {
    SDL_Window *w = (SDL_Window *)win;
    g_pixel_density = SDL_GetWindowPixelDensity(w);
    costumes_window_requests(win);  // (Costumes: "Add a disc image or .nup")
    static bool text_input;
    bool want_text = capturing();
    if (want_text != text_input) {
        if (want_text) SDL_StartTextInput(w);
        else SDL_StopTextInput(w);
        text_input = want_text;
    }
    static bool first = true;
    if (first || g_want_fullscreen_apply.exchange(false)) {
        if (first) {
            const char *mode = getenv("RECOMPLAUNCHER_MODE");
            if (mode && !strcmp(mode, "bigpicture")) g_session_fullscreen = 1;
        }
        first = false;
        SDL_SetWindowFullscreen(w, window_fullscreen());
    }
}

// ------------------------------------------------------------------ render thread
static bool g_inited;
static ImGuiContext *g_ctx;  // ours: the start screen (back to it after a reboot) has its own context
static ImFont *g_font, *g_font_big;
static ImFont *g_menu_font, *g_menu_font_big;  // the menu window (Deface over Baloo 2); the rest keeps g_font
static int g_tab, g_tab_request = -2;  // (-2: no request; -1 is the Prelaunch tab)
static int g_focus_tab = -99;  // put the nav cursor on this tab next frame (-100: the selected one; -99: none)
static int g_focus_frames;

// The start screen's Settings opening: the controller's cursor starts on the first tab the first time in a session,
// later on the tab that's selected
void menu_tabs_focus(bool first_tab) { g_focus_tab = first_tab ? -1 : -100, g_focus_frames = 0; }
int g_tab_request_ext = -1;

static void style_init(void) {
    ImGuiStyle &s = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    s.WindowRounding = 0; s.FrameRounding = 2; s.GrabRounding = 2; s.TabRounding = 0; s.ChildRounding = 0;
    s.WindowPadding = ImVec2(28, 24); s.FramePadding = ImVec2(14, 8); s.ItemSpacing = ImVec2(14, 12);
    s.WindowBorderSize = 0; s.ScrollbarSize = 18; s.ScrollbarRounding = 2;
    theme::apply(s);
    // the game's pause screens (theme.h mp_*): ImGui's own widgets - the Controls page's sliders and check boxes,
    // buttons, fields - in their orange; the window, the tabs and the option rows are drawn (menu_render, tabs_body,
    // option_rows.mm)
    ImVec4 *c = s.Colors;
    c[ImGuiCol_WindowBg] = theme::mp_bg;  // (the menu's own window: drawn, menu_render)
    c[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_PopupBg] = ImVec4(0.03f, 0.025f, 0.02f, 0.98f);
    c[ImGuiCol_Text] = theme::mp_text;
    c[ImGuiCol_TextDisabled] = ImVec4(0.55f, 0.45f, 0.36f, 1);
    c[ImGuiCol_FrameBg] = c[ImGuiCol_Button] = c[ImGuiCol_Header] = theme::mp_fill;
    c[ImGuiCol_FrameBgHovered] = c[ImGuiCol_ButtonHovered] = c[ImGuiCol_HeaderHovered] = theme::mp_fill_hot;
    c[ImGuiCol_FrameBgActive] = c[ImGuiCol_ButtonActive] = c[ImGuiCol_HeaderActive] = ImVec4(0.75f, 0.32f, 0.08f, 0.95f);
    c[ImGuiCol_CheckMark] = theme::mp_bright;
    c[ImGuiCol_SliderGrab] = theme::mp_line;
    c[ImGuiCol_SliderGrabActive] = theme::mp_bright;
    c[ImGuiCol_NavCursor] = theme::mp_bright;
    c[ImGuiCol_Separator] = ImVec4(theme::mp_line.x, theme::mp_line.y, theme::mp_line.z, 0.45f);
    c[ImGuiCol_Border] = ImVec4(theme::mp_line.x, theme::mp_line.y, theme::mp_line.z, 0.55f);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0.25f);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(0.45f, 0.18f, 0.05f, 0.9f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.70f, 0.30f, 0.08f, 1);
    c[ImGuiCol_ScrollbarGrabActive] = theme::mp_line;
    c[ImGuiCol_TableHeaderBg] = theme::mp_fill;
    // (tabs_body draws the tabs' shapes under ImGui's labels)
    c[ImGuiCol_Tab] = c[ImGuiCol_TabHovered] = c[ImGuiCol_TabSelected] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_TabDimmed] = c[ImGuiCol_TabDimmedSelected] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_TabSelectedOverline] = c[ImGuiCol_TabDimmedSelectedOverline] = ImVec4(0, 0, 0, 0);
}


// ---- The menu in the game's own font
// Metroid Prime Remastered draws all its text - the HUD, scans, the pause screens - in Deface, from the player's own
// game files (runtime/game_art.h: FONT_DefaceRTXT5 in romfs/Preload/MPR1/GuiSysMP1.pak, Latin with its accents; the
// start screen's FONT_DefaceTBSM if that one isn't there), a signed distance field. Its glyphs are drawn at the menu's
// two sizes as the start screen draws its buttons' (runtime/ui/launcher.mm: sampled bilinear, the 0.5 outline
// anti-aliased over about a pixel) and put into Baloo 2's fonts in place of their own. Baloo 2 stays for what Deface
// hasn't got - and for its empty boxes (a few accented capitals: one box drawn many times) - and for the whole menu
// while the game files aren't there (the start screen before setup). The start screen's own text the same
// (launcher.mm). LARECOMP_MENU_FONT / LARECOMP_LAUNCHER_FONT (tests): that font file only.
static const uint8_t k_deface_rtxt[16] = {0xd2, 0x55, 0x28, 0xa8, 0x7a, 0x27, 0xfe, 0x4f,
                                          0x89, 0xe8, 0xfb, 0x34, 0xec, 0xce, 0x42, 0xe6};  // FONT_DefaceRTXT5
static const uint8_t k_deface_tbsm[16] = {0xca, 0xb5, 0x3b, 0x04, 0xa7, 0x9f, 0x21, 0x49,
                                          0x93, 0x09, 0x75, 0x93, 0x7f, 0xd2, 0x38, 0xd5};  // FONT_DefaceTBSM
#define DEFACE_CAP 0.52f  // (the capitals' height, a share of the menu font's size)

struct DefaceGlyph { uint32_t cp; int w, h; float ox, oy, adv; std::vector<uint8_t> a; };

// the glyphs of `font` at scale s (its pixels to the screen's), placed for a font whose ascent is `ascent`
static void deface_glyphs(const GameFont &font, float s, float ascent, std::vector<DefaceGlyph> &out) {
    int pw = font.page.w, ph = font.page.h;
    auto field = [&](const GameGlyph &g, float x, float y) {
        x = fminf(fmaxf(x, g.x0), g.x1 - 1), y = fminf(fmaxf(y, g.y0), g.y1 - 1);
        int ix = (int)x, iy = (int)y, ix1 = ix + 1 < pw ? ix + 1 : ix, iy1 = iy + 1 < ph ? iy + 1 : iy;
        float fx = x - ix, fy = y - iy;
        auto at = [&](int X, int Y) { return (float)font.page.rgba[((size_t)Y * pw + X) * 4]; };
        float top = at(ix, iy) + (at(ix1, iy) - at(ix, iy)) * fx, bot = at(ix, iy1) + (at(ix1, iy1) - at(ix, iy1)) * fx;
        return top + (bot - top) * fy;
    };
    auto smooth = [](float a, float b, float v) {
        float t = fminf(fmaxf((v - a) / (b - a), 0.0f), 1.0f);
        return t * t * (3 - 2 * t);
    };
    const float k = 0.75f * 52 / s;  // (the field falls about 52 a pixel of its page)
    const int pad = 1;
    for (int i = 0; i < font.n; i++) {
        const GameGlyph &g = font.g[i];
        if (g.cp < 32 || g.cp > 0xFFFF) continue;
        DefaceGlyph d{g.cp, 1, 1, 0, 0, roundf(g.advance * s), {}};
        if (g.w < 1 || g.h < 1) { d.a.assign(1, 0); out.push_back(std::move(d)); continue; }  // (the space)
        int w = (int)ceilf(g.w * s), h = (int)ceilf(g.h * s);
        d.w = w + 2 * pad, d.h = h + 2 * pad;
        d.ox = roundf(g.left * s) - pad, d.oy = roundf(ascent) - roundf(g.top * s) - pad;
        d.a.assign((size_t)d.w * d.h, 0);
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                float v = field(g, g.x0 + (x + 0.5f) / s - 0.5f, g.y0 + (y + 0.5f) / s - 0.5f);
                d.a[(size_t)(y + pad) * d.w + x + pad] = (uint8_t)(smooth(128 - k, 128 + k, v) * 255 + 0.5f);
            }
        out.push_back(std::move(d));
    }
    // the empty boxes: one picture for many letters
    auto key = [](const DefaceGlyph &d) {
        uint64_t h = 1469598103934665603ull ^ (uint64_t)d.w << 32 ^ (uint64_t)d.h;
        for (uint8_t b : d.a) h = (h ^ b) * 1099511628211ull;
        return h;
    };
    std::vector<uint64_t> keys;
    for (const DefaceGlyph &d : out) keys.push_back(key(d));
    std::vector<DefaceGlyph> kept;
    for (size_t i = 0; i < out.size(); i++) {
        int same = 0;
        for (size_t j = 0; j < out.size(); j++) same += keys[j] == keys[i];
        if (same < 3 || out[i].w == 1) kept.push_back(std::move(out[i]));
    }
    out.swap(kept);
}

extern "C" const char *g_romfs_dir;  // runtime/main.c: the game's romfs (before it's set up: the data root's)

// these fonts (Baloo 2's, already in io's atlas) get Deface's glyphs; `who` names them in the log. The atlas is built
// here (twice): call before the backend's first frame makes its texture. False: the game's font isn't there.
bool menu_deface_fonts(ImGuiIO &io, ImFont *const *fonts, int nfonts, const char *who) {
    std::string romfs = g_romfs_dir && *g_romfs_dir ? g_romfs_dir : "extracted/romfs";  // (the data root's)
    GameFont font = {};
    const char *which = "FONT_DefaceRTXT5";
    GamePak *p = game_pak_open((romfs + "/Preload/MPR1/GuiSysMP1.pak").c_str());
    bool ok = p && game_pak_font(p, k_deface_rtxt, &font);
    game_pak_close(p);
    if (!ok) {
        which = "FONT_DefaceTBSM";
        p = game_pak_open((romfs + "/Preload/MPRT/PreloadFrontEndMPT.pak").c_str());
        ok = p && game_pak_font(p, k_deface_tbsm, &font);
        game_pak_close(p);
    }
    if (!ok) { LOG("[font] %s: Baloo 2 (the game's Deface isn't in its files yet)\n", who); return false; }
    float cap = 30;  // (Deface's H, in its own pixels)
    for (int i = 0; i < font.n; i++) if (font.g[i].cp == 'H' && font.g[i].h > 0) cap = font.g[i].h;
    io.Fonts->Build();  // (Baloo 2's ascent at each size: where the glyphs sit)
    struct Pending { int rect; DefaceGlyph g; };
    std::vector<Pending> pending;
    int skipped = 0;
    for (int fi = 0; fi < nfonts; fi++) {
        ImFont *f = fonts[fi];
        std::vector<DefaceGlyph> gs;
        deface_glyphs(font, f->FontSize * DEFACE_CAP / cap, f->Ascent, gs);
        skipped = font.n - (int)gs.size();
        for (DefaceGlyph &d : gs) {
            int r = io.Fonts->AddCustomRectFontGlyph(f, (ImWchar)d.cp, d.w, d.h, d.adv, ImVec2(d.ox, d.oy));
            pending.push_back({r, std::move(d)});
        }
    }
    io.Fonts->Build();  // (Baloo 2 again, Deface's glyphs over its own)
    unsigned char *px = NULL;
    int tw = 0, th = 0;
    io.Fonts->GetTexDataAsAlpha8(&px, &tw, &th);
    for (const Pending &q : pending) {
        const ImFontAtlasCustomRect *r = io.Fonts->GetCustomRectByIndex(q.rect);
        if (!px || !r || !r->IsPacked()) continue;
        for (int y = 0; y < q.g.h; y++) memcpy(px + (size_t)(r->Y + y) * tw + r->X, &q.g.a[(size_t)y * q.g.w], q.g.w);
    }
    LOG("[font] %s: the game's Deface (%s, %d glyphs; %d left to Baloo 2)\n", who, which, font.n - skipped, skipped);
    game_font_free(&font);
    return true;
}

static void init(void) {
    IMGUI_CHECKVERSION();
    g_ctx = ImGui::CreateContext();
    ImGui::SetCurrentContext(g_ctx);
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    io.IniFilename = NULL;
    ImFontConfig cfg;
    cfg.OversampleH = 2;
    const char *paths[] = {"/System/Library/Fonts/Avenir Next.ttc", "/System/Library/Fonts/Helvetica.ttc",
                           "C:/Windows/Fonts/segoeui.ttf", "/system/fonts/Roboto-Regular.ttf",  // (Android)
                           "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
                           "/usr/share/fonts/TTF/DejaVuSans.ttf", "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf"};
    for (const char *p : paths) {
        if (FILE *f = fopen(p, "rb")) fclose(f);  // a missing file is an assertion in ImGui, not a NULL return
        else continue;
        if (!g_font) g_font = io.Fonts->AddFontFromFileTTF(p, 34, &cfg);
        if (g_font && !g_font_big) { ImFontConfig b = cfg; b.FontNo = 0; g_font_big = io.Fonts->AddFontFromFileTTF(p, 56, &b); }
    }
    // the menu window itself: Baloo 2 SemiBold, as on the start screen (shipped, OFL), at its Settings window's sizes; the
    // FPS counter, overlays and on-screen keyboard keep the fonts above
    char baloo[1024];
    if (const char *f = getenv("LARECOMP_MENU_FONT")) strlcpy(baloo, f, sizeof baloo);  // (test) another weight / face
    if (getenv("LARECOMP_MENU_FONT") || rt_resource("Baloo2-SemiBold.ttf", "third_party/fonts/Baloo2/Baloo2-SemiBold.ttf", baloo, sizeof baloo)) {
        g_menu_font = io.Fonts->AddFontFromFileTTF(baloo, 39, &cfg);
        g_menu_font_big = io.Fonts->AddFontFromFileTTF(baloo, 72, &cfg);
    }
    if (!g_font) g_font = io.Fonts->AddFontDefault();
    if (!g_font_big) g_font_big = g_font;
    if (!g_menu_font || !g_menu_font_big) g_menu_font = g_font, g_menu_font_big = g_font_big;
    if (!getenv("LARECOMP_MENU_FONT") && g_menu_font != g_font) {
        ImFont *mine[] = {g_menu_font, g_menu_font_big};
        menu_deface_fonts(io, mine, 2, "menu");
    }
    style_init();
    vk_imgui_backend_init();
    g_inited = true;
}

static void drain_events(ImGuiIO &io) {
    pthread_mutex_lock(&q_lock);
    std::vector<QEvent> ev;
    ev.swap(q_events);
    pthread_mutex_unlock(&q_lock);
    for (const QEvent &q : ev) {
        switch (q.kind) {
        case QEvent::KEY: io.AddKeyEvent(q.key, q.down); break;
        case QEvent::ANALOG: io.AddKeyAnalogEvent(q.key, q.value > 0.1f, q.value); break;
        case QEvent::MOUSE_POS: io.AddMousePosEvent(q.x, q.y); break;
        case QEvent::MOUSE_BUTTON: io.AddMouseButtonEvent(q.button, q.down); break;
        case QEvent::WHEEL: io.AddMouseWheelEvent(q.x, q.y); break;
        case QEvent::TEXT: io.AddInputCharactersUTF8(q.text); break;
        }
    }
}

// Section header in the big font.
static void header(const char *t) {
    ImGui::PushFont(g_font_big);
    ImGui::TextColored(theme::heading, "%s", t);
    ImGui::PopFont();
    ImGui::Separator();
    ImGui::Spacing();
}

static void hint(const char *t) {
    ImGui::PushTextWrapPos(0);
    ImGui::TextDisabled("%s", t);
    ImGui::PopTextWrapPos();
}

extern "C" double output_scale_dynamic_factor(void);
extern "C" void vk_shader_record_counts(int *programs, int *pipelines);  // runtime/nvn/vulkan/exec.c
extern "C" int texmods_count(void);                                      // runtime/nvn/vulkan/texmods.c
extern "C" const char *texmods_folder(void);
extern "C" int vk_hdr_status(void);  // runtime/nvn/vulkan/hdr.c: 0 no HDR display, 1 available, 2 on now
extern "C" const char *vk_api_status(void);  // runtime/nvn/vulkan/device.c: the graphics API in use
extern "C" float vk_hdr_ui_nits(void);  // (the same: HUD brightness in nits)
extern "C" void renderer_frame_times(float out[3]);  // runtime/nvn/vulkan/exec.c (Vulkan only)
extern "C" void output_scale_render_size(double *w, double *h);
extern "C" uint64_t g_heap_max;  // runtime/kernel.c: the game's largest heap this run

extern "C" double game_display_rate(void);  // runtime/hle/game.c: the display's refresh rate (0: not known)

// Display: the window, the frame rate, wide screens and HDR (Graphics: how the game image is rendered and scaled)
static void tab_display(void) {
    float scale = ImGui::GetFontSize() / 34;
    opt_begin("##video", scale);
    opt_section("Screen");
    bool fs = window_fullscreen();
    if (opt_toggle("Fullscreen", &fs, false, "Fills the screen. Also: F11, Alt+Enter or Cmd+Ctrl+F.")) {
        g_settings.fullscreen = fs;
        g_session_fullscreen = -1;
        g_want_fullscreen_apply.store(true);
    }
    // (runtime/nvn/vulkan/device.c present_mode; the swapchain is remade on a change)
    opt_toggle("V-Sync", &g_settings.vsync, true,
               "On: no tearing - the screen only ever shows whole frames.\n\nOff: each frame goes to the screen "
               "the moment it's done - a little less input lag, but tearing (a line across the image where two "
               "frames meet).");
    {
        static char match[40];
        double hz = game_display_rate();
        if (hz > 1) snprintf(match, sizeof match, "Match display (%.0f)", hz);
        else snprintf(match, sizeof match, "Match display");
        static const char *const rates[] = {match, "30", "60 (original)", "90", "120", "144", "240"};
        static const int values[] = {FRAME_RATE_DISPLAY, 30, 60, 90, 120, 144, 240};
        int i = 2;
        for (int k = 0; k < 7; k++) if (g_settings.frame_rate == values[k]) i = k;
        if (opt_choice("Frame rate", &i, rates, 7, 2,
                       "Frames per second; the game's speed is the same at every one.\n\nMatch display: as many as your "
                       "monitor or TV shows, whatever its refresh rate, and it follows when that changes. If your machine "
                       "doesn't get that far, each frame moves the game on by exactly the time it took - ideal for G-Sync, "
                       "FreeSync and VRR screens.\n\n60 is the game's own rate. The higher ones fix the rate: pick one your "
                       "screen's refresh rate is a multiple of (with V-Sync on, 90 on a 60 or 144 Hz screen judders). 30: for "
                       "slower machines and the Steam Deck - a steady 30.\n\nWhen "
                       "your machine can't keep up, the game still runs at full speed (down to 20 fps), only less "
                       "smoothly.", false))
            g_settings.frame_rate = values[i];
    }
    opt_toggle("Show FPS", &g_settings.show_fps, false,
               "Shows the frame rate in the top right corner, and below it what each frame takes, in milliseconds: "
               "GAME the game's world update, RENDER the game's drawing and PrimeRecomp's translation of it (the "
               "CPU), GPU the graphics card's work. The largest is what holds the frame rate back - a frame at 60 "
               "fps has 16.7 ms.");
    // (runtime/nvn/vulkan/exec.c vk_present_draw: applied as the picture goes to the window, this menu left out)
    opt_slider("Gamma", &g_settings.gamma, GAMMA_MIN, GAMMA_MAX, 0.05f, 1.0f, "%.2f",
               "Brightens (above 1.00) or darkens (below) the picture's dark and middle tones, while black stays "
               "black and white stays white: for a dark room, a dim screen, or places too dark to see your way "
               "in. 1.00 is the game's own look. The HUD changes with the picture; this menu doesn't.\n\nWith HDR "
               "on it changes everything up to paper white, and the highlights above it keep their brightness.");
    opt_section("Screen shape");
    {   // (runtime/hle/game.c widescreen_allowed / wide_frame; the renderers' output_scale reshape)
        const char *aspects[] = {"Unlocked", "Original 16:9"};
        opt_choice("Aspect ratio", &g_settings.aspect, aspects, 2, ASPECT_UNLOCKED,
                   "Unlocked: the game fills the screen instead of leaving black bars. Wider than 16:9 - an ultrawide "
                   "screen, 21:9 or 32:9 - it shows more of the world to the sides; taller - 16:10 (the Steam Deck), "
                   "3:2, 4:3 - more above and below. The HUD keeps its shape (HUD position: where its outer pieces go), "
                   "the pause screens stay in the middle 16:9 (Pause screen), and the title screen and the movies stay "
                   "16:9. Original 16:9: the game's own framing, with bars.");
    }
    bool narrow = g_settings.aspect == ASPECT_ORIGINAL;  // (HUD position and Pause screen: not on a 16:9 picture)
    static const char *const unused16 = "\n\nNot used at Original 16:9: everything is drawn as the game draws it.";
    {   // (runtime/nvn/vulkan/exec.c hud_side)
        const char *places[] = {"Screen edges", "21:9", "Middle 16:9"};
        char d[700];
        snprintf(d, sizeof d,
                 "On a screen of another shape than 16:9, with the aspect ratio unlocked: where the HUD's outer pieces "
                 "go - the radar, map, visor and beam icons, missile count and the frames around them. Screen edges: "
                 "out to the sides of a wider screen, the top and bottom of a taller one (16:10, 4:3). 21:9: as far as "
                 "a 21:9 screen's edges - on a 32:9 screen, nearer the middle. Middle 16:9: where the game puts them, "
                 "in the middle of the screen.%s", narrow ? unused16 : "");
        if (narrow) opt_disable_next();
        opt_choice("HUD position", &g_settings.hud, places, 3, HUD_EDGES, d);
    }
    {   // (runtime/nvn/vulkan/exec.c pause_fill)
        const char *fits[] = {"Stretched", "Middle 16:9"};
        char d[600];
        snprintf(d, sizeof d,
                 "On a screen of another shape than 16:9, with the aspect ratio unlocked: the map and the pause menu "
                 "(inventory, log book, options). Middle 16:9: as the game draws them, in the middle of the screen, "
                 "with the world dimmed around them. Stretched: stretched to the screen's edges - on a 32:9 screen, "
                 "twice as wide.%s",
                 narrow ? unused16 : "");
        if (narrow) opt_disable_next();
        opt_choice("Pause screen", &g_settings.pause, fits, 2, PAUSE_MIDDLE, d);
    }
    opt_section("Stereoscopic 3D");
    {   // (runtime/nvn/vulkan/exec.c sv)
        const char *modes[] = {"Off", "Side by side, half width", "Side by side, full width"};
        opt_choice("Stereoscopic 3D", &g_settings.stereo, modes, 3, STEREO_OFF,
                   "The world in 3D: a picture drawn for each eye, side by side. Half width: each squeezed into half the "
                   "screen, as 3D TVs and projectors take it (in their side-by-side 3D mode) - play in fullscreen. Full "
                   "width: each at its own shape in half the window, for VR headsets that show the desktop or a window in "
                   "side-by-side 3D, and for a window twice as wide as one eye's picture.\n\nThe HUD, the helmet, the menus "
                   "and the pause screens are at the screen's depth. Every frame is drawn twice: about half the frame rate "
                   "where the graphics card or the processor holds it back. DLSS and FSR 3 / 4 aren't used with it.");
        if (!g_settings.stereo) opt_disable_next();
        opt_int("3D depth", &g_settings.stereo_depth, STEREO_DEPTH_MIN, STEREO_DEPTH_MAX, 10, 100, "%d%%",
                "How deep the world is: 100% is the distance between a person's eyes. Lower it if it strains your eyes.");
        if (!g_settings.stereo) opt_disable_next();
        opt_slider("Screen distance", &g_settings.stereo_screen, STEREO_SCREEN_MIN, STEREO_SCREEN_MAX, 0.25f, 2.5f, "%.2f m",
                   "What's this far from Samus is seen at the screen's own depth: nearer things come out of it, farther "
                   "ones are behind it. Raise it for a gentler picture with more coming out of the screen; lower it to push "
                   "everything back.");
        if (!g_settings.stereo) opt_disable_next();
        opt_toggle("Swap eyes", &g_settings.stereo_swap, false,
                   "The right eye's picture at the left: for a display that takes them the other way round, or for looking "
                   "at the two with your eyes crossed.");
    }
    opt_section("HDR");
    {   // (runtime/nvn/vulkan/hdr.c; device.c makes the swapchain again on a change)
        int st = vk_hdr_status();
        char d[900];
        snprintf(d, sizeof d,
                 "High dynamic range: the bright parts of the picture - the sun on the snow, lights, explosions, beam "
                 "shots, lava - go past the brightness of white menus, up to your display's peak, while the rest of "
                 "the picture looks as it always has. Needs an HDR display with HDR turned on in the system's display "
                 "settings (Windows: Settings > System > Display > Use HDR).\n\n%s",
                 st == 2 ? "On: the game goes to your display as HDR." :
                 st == 1 ? "Your display takes HDR." :
                 "Your display isn't taking HDR right now: turn on HDR in the system's display settings (it applies "
                 "at once).");
        if (st == 0 && !g_settings.hdr) opt_disable_next();
        opt_toggle("HDR", &g_settings.hdr, false, d);
        if (!g_settings.hdr) opt_disable_next();
        opt_int("Peak brightness", &g_settings.hdr_peak, HDR_PEAK_MIN, HDR_PEAK_MAX, 50, 1000, "%d nits",
                "The brightest your display gets, in nits (cd/m2): the game's brightest highlights are made to reach "
                "it and no further, so nothing clips. The Windows HDR Calibration app, or your display's "
                "specifications, tell what it is (often 600 to 1000 for a monitor, 1000 to 2000 for a TV).");
        if (!g_settings.hdr) opt_disable_next();
        opt_int("Paper white", &g_settings.hdr_paper, HDR_PAPER_MIN, HDR_PAPER_MAX, 10, 200, "%d nits",
                "How bright white is - the menus, the HUD, a white wall in daylight: everything up to the game's own "
                "white. 200 suits most rooms; more in a bright room, less in a dark one. The highlights go above it "
                "up to the peak brightness.");
        if (!g_settings.hdr) opt_disable_next();
        {   // (issue #92; hdr.c vk_hdr_ui_nits)
            char f[40];
            snprintf(f, sizeof f, "%%d%%%% (%d nits)", (int)lroundf(vk_hdr_ui_nits()));
            opt_int("HUD brightness", &g_settings.hdr_hud, HDR_HUD_MIN, HDR_HUD_MAX, 5, 100, f,
                    "How bright the HUD is next to the world, as a part of paper white: the visor's readouts, scan "
                    "text and the helmet, and the game's menus, map and this menu with them. Lower it when the HUD "
                    "looks too bright over a darker world (in a dark room especially), raise it to make it stand out. "
                    "The world keeps its brightness; at 100% the HUD is as bright as paper white.");
        }
        if (!g_settings.hdr) opt_disable_next();
        opt_int("Wide color", &g_settings.hdr_wide, 0, HDR_WIDE_MAX, 5, 0, "%d%%",
                "Makes the world's colors richer - lava, energy, plants, water, Phazon, the sky - out into the wider "
                "color range HDR displays have, past what an ordinary (SDR) screen can show (up to BT.2020 at 100%: "
                "your display shows as much of it as it can). The game has no colors of its own past the ordinary "
                "range: these are made from its colors, so Off keeps the game's look. The more colorful something "
                "is, the more it changes; grays stay gray, nothing gets brighter or darker, and the HUD, visors and "
                "menus keep their colors.",
                "Off");
    }
    opt_end();
}

// Graphics: how the game image is rendered (runtime/nvn/output_scale.c), scaled and sharpened on its way to the window
// (runtime/nvn/vulkan/exec.c post_process), the models' and textures' detail, and the renderer itself
static void tab_graphics(void) {
    float scale = ImGui::GetFontSize() / 34;
    opt_begin("##graphics", scale);
    opt_section("Resolution");
    // display order -> RES_* (the ini / enum order predates the menu order)
    // (Match display in the middle: left from it 75% / 50% / 25%, right the supersampled 150% / 200%, Dynamic, then the
    // fixed heights; user 2026-10-11 in LAS Recomp. MPR's own image is 1600 x 900, so LAS's "1x-4x" of 1080p became
    // heights: 4K asked for by the user 2026-10-23; 8K = 4K supersampled on a 4K screen)
    enum { RES_MATCH_AT = 3, NMODE = 7, NRES = NMODE + N_RES_LINES };
    static const char *res[NRES] = {"25%", "50%", "75%", "Match display", "150%", "200%", "Dynamic"};
    static const int res_mode[NMODE] = {RES_Q25, RES_Q50, RES_Q75, RES_MATCH, RES_Q150, RES_Q200, RES_DYNAMIC};
    for (int i = 0; i < N_RES_LINES; i++) res[NMODE + i] = g_res_names[i];
    {
        int ri = RES_MATCH_AT;
        for (int i = 0; i < NMODE; i++) if (res_mode[i] == g_settings.res_mode) ri = i;
        for (int i = 0; i < N_RES_LINES; i++)
            if (g_settings.res_mode == RES_FIXED && g_settings.res_lines == g_res_lines[i]) ri = NMODE + i;
        double rw, rh;
        output_scale_render_size(&rw, &rh);
        char d[900];
        int n = snprintf(d, sizeof d, "How sharp the 3D image is. Match display: your screen's own resolution (a 4K "
                                      "screen renders 4K). 150%% / 200%%: more than your screen, scaled down to it "
                                      "(supersampling: smoother edges and finer detail, for 2.25 or 4 times the GPU "
                                      "work). Dynamic: as sharp as your GPU keeps at full speed. 900p: the Switch's own. "
                                      "1080p-8K: that many lines, whatever the window (a screen taller than "
                                      "16:9 adds its extra ones). 75%% / 50%% / 25%%: a share of "
                                      "the display, for slower machines.\n\nRendering at %.0f x %.0f.", rw, rh);
        if (g_settings.res_mode == RES_DYNAMIC)
            snprintf(d + n, sizeof d - n, " Dynamic: %.0f%% of the display right now.", output_scale_dynamic_factor() * 100);
        if (opt_choice("Internal resolution", &ri, res, NRES, RES_MATCH_AT, d, false)) {
            if (ri < NMODE) g_settings.res_mode = res_mode[ri];
            else g_settings.res_mode = RES_FIXED, g_settings.res_lines = g_res_lines[ri - NMODE];
        }
    }
    // NVIDIA DLSS (runtime/nvn/dlss.h): offered when primerecomp_ngx.dll is next to the executable (Windows) or it was
    // built in (Linux); it takes over from the upscaler, scaling filter and anti-aliasing, which stay for menus,
    // movies and when it can't run
    bool dl_on = false;
    if (dlss_compiled()) {
        bool avail = dlss_available();
        char d[900];
        snprintf(d, sizeof d,
                 "NVIDIA's AI upscaling and anti-aliasing, on GeForce RTX graphics cards. It builds each frame from "
                 "several rendered ones, so a lower internal resolution still looks sharp, and edges are smooth. "
                 "While it's on it replaces the upscaler, the scaling filter and anti-aliasing below (they stay for "
                 "menus and movies). At Match display it only anti-aliases (DLAA).\n\nTurning and walking stay sharp; "
                 "things that move on their own (enemies, shots) can leave faint trails.\n\nDLSS: %s", dlss_status());
        if (!avail && !g_settings.dlss) opt_disable_next();
        opt_toggle("NVIDIA DLSS", &g_settings.dlss, false, d);
        dl_on = g_settings.dlss && avail;
    }
    // AMD FSR 3 / FSR 4 where AMD's runtime runs them on this GPU (runtime/nvn/fsr.h): temporal, they take over from the
    // scaling filter and anti-aliasing too, and work at Match display (anti-aliasing only, like DLAA). Without either,
    // no row: the scaling filter is all there is.
    bool fsr_t = false;  // (FSR 3 / 4 takes the frames)
    bool f3 = fsr_available(3), f4 = fsr_available(4), fsr_any = f3 || f4;  // (fsr_any: the SMAA row points to it, #122)
    if (fsr_any) {
        const char *ups[3];
        int upv[3], nu = 0;
        ups[nu] = "Off", upv[nu++] = UPSCALE_FSR1;
        if (f3) ups[nu] = "AMD FSR 3", upv[nu++] = UPSCALE_FSR3;
        if (f4) ups[nu] = "AMD FSR 4", upv[nu++] = UPSCALE_FSR4;
        int eff = g_settings.upscaler;  // (what runs: FSR 4 -> FSR 3 -> none where one isn't there, as exec.c tu_kind)
        if (eff == UPSCALE_FSR4 && !f4) eff = UPSCALE_FSR3;
        if (eff == UPSCALE_FSR3 && !f3) eff = UPSCALE_FSR1;
        int ui = 0;
        for (int i = 0; i < nu; i++) if (upv[i] == eff) ui = i;
        fsr_t = !dl_on && (eff == UPSCALE_FSR3 || eff == UPSCALE_FSR4);
        char udm[1800];
        size_t n = (size_t)snprintf(udm, sizeof udm,
                 "AMD's temporal upscalers: each frame is built from several rendered ones, so a lower internal "
                 "resolution still looks sharp and edges are smooth. They replace the scaling filter and anti-aliasing "
                 "below (those stay for menus and movies), and at Match display they only anti-alias.%s%s\n\nTurning "
                 "and walking stay sharp; things that move on their own (enemies, shots) can leave faint trails.\n\n"
                 "Off: the scaling filter below scales the image.",
                 f3 ? "\n\nAMD FSR 3: runs on any graphics card." : "",
                 f4 ? "\n\nAMD FSR 4: the same with AMD's AI model - sharper and steadier, for a little more GPU time. "
                      "On AMD Radeon graphics." : "");
#ifdef _WIN32
        if (n < sizeof udm) n += (size_t)snprintf(udm + n, sizeof udm - n, "\n\nAMD FSR 3 / 4: %s.", fsr_status());
#endif
        if (dl_on) {
            if (n < sizeof udm) snprintf(udm + n, sizeof udm - n, "\n\nNot used while NVIDIA DLSS is on.");
            opt_disable_next();
        }
        if (opt_choice("Upscaler", &ui, ups, nu, 0, udm)) g_settings.upscaler = upv[ui];
    }
    {   // (exec.c post_process; shaders.c resample.frag)
        char d[1600];
        size_t n = (size_t)snprintf(d, sizeof d,
                 "How the game image is scaled to the window when its resolution isn't the screen's: below Match "
                 "display, above it (150%%, 200%%, 8K: scaled down), or a fixed height.\n\nAMD FSR 1: edge-aware "
                 "upscaling, sharpened as Sharpening says (scaling down, it's Lanczos, or Area at a whole ratio like 2:1). Bilinear: plain and soft. Nearest "
                 "neighbor: blocky, every pixel as it is. Bicubic: sharp, faint halos at hard edges. Zero tangent: "
                 "smoother than bicubic, no halos. Mitchell: between sharp and smooth. B-spline: the smoothest, soft. "
                 "Lanczos: the sharpest, with some ringing. Gaussian: soft, no halos. Area: each pixel the average of "
                 "what it covers - the best for scaling down by a whole ratio (2:1, 3:1); at others, every few pixels come out "
                 "sharper, a faint grid in motion.");
        int sf = g_settings.scale_filter >= 0 && g_settings.scale_filter < FILTER_COUNT ? g_settings.scale_filter : FILTER_FSR1;
        if (dl_on || fsr_t) {
            if (n < sizeof d)
                snprintf(d + n, sizeof d - n, "\n\nWhile %s is on, only menus and movies use it.", dl_on ? "NVIDIA DLSS" : "AMD FSR 3 / 4");
        } else if (g_settings.res_mode == RES_MATCH) {
            if (n < sizeof d)
                snprintf(d + n, sizeof d - n, "\n\nNot used at Match display: the image is already your screen's size.");
            opt_disable_next();
        }
        if (opt_choice("Scaling filter", &sf, g_filter_names, FILTER_COUNT, FILTER_FSR1, d, false))
            g_settings.scale_filter = sf;
    }
    opt_int("Sharpening", &g_settings.sharpness, 0, SHARPNESS_MAX, 5, 0, "%d%%",
            "Sharpens the final image at any resolution, also at Match display and after DLSS or FSR 3 / 4: AMD's "
            "contrast-adaptive sharpening (RCAS, FSR 1's sharpening half), which brings out edges and texture detail "
            "while leaving flat areas alone. Higher: crisper; too high shows halos and noise. 90% is AMD's own "
            "amount.\n\nOff: none, also when the AMD FSR 1 scaling filter scales up. Set to an amount, FSR 1 sharpens "
            "by that amount.",
            "Off");
    opt_section("Detail");
    if (dl_on || fsr_t) opt_disable_next();
    {   // (SMAA or nothing: a check box)
        bool aa = g_settings.antialias == AA_SMAA;
        char ad[640];
        snprintf(ad, sizeof ad, "Smooths jagged edges of the game image before it is scaled to the window. SMAA finds the edges "
                 "and blends only along them, so textures stay sharp. Most useful at a lower internal resolution.%s",
                 dl_on ? "\n\nNot used while NVIDIA DLSS is on." : fsr_t ? "\n\nNot used while AMD FSR 3 / 4 is on: it anti-aliases." :
                 fsr_any ? "\n\nSmoother still, also in motion: AMD FSR 3 / 4 in Upscaler above. It builds each frame from "
                           "several rendered ones and replaces SMAA; at Match display it only anti-aliases." : "");
        if (opt_toggle("Anti-aliasing (SMAA)", &aa, false, ad))
            g_settings.antialias = aa ? AA_SMAA : AA_OFF;
    }
    {
        static const char *const af[] = {"Game's own", "2x", "4x", "8x", "16x"};
        static const int levels[] = {0, 2, 4, 8, 16};
        int ai = 4;
        for (int i = 0; i < 5; i++) if (levels[i] == g_settings.aniso) ai = i;
        if (opt_choice("Texture filtering", &ai, af, 5, 4,
                       "Anisotropic filtering: floors, walls and paths seen at a shallow angle stay sharp into the "
                       "distance instead of blurring. 16x is the sharpest and costs next to nothing on a recent GPU. "
                       "Game's own: the Switch's filtering.", false))
            g_settings.aniso = levels[ai];
    }
    {   // (runtime/hle/game.c rt_lod_params)
        static const char *const md[] = {"Original", "High", "Highest"};
        int mi = g_settings.model_detail;
        if (opt_choice("Model detail", &mi, md, DETAIL_COUNT, DETAIL_ORIGINAL,
                       "How far away things keep their full detail. The game swaps each model for simpler versions "
                       "as it gets smaller on the screen, by a rule made for the Switch's 900 lines - at higher "
                       "resolutions you can see the swaps happen.\n\nOriginal: the game's own. High: each swap at "
                       "twice the distance. Highest: always the most detailed version, no swaps.\n\nHigher settings "
                       "take more GPU time; on a Steam Deck, keep Original.", false))
            g_settings.model_detail = mi;
    }
    opt_section("Advanced");
#ifdef VKGL
    {   // the graphics API (runtime/nvn/vulkan/device.c choose_api), from the next start
        static const char *api[3] = {"Auto", "Vulkan", "OpenGL"};
        static const int api_v[3] = {RENDERER_AUTO, RENDERER_VULKAN, RENDERER_OPENGL};
        int ai = 0;
        for (int i = 0; i < 3; i++) if (api_v[i] == g_settings.renderer) ai = i;
        char d[700];
        snprintf(d, sizeof d,
                 "How PrimeRecomp talks to your graphics card. Vulkan runs best and has every feature. OpenGL is for "
                 "graphics cards and drivers without Vulkan (such as the GeForce GTX 400 / 500 series): it runs the "
                 "same game, without HDR, NVIDIA DLSS or AMD FSR 3 / 4, and needs OpenGL 4.5. Auto: Vulkan where it "
                 "works, else OpenGL.\n\nApplies the next time PrimeRecomp starts.\n\nIn use: %s", vk_api_status());
        if (opt_choice("Graphics API", &ai, api, 3, 0, d)) g_settings.renderer = api_v[ai];
    }
#endif
    {   // (runtime/nvn/vulkan/exec.c: the shader record, vk_preload_start; the start screen waits for it on PLAY)
        int progs, pipes;
        vk_shader_record_counts(&progs, &pipes);
        char d[900];
        snprintf(d, sizeof d,
                 "Builds the game's shaders while the start screen is up: everything you've already seen, and the "
                 "shaders of the rest of the game that come with PrimeRecomp (their code read from your own game "
                 "files). Without it, a shader is built the first time it's needed in a session, and whatever uses it "
                 "is missing for a moment - the pop-in and hitch as you walk into a room.\n\nThe first start takes a "
                 "while longer (a minute or more on a Steam Deck; B plays at once, the rest loads while you play), "
                 "later ones a few seconds; it uses more memory, the frame rate stays the same. From the next start "
                 "screen on.\n\nRecorded so far (on or off): %d shader programs, %d pipelines.",
                 progs, pipes);
        opt_toggle("Pre-load shaders", &g_settings.preload_shaders, false, d);
    }
    {   // (runtime/kernel.c kernel_set_memory_layout: set once per run)
        static const char *const mem[] = {"4 GB (Switch)", "6 GB", "8 GB"};
        int mi = g_settings.game_memory >= 8 ? 2 : g_settings.game_memory >= 6 ? 1 : 0;
        char d[900];
        snprintf(d, sizeof d,
                 "How much memory the game is told it has, as an emulator's memory layout setting. The game takes as "
                 "much as it can get at start, but needs no more than the Switch's 4 GB: more is room for mods that "
                 "load large files into the game - big texture or model replacements in a mod's romfs. It looks and "
                 "plays the same otherwise.\n\nThe extra is real memory once used: 6 GB needs about 2 GB more RAM, 8 GB "
                 "about 4 GB more (and more GPU memory with some graphics cards). Not for a Steam Deck.\n\nApplies the "
                 "next time PrimeRecomp starts. This run: up to %llu MB for the game.",
                 (unsigned long long)(g_heap_max >> 20));
        if (opt_choice("Game memory", &mi, mem, 3, 0, d, false)) g_settings.game_memory = mi == 2 ? 8 : mi == 1 ? 6 : 4;
    }
    // (texture mods: the Mods tab; LAS Recomp's "Remove blur" and "Hide Hero Mode icon" are gone: Link's Awakening only)
    // Steam Deck presets (settings.c settings_steam_deck_preset; a Deck's first start takes the 30 fps one)
    opt_section(settings_on_steam_deck() ? "Steam Deck" : "Steam Deck / handhelds");
    if (opt_button("Preset: steady 30 fps",
                   "Sets the Display and Graphics options for a Steam Deck (or a similar handheld): 30 fps at full "
                   "game speed, rendered at 900p (the Switch's own) and scaled down to the screen, SMAA "
                   "anti-aliasing, 4x texture filtering, no sharpening, the game's own model detail. The smoothest "
                   "choice when 60 isn't steady."))
        settings_steam_deck_preset(30);
    if (opt_button("Preset: 60 fps",
                   "Sets the Display and Graphics options for 60 fps on a Steam Deck: rendered at 900p (the Switch's "
                   "own) and scaled down to the screen - at lower resolutions fine texture shimmers in a faint grid as "
                   "the camera turns - SMAA anti-aliasing, 2x texture filtering, no sharpening, the game's own model "
                   "detail. Turn on Show FPS to see whether it holds 60 where you play; if not, the 30 fps preset is "
                   "smoother."))
        settings_steam_deck_preset(60);
    opt_end();
}
extern "C" bool motion_available(void);  // runtime/hle/motion.c
extern "C" const char *motion_direct(void);

// Gameplay: Metroid Prime's own options (runtime/hle/game.c), live
static void tab_gameplay(void) {
    opt_begin("##gameplay", ImGui::GetFontSize() / 34);
    opt_section("Camera");
    {
        float fov = (float)g_settings.fov;
        const double pi = 3.14159265358979;
        double across = 2 * atan(tan(g_settings.fov * pi / 360) * 16 / 9) * 180 / pi;
        char d[400];
        snprintf(d, sizeof d, "How much of the world the view takes in, in degrees from top to bottom. 55 is the game's "
                              "own. Wider shows more around you (and makes the world look farther away); the visor "
                              "and HUD stay as they are. Cutscenes keep their own framing.\n\nNow %d degrees, %.0f across "
                              "a 16:9 screen.", g_settings.fov, across);
        if (opt_slider("Field of view", &fov, FOV_MIN, FOV_MAX, 1, FOV_GAME, "%g", d)) g_settings.fov = (int)lroundf(fov);
    }
    {
        float wfov = (float)g_settings.weapon_fov;
        char d[400];
        snprintf(d, sizeof d, "The arm cannon is drawn as at this field of view, whatever the view's: at 55, the game's "
                              "own, it keeps its size and place on screen when you widen the view (with the view's, a "
                              "wide view shrinks it towards the middle). Its shots and effects go with it. Set it to "
                              "the field of view above (now %d) to have it widen with the view.", g_settings.fov);
        if (opt_slider("Weapon field of view", &wfov, FOV_MIN, FOV_MAX, 1, FOV_GAME, "%g", d))
            g_settings.weapon_fov = (int)lroundf(wfov);
    }
    opt_section("HUD");
    opt_toggle("Crosshair", &g_settings.crosshair, true,
               "The aiming crosshair in the middle of the Combat Visor (and the Pointer control scheme's). Off: no "
               "crosshair; the lock-on, scan and grapple markers still show what you can target.");
    opt_toggle("HUD", &g_settings.show_hud, true,  // (runtime/nvn/vulkan/exec.c: its draws left out in play)
               "Off: no HUD while you play - no energy, radar, map or missile readouts, no visor frame or helmet "
               "around them - just the world, the arm cannon and the visor's glass (water, steam, reflections), for "
               "screenshots and a clean view. The crosshair goes with it. The pause screens, the map "
               "and this menu are shown as ever.");
    opt_section("Scan Visor");
    {   // (runtime/hle/cheats.c scan_frame; discussion #170)
        static const char *const names[] = {"Game's own", "2x", "4x", "Instant"};
        static const int speeds[] = {1, 2, 4, SCAN_INSTANT};
        int i = 0;
        for (int k = 0; k < 4; k++) if (g_settings.scan_speed == speeds[k]) i = k;
        if (opt_choice("Scan speed", &i, names, 4, 0,
                       "How fast the Scan Visor scans what you've locked on to. 2x and 4x fill the bar in a half or a "
                       "quarter of the time; Instant finishes a scan as it starts. What a scan shows and unlocks stays "
                       "the game's own.", false))
            g_settings.scan_speed = speeds[i];
    }
    opt_toggle("Charge at once", &g_settings.charge_at_once, false,  // (decomp/ CPlayerGunMP1::UpdateChargeState)
               "With the Charge Beam, holding fire charges a shot right away, as in the GameCube game. The remaster fires a "
               "short burst first. Tapping fire works as always.");
    opt_toggle("Scan dash", &g_settings.scan_dash, false,  // (runtime/hle/cheats.c scan_dash_frame; discussion #174)
               "Dash sideways off what you've locked on to with the Scan Visor, as in the GameCube game's first version: "
               "lock on, hold left or right and jump. Let go of the lock-on during the dash to fly on.");
    opt_section("Cutscenes");
    opt_toggle("Skip any cutscene", &g_settings.skippable_cutscenes, false,
               "Every cutscene can be skipped, the first time too: press the game's A or + (Start) once it has played for "
               "two seconds. The game normally lets you skip only the ones you've seen before.");
    opt_section("Language");
    {   // what the game is told the console's language is: its text follows this (runtime/settings.c)
        char autol[64];
        snprintf(autol, sizeof autol, "Auto (%s)", settings_language_name());
        const char *names[N_LANGUAGES];
        names[0] = autol;
        for (int i = 1; i < N_LANGUAGES; i++) names[i] = g_language_names[i];
        opt_choice("Language", &g_settings.language, names, N_LANGUAGES, LANG_AUTO,
                   "The game's text language, as its own system setting (Auto: your computer's). Applies when the "
                   "game restarts: Quit -> Quit to Start Screen, then Play.", false);
    }
#ifndef __ANDROID__
    opt_section("Discord");
    {   // runtime/discord.c (issue #96)
        char d[700];
        snprintf(d, sizeof d, "Your Discord profile shows what you're playing: the world Samus is in, your item "
                              "percentage and how long you've played, as games with Discord support do.\n\n"
                              "Needs the Discord app running on this computer: PrimeRecomp tells it, and nothing "
                              "else. Turning this off clears it at once.\n\n%s", discord_status_text());
        if (opt_toggle("Discord status", &g_settings.discord, true, d)) settings_save();
    }
#endif
    opt_end();
}

// Cheats (runtime/hle/cheats.c), live
// Upgrades: Samus' items in the game being played (runtime/hle/cheats.c: set as the game's pickups set them, on the
// game's thread; kept by a save at a save station like any pickup)
extern "C" int cheats_item(int item);  // its capacity, -1: no game in play
extern "C" void cheats_item_set(int item, int capacity);
extern "C" int cheats_item_most(int item);
enum { IT_ICE = 1, IT_WAVE = 2, IT_PLASMA = 3, IT_MISSILES = 4, IT_BOMBS = 6, IT_POWER_BOMBS = 7, IT_FLAMETHROWER = 8,
       IT_THERMAL = 9, IT_CHARGE = 10, IT_SUPER_MISSILE = 11, IT_GRAPPLE = 12, IT_XRAY = 13, IT_ICE_SPREADER = 14,
       IT_SPACE_JUMP = 15, IT_MORPH_BALL = 16, IT_BOOST = 18, IT_SPIDER = 19, IT_GRAVITY = 21, IT_VARIA = 22,
       IT_PHAZON = 23, IT_TANKS = 24, IT_WAVEBUSTER = 28, IT_ARTIFACT = 29 };

static const char *const UPGRADE_NOTE =
    "\n\nChanges the game you're playing, as finding the item would (or as if you never had): a save at a save station "
    "keeps it. Turning off something you need to get back out of where you are can leave you stuck.";

static void item_toggle(const char *label, int item, const char *what) {
    char d[700];
    snprintf(d, sizeof d, "%s%s", what, UPGRADE_NOTE);
    bool on = cheats_item(item) > 0;
    if (opt_toggle(label, &on, false, d)) cheats_item_set(item, on ? 1 : 0);
}

static void upgrades_section(void) {
    opt_section("Upgrades");
    if (cheats_item(IT_MISSILES) < 0) {
        hint("Load a save to set Samus' upgrades: her beams, visors, suits, missiles and the rest.");
        return;
    }
    {
        char d[700];
        snprintf(d, sizeof d, "Every beam, visor, suit and morph ball upgrade, the space jump boots and the grapple "
                              "beam, and as many missiles (250), power bombs (8) and energy tanks (14) as the game "
                              "holds, all full. Not the Chozo artifacts (below).%s", UPGRADE_NOTE);
        if (opt_button("Unlock all upgrades", d)) {
            for (int i = 0; i <= IT_TANKS; i++) cheats_item_set(i, cheats_item_most(i));
            cheats_item_set(IT_WAVEBUSTER, 1);
        }
    }
    {
        char d[700];
        int m = cheats_item(IT_MISSILES), pb = cheats_item(IT_POWER_BOMBS), t = cheats_item(IT_TANKS);
        snprintf(d, sizeof d, "How many missiles Samus can carry: the Missile Launcher holds 5, each expansion 5 more, "
                              "up to 250. More fills them up.%s", UPGRADE_NOTE);
        if (opt_int("Missiles", &m, 0, cheats_item_most(IT_MISSILES), 5, 0, "%d", d, "None")) cheats_item_set(IT_MISSILES, m);
        snprintf(d, sizeof d, "How many power bombs Samus can carry: 4 with the Power Bomb itself, each expansion 1 "
                              "more, up to 8. Needs the Morph Ball. More fills them up.%s", UPGRADE_NOTE);
        if (opt_int("Power bombs", &pb, 0, cheats_item_most(IT_POWER_BOMBS), 1, 0, "%d", d, "None"))
            cheats_item_set(IT_POWER_BOMBS, pb);
        snprintf(d, sizeof d, "Each energy tank is 100 more energy, up to 14 (1499). More fills the energy up.%s",
                 UPGRADE_NOTE);
        if (opt_int("Energy tanks", &t, 0, cheats_item_most(IT_TANKS), 1, 0, "%d", d, "None")) cheats_item_set(IT_TANKS, t);
    }
    {   // the suits are items of their own; she wears the best she has (Phazon, Gravity, Varia): here, each comes with
        // the ones before it, as in the game
        static const char *const suits[] = {"Power Suit", "Varia Suit", "Gravity Suit", "Phazon Suit"};
        int s = cheats_item(IT_PHAZON) > 0 ? 3 : cheats_item(IT_GRAVITY) > 0 ? 2 : cheats_item(IT_VARIA) > 0 ? 1 : 0;
        char d[700];
        snprintf(d, sizeof d, "The suit Samus wears, with the ones before it. Varia: no damage from heat (Magmoor "
                              "Caverns). Gravity: moving freely under water, and seeing farther there. Phazon: Phazon "
                              "doesn't hurt her.%s",
                 UPGRADE_NOTE);
        if (opt_choice("Suit", &s, suits, 4, 0, d, false)) {
            cheats_item_set(IT_VARIA, s >= 1);
            cheats_item_set(IT_GRAVITY, s >= 2);
            cheats_item_set(IT_PHAZON, s >= 3);
        }
    }
    opt_section("Beams");
    item_toggle("Charge Beam", IT_CHARGE, "Hold fire to charge a stronger shot; needed for the beam combos.");
    item_toggle("Ice Beam", IT_ICE, "Freezes enemies; opens white doors.");
    item_toggle("Wave Beam", IT_WAVE, "Arcing electric shots; opens purple doors.");
    item_toggle("Plasma Beam", IT_PLASMA, "Burning shots; opens red doors.");
    item_toggle("Super Missile", IT_SUPER_MISSILE, "Power Beam combo: a charged shot with missiles.");
    item_toggle("Ice Spreader", IT_ICE_SPREADER, "Ice Beam combo.");
    item_toggle("Wavebuster", IT_WAVEBUSTER, "Wave Beam combo.");
    item_toggle("Flamethrower", IT_FLAMETHROWER, "Plasma Beam combo.");
    opt_section("Visors");
    item_toggle("Thermal Visor", IT_THERMAL, "Sees heat: enemies in the dark, power conduits.");
    item_toggle("X-Ray Visor", IT_XRAY, "Sees through walls: hidden platforms and invisible enemies.");
    opt_section("Morph Ball");
    item_toggle("Morph Ball", IT_MORPH_BALL, "Roll into a ball through narrow tunnels.");
    item_toggle("Morph Ball Bomb", IT_BOMBS, "Bombs in morph ball form: break weak floors, bomb jump.");
    item_toggle("Boost Ball", IT_BOOST, "Charge to boost the morph ball: half pipes.");
    item_toggle("Spider Ball", IT_SPIDER, "The morph ball holds on to magnetic rails.");
    opt_section("Movement");
    item_toggle("Space Jump Boots", IT_SPACE_JUMP, "A second jump in the air.");
    item_toggle("Grapple Beam", IT_GRAPPLE, "Swing from grapple points.");
    // (At the Artifact Temple too: cheats.c temple_artifact. Truth's place there is where it's found: only the pickup
    // counts. Issue #110.)
    opt_section("Chozo Artifacts");
    static const char *const artifacts[12] = {"Truth", "Strength", "Elder", "Wild", "Lifegiver", "Warrior", "Chozo",
                                              "Nature", "Sun", "World", "Spirit", "Newborn"};
    for (int i = 0; i < 12; i++) {
        char label[48];
        snprintf(label, sizeof label, "Artifact of %s", artifacts[i]);
        item_toggle(label, IT_ARTIFACT + i, i ? "One of the twelve Chozo artifacts. The Artifact Temple counts it the "
                                                "next time you enter."
                                              : "One of the twelve Chozo artifacts. This one is found in the Artifact Temple "
                                                "itself, which counts it only once you pick it up there.");
    }
}

static void open_mods_folder(void) {
    char *cwd = SDL_GetCurrentDirectory();
    char url[1200];
    snprintf(url, sizeof url, "file:///%s%s", cwd ? cwd : "", mods_folder());
    for (char *c = url; *c; c++) if (*c == '\\') *c = '/';
    SDL_OpenURL(url);
    SDL_free(cwd);
}

// Mods: emulator mods (runtime/mods.c - game files and cheat files made for Ryujinx / yuzu and the Switch, a folder
// each in mods/: switched on and off, in order) and texture mods (runtime/nvn/vulkan/texmods.c)
// Samus' suit colors (runtime/nvn/vulkan/suitmods.c): the Mods tab's first section, a mod built in
static void suit_rows(void) {
    opt_section("Suit");
    {   // runtime/nvn/vulkan/suitmods.c
        static const char *const styles[SUIT_STYLES] = {"Original", "Custom"};
        static const char *const where =
            "\n\nEvery suit changes: Power, Varia, Gravity and Phazon. You see it on the pause screen's Samus "
            "(Inventory, X to look closer), in cutscenes and anywhere else she's shown. The visor, the suit's lights, "
            "the arm cannon in your view and the morph ball keep their colors.\n\nMade from your own game files as the "
            "suit loads: a change shows within a second.";
        char d[900];
        snprintf(d, sizeof d, "Samus' suit in other colors. Original: the game's. Custom: your own, below.%s%s",
                 g_settings.costume[0] ? "\n\nNot seen now: only the game's own suits change, not the costume "
                                         "that is on (Costumes tab)." : "", where);
        opt_choice("Suit colors", &g_settings.suit_style, styles, SUIT_STYLES, SUIT_ORIGINAL, d, true);
        if (opt_button("Random colors",
                       "Picks a helmet, armor and body color at random (Custom, each one other than before) - press "
                       "it again for another set. Your colors so far are replaced.")) {
            int *part[3] = {&g_settings.suit_helmet, &g_settings.suit_armor, &g_settings.suit_body};
            for (int k = 0; k < 3; k++) {
                int c = (int)SDL_rand(N_SUIT_COLORS - 1);  // (one of the others: the current one skipped)
                *part[k] = c >= *part[k] ? c + 1 : c;
            }
            g_settings.suit_style = SUIT_CUSTOM;
        }
        if (g_settings.suit_style == SUIT_CUSTOM) {
            opt_indent(1);
            snprintf(d, sizeof d, "The helmet's color: its shell, the brow over the visor and the bulbs at its "
                                  "sides.%s", where);
            opt_choice("Helmet", &g_settings.suit_helmet, g_suit_color_names, N_SUIT_COLORS, SUIT_COLOR_BLUE, d, true);
            snprintf(d, sizeof d, "The armor's color: the Power Suit's chest and shoulders (maroon), the Varia and "
                                  "Gravity Suits' chest, the Phazon Suit's light plates.%s", where);
            opt_choice("Armor", &g_settings.suit_armor, g_suit_color_names, N_SUIT_COLORS, SUIT_COLOR_RED, d, true);
            snprintf(d, sizeof d, "The rest of the suit: the gold arms and legs, the Varia Suit's shoulders, the "
                                  "Gravity Suit's purple, the Phazon Suit's dark body.%s", where);
            opt_choice("Body", &g_settings.suit_body, g_suit_color_names, N_SUIT_COLORS, SUIT_COLOR_WHITE, d, true);
            opt_indent(-1);
        }
    }
}

static void tab_mods(void) {
    if (ImGui::IsWindowAppearing()) mods_scan();  // (the folder as it is when the tab opens)
    opt_begin("##mods", ImGui::GetFontSize() / 34);
    suit_rows();
    opt_section("Emulator mods");
    static const char *how =
        "Mods made for the Switch emulators (Ryujinx, yuzu and its successors) or a modded Switch: game file mods from "
        "GameBanana and similar sites, and Atmosphere cheat files.\n\nTo add one, open the mods folder (below) and "
        "unpack the mod's archive into a folder of its own there. Its romfs or cheats folder can be right inside that "
        "folder, or where an archive for the Switch's SD card has it (atmosphere\\contents\\010012101468C000\\romfs); "
        "PrimeRecomp finds it either way. Mods made for version 1.0.0 of Metroid Prime Remastered.";
    int n = mods_count(), move_from = -1, move_to = -1;  // (a move: after the rows - the row keeps its id, and the cursor)
    if (!n) opt_action("No mods in the mods folder", "", how, false);
    for (int i = 0; i < n; i++) {
        ModInfo m;
        if (!mods_info(i, &m)) break;
        char d[2400], parts[600] = "", value[32];
        if (m.romfs[0]) {
            size_t l = strlen(parts);
            if (m.counted)
                snprintf(parts + l, sizeof parts - l, "Game files: %d - at the game's last start %d of the game's "
                         "files replaced, %d added%s.\n", m.romfs_files, m.replaced, m.added,
                         m.covered ? " (a higher mod has some of the same files: its are used)" : "");
            else snprintf(parts + l, sizeof parts - l, "Game files: %d.\n", m.romfs_files);
        }
        if (m.cheats[0]) {
            size_t l = strlen(parts);
            snprintf(parts + l, sizeof parts - l, "Cheat files: %d (switched in the Cheats tab).\n", m.cheat_files);
        }
        if (m.exefs[0]) {
            size_t l = strlen(parts);
            snprintf(parts + l, sizeof parts - l, "Code patches (.ips, .pchtxt): %d - built into the game code, "
                     "those made for your game's version. Switching this mod on or off builds the game code again "
                     "the next time PrimeRecomp starts (closed and opened again): a few minutes, as at setup.\n",
                     m.exefs_files);
        }
        snprintf(d, sizeof d, "%s\nA or click: on / off. X (PlayStation: square) or Ctrl+Up: higher; Y (triangle) or "
                 "Ctrl+Down: lower. When two mods have the same game file, the higher one's is used.\n\nChanges are "
                 "used from the game's next start (Quit tab: Quit to Start Screen, then PLAY).",
                 parts);
        snprintf(value, sizeof value, "%d.", i + 1);  // (its place in the order, then its check box)
        if (opt_check(m.name, m.on, value, d, false)) { mods_set_on(i, !m.on); settings_save(); }
        if (ImGui::IsItemFocused()) {
            // (X and Y, as key_from_pad has them: GamepadFaceUp / R3. FaceUp is also ImGui's "activate" - it switched
            // the mod: the row's while it has the cursor)
            ImGui::SetKeyOwner(ImGuiKey_GamepadFaceUp, ImGui::GetItemID());
            ImGuiIO &io = ImGui::GetIO();
            if (io.KeyCtrl)  // (Ctrl+Up / Down move the mod, not the cursor)
                for (ImGuiKey k : {ImGuiKey_UpArrow, ImGuiKey_DownArrow}) ImGui::SetKeyOwner(k, ImGui::GetItemID());
            bool up = ImGui::IsKeyPressed(ImGuiKey_GamepadFaceUp, false) || (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_UpArrow, false));
            bool down = ImGui::IsKeyPressed(ImGuiKey_GamepadR3, false) || (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_DownArrow, false));
            int to = up ? i - 1 : down ? i + 1 : i;
            if (to != i && to >= 0 && to < n) move_from = i, move_to = to;
        }
    }
    if (move_from >= 0) { mods_move(move_from, move_to); settings_save(); }
    if (opt_button("Open the mods folder", n ? how : "Opens the mods folder, in PrimeRecomp's folder: where mods go."))
        open_mods_folder();
    opt_section("Texture mods");
    {   // (runtime/nvn/vulkan/texmods.c)
        char d[1100];
        snprintf(d, sizeof d,
                 "Draws image files from the mods folder in place of the game's own textures: texture packs made for "
                 "Metroid Prime Remastered. Each file is named after the texture it replaces, the way Dump textures "
                 "names them (tex_<size>_<name>), in any folders under mods. PNG, or DDS (BC1 to BC7: smaller and "
                 "faster for big packs); bigger than the original is fine. Packs for the GameCube or Wii game "
                 "(Dolphin's) don't fit Remastered's models.\n\nFrom the next start. Found: %d replacement texture%s.",
                 texmods_count(), texmods_count() == 1 ? "" : "s");
        if (opt_toggle("Texture mods", &g_settings.texture_mods, true, d)) settings_save();
        if (opt_toggle("Dump textures", &g_settings.dump_textures, false,
                       "For making texture mods: every texture the game loads, as you play, is saved to the "
                       "dump\\textures folder as a PNG named the way the mods folder wants it. Find the one you want to "
                       "change, edit it (any size), and put it in mods.\n\nEach texture is saved once; loading is "
                       "slower while this is on."))
            settings_save();
    }
    opt_end();
}

// The emulator mods' Atmosphere cheat files (runtime/hle/atmocheats.c): each cheat switched on / off; master cheats
// always on; those that can't run here, with why
static void cheat_files_section(void) {
    if (ImGui::IsWindowAppearing()) { mods_scan(); atmo_cheats_load(); }  // (the files as they are when the tab opens)
    opt_section("Cheat files");
    char how[900];
    snprintf(how, sizeof how,
             "Atmosphere cheat files - the cheats made for a modded Switch and the emulators - in an emulator mod's "
             "cheats folder (Mods tab), named %s for this game (version 1.0.0). Cheats that change memory work; "
             "those that change the game's code can't, as it's compiled ahead of time here.\n\nNew files are read "
             "when this tab opens; cheats run 12 times a second while you play.",
             atmo_cheats_file()[0] ? atmo_cheats_file() : "<build id>.txt");
    int n = atmo_cheats_count();
    if (!n) { opt_action("No cheat files in the mods", "", how, false); return; }
    for (int i = 0; i < n; i++) {
        AtmoCheat c;
        if (!atmo_cheat_info(i, &c)) break;
        char d[1500], label[480];
        snprintf(label, sizeof label, "%s", c.name);
        switch (c.kind) {
        case ATMO_HEADING:
            opt_disable_next();
            opt_action(label, "", how, false);
            continue;
        case ATMO_MASTER:
            snprintf(d, sizeof d, "From %s. A master cheat: always on, as on the Switch (the file's {...} entry).\n\n%s",
                     c.mod, how);
            opt_disable_next();
            opt_action(label, "Always", d, false);
            continue;
        case ATMO_CODE: case ATMO_UNSUPPORTED:
            snprintf(d, sizeof d, "From %s. Can't run here: %s.\n\n%s", c.mod, c.note, how);
            opt_disable_next();
            opt_action(label, "-", d, false);
            continue;
        default:
            snprintf(d, sizeof d, "From %s.\n\n%s", c.mod, how);
            if (opt_check(label, c.on, "", d, false)) { atmo_cheat_set(i, !c.on); settings_save(); }
        }
    }
}

static void tab_cheats(void) {
    opt_begin("##cheats", ImGui::GetFontSize() / 34);
    opt_section("Samus");
    opt_toggle("Infinite energy", &g_settings.inf_energy, false,
               "Hits still land (the flash, the knockback) but take no energy, however hard they hit, and the energy "
               "stays full.");
    opt_toggle("Infinite missiles", &g_settings.inf_missiles, false,
               "Missiles stay full, the beam combos' too. Needs the Missile Launcher (and holds as many as you've "
               "found room for).");
    opt_toggle("Infinite power bombs", &g_settings.inf_power_bombs, false,
               "Power bombs stay full once you have them.");
    opt_toggle("Moon jump", &g_settings.moon_jump, false,  // (runtime/hle/cheats.c moon_jump_frame)
               "Hold jump (B; your binding for it on a keyboard) and Samus keeps rising, however high - over walls, "
               "up to ledges, out of pits. Let go and she falls as usual. In the Morph Ball it lifts the ball too.");
    opt_toggle("Phazon Beam", &g_settings.phazon_beam, false,  // (runtime/hle/cheats.c phazon_frame; discussion #168)
               "Click the right stick (P on a keyboard; Controls tab: Right stick press) to turn the arm cannon's beam "
               "into the Phazon Beam, anywhere, and again to change back. The game itself only has it in the Phazon "
               "pools near the end. While it's on, the other beams can't be picked, as in the pools.");
    opt_section("Unlocks");
    opt_toggle("Hard difficulty", &g_settings.unlock_hard, false,  // (runtime/hle/cheats.c rt_frontend_think; #64)
               "Hard on the new-game Difficulty screen without finishing the game first. It's the game's own Hard: "
               "among other things, a hit takes about half again as much energy.\n\nUnlocked the way finishing the "
               "game does it, on the game's title menus (if you're playing: Quit tab, Quit to Start Screen, then "
               "PLAY). The game saves it, so Hard stays once this is off. Finishing on Normal afterwards doesn't "
               "unlock the Extras item a first finish brings.");
    upgrades_section();
    opt_section("Hints");
    {   // (settings.c g_hint_waits: the game's own, 1 s, 30 s, 1..30 min)
        static char names[N_HINT_WAITS][16];
        static const char *ptrs[N_HINT_WAITS];
        for (int i = 0; i < N_HINT_WAITS; i++) {
            int s = g_hint_waits[i];
            if (!s) snprintf(names[i], sizeof names[i], "Game's own");
            else if (s < 60) snprintf(names[i], sizeof names[i], "%d sec", s);
            else snprintf(names[i], sizeof names[i], "%d min", s / 60);
            ptrs[i] = names[i];
        }
        int hi = settings_hint_wait_index(g_settings.hint_seconds);
        if (opt_choice("Hint timer", &hi, ptrs, N_HINT_WAITS, 0,
                       "The longest the game waits before a hint first shows where to go next. On its own it waits 15 "
                       "to 40 minutes for most hints. 1 sec: as soon as the game has one for you. After it has shown, "
                       "the game's own wait before showing it again stands (30 minutes) - L3 brings it back sooner. "
                       "Hints the game shows right away still do.\n\nNeeds the game's own Hint System option on "
                       "(pause menu, Options).", false))
            g_settings.hint_seconds = g_hint_waits[hi];
    }
    opt_toggle("Hint on L3", &g_settings.hint_on_l3, true,
               "Holding the left stick in for a moment (keyboard: H - or whatever you bind to Left stick press, "
               "Controls tab) shows the next hint now: the one the game is counting down to, or the last one again if you're still "
               "on your way. A quick click does nothing, so clicking the stick while running doesn't bring hints "
               "back. The game itself does nothing with that button.\n\nNeeds the game's own Hint System "
               "option on (pause menu, Options), and a hint the game has for you - early on, and right after you've "
               "found what the last one pointed to, there may be none.");
    cheat_files_section();
    opt_end();
}

extern "C" const char *rumble_output_name(void);  // runtime/hle/rumble.c
extern "C" int audio_output_channels(int *device_ch);  // runtime/services/audio.c
extern "C" int audio_levels(float peak[8], float rms[8]);

// Under Volume while the game runs: each channel as heard, a bar to its loudness (up at once, down at 1.5 of the scale a
// second) with a mark at its loudest of the last 1.5 s, from -48 dB to 0; lighter from -6 dB
static void volume_meter(int channels) {
    static float level[8], hold[8], held[8];
    static const char *const names[8] = {"L", "R", "C", "Sub", "RL", "RR", "SL", "SR"};
    static int quiet;
    float peak[8] = {}, rms[8] = {}, dt = fminf(ImGui::GetIO().DeltaTime, 0.1f), fs = ImGui::GetFontSize(), px = fs * 0.72f;
    bool fresh = audio_levels(peak, rms) > 0;  // (none in this frame: it goes on from the last ones, for a moment)
    quiet = fresh ? 0 : quiet + 1;
    auto scale = [](float v) { return v > 1e-5f ? fminf(fmaxf(1 + 20 * log10f(v) / 48, 0), 1) : 0.0f; };
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImVec2 at = ImGui::GetCursorScreenPos();
    float w = ImGui::GetContentRegionAvail().x, line = fs * 0.78f, x0 = at.x + fs * 2.4f, bw = w - fs * 2.4f - 2, loud = 1 - 6 / 48.0f;
    for (int c = 0; c < channels && c < 8; c++) {
        if (fresh || quiet > 6) {
            float r = scale(rms[c]), p = scale(peak[c]);
            level[c] = r >= level[c] ? r : fmaxf(r, level[c] - dt * 1.5f);
            if (p >= hold[c]) hold[c] = p, held[c] = 1.5f;
            else if ((held[c] -= dt) <= 0) hold[c] = fmaxf(p, hold[c] - dt * 0.8f);
        }
        float y = at.y + c * line + fs * 0.12f, h = line * 0.62f, hx = x0 + hold[c] * bw;
        dl->AddText(ImGui::GetFont(), px, ImVec2(at.x + fs * 0.6f, y + (h - px) * 0.5f), theme::u32(theme::mp_text_dim), names[c]);
        dl->AddRectFilled(ImVec2(x0, y), ImVec2(x0 + bw, y + h), theme::u32(theme::mp_fill));
        if (level[c] > 0) dl->AddRectFilled(ImVec2(x0, y), ImVec2(x0 + fminf(level[c], loud) * bw, y + h), theme::u32(theme::mp_line));
        if (level[c] > loud) dl->AddRectFilled(ImVec2(x0 + loud * bw, y), ImVec2(x0 + level[c] * bw, y + h), theme::u32(theme::mp_bright));
        if (hold[c] > 0) dl->AddRectFilled(ImVec2(hx - fs * 0.06f, y), ImVec2(hx + fs * 0.06f, y + h), theme::u32(theme::mp_text));
    }
    ImGui::Dummy(ImVec2(w, channels * line + fs * 0.25f));
}

static const char *channels_name(int ch) {
    switch (ch) {
    case 1: return "mono";
    case 2: return "stereo";
    case 3: return "2.1";
    case 4: return "quad";
    case 5: return "4.1";
    case 6: return "5.1";
    case 7: return "6.1";
    case 8: return "7.1";
    }
    return "unknown";
}

static void tab_audio(void) {
    opt_begin("##audio", ImGui::GetFontSize() / 34);
    opt_section("Sound");
    float pct = roundf(g_settings.volume * 100);
    if (opt_slider("Volume", &pct, 0, 200, 5, 100, "%g%%",
                   "The game's volume. 100% is the game's own level; above it, louder."))
        g_settings.volume = pct / 100.0f;
    if (int ch = audio_output_channels(NULL)) volume_meter(ch);
    {   // (runtime/services/audio.c out_channels / speaker_layout)
        const char *outs[SPEAKERS_COUNT] = {"Auto", "Stereo", "5.1 surround", "7.1 surround"};
        int dev, out = audio_output_channels(&dev);  // (0 on the start screen: the game's sound isn't open yet)
        char now[200] = "", desc[1000];
        if (out && dev && dev != out)
            snprintf(now, sizeof now, "\n\nPlaying now: %s, mixed to your %s output.", channels_name(out), channels_name(dev));
        else if (out)
            snprintf(now, sizeof now, "\n\nPlaying now: %s.", channels_name(out));
        snprintf(desc, sizeof desc,
                 "The game mixes its sound in 5.1 surround - front, center, rear and subwoofer - as a Switch does for a "
                 "TV or receiver with surround sound. Auto: as your sound output is set up (on Windows: Sound "
                 "settings, the output's speaker setup) - stereo on headphones and most TVs and monitors. Stereo: the "
                 "center and rear folded into the two sides. 5.1 surround: the game's six channels as they are. 7.1 "
                 "surround: the same on eight speakers, each rear channel shared by the side and back speakers (the "
                 "game has no 7.1 mix of its own).%s", now);
        opt_choice("Speakers", &g_settings.speakers, outs, SPEAKERS_COUNT, SPEAKERS_AUTO, desc);
    }
    opt_toggle("Room reverb", &g_settings.reverb, true,
               "The game's echo in caves, ruins and big rooms.");
    // (LAS Recomp's "Movie audio" - Link's Awakening's opening and ending - isn't shown; primerecomp.ini movie_audio
    // still mutes Metroid Prime's movies, the game over one among them)
    // (Rumble: the Input tab)
    opt_end();
}

// Save sync (runtime/save_sync.c), under Quit while it's on: where the save stands with the save server, and when
// this device and another both changed it, the two saves and the two answers (each asked again first, as Quit's)
static void save_sync_rows(void) {
    RecompSavesStatus st;
    recomp_saves_status(&st);
    if (st.phase == RECOMP_SAVES_OFF) return;
    static int ask;  // 0: the answers; 1: keep this device's?; 2: use the server's?
    bool conflict = st.phase == RECOMP_SAVES_CONFLICT;
    if (!conflict) ask = 0;
    if (ask && (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
        ask = 0;
    static const char *const states[] = {"Off", "Asking", "Up to date", "Uploading", "Downloading", "Two saves",
                                         "Not reachable", "Failed"};
    opt_section("Save sync");
    opt_action("Save server", st.phase >= 0 && st.phase < 8 ? states[st.phase] : "?", st.text);
    if (st.phase == RECOMP_SAVES_OFFLINE || st.phase == RECOMP_SAVES_FAILED) {
        if (opt_action("Try again", "", "Asks the save server again now (it's asked again by itself every minute too)."))
            recomp_saves_retry();
    }
    if (!conflict) return;
    char server[200], desc[400];
    snprintf(server, sizeof server, "%s, %s", st.server_device[0] ? st.server_device : "?", st.server_when);
    snprintf(desc, sizeof desc, "The newest save on the save server: the device that saved it, and when%s%s.",
             st.server_note[0] ? ". Where it was: " : "", st.server_note);
    opt_action("This device", st.local_when, "This device's save, and when it last changed.", true);
    opt_action("Server", server, desc, true);
    const char *keep = "This device's save goes up to the save server, and the other devices get it at their next "
                       "start. The server keeps the other save in its history.";
    const char *use = st.booted ? "The server's save replaces this device's when the game next starts (Quit to Start "
                                  "Screen, then PLAY); nothing goes up from here until then. This device's save is "
                                  "backed up first (save-sync/backups in PrimeRecomp's folder)."
                                : "The server's save replaces this device's. This device's save is backed up first "
                                  "(save-sync/backups in PrimeRecomp's folder).";
    if (!ask) {
        if (opt_action("Keep this device's save", "", keep)) ask = 1;
        if (opt_action("Use the server's save", "", use)) ask = 2;
    } else {
        if (opt_action(ask == 1 ? "Yes, keep this device's save" : "Yes, use the server's save", "", ask == 1 ? keep : use)) {
            if (ask == 1) recomp_saves_keep_local();
            else recomp_saves_use_server();
            ask = 0;
        }
        if (opt_action("Cancel", "", "Decide later: the question stays here and on the start screen.")) ask = 0;
    }
}

// Quit: back to the start screen (the game reboots to it - PrimeRecomp's own since 2026-10-23; e12a7f6 had a
// "Restart Game" here while it was still LAS Recomp's) or out to the desktop. Each asks first (progress since the
// last save is lost); B / Esc or Cancel backs out.
extern "C" void rt_request_reboot(int kind);  // runtime/main.c (RT_REBOOT_TITLE = 2: the start screen)
static void tab_quit(float scale, bool in_game) {
    static int ask;  // 0: the two choices; 1: start screen?; 2: desktop?
    if (ask && (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
        ask = 0;
    const char *lost = in_game ? "\n\nProgress since your last save is lost." : "";
    char d1[200], d2[200];
    snprintf(d1, sizeof d1, "Leaves the game for the PrimeRecomp start screen (PLAY starts it again).%s", lost);
    snprintf(d2, sizeof d2, "Closes PrimeRecomp.%s", lost);
    opt_begin("##quit", scale);
    opt_section("Save");  // (runtime/hle/saveanywhere.c)
    if (!in_game) opt_disable_next();
    if (opt_action("Save here", save_here_status(),
                   in_game ? "Saves your game now, in this room, as a save station does (F5 on a keyboard), with "
                             "everything you have now. Loading it starts you in this room: where you stood (Back to "
                             "the same spot) or at the room's start point.\n\nOn the game's pause screen or map it saves "
                             "once you're back in play. Not during a cutscene or a load."
                           : "Saves while you're playing."))
        save_here_request();
    opt_toggle("Back to the same spot", &g_settings.save_here_exact, true,
               "On: loading a save made with Save here puts you back where you stood. Off: at the room's start point, "
               "as the game does.\n\nA save made in the Morph Ball, or one from a save station, always starts at the "
               "room's start point.");
    opt_section("Quit");
    if (!ask) {
        if (!in_game) opt_disable_next();  // (already on it)
        if (opt_action("Quit to Start Screen", "", in_game ? d1 : "You're on the start screen.")) ask = 1;
        if (opt_action("Quit to Desktop", "", d2)) ask = 2;
    } else {
        if (opt_action(ask == 1 ? "Yes, quit to Start Screen" : "Yes, quit to Desktop", "", ask == 1 ? d1 : d2)) {
            settings_save();
            if (ask == 1) {
                rt_request_reboot(2);
                set_open(false);
            } else {
                SDL_Event q = {};
                q.type = SDL_EVENT_QUIT;
                SDL_PushEvent(&q);
            }
            ask = 0;
        }
        if (opt_action("Cancel", "", "Stays where you are.")) ask = 0;
    }
    save_sync_rows();
    opt_end();
}

// (LAS Recomp's Movement - "D-pad moves Link" would take Metroid Prime's visor / beam d-pad - and Button prompts -
// its glyph sheets - aren't shown)
// Input tab, "Wii Remote" (runtime/hle/wiimote.c): status, the pointer's calibration, and beside the rows the IR
// camera's view (1024 x 768) with its dots, the screen as the pointer's area sees it, and the pointer
static float wiimote_picture(ImDrawList *dl, ImVec2 o, float w, float h, void *) {
    WiimoteState s;
    wiimote_state(&s);
    float bw = fminf(w, h / 0.75f), bh = bw * 0.75f, k = bw / 480;
    if (bw < 60) return 0;
    dl->AddRectFilled(o, ImVec2(o.x + bw, o.y + bh), IM_COL32(12, 8, 6, 255));
    dl->AddRect(o, ImVec2(o.x + bw, o.y + bh), theme::u32(theme::mp_line, 0.7f), 0, 0, 1.5f * k);
    for (int i = 0; i < 4; i++)  // (the camera's image mirrored sideways, as the pointer reads it: wiimote.c pointer_raw)
        if (s.dots[i].valid)
            dl->AddCircleFilled(ImVec2(o.x + bw * (1 - s.dots[i].x / 1024.0f), o.y + bh * (s.dots[i].y / 768.0f)),
                                6 * k, IM_COL32(255, 255, 255, 255));
    float area = g_settings.wiimote_area, mx = g_settings.wiimote_mid[0], my = g_settings.wiimote_mid[1];
    ImVec2 c(o.x + bw * 0.5f, o.y + bh * 0.5f);
    ImVec2 sa(c.x + (mx - area) * bw * 0.5f, c.y - (my + area) * bh * 0.5f), sb(c.x + (mx + area) * bw * 0.5f, c.y - (my - area) * bh * 0.5f);
    dl->AddRect(sa, sb, theme::u32(theme::mp_line), 0, 0, 2 * k);  // (the screen within the camera's view)
    if (s.pointer_valid) {
        ImVec2 p(c.x + (mx + s.pointer[0] * area) * bw * 0.5f, c.y - (my + s.pointer[1] * area) * bh * 0.5f);
        dl->AddLine(ImVec2(p.x - 10 * k, p.y), ImVec2(p.x + 10 * k, p.y), theme::u32(theme::mp_bright), 3 * k);
        dl->AddLine(ImVec2(p.x, p.y - 10 * k), ImVec2(p.x, p.y + 10 * k), theme::u32(theme::mp_bright), 3 * k);
    }
    return bh;
}
static void wiimote_section(void) {
    WiimoteState w;
    wiimote_state(&w);
    bool on = g_settings.wiimote;
    char now[160], d[900];
    if (!on) snprintf(now, sizeof now, "Off");
    else if (!w.connected) snprintf(now, sizeof now, "Looking for one...");
    else snprintf(now, sizeof now, "%s: battery %.0f%%%s", w.name, w.battery, w.nunchuk ? ", Nunchuk" : ", no Nunchuk");
    snprintf(d, sizeof d, "Now: %s\n\nMayflash DolphinBar: set it to mode 4 (its mode button until light 4), plug it in, press its "
             "sync button and the remote's red sync button (under the battery cover). A remote paired with the PC's own "
             "Bluetooth works too. The game finds it within a few seconds.", now);
    if (opt_toggle("Use a Wii Remote", &g_settings.wiimote, true, d)) settings_save();
    if (!on || !w.connected) return;
    static uint64_t calibrate_at;  // (a countdown: click, then point at the screen's middle)
    uint64_t t = SDL_GetTicks();
    if (calibrate_at && t >= calibrate_at) {
        calibrate_at = 0;
        if (wiimote_calibrate_middle()) settings_save();
    }
    char value[64];
    if (calibrate_at) snprintf(value, sizeof value, "Point at the middle... %llu", (unsigned long long)((calibrate_at - t) / 1000 + 1));
    else if (w.pointer_valid) snprintf(value, sizeof value, "%+.2f, %+.2f", w.pointer[0], w.pointer[1]);
    else snprintf(value, sizeof value, "Sensor bar not seen");
    if (opt_action("Center the pointer", value,
                   "Once (it remembers): select this, then point at the middle of your screen until the countdown ends. Or point "
                   "there and press Home.\n\nAiming uses the game's own Pointer controls: pause, Options -> Controls -> Control "
                   "Scheme -> Pointer. Laid out like Metroid Prime: Trilogy: A shoots, B jumps, Z locks on, C morphs, + fires a "
                   "missile, the d-pad picks visors, hold - and push the stick to pick a beam, 2 the map, 1 the pause menu, the "
                   "Nunchuk's stick moves.") && !calibrate_at)
        calibrate_at = t + 3000;
    opt_desc_picture(wiimote_picture, NULL);
    if (opt_slider("Pointer area", &g_settings.wiimote_area, 0.2f, 1.0f, 0.05f, 0.5f, "%.2f",
                   "How much of the sensor's view is the screen. A smaller area needs less movement to reach the screen's edges; "
                   "the game's own Aim Sensitivity sets how fast the view turns."))
        settings_save();
    opt_desc_picture(wiimote_picture, NULL);
    if (opt_slider("Pointer smoothing", &g_settings.wiimote_smooth, 0.0f, 0.9f, 0.05f, 0.3f, "%.2f",
                   "Steadies the pointer. Higher is steadier, and a little slower to follow."))
        settings_save();
    opt_desc_picture(wiimote_picture, NULL);
}

// A stick's picture beside its dead zone (runtime/hle/input.c dead_zone): full tilt the ring, the dead zone the shaded
// middle, the dot lit once it's past it. ud: 0 the left one, 1 the right
extern "C" bool input_raw_sticks(float out[4]);
static float stick_picture(ImDrawList *dl, ImVec2 at, float w, float h, void *ud) {
    int i = ud ? 1 : 0;
    float raw[4], fs = ImGui::GetFontSize(), r = fminf(w * 0.28f, (h - fs * 1.6f) * 0.5f), dz = g_settings.deadzone[i];
    if (r < 24) return 0;
    bool have = input_raw_sticks(raw);
    float k = r / 100;
    ImVec2 c(at.x + w * 0.5f, at.y + r + 4 * k);
    dl->AddCircleFilled(c, r, IM_COL32(12, 8, 6, 255), 64);
    dl->AddCircle(c, r, theme::u32(theme::mp_line), 64, 2 * k);
    if (dz > 0) dl->AddCircleFilled(c, fmaxf(r * dz, 2 * k), IM_COL32(120, 52, 16, 255), 48);
    if (i == 0 && g_settings.straight_deg > 0) {  // (the straight-ahead wedges: up and down)
        float a = g_settings.straight_deg * 3.14159265f / 180;
        for (int s = -1; s <= 1; s += 2)
            dl->AddTriangleFilled(c, ImVec2(c.x - r * sinf(a), c.y + s * r * cosf(a)),
                                  ImVec2(c.x + r * sinf(a), c.y + s * r * cosf(a)), IM_COL32(96, 42, 14, 255));
    }
    char t[48] = "No controller";
    if (have) {
        float x = raw[2 * i], y = raw[2 * i + 1], m = sqrtf(x * x + y * y), s = m > 1 ? 1 / m : 1;  // (a square stick's
        dl->AddCircleFilled(ImVec2(c.x + x * s * r, c.y - y * s * r), 8 * k,                         // corners: on the ring)
                            theme::u32(m > dz ? theme::mp_bright : theme::mp_text_dim), 24);
        snprintf(t, sizeof t, "Stick at %.0f%%", fminf(m, 1) * 100);
    }
    dl->AddText(ImVec2(c.x - ImGui::CalcTextSize(t).x * 0.5f, c.y + r + fs * 0.4f), theme::u32(theme::mp_text_dim), t);
    return 2 * r + fs * 1.6f;
}
static void sticks_section(void) {
    static const char *const names[2] = {"Left stick dead zone", "Right stick dead zone"};
    for (int i = 0; i < 2; i++) {
        float pct = roundf(g_settings.deadzone[i] * 100);
        if (opt_slider(names[i], &pct, 0, DEADZONE_MAX * 100, 1, 5, "%.0f%%",
                       "A stick inside its dead zone counts as let go: one that rests a little off its middle - most do - no "
                       "longer walks Samus or turns the view. Past it the stick counts up from zero, so full tilt is still "
                       "full.\n\nRaise it if the dot stays lit with the stick let go, lower it if small moves are lost.\n\nTo look "
                       "up and down the other way, use the game's own setting: pause, Options -> Controls -> Invert Y-Axis.")) {
            g_settings.deadzone[i] = roundf(pct) / 100;
            settings_save();
        }
        opt_desc_picture(stick_picture, (void *)(intptr_t)i);
    }
    // (runtime/hle/input.c straight_snap)
    if (opt_int("Left stick straight ahead", &g_settings.straight_deg, 0, STRAIGHT_MAX, 1, 0, "%d degrees",
                "The left stick pushed within this angle of straight forward or back counts as dead straight (the wedges in its "
                "picture).\n\nFor the game's Classic controls and Legacy sticks, where pushing the stick sideways turns Samus: a "
                "stick in a round gate is rarely pushed exactly straight, so she walks in curves. 8 to 10 degrees is about a "
                "GameCube stick's notch.", "Off"))
        settings_save();
    opt_desc_picture(stick_picture, NULL);
}

// Report bugs (runtime/report.c): the Bug report form's questions, the log to send with it, and sending it to the
// project's GitHub Issues under the player's own GitHub account - the log always goes with it (no log, no report).
// The same page on the start screen's Settings and in the game (where this run's log is the one by default).
static std::string when_text(int64_t t) {  // "Nov 21, 18:23"
    time_t tt = (time_t)t;
    struct tm *lt = localtime(&tt);
    char b[64] = "";
    if (lt) strftime(b, sizeof b, "%b %d, %H:%M", lt);
    return b;
}

static void open_file(const char *path) {  // (its own program: a text editor for a log, the file manager for a folder)
    char url[1200];
    snprintf(url, sizeof url, "file://%s%s", path[0] == '/' ? "" : "/", path);
    for (char *c = url; *c; c++) if (*c == '\\') *c = '/';
    SDL_OpenURL(url);
}

static void tab_report(bool in_game) {
    static ReportForm f;  // (kept while PrimeRecomp runs: closing the menu doesn't lose what was typed)
    static bool own_copy, log_ok, setup_filled, shot_test = getenv("LARECOMP_REPORT_TEST") != NULL;
    static int log_sel = -1, was_state = -1;
    if (!setup_filled) {
        report_setup_text(f.setup, sizeof f.setup);
        setup_filled = true;
        if (shot_test) {  // (test: a page filled in, for a screenshot)
            snprintf(f.title, sizeof f.title, "The game froze when the door to the Ruined Courtyard opened");
            snprintf(f.what, sizeof f.what, "The picture stopped for about five seconds and the sound stuttered.");
            snprintf(f.where, sizeof f.where, "Phendrana Drifts, Ruined Courtyard, the door from the Ruins Entryway. Every time.");
        }
    }
    ReportState rs;
    report_state(&rs);
    ReportLog logs[2];
    int nlogs = report_logs(logs);
    if (log_sel < 0 || log_sel >= nlogs) log_sel = !in_game && nlogs > 1 ? 1 : 0;  // (the start screen: the run before)
    // the code shown: GitHub's page opens; on the start screen the code goes on the clipboard too, to paste there (SDL's
    // clipboard is the main thread's: the in-game menu is drawn on the render thread)
    static bool clipped;
    if (rs.state == REP_AUTHORIZE && was_state != REP_AUTHORIZE) {
        clipped = !in_game && SDL_SetClipboardText(rs.user_code);
        SDL_OpenURL(rs.verify_url);
    }
    was_state = rs.state;
    float scale = ImGui::GetFontSize() / 34;  // (as the other option-row pages)

    opt_begin("##report", scale);
    opt_section("Your report");
    auto text_row = [&](const char *label, char *buf, size_t cap, const char *desc) {
        std::string d = desc;
        if (buf[0]) d += std::string("\n\nNow: ") + buf;
        opt_text(label, buf, cap, "Not filled in", d.c_str());
    };
    text_row("Title", f.title, sizeof f.title, "The issue's title: a few words on what went wrong, e.g. \"Freeze when the "
             "Ruined Courtyard's door opens\". One problem per report, please.");
    text_row("What happened", f.what, sizeof f.what, "What you saw or heard, and what you expected instead.");
    text_row("Where and how", f.where, sizeof f.where, "Where, and how to make it happen: the room (the map names it) or the "
             "menu, cutscene or start screen, and the moment. Does it happen every time? The steps to get there help a lot.");
    text_row("Your setup", f.setup, sizeof f.setup, "Filled in from what PrimeRecomp knows: your controller, whether you "
             "started it from Steam, your display, the frame rate, HDR, the upscaler, mods and your graphics card. Add your "
             "CPU, the aspect ratio you play at, or anything else that may matter.");

    opt_section("The log");
    for (int i = 0; i < nlogs; i++) {
        char label[160], desc[600];
        long long kb = (logs[i].size + 1023) / 1024;  // (a few bytes: 1 KB, not 0)
        if (logs[i].this_run)
            snprintf(label, sizeof label, "This run's log  (%lld KB)", kb);
        else
            snprintf(label, sizeof label, "%s  (%s, %lld KB)", i == 0 ? "An earlier run's log" : "The run before's log",
                     when_text(logs[i].modified).c_str(), kb);
        std::string which = logs[i].this_run ? "the log of the run you're in now"
                                             : "last written " + when_text(logs[i].modified);
        snprintf(desc, sizeof desc, "%s - %s. Send the log of the run where the problem happened: each start of "
                 "PrimeRecomp renames the last log to primerecomp.previous.log and begins a new one, so after a crash or "
                 "a freeze it's the run before's. It's sent along with the report, always, with your home folder written "
                 "as ~ in it.", logs[i].name, which.c_str());
        if (opt_radio(label, log_sel == i, desc)) log_sel = i;
    }
    if (!nlogs) {
        opt_disable_next();
        opt_action("No log found", "", "PrimeRecomp writes no log file in this run (it was started from a terminal, or "
                   "with what it prints sent elsewhere), and there's none from an earlier run. A report can't be sent "
                   "without one: start PrimeRecomp the usual way, make the problem happen, then report it.");
    } else if (opt_action("Open the log", "", "Opens the chosen log, so you can see what's sent.")) {
        open_file(logs[log_sel].path);
    }

    opt_section("Before you send it");
    if (opt_check("My own copy of the game, v1.0.0", own_copy, "", "I'm playing my own copy of Metroid Prime "
                  "Remastered for Nintendo Switch, version 1.0.0 (no updates)."))
        own_copy = !own_copy;
    if (opt_check("The log is from the problem's run", log_ok, "", "The log chosen above is from the run where the "
                  "problem happened, not from a later start of PrimeRecomp."))
        log_ok = !log_ok;
    if (opt_check("I looked at the open issues", f.checked_issues, "", "This problem isn't on the open issues yet "
                  "(See the open issues, below, opens them in your browser). If it is, add to that one on GitHub instead."))
        f.checked_issues = !f.checked_issues;
    if (opt_action("See the open issues", "", "Opens the project's issues on GitHub in your browser.")) {
        char url[200];
        snprintf(url, sizeof url, "https://github.com/%s/issues", report_repo());
        SDL_OpenURL(url);
    }

    opt_section("Send it to GitHub");
    bool ready = f.title[0] && f.what[0] && f.where[0] && nlogs && own_copy && log_ok;
    std::string missing;
    if (!f.title[0]) missing += "\n- the title";
    if (!f.what[0]) missing += "\n- what happened";
    if (!f.where[0]) missing += "\n- where and how";
    if (!nlogs) missing += "\n- a log";
    if (!own_copy) missing += "\n- the own-copy check";
    if (!log_ok) missing += "\n- the log check";
    static const char *const sign_desc = "The report goes on the project's GitHub Issues under your own GitHub account, "
        "so GitHub tells you when someone replies, and you can add screenshots or a video to it. Signing in shows a code: "
        "PrimeRecomp opens github.com/login/device in your browser (or open it on your phone) - enter the code there and "
        "authorize PrimeRecomp. No GitHub account? Making one is free. The sign-in is kept only until PrimeRecomp closes.";
    if (!report_available()) {
        opt_disable_next();
        opt_action("Sign in with GitHub", "", "Sending from here isn't set up in this build. Use the form on GitHub, "
                   "below: it opens in your browser with your answers filled in, and the log's folder opens beside it, "
                   "to drag the log into the form.");
    } else if (rs.state == REP_SIGNED_OUT) {
        if (opt_action("Sign in with GitHub", "", sign_desc)) report_sign_in();
    } else if (rs.state == REP_CODE) {
        opt_disable_next();
        opt_action("Signing in", "...", "Asking GitHub for a sign-in code.");
        if (opt_action("Cancel sign-in", "", "Stops signing in.")) report_sign_in_cancel();
    } else if (rs.state == REP_AUTHORIZE) {
        char desc[700];
        long left = (long)(rs.code_expires - time(NULL));
        snprintf(desc, sizeof desc, "Go to %s (in your browser, or on your phone), enter this code and authorize "
                 "PrimeRecomp.%s It works for %ld more minutes. Select this to open the page again.", rs.verify_url,
                 clipped ? " The code is on the clipboard too." : "", left > 0 ? (left + 59) / 60 : 0);
        if (opt_action("Enter this code on GitHub", rs.user_code, desc)) SDL_OpenURL(rs.verify_url);
        if (opt_action("Cancel sign-in", "", "Stops signing in.")) report_sign_in_cancel();
    } else if (rs.state == REP_SIGNED_IN) {
        std::string d = "Sends the report to the project's GitHub Issues, with the log chosen above: first the log (a "
                        "secret gist on your GitHub account, which the report links), then the report.";
        if (!ready) d = "Fill these in first:" + missing, opt_disable_next();
        if (opt_action("Send the report", "", d.c_str()) && ready && nlogs) {
            snprintf(f.log_path, sizeof f.log_path, "%s", logs[log_sel].path);
            snprintf(f.log_label, sizeof f.log_label, "%s", logs[log_sel].this_run ? "the log of the run it was sent from"
                     : log_sel == 1 ? "the log of the run before the one it was sent from" : "an earlier run's log");
            report_send(&f);
        }
        if (opt_action("Sign out", rs.login[0] ? rs.login : "", "Forgets the GitHub sign-in now (it's forgotten anyway "
                       "when PrimeRecomp closes)."))
            report_sign_out();
    } else if (rs.state == REP_SENDING) {
        opt_disable_next();
        opt_action(rs.step[0] ? rs.step : "Sending...", "", "Sending the log, then the report.");
    } else if (rs.state == REP_SENT) {
        char label[64];
        snprintf(label, sizeof label, "Open issue #%d", rs.issue_number);
        if (opt_action(label, "", "Sent. Opens your report on GitHub: add screenshots or a short video there (drag them "
                       "into a comment), and GitHub tells you when someone replies.") && rs.issue_url[0])
            SDL_OpenURL(rs.issue_url);
        if (opt_action("Write another report", "", "Clears the page for a new report (the setup stays).")) {
            f.title[0] = f.what[0] = f.where[0] = 0;
            f.checked_issues = false, own_copy = log_ok = false;
            report_sent_done();
        }
    }
    if (rs.state != REP_SENT && rs.state != REP_SENDING &&
        opt_action("Use the form on GitHub instead", "", "Opens the Bug report form in your browser with your answers "
                   "filled in, and the log's folder beside it: drag the log into the form's Log box, then submit it there. "
                   "The form needs a GitHub account too.")) {
        char url[8192];
        report_form_url(&f, url, sizeof url);
        SDL_OpenURL(url);
        if (nlogs) {  // (its folder)
            std::string dir = logs[log_sel].path;
            size_t cut = dir.find_last_of("/\\");
            if (cut != std::string::npos) open_file(dir.substr(0, cut).c_str());
        }
    }
    if (rs.state == REP_SENT) {
        ImGui::Dummy(ImVec2(0, 10 * scale));
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored(theme::good, "Sent: issue #%d, with the log. Thank you!", rs.issue_number);
        ImGui::PopTextWrapPos();
    } else if (rs.error[0]) {
        ImGui::Dummy(ImVec2(0, 10 * scale));
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored(theme::bad, "%s", rs.error);
        ImGui::PopTextWrapPos();
    }
    opt_end();
}

// Input: the controller's gyro, rumble and sticks, the keyboard and mouse, the Wii Remote (runtime/hle/input.c,
// motion.c, rumble.c, wiimote.c). The buttons' bindings: the Controls tab.
static void tab_input(void) {
    char buf[1400];
    auto toggle = [](const char *label, bool *v, bool def, const char *desc) {
        if (opt_toggle(label, v, def, desc)) settings_save();
    };
    opt_begin("##input", ImGui::GetFontSize() / 34);
    opt_section("Controller");
    {   // (runtime/hle/motion.c)
        const char *direct = motion_direct();
        char now[160];
        if (direct) snprintf(now, sizeof now, "the %s's own gyro, read beside Steam Input", direct);
        else snprintf(now, sizeof now, "%s", motion_available() ? "gyro found" : "no gyro found");
        snprintf(buf, sizeof buf,
                 "Your controller's gyro drives the game's own motion aiming, as a Joy-Con or Pro Controller does on the "
                 "Switch.\n\nNow: %s.\n\nPick it in the game: pause, Options -> Controls -> Control Scheme -> Pointer (aim and turn "
                 "by pointing, as on the Wii) or Hybrid (sticks, aiming by motion). The game then asks to calibrate: lay the "
                 "controller flat for a moment.\n\nNeeds a controller with a gyro: Steam Deck, Steam Controller, DualSense, "
                 "DualShock 4, Switch Pro Controller, Joy-Con (Xbox controllers have none). Works through Steam Input too: the "
                 "real controller's gyro is read directly, and Steam keeps the buttons and sticks.", now);
        toggle("Gyro aiming", &g_settings.gyro, true, buf);
    }
    {   // (runtime/hle/rumble.c)
        const char *now = rumble_output_name();
        snprintf(buf, sizeof buf, "The game's rumble on the controller (missiles, damage...).\n\nYour controller now: %s.", now ? now : "none connected");
        toggle("Rumble", &g_settings.rumble, true, buf);
        opt_indent(1);
        if (!g_settings.rumble) opt_disable_next();
        toggle("HD rumble", &g_settings.hd_rumble, true,
               "The game's own rumble as a Switch plays it - two tones at the frequencies the game asks for, from soft taps to "
               "heavy thuds - on a Nintendo Switch Pro Controller, a single Joy-Con, or a DualSense connected by USB (its "
               "haptics).\n\nOthers - Xbox, DualShock 4, a DualSense on Bluetooth, Joy-Con pairs, Steam Input - rumble with their "
               "two motors either way.");
        float pct = roundf(g_settings.rumble_strength * 100);
        if (!g_settings.rumble) opt_disable_next();
        if (opt_slider("Rumble strength", &pct, 0, RUMBLE_STRENGTH_MAX * 100, 10, 100, "%.0f%%",
                       "100% is the game's own. On a controller with two motors (Xbox, DualShock) the game's gentle rumbles are "
                       "boosted to be felt.")) {
            g_settings.rumble_strength = pct / 100;
            settings_save();
        }
        opt_indent(-1);
    }
    opt_section("Controller sticks");
    sticks_section();
    // (Flick stick and Legacy sticks: one or the other)
    if (g_settings.legacy_sticks && !g_settings.flick_stick) opt_disable_next();
    toggle("Flick stick", &g_settings.flick_stick, false,
           "Push the right stick all the way out and Samus turns to face that way at once: up is ahead, right a quarter turn "
           "right, down behind you. Keep it out and turn it round, and she turns with it. Let it back in to stop.\n\nLook up and "
           "down with the gyro (Gyro aiming above, with the game's Hybrid or Pointer controls) or the mouse; the right stick no "
           "longer does. In the Morph Ball and while locked on the stick works as before.\n\nNot together with Legacy sticks.");
    // (runtime/hle/game.c legacy_frame; issue #68)
    if (g_settings.flick_stick && !g_settings.legacy_sticks) opt_disable_next();
    toggle("Legacy sticks", &g_settings.legacy_sticks, false,
           "The left stick walks forward and back and turns Samus; the right stick looks up and down and strafes, as the Legacy "
           "stick layout of many shooters.\n\nFor the game's Dual Stick controls (pause, Options -> Controls -> Control Scheme); "
           "the other schemes keep the sticks as they are. In the Morph Ball, and while locked on (circling the target), the "
           "left stick works as before.\n\nNot together with Flick stick.");
    // (runtime/hle/input.c fill_state; issues #91, #112)
    toggle("Swap map sticks", &g_settings.swap_map_sticks, false,
           "On the map screen the left stick moves the map around and the right stick turns it, as the sticks move and look in "
           "play. The game has them the other way round, and the map's prompts still show its own sticks.");
    static const char *const inv = "On the map screen the stick that turns the map turns it the other way: the left stick, or the "
                                   "right one with Swap map sticks, and W A S D on the keyboard. Moving the map around stays as "
                                   "it is.";
    toggle("Invert map left and right", &g_settings.invert_map_x, false, inv);
    toggle("Invert map up and down", &g_settings.invert_map_y, false, inv);

    opt_section("Keyboard and mouse");
    {   // (runtime/hle/bindings.c: the keyboard-only layout's own bindings; input.c: the mouse left alone, key_ease)
        char shoot[64], lock[64], now[200] = "";
        if (g_settings.keyboard_only) {
            bind_key_combo_name(BIND_ZR, shoot, sizeof shoot);
            bind_key_combo_name(BIND_ZL, lock, sizeof lock);
            snprintf(now, sizeof now, "On now: %s shoots, %s locks on.\n\n", shoot, lock);
        }
        snprintf(buf, sizeof buf,
                 "%sPlay with the keyboard alone. The mouse isn't captured (it still points and clicks in menus), and the keyboard "
                 "gets bindings of its own (Controls tab), with keys for what the mouse did.\n\nBy default: W / S / A / D walk and "
                 "strafe, the arrows turn and look up and down, Left Shift (held) locks on and scans, Right Ctrl (Right Option on "
                 "a Mac) shoots and, held, charges; Enter shoots too, Space jumps, Left Ctrl is the Morph Ball, F a missile, X the "
                 "beam menu (and the Spring Ball), 1-4 the beams, Q / E / R / T the visors, Tab the map, Esc the pause menu.\n\nThe "
                 "keyboard and mouse bindings stay as they were, for when it's off.", now);
        if (opt_toggle("Keyboard only", &g_settings.keyboard_only, false, buf)) {
            bind_capture_cancel();
            bind_keyboard_only_set(g_settings.keyboard_only);
            settings_save();
        }
        opt_indent(1);
        if (!g_settings.keyboard_only) opt_disable_next();
        if (opt_slider("Turning keys ease in", &g_settings.key_turn_ease, 0, KEY_EASE_MAX, 0.05f, 0.2f,
                       g_settings.key_turn_ease <= 0 ? "Off" : "%.2f s",
                       "A tap of a turning key (the arrows) turns Samus a little, and a key held turns her faster until she turns at "
                       "full speed after this long, for fine aiming as well as quick turns. Off: full speed at once.\n\nWith "
                       "Keyboard only."))
            settings_save();
        opt_indent(-1);
    }
    bool no_mouse = g_settings.keyboard_only;  // (the mouse's own options: no mouse aim with Keyboard only)
    if (no_mouse) opt_disable_next();
    toggle("Mouse aim", &g_settings.mouse_aim, true,
           "The mouse turns Samus and aims up and down directly, as in a PC shooter (the game's Dual Stick control scheme). It's "
           "captured while you play and let go in menus. In the Morph Ball and while locked on it works the camera stick "
           "instead.");
    opt_indent(1);
    if (no_mouse) opt_disable_next();
    if (opt_slider("Mouse sensitivity", &g_settings.mouse_sens, MOUSE_SENS_MIN, MOUSE_SENS_MAX, g_settings.mouse_sens < 2 ? 0.05f : 0.25f, 1,
                   "%.2f", "How far the view turns as the mouse moves. 1 is 0.044 degrees per mouse count."))
        settings_save();
    if (no_mouse) opt_disable_next();
    toggle("Invert vertical", &g_settings.mouse_invert, false, "Moving the mouse forward looks down.");
    opt_indent(-1);
    // (runtime/hle/game.c mouse_flick; issue #89)
    if (no_mouse) opt_disable_next();
    toggle("Flick up: Spring Ball jump", &g_settings.mouse_flick_jump, false,
           "In the Morph Ball, push the mouse up quickly and Samus does a Spring Ball jump, as flicking the controller up does in "
           "the game's motion controls. A slow push up only moves the camera.\n\nIt presses the game's Spring Ball button, X, in "
           "the Dual Stick controls (the other control schemes have no Spring Ball button).");
    opt_section("Wii Remote");
    wiimote_section();
    opt_end();
}

// Controls: the buttons' bindings, for controllers and the keyboard (runtime/ui/controls_ui.mm), and the menu's keys.
// (Sticks, gyro, rumble, mouse, Wii Remote: the Input tab.)
static void tab_controls(void) { controls_bindings_draw(ImGui::GetFontSize() / 34); }

// Reboot (runtime/main.c): the game is gone - menu and name dialog close; the ImGui context stays.
RT_ON_RESET(menu_reset) {
    set_open(false);
    g_kbd = 0;
    osk_cancel();
    pthread_mutex_lock(&q_lock);
    q_events.clear();
    pthread_mutex_unlock(&q_lock);
}

static void keyboard_draw(ImGuiIO &io, float scale) {
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), io.DisplaySize, IM_COL32(0, 0, 0, 120));
    float w = fminf(io.DisplaySize.x * 0.9f, 1100 * scale);
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(w, 0), ImGuiCond_Always);
    ImGui::Begin("##kbd", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                                    ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::PushFont(g_font_big);
    ImGui::TextColored(theme::heading, "Enter your name");
    ImGui::PopFont();
    static bool was_open, was_pad;
    bool pad = g_last_pad.load(), appearing = !was_open || pad != was_pad;  // (switching device: focus the new one)
    was_open = true, was_pad = pad;
    if (!pad) {  // keyboard: type straight into the field
        if (appearing) ImGui::SetKeyboardFocusHere();
        ImGui::SetNextItemWidth(-1);
        ImGui::PushFont(g_font_big);
        ImGui::InputText("##name", g_kbd_text, (size_t)(g_kbd_max * 4 + 1 < (int)sizeof g_kbd_text ? g_kbd_max * 4 + 1 : sizeof g_kbd_text),
                         ImGuiInputTextFlags_CallbackCharFilter,
                         [](ImGuiInputTextCallbackData *d) -> int { return d->EventChar < 0x20 ? 1 : 0; });
        ImGui::PopFont();
        if ((int)strlen(g_kbd_text) > g_kbd_max) g_kbd_text[g_kbd_max] = 0;
        ImGui::TextDisabled("Enter  confirm      Esc  cancel      (%d / %d)", (int)strlen(g_kbd_text), g_kbd_max);
    } else {  // controller: on-screen keyboard (osk.mm, shared with our menus' text fields)
        int r = osk_keys(g_kbd_text, sizeof g_kbd_text, g_kbd_max, appearing, scale, g_font_big);
        if (r) g_kbd = r > 0 ? 2 : 3;  // (Start / + confirms in menu_handle_event too)
    }
    ImGui::End();
    if (g_kbd.load() != 1) was_open = false;
}

// Game thread (runtime/hle/swkbd.c): show the dialog, re-present the last frame until it's answered.
// Returns 1 confirmed (out = text, UTF-8), 0 cancelled.
extern "C" int menu_keyboard_run(const char *initial, int max_len, char *out, int cap) {
    extern void backend_represent(void);
    snprintf(g_kbd_text, sizeof g_kbd_text, "%s", initial ? initial : "");
    g_kbd_max = max_len > 0 && max_len < (int)sizeof g_kbd_text / 4 ? max_len : 8;
    input_reset();
    g_kbd = 1;
    // (test) LARECOMP_KBD_AUTO=<text>: answer at once
    if (getenv("LARECOMP_KBD_AUTO")) { snprintf(g_kbd_text, sizeof g_kbd_text, "%s", getenv("LARECOMP_KBD_AUTO")); g_kbd = 2; }
    while (g_kbd.load() == 1 && !g_rt_unwind) {  // ~60 Hz (a reboot cancels)
        uint64_t t0 = SDL_GetTicks();
        backend_represent();
        uint64_t dt = SDL_GetTicks() - t0;
        if (dt < 16) SDL_Delay((uint32_t)(16 - dt));
    }
    bool ok = g_kbd.load() == 2 && g_kbd_text[0];
    if (ok) snprintf(out, cap, "%s", g_kbd_text);
    g_kbd = 0;
    input_reset();
    return ok;
}

// ---- the menu's screen: in game and the start screen's Settings (launcher.mm) ----
// It fills the window it's drawn into, edge to edge (it was a box in the middle, 1500 units wide at most; user
// 2026-12-31): the tabs in a bar across the top between the L1 / R1 buttons at its two ends, the page under it, what the
// buttons do in a bar along the bottom. The look stays the game's pause screens'. On screens wider than 21:9 the page and
// the tabs keep to the middle 21:9, the bars and the backdrop run on to the edges.
struct MenuFrame {
    ImVec2 a, b;        // the window
    float x0, x1;       // the page's left and right
    float bar, foot;    // where the top bar ends and the bottom one starts
    float top, bottom;  // the page's
};
static MenuFrame menu_frame(float scale) {
    MenuFrame f;
    f.a = ImGui::GetWindowPos();
    f.b = ImVec2(f.a.x + ImGui::GetWindowWidth(), f.a.y + ImGui::GetWindowHeight());
    float w = f.b.x - f.a.x, h = f.b.y - f.a.y, page = fminf(w, h * 2.42f), margin = (page > 1700 * scale ? 48 : 28) * scale;
    f.x0 = f.a.x + (w - page) * 0.5f + margin;
    f.x1 = f.b.x - (w - page) * 0.5f - margin;
    f.bar = f.a.y + 84 * scale;
    f.foot = f.b.y - 60 * scale;
    f.top = f.bar + 24 * scale;
    f.bottom = f.foot - 18 * scale;
    return f;
}

// Whether the controller was used last (the bars name its buttons), or the keyboard and mouse. LARECOMP_PAD_TYPE (test):
// always a controller, of that type.
bool menu_uses_pad(void) {  // (the start screen too: launcher.mm)
    static bool pad;
    static const bool test = getenv("LARECOMP_PAD_TYPE") != NULL;
    ImGuiIO &io = ImGui::GetIO();
    if (io.MouseDelta.x * io.MouseDelta.x + io.MouseDelta.y * io.MouseDelta.y > 4 || io.MouseWheel != 0) pad = false;
    for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; k++)
        if (ImGui::IsKeyDown((ImGuiKey)k)) {
            if (k >= ImGuiKey_GamepadStart && k <= ImGuiKey_GamepadRStickDown) pad = true;
            else if (k < ImGuiKey_GamepadStart) pad = false;
        }
    return pad || test;
}
// The controller's button that means `label` (BIND_A accepts, BIND_B goes back: key_from_pad) in its own words
static const char *menu_face_name(int label) {
    SDL_JoystickID which = g_last_pad_id.load();
    int fam = input_pad_family();
    for (int b : {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_NORTH})
        if (bind_face_label(which, (Uint8)b) == label) return bind_pad_label(b, fam);
    return label == BIND_A ? "A" : label == BIND_B ? "B" : "X";
}

// A button's name on a cut-corner cap, around c; its width
static float key_cap_width(const char *text, float px) { return fmaxf(ImGui::GetFont()->CalcTextSizeA(px, FLT_MAX, 0, text).x + px * 0.95f, px * 1.75f); }
static void key_cap(ImDrawList *dl, ImVec2 c, const char *text, float px, float k, bool lit) {
    float w = key_cap_width(text, px), h = px * 1.42f, tw = ImGui::GetFont()->CalcTextSizeA(px, FLT_MAX, 0, text).x;
    ImVec2 a(c.x - w * 0.5f, c.y - h * 0.5f), b(c.x + w * 0.5f, c.y + h * 0.5f);
    theme::chamfer_fill(dl, a, b, h * 0.26f, theme::u32(lit ? theme::mp_fill_hot : theme::mp_fill));
    if (lit) theme::chamfer_glow(dl, a, b, h * 0.26f, theme::mp_bright, 2.0f * k, k);
    else theme::chamfer_line(dl, a, b, h * 0.26f, theme::u32(theme::mp_line), 1.6f * k);
    dl->AddText(ImGui::GetFont(), px, ImVec2(c.x - tw * 0.5f, c.y - px * 0.5f), theme::u32(lit ? theme::mp_text : theme::mp_bright), text);
}

// The backdrop and the two bars, under everything else
static void menu_backdrop(const MenuFrame &f, float k) {
    ImDrawList *dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(f.a, f.b, theme::u32(theme::mp_bg));
    theme::dot_grid(dl, ImVec2(f.a.x, f.bar), ImVec2(f.b.x, f.foot), 26 * k, theme::u32(theme::mp_line, 0.07f));
    ImU32 hi = IM_COL32(74, 28, 8, 245), lo = IM_COL32(22, 9, 4, 245);
    dl->AddRectFilledMultiColor(f.a, ImVec2(f.b.x, f.bar), hi, hi, lo, lo);
    dl->AddRectFilledMultiColor(ImVec2(f.a.x, f.foot), f.b, lo, lo, hi, hi);
    for (float y : {f.bar, f.foot}) {  // (glowing edges, as the pause screens' frames)
        for (int i = 3; i >= 1; i--)
            dl->AddLine(ImVec2(f.a.x, y), ImVec2(f.b.x, y), theme::u32(theme::mp_line, 0.08f), (2 + i * 3.0f) * k);
        dl->AddLine(ImVec2(f.a.x, y), ImVec2(f.b.x, y), theme::u32(theme::mp_line, 0.9f), 2 * k);
    }
}

// The bottom bar: what the buttons do (the mouse can press Close), and the version at its right end. True: Close.
static bool menu_footer(const MenuFrame &f, float k, bool in_game, bool can_close = true, bool binds = false) {
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImFont *font = ImGui::GetFont();
    float px = 25 * k, cy = (f.foot + f.b.y) * 0.5f, x = f.x0;
    char ver[64];
    snprintf(ver, sizeof ver, "PrimeRecomp %s", rt_version());
    float vx = f.x1 - font->CalcTextSizeA(px, FLT_MAX, 0, ver).x;
    dl->AddText(font, px, ImVec2(vx, cy - px * 0.5f), theme::u32(theme::mp_text_dim), ver);
    bool pad = menu_uses_pad(), closed = false;
    const struct { const char *cap, *what; bool close, on; } hints[] = {
        {pad ? "D-pad" : "Arrows", "Move, change", false, true},
        {pad ? menu_face_name(BIND_A) : "Enter", "Select", false, true},
        {pad ? menu_face_name(BIND_X) : "Del", "Default", false, binds},
        {pad ? menu_face_name(BIND_B) : "Esc", in_game ? "Close" : "Back", true, can_close},
    };
    for (auto &h : hints) {
        if (!h.on) continue;
        float cw = key_cap_width(h.cap, px), tw = font->CalcTextSizeA(px, FLT_MAX, 0, h.what).x, w = cw + 12 * k + tw;
        if (x + w > vx - 24 * k) break;
        bool lit = false;
        if (h.close) {
            ImGui::SetCursorScreenPos(ImVec2(x, f.foot));
            closed = ImGui::InvisibleButton("##close", ImVec2(w, f.b.y - f.foot));
            lit = ImGui::IsItemHovered();
        }
        key_cap(dl, ImVec2(x + cw * 0.5f, cy), h.cap, px, k, lit);
        dl->AddText(font, px, ImVec2(x + cw + 12 * k, cy - px * 0.5f), theme::u32(lit ? theme::mp_bright : theme::mp_text), h.what);
        x += w + 40 * k;
    }
    return closed;
}

// The tabs and their pages, between the bars (in_game false: nothing of the game is loaded yet; prelaunch: the start
// screen's own first tab, game files and fonts, drawn by launcher.mm).
static void tabs_body(float scale, bool in_game, void (*prelaunch)(float), const MenuFrame &fr) {
    // (id: the page; -1 = Prelaunch)
    struct Tab { const char *name; int id; bool on; };
    Tab tabs[16];
    int ntabs = 0;
    if (prelaunch) tabs[ntabs++] = {"Prelaunch", -1, true};
    // (ids 2-4 were LAS Recomp's Save Editor, Randomizer and Warp, 5 and 6 its Cheats and Gameplay - now Metroid
    // Prime's; ids stay: test hooks)
    // (Cosmetics, id 7: LAS Recomp's tunic / heart colors - nothing to recolor in Metroid Prime, so not shown)
    // (Mods, id 2: emulator mods and texture mods)
    // (Report bugs, id 10: runtime/report.c - a bug report to GitHub Issues with the log)
    // (Progress, id 11: completion, runtime/ui/achievements_ui.mm - 12 was Completion's own tab; Achievements, id 15:
    // the achievements and RetroAchievements, back on a tab of their own - user 2026-12-09)
    // (Display, id 0, was Video; Graphics, id 13, its rendering half; Input, id 14, the Controls tab's sticks, mouse
    // and Wii Remote with Gameplay's gyro and Audio's rumble - user 2026-11-29: less on each tab)
    static const char *names[] = {"Display", "Audio", "Mods", "", "", "Cheats", "Gameplay", "", "Controls", "Quit",
                                  "Report bugs", "Progress", "", "Graphics", "Input", "Achievements", "Costumes"};
    // Gameplay, Costumes, Display, Graphics, Audio, Controls, Input, Mods, Cheats, Progress, Achievements, Report bugs,
    // Quit
    static const int order[] = {6, 16, 0, 13, 1, 8, 14, 2, 5, 11, 15, 10, 9};
    if (g_tab == 12) g_tab = 11;
    if (g_tab_request == 12) g_tab_request = 11;
    if (g_tab_request_ext == 12) g_tab_request_ext = 11;
    for (int i : order)  // (Quit: in game only - the start screen has its own QUIT)
        if (i != 9 || !prelaunch) tabs[ntabs++] = {names[i], i, true};
    int cur = 0;  // g_tab / g_tab_request hold ids
    for (int i = 0; i < ntabs; i++) if (tabs[i].id == g_tab) cur = i;
    if (!tabs[cur].on) cur = 0;
    // L/R (or Q/E) switch tabs, skipping grayed-out ones (not while typing: Q / E are letters then, and the on-screen
    // keyboard has the controller)
    if (g_tab_request_ext >= 0) { g_tab_request = g_tab_request_ext; g_tab_request_ext = -1; }
    bool any_popup = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId), typing = ui_text_busy();
    static int focused_tab = -99;  // the tab the controller's cursor is on (from the frame before; -99: none)
    if (!any_popup && !typing) {
        int step = ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false) || ImGui::IsKeyPressed(ImGuiKey_E, false) ? 1
                 : ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false) || ImGui::IsKeyPressed(ImGuiKey_Q, false) ? -1 : 0;
        if (step) {
            int i = cur;
            do i = (i + step + ntabs) % ntabs; while (!tabs[i].on);
            g_tab_request = tabs[i].id;
            // the cursor on the tab bar goes along (left behind, A on it switched straight back; user 2026-10-11)
            if (focused_tab != -99) g_focus_tab = tabs[i].id, g_focus_frames = 0;
        }
    }
    // Down with the cursor on the tab bar: the page's first row
    bool down_from_tab = focused_tab != -99 && ImGui::GetCurrentContext()->NavCursorVisible && !any_popup &&
                         (ImGui::IsKeyPressed(ImGuiKey_GamepadDpadDown) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickDown) ||
                          ImGui::IsKeyPressed(ImGuiKey_DownArrow));
    opt_focus_first(down_from_tab);
    // the tabs as the pause screens' buttons (style_init leaves ImGui's own tab shapes clear): cut-corner boxes drawn
    // under the labels - a second draw channel for the labels, the shapes put in the first as each tab is laid out
    ImDrawList *tdl = ImGui::GetWindowDrawList();
    ImDrawListSplitter tsplit;
    tsplit.Split(tdl, 2);
    tsplit.SetCurrentChannel(tdl, 1);
    // L1 / R1 (Q / E) at the bar's two ends: pressed or clicked, the tab before / after
    ImFont *font = ImGui::GetFont();
    bool pad = menu_uses_pad();
    const char *prev = pad ? bind_pad_label(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, input_pad_family()) : "Q";
    const char *next = pad ? bind_pad_label(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, input_pad_family()) : "E";
    float cap_px = 32 * scale, cap_w = fmaxf(key_cap_width(prev, cap_px), key_cap_width(next, cap_px)), mid = (fr.a.y + fr.bar) * 0.5f;
    for (int side = -1; side <= 1; side += 2) {
        float cx = side < 0 ? fr.x0 + cap_w * 0.5f : fr.x1 - cap_w * 0.5f;
        ImGui::SetCursorScreenPos(ImVec2(cx - cap_w * 0.5f, fr.a.y));
        if (ImGui::InvisibleButton(side < 0 ? "##prev" : "##next", ImVec2(cap_w, fr.bar - fr.a.y)) && !any_popup) {
            int i = cur;
            do i = (i + side + ntabs) % ntabs; while (!tabs[i].on);
            g_tab_request = tabs[i].id;
        }
        bool down = !typing && (side < 0 ? ImGui::IsKeyDown(ImGuiKey_GamepadL1) || ImGui::IsKeyDown(ImGuiKey_Q)
                                         : ImGui::IsKeyDown(ImGuiKey_GamepadR1) || ImGui::IsKeyDown(ImGuiKey_E));
        key_cap(tdl, ImVec2(cx, mid), side < 0 ? prev : next, cap_px, scale, down || ImGui::IsItemHovered());
    }
    // the tabs share the room between them: each as wide as its label and an equal part of what's left. Labels too long
    // for the bar together (a narrow window): all of them smaller, none cut short (ImGui's TabItemCalcSize: label + 2 x
    // padding + 1)
    float tabs_x0 = fr.x0 + cap_w + 20 * scale, tabs_x1 = fr.x1 - cap_w - 20 * scale, room = tabs_x1 - tabs_x0;
    float labels = 0, gaps = ImGui::GetStyle().ItemInnerSpacing.x * (ntabs - 1) + ntabs + 2, tab_font = 1;
    for (int k = 0; k < ntabs; k++) {
        char l[64];
        snprintf(l, sizeof l, " %s ", tabs[k].name);
        labels += ImGui::CalcTextSize(l).x;
    }
    if (labels + gaps > room) tab_font = fmaxf(0.5f, (room - gaps) / labels), labels *= tab_font;
    float tab_pad = fmaxf(0, (room - gaps - labels) / (2 * ntabs));
    ImGui::SetWindowFontScale(tab_font);
    float tab_h = font->FontSize * ImGui::GetIO().FontGlobalScale * tab_font + ImGui::GetStyle().FramePadding.y * 2;
    ImGui::SetCursorScreenPos(ImVec2(tabs_x0, mid - tab_h * 0.5f + 1.5f * scale));
    ImGuiWindow *win = ImGui::GetCurrentWindow();
    ImRect work = win->WorkRect;
    win->WorkRect.Max.x = tabs_x1;  // (the tab bar takes the window's width from here on: ours ends at the right cap)
    // (the bar keeps the padding it starts with to place the labels; each tab takes it again for its width)
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(tab_pad, ImGui::GetStyle().FramePadding.y));
    bool tab_bar = ImGui::BeginTabBar("##tabs", ImGuiTabBarFlags_NoTabListScrollingButtons);
    ImGui::PopStyleVar();
    win->WorkRect = work;
    if (tab_bar) {
        for (int k = 0; k < ntabs; k++) {
            const Tab &t = tabs[k];
            ImGuiTabItemFlags f = g_tab_request == t.id && t.on ? ImGuiTabItemFlags_SetSelected : 0;
            char lbl[64];
            snprintf(lbl, sizeof lbl, " %s ", t.name);  // (eleven tabs: tight, so none is cut short)
            ImGui::BeginDisabled(!t.on);  // (out of the game: Save Editor, Warp, Cheats)
            // focus (controller / keyboard): the tab lights up a little with a cyan bar along its bottom, instead of
            // ImGui's outline (it sits 4 px outside the tab and the tab bar's clipping could cut its top off on macOS)
            // (focused_tab: from the frame before - colors go in before the tab is drawn)
            bool lit = focused_tab == t.id && ImGui::GetCurrentContext()->NavCursorVisible;
            ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));
            if (lit) {  // (ImGui's own tab clear: the shape drawn below shows it lit)
                ImGui::PushStyleColor(ImGuiCol_Tab, ImVec4(0, 0, 0, 0));
                ImGui::PushStyleColor(ImGuiCol_TabHovered, ImVec4(0, 0, 0, 0));
            }
            if (g_focus_tab == -1 && !prelaunch) g_focus_tab = order[0];  // (no Prelaunch in game: the first tab)
            bool focus_here = g_focus_tab == t.id || (g_focus_tab == -100 && t.id == g_tab);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(tab_pad, ImGui::GetStyle().FramePadding.y));
            bool open = ImGui::BeginTabItem(lbl, NULL, f);
            ImGui::PopStyleVar();  // (the tab's own size only, not its page's controls)
            ImGui::PopStyleColor(lit ? 3 : 1);
            if (focus_here) {  // the controller's cursor starts on this tab (SetKeyboardFocusHere skips tabs: no tab stop)
                ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
                ImGui::SetNavCursorVisible(true);
                // a few frames: the page's child window appearing makes ImGui pick its first widget once it's laid out
                if (++g_focus_frames >= 4) g_focus_tab = -99, g_focus_frames = 0;
                else g_focus_tab = t.id;
            }
            {   // its shape: dim orange-brown; the open page's lit, with a glowing outline; the cursor's (controller /
                // keyboard focus) or the mouse's a little lit
                ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                a.x += 2 * scale, b.x -= 2 * scale, b.y -= 3 * scale;
                bool hot = lit || ImGui::IsItemHovered();
                float cut = (b.y - a.y) * 0.32f;
                ImVec4 fill = open ? theme::mp_fill_hot : hot ? ImVec4(0.46f, 0.18f, 0.05f, 0.88f) : theme::mp_fill;
                if (!t.on) fill.w *= 0.45f;
                tsplit.SetCurrentChannel(tdl, 0);
                theme::chamfer_fill(tdl, a, b, cut, theme::u32(fill));
                if (open || lit) theme::chamfer_glow(tdl, a, b, cut, theme::mp_bright, 2.0f * scale, scale, open ? 1 : 0.6f);
                else theme::chamfer_line(tdl, a, b, cut, theme::u32(theme::mp_line, t.on ? 0.6f : 0.25f), 1.2f * scale);
                tsplit.SetCurrentChannel(tdl, 1);
            }
            if (ImGui::IsItemFocused()) focused_tab = t.id;
            else if (focused_tab == t.id) focused_tab = -99;
            ImGui::EndDisabled();
            if (open) {
                g_tab = t.id;
                ImGui::SetWindowFontScale(1);
                ImGui::SetCursorScreenPos(ImVec2(fr.x0, fr.top));
                ImGui::BeginChild("##page", ImVec2(fr.x1 - fr.x0, fr.bottom - fr.top), ImGuiChildFlags_None,
                                  ImGuiWindowFlags_NavFlattened);
                switch (t.id) {
                case -1: prelaunch(scale); break;
                case 0: tab_display(); break;
                case 13: tab_graphics(); break;
                case 1: tab_audio(); break;
                case 2: tab_mods(); break;
                case 5: tab_cheats(); break;
                case 6: tab_gameplay(); break;
                case 8: tab_controls(); break;
                case 14: tab_input(); break;
                case 9: tab_quit(scale, in_game); break;
                case 10: tab_report(in_game); break;
                case 11: progress_tab(ImGui::GetFontSize() / 34); break;
                case 15: achievements_tab(ImGui::GetFontSize() / 34); break;
                case 16: costumes_tab(ImGui::GetFontSize() / 34, in_game); break;
                }
                static const char *scroll_test = getenv("LARECOMP_MENU_SCROLL");  // test hook: page scroll, 0..1
                if (scroll_test) ImGui::SetScrollY(ImGui::GetScrollMaxY() * (float)atof(scroll_test));
                ImGui::EndChild();
                ImGui::SetWindowFontScale(tab_font);
                ImGui::EndTabItem();
            }
        }
        g_tab_request = -2;
        opt_focus_first(false);  // (a page without option rows: nothing took it)
        ImGui::EndTabBar();
    }
    ImGui::SetWindowFontScale(1);
    tsplit.Merge(tdl);
}

// The whole of it, into the current window (its background left clear). True: Close was clicked.
static bool menu_screen(float scale, bool in_game, void (*prelaunch)(float)) {
    MenuFrame f = menu_frame(scale);
    menu_backdrop(f, scale);
    bool close = menu_footer(f, scale, in_game, true, g_tab == 8);
    tabs_body(scale, in_game, prelaunch, f);
    return close;
}

// The same screen for a page of its own, without tabs (the start screen's Game Files, launcher.mm): the backdrop and the
// bars with its title; its page's place in a / size. can_close false: no way back now (it's working). True: Close.
bool menu_page_frame(float scale, ImFont *title_font, const char *title, bool can_close, ImVec2 *a, ImVec2 *size) {
    MenuFrame f = menu_frame(scale);
    menu_backdrop(f, scale);
    float px = 46 * scale;
    ImGui::GetWindowDrawList()->AddText(title_font, px, ImVec2(f.x0, (f.a.y + f.bar - px) * 0.5f), theme::u32(theme::mp_bright), title);
    *a = ImVec2(f.x0, f.top), *size = ImVec2(f.x1 - f.x0, f.bottom - f.top);
    return menu_footer(f, scale, false, can_close);
}

// ... for the start screen's Settings (launcher.mm)
bool menu_tabs_draw(float scale, ImFont *font, ImFont *font_big, bool in_game, void (*prelaunch)(float)) {
    ImFont *f0 = g_font, *f1 = g_font_big;
    g_font = font, g_font_big = font_big;
    ImGuiStyle saved = ImGui::GetStyle();  // the menu's look (the start screen has its own style)
    style_init();
    ImGui::GetStyle().ScaleAllSizes(scale);
    bool close = menu_screen(scale, in_game, prelaunch);
    ImGui::GetStyle() = saved;
    g_font = f0, g_font_big = f1;
    return close;
}

// How a save made with Save here went, over the game at the bottom middle (it may run after the menu is closed)
static void save_notice_draw(ImVec2 disp, const char *text, float scale) {
    float size = g_menu_font->FontSize * scale * 0.8f, px = 26 * scale, py = 12 * scale;
    ImVec2 t = g_menu_font->CalcTextSizeA(size, FLT_MAX, 0, text);
    ImVec2 a((disp.x - t.x) * 0.5f - px, disp.y * 0.88f - t.y - 2 * py), b(a.x + t.x + 2 * px, a.y + t.y + 2 * py);
    ImDrawList *dl = ImGui::GetForegroundDrawList();
    theme::chamfer_fill(dl, a, b, 10 * scale, theme::u32(theme::mp_bg));
    theme::chamfer_line(dl, a, b, 10 * scale, theme::u32(theme::mp_line), 1.6f * scale);
    dl->AddText(g_menu_font, size, ImVec2(a.x + px, a.y + py), theme::u32(theme::mp_bright), text);
}

void menu_render(void *cmd, uint32_t target_w, uint32_t target_h) {
    const double tw = target_w, th = target_h;
    bool open = g_open.load();
    bool kbd = g_kbd.load() == 1;
    bool popup = achievements_popup_active(!open && !kbd);  // (one just earned: over the game, not over the menu)
    const char *notice = open || kbd || popup ? NULL : save_here_notice();
    if (!open && !kbd && !g_settings.show_fps && !popup && !notice) {
        if (g_inited) { pthread_mutex_lock(&q_lock); q_events.clear(); pthread_mutex_unlock(&q_lock); }
        return;
    }
    if (!g_inited) init();
    ImGui::SetCurrentContext(g_ctx);
    ImGuiIO &io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)tw, (float)th);
    io.DisplayFramebufferScale = ImVec2(1, 1);
    static double last;
    double now = SDL_GetTicks() / 1000.0;
    io.DeltaTime = last > 0 && now > last ? (float)(now - last) : 1.0f / 60;
    last = now;
    drain_events(io);
    // fonts are built at 34/56 px for a ~1080 px tall output; scale to the window
    float scale = (float)(th / 1080.0);
    if (scale < 0.45f) scale = 0.45f;
    io.FontGlobalScale = scale;

    // spacing/rounding follow the output size too (style tuned for 1080 p)
    static ImGuiStyle base;
    static float style_scale = -1;
    if (style_scale < 0) base = ImGui::GetStyle();
    if (fabsf(style_scale - scale) > 0.01f) {
        ImGui::GetStyle() = base;
        ImGui::GetStyle().ScaleAllSizes(scale);
        style_scale = scale;
    }
    ImGui_ImplVulkan_NewFrame();
    ImGui::NewFrame();

    if (g_settings.show_fps) {
        ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - 16 * scale, 16 * scale), 0, ImVec2(1, 0));
        ImGui::SetNextWindowBgAlpha(0.5f);
        ImGui::Begin("##fps", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
                                        ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoFocusOnAppearing);
        ImGui::Text("%.0f fps", io.Framerate);
#ifndef __APPLE__
        float ms[3];  // (game update / render thread / GPU per frame: runtime/nvn/vulkan/exec.c vk_pace_frame)
        renderer_frame_times(ms);
        if (ms[1] >= 0) {
            ImGui::SetWindowFontScale(0.6f);
            ImGui::TextDisabled("game %.1f  render %.1f", ms[0], ms[1]);
            if (ms[2] >= 0) ImGui::TextDisabled("GPU %.1f ms", ms[2]);
            ImGui::SetWindowFontScale(1.0f);
        }
#endif
        ImGui::End();
    }

    if (open) {
        ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);  // (the whole screen: menu_frame)
        ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));  // (drawn: menu_backdrop)
        ImGui::Begin("##menu", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                                         ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PopStyleColor();
        ImFont *keep_big = g_font_big;  // (the window in the menu's font; header() uses g_font_big)
        g_font_big = g_menu_font_big;
        ImGui::PushFont(g_menu_font);
        // (B / Esc close it too. "Title screen" - rt_request_reboot(RT_REBOOT_TITLE) - is to find a new home; user
        // 2026-10-11.)
        bool any_popup = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId), typing = ui_text_busy();  // (before the pages)
        if (menu_screen(scale, true, NULL)) set_open(false);
        // B with nothing focused-deeper closes the menu (not the Esc / B that ends typing: typing is from the frame
        // before, so it's still true the frame a field lets go)
        if (!any_popup && !typing && !ui_text_busy() && ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) &&
            (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
            set_open(false);
        ImGui::PopFont();
        g_font_big = keep_big;
        ImGui::End();
        osk_draw(g_font_big, scale);  // (a text field activated with the controller)
    }

    if (popup && !open && !kbd) achievements_popup_draw(io.DisplaySize, g_menu_font, g_menu_font_big, scale);
    if (notice) save_notice_draw(io.DisplaySize, notice, scale);
    if (kbd) keyboard_draw(io, scale);
    ImGui::Render();
    g_text_busy = open && ui_text_busy();
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), (VkCommandBuffer)cmd);  // inside the window image's rendering
}
