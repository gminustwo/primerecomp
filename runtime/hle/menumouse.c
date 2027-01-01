// The game's menus with the mouse: the item under the pointer is selected, a left click on it chooses it.
//
// The new menus (the title screen, the save slots, the difficulty, Settings - CUIMenuGOC, its items CUIWidgetGOC
// with a CUIButtonGOC each) still carry the Switch's touch screen code (CUIWidgetGOC::ProcessWidgetTouchScreenInput),
// but the game never runs it - its gate asks for an input that never reads as pressed - and what it would go by isn't
// kept up: the screen-to-UI transform (CGameInstanceState +0x70) stays the identity, the buttons' touch boxes hold
// stale numbers. Their touch centres are kept (where each item sits: pointer_ui / item_at below), so the pointer is
// matched to the items here, as each menu thinks (CUIMenuGOC::BeforeThink, a virtual call: the runtime steps in at
// dispatch, no game-code change):
// - the pointer moved onto an item it can select (CanBeSelected, ShouldProcessInput): selected the way the game moves
//   its own selection (the item's +0x150 set to itself, CUIWidgetGOC::ProcessDeferredSelection from the one selected
//   now) - the highlight and its sound, as with the d-pad;
// - a left click on an item: selected first if it isn't, then an A press (runtime/hle/input.c) once it is - the game's
//   own confirm, so what A does there happens (a click elsewhere does nothing);
// - from the click until the game has taken it, and while an item is pressed, the pointer selects nothing: with the keys
//   the selection can't move then either, and the save slots start the one selected last.
// Only while the game isn't in play, the mouse isn't captured and the pointer is shown (input_menu_pointer). The pause
// screen's pages (inventory, Log Book, Options) are the older kind, with mouse support of their own at the end of this
// file; the map goes by the keys and the controller.
// (debug) LARECOMP_LOG_MENU_MOUSE=1: what was selected and chosen ("[menumouse]"); 2: also each pointer move and the
// item under it; 3: also where each item sits.
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "../hle.h"

extern bool input_menu_pointer(float *x, float *y, uint32_t *moves, uint32_t *clicks);  // runtime/hle/input.c
extern void input_menu_press_a(void);
extern void input_menu_press(int btn);
extern int input_menu_presses(void), input_menu_wheel(void);
extern uint32_t input_menu_right_clicks(void);
extern bool input_menu_left_held(void);
extern void vk_menu_rect(float r[4]);  // runtime/nvn/vulkan/device.c

#define GUEST_PTR_OK(p) ((p) >= GUEST_LO && (p) < GUEST_HI && !((p) & 7))

static GuestFn g_before_think;
static uint64_t fn_component, fn_widget_cast, fn_button_cast, fn_can_select, fn_should_input, fn_deferred;
static int g_log = -1;

static uint64_t call(Cpu *c, uint64_t fn, uint64_t a0, uint64_t a1, uint64_t a2) {
    c->x[0] = a0, c->x[1] = a1, c->x[2] = a2;
    guest_call(c, fn);
    return c->x[0];
}

// The pointer in the menus' own space: the UI camera's 16 x 9 view of the screen, y up (measured on the title menu:
// its items' touch centres 0.75 apart where they're 0.0845 of the screen apart; the game's own screen-to-UI transform,
// CGameInstanceState +0x70, is left as it is - the camera never fills it in, the touch code being unused). False if
// the pointer is off the game's image.
static bool pointer_ui(float px, float py, float *ux, float *uy) {
    float r[4];
    vk_menu_rect(r);
    float u = (px - r[0]) / r[2], v = (py - r[1]) / r[3];
    if (u < 0 || u > 1 || v < 0 || v > 1) return false;
    *ux = (u * 2 - 1) * 8.0f, *uy = -(v * 2 - 1) * 4.5f;
    return true;
}

// An item's state (+0x80, NUIWidgetGOC::EUIWidgetState)
enum { ITEM_PRESSED = 2, ITEM_RELEASED = 3, ITEM_SELECTED = 4 };

// The menu's item under the pointer (0: none), of those the player could move to now. Each item's touch centre
// (CUIButtonGOC::IsTouching's circle: its entity's +0x40 -> +0x3c, +0x40) is where it sits - the left of a title menu
// row, the middle of a save slot -, and the buttons' own touch boxes aren't kept up to date, so an item's area is made
// from where the items are: up and down halfway to the nearest item above or below (0.5 if none), sideways up to 7.5
// (nearly half the screen). Of the items the pointer is in the areas of, the nearest (the row first).
typedef struct { uint64_t w; float x, y; } Item;
static uint64_t item_at(Cpu *c, uint64_t menu, uint64_t mgr, float ux, float uy) {
    int n = (int)LD32(menu + 0xc0);
    uint64_t ids = LD64(menu + 0xc8);
    if (n <= 0 || n > 256 || !GUEST_PTR_OK(ids & ~7ull)) return 0;
    Item it[256];
    int m = 0;
    for (int i = 0; i < n; i++) {
        uint64_t w = call(c, fn_widget_cast, call(c, fn_component, mgr + 0x30, LD32(ids + 4 * i), 0), 0, 0);
        if (!GUEST_PTR_OK(w)) continue;
        bool selected = LD32(w + 0x80) == ITEM_SELECTED;
        if (!selected && !(call(c, fn_can_select, w, 0, 0) & 1)) continue;
        if (!(call(c, fn_should_input, w, 0, 0) & 1)) continue;
        uint64_t btn = call(c, fn_button_cast, call(c, fn_component, mgr + 0x30, LD32(w + 0x90), 0), 0, 0);
        if (!GUEST_PTR_OK(btn)) continue;
        uint64_t ent = LD64(btn + 0x20), tf = GUEST_PTR_OK(ent) ? LD64(ent + 0x40) : 0;
        if (!GUEST_PTR_OK(tf)) continue;
        float x, y;
        memcpy(&x, (const void *)(uintptr_t)(tf + 0x3c), 4), memcpy(&y, (const void *)(uintptr_t)(tf + 0x40), 4);
        if (!isfinite(x) || !isfinite(y) || fabsf(x) > 100 || fabsf(y) > 100) continue;
        it[m++] = (Item){w, x, y};
        if (g_log > 1) LOG("[menumouse] item %llx at %.3f %.3f, state %d\n", (unsigned long long)w, x, y, (int)LD32(w + 0x80));
    }
    uint64_t best = 0;
    float best_d = 1e9f;
    for (int i = 0; i < m; i++) {
        float half = 1e9f;
        for (int j = 0; j < m; j++) {  // (halfway to the nearest row above or below)
            float dy = fabsf(it[j].y - it[i].y);
            if (j != i && fabsf(it[j].x - it[i].x) < 1.0f && dy > 0.05f && dy / 2 < half) half = dy / 2;
        }
        if (half > 1e8f) half = 0.5f;  // (a single row)
        float dy = fabsf(uy - it[i].y), dx = fabsf(ux - it[i].x);
        float d = dy / half + dx / 7.5f;
        if (dy <= half && dx <= 7.5f && d < best_d) best = it[i].w, best_d = d;
    }
    return best;
}

// The menu's selected item (its id, as select_item wants it; the game's invalid one if there's none), and whether one is
// being pressed. (Not CUIMenuGOC::FindSelectedWidget: it goes from item to item by their Down and Right links from the
// menu's first one, and doesn't find the save slots' selected one. That one then stayed selected next to the slot under
// the pointer: going back to it changed nothing for the game, and a click on it started the other slot, a new game if that
// was empty - issue #214, 2026-12-31.)
static uint32_t selected_item(Cpu *c, uint64_t menu, uint64_t mgr, bool *pressed) {
    int n = (int)LD32(menu + 0xc0);
    uint64_t ids = LD64(menu + 0xc8);
    uint32_t sel = 0xFFFFFFFFu;
    *pressed = false;
    if (n <= 0 || n > 256 || !GUEST_PTR_OK(ids & ~7ull)) return sel;
    for (int i = 0; i < n; i++) {
        uint64_t w = call(c, fn_widget_cast, call(c, fn_component, mgr + 0x30, LD32(ids + 4 * i), 0), 0, 0);
        if (!GUEST_PTR_OK(w)) continue;
        int state = (int)LD32(w + 0x80);
        if (state == ITEM_SELECTED && sel == 0xFFFFFFFFu) sel = LD32(w + 0x18);
        if (state == ITEM_PRESSED || state == ITEM_RELEASED) *pressed = true;
    }
    return sel;
}

static void select_item(Cpu *c, uint64_t mgr, uint64_t w, uint32_t now) {
    ST32(w + 0x150, LD32(w + 0x18));
    call(c, fn_deferred, w, mgr, now);
}

static void rt_before_think(Cpu *c) {
    static uint32_t seen_moves, seen_clicks;
    static uint64_t pending;  // the item clicked: chosen once it's selected, and nothing else selected until the game has
    static int pending_frames;  // taken that (or this many frames have passed)
    static uint64_t pending_menu;
    static bool pending_a;  // (A was pressed for it)
    uint64_t menu = c->x[0], mgr = c->x[1];
    static int first;
    if (g_log > 1 && !first++) LOG("[menumouse] BeforeThink reached (menu %llx)\n", (unsigned long long)menu);
    float px, py;
    uint32_t moves, clicks;
    bool on = input_menu_pointer(&px, &py, &moves, &clicks);
    bool moved = moves != seen_moves, clicked = clicks != seen_clicks;
    if (g_log > 1 && (moved || clicked))
        LOG("[menumouse] think: menu %llx focused %d, pointer %s at %.3f %.3f (moves %u clicks %u)\n",
            (unsigned long long)menu, GUEST_PTR_OK(menu) ? LD8(menu + 0xd5) : -1, on ? "on" : "off", px, py, moves, clicks);
    if (on && GUEST_PTR_OK(menu) && GUEST_PTR_OK(mgr) && LD8(menu + 0xd5) && (moved || clicked || pending)) {
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        float ux = 0, uy = 0;
        bool pressed;
        uint32_t now = selected_item(c, menu, mgr, &pressed);
        uint64_t w = pointer_ui(px, py, &ux, &uy) ? item_at(c, menu, mgr, ux, uy) : 0;
        if (g_log > 1) LOG("[menumouse] at %.3f %.3f -> ui %.3f %.3f: item %llx\n", px, py, ux, uy, (unsigned long long)w);
        if (pending && pending_menu != menu) pending = 0;  // (another menu has come up)
        if (pressed) {
            if (g_log && (moved || clicked)) LOG("[menumouse] an item is being pressed: the pointer selects nothing\n");
            pending = 0;
        } else if (pending) {
            if (!pending_a && LD32(pending + 0x80) == ITEM_SELECTED) {
                if (g_log) LOG("[menumouse] %llx chosen\n", (unsigned long long)pending);
                input_menu_press_a(), pending_a = true, pending_frames = 30;
            } else if (--pending_frames <= 0) pending = 0;
        } else if (w && (moved || clicked)) {
            bool selected = LD32(w + 0x80) == ITEM_SELECTED;
            if (!selected) {
                if (g_log) LOG("[menumouse] menu %llx: %llx selected (pointer %.3f %.3f)\n", (unsigned long long)menu,
                               (unsigned long long)w, ux, uy);
                select_item(c, mgr, w, now);
            }
            if (clicked) {
                pending = w, pending_menu = menu, pending_a = selected, pending_frames = 30;
                if (selected) {
                    if (g_log) LOG("[menumouse] %llx clicked: chosen\n", (unsigned long long)w);
                    input_menu_press_a();
                }
            }
        }
        if (g_log && clicked && !w) LOG("[menumouse] click on nothing (pointer %.3f %.3f)\n", px, py);
        *c = *saved;
        free(saved);
        seen_moves = moves, seen_clicks = clicks;
    } else if (!on) {
        seen_moves = moves, seen_clicks = clicks, pending = 0;
    }
    g_before_think(c);
}

// ---- The pause screen's pages: the inventory, the Log Book, Options (discussion #172)
// Each page (CPauseScreenMP1: CInventoryScreenMP1, CLogBookScreenMP1, COptionsScreenMP1) has a menu on the left and one
// on the right (CGuiTableGroup, +0x98 and +0xc0; the row selected at +0x118 - on the right from 1 to 5, 0 and 6 being
// the scroll arrows), +0x18 the one with the cursor (0 left, 1 right, 2 the text in the middle) and +0x1c 0 while it
// takes input. All three are drawn in the same frame, so where things are is fixed (measured off the picture, in 640ths
// of the 16:9 picture's width). They read the buttons in ProcessControllerInput, a virtual call: the runtime steps in
// there, before the game does, and
// - the pointer moved onto a row of the menu with the cursor selects it, through the game's own
//   CGuiTableGroup::MAF_SelectRowAtIndex (the highlight and the sound with it);
// - a click on a row, of either menu: the cursor brought to that menu first (B back, A on), the row selected, then A;
// - Options' own controls: a click on a choice selects it, the slider follows the button held down;
// - the Yes / No prompts (Quit Game, Restore Defaults: CYesNoMenu, +0x310 / +0x318, its menu +0x28);
// - the labels below: the other two pages (L, R), Back, Exit, Select; Zoom and View Controls (X);
// - the right button is back (B), the wheel up and down.
enum { SW_A = 0, SW_B = 1, SW_X = 2, SW_L = 6, SW_R = 7, SW_MINUS = 11, SW_UP = 13, SW_DOWN = 15 };  // (input.c BTN_*)
enum { PAGE_INVENTORY, PAGE_LOG, PAGE_OPTIONS, PAGES };
static GuestFn g_page_input[PAGES];
static uint64_t fn_select_row, fn_row_enabled, fn_is_active;

static bool in(float x, float y, float x0, float x1, float y0, float y1) { return x >= x0 && x < x1 && y >= y0 && y < y1; }

static void select_row(Cpu *c, uint64_t table, int row) {
    if (g_log) LOG("[menumouse] row %d -> %d\n", (int)LD32(table + 0x118), row);
    call(c, fn_select_row, table, (uint64_t)row, 0);
}
static bool row_enabled(Cpu *c, uint64_t table, int row) {
    return row >= 0 && row < (int)LD32(table + 0x110) && (call(c, fn_row_enabled, table, (uint64_t)row, 0) & 1);
}

static void page_mouse(Cpu *c, uint64_t s, int page) {
    static uint32_t seen_moves, seen_clicks, seen_right;
    static uint64_t last_page;
    static struct { int col, row, frames, tries; bool on; } goal;  // a row clicked, on its way to be chosen
    static bool dragging;
    float px, py, r[4];
    uint32_t moves, clicks, right = input_menu_right_clicks();
    int wheel = input_menu_wheel();
    bool on = input_menu_pointer(&px, &py, &moves, &clicks);
    bool fresh = last_page != s;  // (a click on the way here isn't this page's)
    bool moved = !fresh && moves != seen_moves, clicked = !fresh && clicks != seen_clicks;
    bool back = !fresh && right != seen_right;
    last_page = s, seen_moves = moves, seen_clicks = clicks, seen_right = right;
    if (fresh) goal.on = dragging = false;
    uint64_t left_menu = LD64(s + 0x98), right_menu = LD64(s + 0xc0);
    if (!on || !GUEST_PTR_OK(left_menu) || !GUEST_PTR_OK(right_menu)) { goal.on = dragging = false; return; }
    vk_menu_rect(r);
    float x = (px - r[0]) / r[2] * 640, y = (py - r[1]) / r[3] * 360;
    int focus = (int)LD32(s + 0x18);
    if (back && !input_menu_presses()) { input_menu_press(SW_B), goal.on = false; return; }

    uint64_t prompt = page != PAGE_OPTIONS ? 0 : LD64(s + 0x310) ? LD64(s + 0x310) : LD64(s + 0x318);
    if (prompt) {
        goal.on = dragging = false;
        uint64_t menu = GUEST_PTR_OK(prompt) && LD64(prompt + 0x20) ? LD64(prompt + 0x28) : 0;  // (+0x20: loaded)
        if (!GUEST_PTR_OK(menu)) return;
        int row = in(x, y, 232, 318, 206, 234) ? 0 : in(x, y, 322, 415, 206, 234) ? 1 : -1;  // (Yes, No)
        if (row >= 0 && (moved || clicked) && (int)LD32(menu + 0x118) != row) select_row(c, menu, row);
        if (clicked && (row >= 0 || in(x, y, 355, 400, 290, 326))) input_menu_press(SW_A);
        else if (clicked && in(x, y, 240, 285, 290, 326)) input_menu_press(SW_B);
        return;
    }
    if (LD32(s + 0x1c) != 0) { dragging = false; return; }  // (coming in or going out)
    // Options' controls diagram (+0x330: on foot, in the ball) and the inventory's Samus zoomed in on (CSamusDollMP1,
    // +0x310; how far in, +0x160): over the rows, only their own prompts
    if (page == PAGE_OPTIONS && LD32(s + 0x330) != 0) {
        goal.on = dragging = false;
        if (clicked && !input_menu_presses() && in(x, y, 140, 454, 336, 360)) input_menu_press(x < 330 ? SW_X : SW_B);
        return;
    }
    if (page == PAGE_INVENTORY && GUEST_PTR_OK(LD64(s + 0x310)) && LD32(LD64(s + 0x310) + 0x160) != 0) {
        goal.on = false;
        if (clicked && !input_menu_presses() && in(x, y, 412, 474, 322, 350)) input_menu_press(SW_B);  // (Exit)
        return;
    }

    if (goal.on) {  // (a click under way: a step once the last one has been taken)
        if (++goal.frames > 120 || goal.tries > 3) { goal.on = false; return; }
        if (input_menu_presses() || goal.frames < 0) return;
        if (focus != goal.col) {
            input_menu_press(focus > goal.col ? SW_B : SW_A);
            goal.tries++, goal.frames = -4;
            return;
        }
        uint64_t menu = goal.col ? right_menu : left_menu;
        goal.on = false;
        if (!row_enabled(c, menu, goal.row)) return;
        if ((int)LD32(menu + 0x118) != goal.row) select_row(c, menu, goal.row);
        input_menu_press(SW_A);
        return;
    }
    for (; wheel && input_menu_presses() < 3; wheel += wheel > 0 ? -1 : 1) input_menu_press(wheel > 0 ? SW_DOWN : SW_UP);

    // the rows: five a side, 44 1/4 apart
    int row = (int)floorf((y - 65) / 44.25f), col = in(x, y, 56, 170, 65, 286) ? 0 : in(x, y, 470, 584, 65, 286) ? 1 : -1;
    if (col >= 0) {
        uint64_t menu = col ? right_menu : left_menu;
        row += col;  // (the right menu's rows from 1)
        if (!row_enabled(c, menu, row)) return;
        if (moved && !clicked && focus == col && (int)LD32(menu + 0x118) != row) select_row(c, menu, row);
        if (clicked && !(col == 0 && focus == 1 && (int)LD32(menu + 0x118) == row)) {  // (its items are up already)
            if (g_log) LOG("[menumouse] page %d: %s row %d clicked\n", page, col ? "right" : "left", row);
            goal.col = col, goal.row = row, goal.frames = goal.tries = 0, goal.on = true;
        }
        return;
    }
    if (page == PAGE_OPTIONS && focus == 1) {
        static const int tables[3] = {0x2d8, 0x2e0, 0x2e8};  // (two, three and four choices)
        for (int i = 0; clicked && i < 3; i++) {
            uint64_t t = LD64(s + tables[i]);
            if (!GUEST_PTR_OK(t) || !(call(c, fn_is_active, t, 0, 0) & 1)) continue;
            static const float from[3] = {202, 200, 187}, width[3] = {118, 80, 66.7f};
            int k = (int)floorf((x - from[i]) / width[i]);
            if (y >= 94 && y < 130 && k >= 0 && k < i + 2 && (int)LD32(t + 0x118) != k) select_row(c, t, k);
        }
        // (the slider, CGuiSliderGroup: +0x108 its lowest value, +0x10c its highest, +0x118 where the knob is, from
        // which its Update takes the value, in steps, and tells the option)
        uint64_t t = LD64(s + 0x2d0);
        if (GUEST_PTR_OK(t) && (call(c, fn_is_active, t, 0, 0) & 1)) {
            if (clicked && in(x, y, 228, 410, 82, 108)) dragging = true;
            if (!input_menu_left_held() && !clicked) dragging = false;
            if (dragging) {
                float *v = (float *)(uintptr_t)(t + 0x108), at = (x - 240) / 158;
                v[4] = v[0] + (v[1] - v[0]) * (at < 0 ? 0 : at > 1 ? 1 : at);
            }
        } else dragging = false;
    }
    if (!clicked || input_menu_presses()) return;
    int btn = in(x, y, 46, 184, 304, 346) ? SW_L : in(x, y, 456, 596, 304, 346) ? SW_R :
              in(x, y, 240, 285, 290, 326) ? SW_B : in(x, y, 298, 342, 290, 326) ? SW_MINUS :
              in(x, y, 355, 400, 290, 326) ? SW_A : focus < 2 && in(x, y, 364, 460, 240, 276) ? SW_X : -1;
    if (g_log) LOG("[menumouse] page %d: click at %.0f %.0f, button %d\n", page, x, y, btn);
    if (btn >= 0) input_menu_press(btn);
}

static void rt_page_input(Cpu *c, int page) {
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    if (GUEST_PTR_OK(c->x[0])) page_mouse(c, c->x[0], page);
    *c = *saved;
    free(saved);
    g_page_input[page](c);
}
static void rt_inventory_input(Cpu *c) { rt_page_input(c, PAGE_INVENTORY); }
static void rt_log_input(Cpu *c) { rt_page_input(c, PAGE_LOG); }
static void rt_options_input(Cpu *c) { rt_page_input(c, PAGE_OPTIONS); }

static void pause_hooks_init(void) {
    static const struct { const char *name, *what; GuestFn fn; } pages[PAGES] = {
        {"_ZN19CInventoryScreenMP122ProcessControllerInputERK11CFinalInput", "CInventoryScreenMP1::ProcessControllerInput", rt_inventory_input},
        {"_ZN17CLogBookScreenMP122ProcessControllerInputERK11CFinalInput", "CLogBookScreenMP1::ProcessControllerInput", rt_log_input},
        {"_ZN17COptionsScreenMP122ProcessControllerInputERK11CFinalInput", "COptionsScreenMP1::ProcessControllerInput", rt_options_input},
    };
    static bool hooked[PAGES];
    fn_select_row = guest_sym("_ZN14CGuiTableGroup20MAF_SelectRowAtIndexEi");
    fn_row_enabled = guest_sym("_ZNK14CGuiTableGroup20IsEnabledWorkerInRowEi");
    fn_is_active = guest_sym("_ZNK10CGuiWidget11GetIsActiveEv");
    for (int i = 0; i < PAGES; i++) {
        uint64_t f = guest_sym(pages[i].name);
        g_page_input[i] = dispatch_lookup(f);
        if (g_page_input[i] && !hooked[i]) hle_override(f, pages[i].fn, pages[i].what), hooked[i] = true;
    }
}

void menumouse_hooks_init(void) {  // (game.c game_hooks_init, each boot)
    pause_hooks_init();
    if (g_log < 0) g_log = getenv("LARECOMP_LOG_MENU_MOUSE") ? atoi(getenv("LARECOMP_LOG_MENU_MOUSE")) : 0;
    fn_component = guest_sym("_ZN19CStateManagerObject13ComponentByIdE15CValueVersionIdIjjtLj16ELj16EE");
    fn_widget_cast = guest_sym("_ZN12CUIWidgetGOC9CastToPtrEP20CGameObjectComponent");
    fn_button_cast = guest_sym("_ZN12CUIButtonGOC9CastToPtrEP20CGameObjectComponent");
    fn_can_select = guest_sym("_ZNK12CUIWidgetGOC13CanBeSelectedEv");
    fn_should_input = guest_sym("_ZNK12CUIWidgetGOC18ShouldProcessInputEv");
    fn_deferred = guest_sym("_ZN12CUIWidgetGOC24ProcessDeferredSelectionER13CStateManager15CValueVersionIdIjjtLj16ELj16EE");
    uint64_t bt = guest_sym("_ZN10CUIMenuGOC11BeforeThinkER13CStateManagerf");
    static bool hooked;
    g_before_think = dispatch_lookup(bt);
    if (!g_before_think) {
        LOG("[menumouse] the menus' think wasn't found: no mouse in the game's menus\n");
        return;
    }
    if (!hooked) hle_override(bt, rt_before_think, "CUIMenuGOC::BeforeThink"), hooked = true;
}
