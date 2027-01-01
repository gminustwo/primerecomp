// The menu's Mods page, its first half: the mods site's mods (runtime/modstore.c) - those that are here, and those to get
// from it. (Emulator mods, and texture files put into the mods folder by hand: menu.mm tab_mods.)
#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string>
#include <vector>

#include "imgui.h"
#include "imgui_internal.h"  // (SetKeyOwner, ScrollToRect)
#include "costumes_ui.h"
#include "option_rows.h"
#include "theme.h"

extern "C" {
#include "../modstore.h"
#include "../settings.h"
}

bool menu_uses_pad(void);              // menu.mm
extern const char *g_menu_a_does, *g_menu_x_does;  // (the same) what A and X do to the one selected: in the bar at the bottom
bool costumes_restart_rows(void);      // costumes_ui.mm

static StoreMod g_shown[64];  // (the picture beside the rows is drawn after them: kept)
static float mod_picture(ImDrawList *dl, ImVec2 at, float w, float h, void *ud) {
    const StoreMod &m = *(const StoreMod *)ud;
    float pw = fminf(w, h * 16 / 9), ph = pw * 9 / 16;
    if (ph < 60 || !m.picture[0]) return 0;
    Costume c = {};
    snprintf(c.picture, sizeof c.picture, "%s", m.picture);
    c.stamp = m.stamp;
    ImVec2 b(at.x + pw, at.y + ph);
    if (!costume_picture(c, dl, at, b, 1)) return 0;
    dl->AddRect(at, b, theme::u32(theme::mp_line, 0.45f), 0, 0, 1.5f);
    return ph;
}

static const char *kind_name(const char *kind) {
    return !strcmp(kind, "controls") ? "Controls" : !strcmp(kind, "gameplay") ? "Gameplay" : !strcmp(kind, "look") ? "Look" :
           !strcmp(kind, "textures") ? "Textures" : "";
}

static std::string about(const StoreMod &m) {
    std::string d = m.text[0] ? m.text : m.about;
    if (!d.empty() && d.back() != '.') d += '.';
    return d + "\n\nVersion " + m.version + ", by " + m.author + ".";
}

// ------------------------------------------------------------------ the cards
// A mod as on the mods site: its picture, its kind, its name, what it does in a few words, and who made it, with what's
// up with it at the right (the card's state). Those that are here have a check box on their picture.
enum { CARD_GET = -1, CARD_OFF, CARD_ON };
struct Cards {
    float s, fs, gap, margin, w, text, h;  // (text: the longest description's height)
    int cols, i;
};
static const float PAD = 16, KIND = 0.72f, NAME = 0.98f, ABOUT = 0.76f, FOOT = 0.72f;  // (the lines' sizes, of the font's)

static Cards cards_begin(float s, const std::vector<StoreMod> &list) {
    Cards g = {};
    g.s = s, g.fs = ImGui::GetFontSize(), g.gap = 16 * s, g.margin = 6 * s;  // (the margin: the selected one's glow)
    float room = ImGui::GetContentRegionAvail().x - 2 * g.margin;
    g.cols = (int)((room + g.gap) / (240 * s + g.gap));
    g.cols = g.cols < 2 ? 2 : g.cols > 4 ? 4 : g.cols;
    g.w = floorf((room - (g.cols - 1) * g.gap) / g.cols);
    for (const StoreMod &m : list)
        g.text = fmaxf(g.text, ImGui::GetFont()->CalcTextSizeA(g.fs * ABOUT, FLT_MAX, g.w - 2 * PAD * s, m.about).y);
    g.h = floorf(g.w * 9 / 16 + g.text + g.fs * (KIND + NAME + FOOT + 1.15f) + PAD * 0.8f * s);
    ImGui::Dummy(ImVec2(0, 2 * s));
    ImGui::Indent(g.margin);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(g.gap, g.gap));
    return g;
}

static void cards_end(Cards &g) {
    ImGui::PopStyleVar();
    ImGui::Unindent(g.margin);
}

// The next one: true when it's pressed. id: its mod's (so the cursor goes along when it's installed or removed).
// progress: of its download, < 0: none
static bool card(Cards &g, const char *id, const StoreMod &m, int on, const char *state, float progress, const char *desc) {
    if (g.i % g.cols) ImGui::SameLine(0, g.gap);
    bool hov, foc, pressed = opt_item(id, m.name, desc, ImVec2(g.w, g.h), &hov, &foc), first_row = g.i++ < g.cols;
    ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    static std::string at;  // the one the controller is on: in sight, under its heading
    if (foc) {
        std::string now = std::string(id) + (on == CARD_GET ? "|get" : "|here");
        if (at != now) {
            float up = first_row ? g.fs * 1.5f : 0;
            ImGui::ScrollToRect(ImGui::GetCurrentWindow(), ImRect(a.x, a.y - up - g.margin, b.x, b.y + g.margin),
                                ImGuiScrollFlags_KeepVisibleEdgeY);
        }
        at = now;
    }
    if (!ImGui::IsItemVisible()) return pressed;
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImFont *font = ImGui::GetFont();
    float s = g.s, fs = g.fs, cut = 18 * s, ph = g.w * 9 / 16;
    bool lit = hov || foc, sel = on == CARD_ON;
    theme::chamfer_fill(dl, a, b, cut, lit ? IM_COL32(96, 36, 8, 235) : sel ? IM_COL32(62, 24, 7, 225) : IM_COL32(26, 12, 6, 215));
    Costume c = {};
    snprintf(c.picture, sizeof c.picture, "%s", m.picture);
    c.stamp = m.stamp;
    ImVec2 q(b.x, a.y + ph);
    if (!costume_picture(c, dl, a, q, lit || on ? 1 : 0.65f, cut)) {  // (none yet)
        theme::dot_grid(dl, ImVec2(a.x + cut, a.y + cut * 0.5f), q, 18 * s, theme::u32(theme::mp_line, 0.14f));
        line_fit(dl, (a.x + b.x) * 0.5f, a.y + ph * 0.5f - fs * 0.45f, fs * 0.9f, g.w - 2 * PAD * s, theme::u32(theme::mp_text_dim), m.name);
    }
    dl->AddLine(ImVec2(a.x + 1 * s, q.y), ImVec2(q.x - 1 * s, q.y), theme::u32(theme::mp_line, lit || sel ? 0.9f : 0.45f), 1.5f * s);
    if (progress >= 0) {
        float x1 = a.x + g.w * fminf(1, progress);
        dl->AddRectFilled(ImVec2(a.x, q.y - 9 * s), q, IM_COL32(0, 0, 0, 190));
        dl->AddRectFilled(ImVec2(a.x, q.y - 9 * s), ImVec2(x1, q.y), theme::u32(theme::mp_bright));
    }
    float x = a.x + PAD * s, room = g.w - 2 * PAD * s, y = q.y + fs * 0.26f;
    ImU32 dim = theme::u32(theme::mp_text_dim), text = theme::u32(theme::mp_text), bright = theme::u32(theme::mp_bright);
    line_fit(dl, x, y, fs * KIND, room, theme::u32(theme::mp_line), kind_name(m.kind), true);
    y += fs * (KIND + 0.10f);
    line_fit(dl, x, y, fs * NAME, room, lit || sel ? bright : text, m.name, true);
    y += fs * (NAME + 0.20f);
    dl->AddText(font, fs * ABOUT, ImVec2(x, y), text, m.about, NULL, room);
    y = b.y - PAD * 0.8f * s - fs * FOOT;
    float sw = font->CalcTextSizeA(fs * FOOT, FLT_MAX, 0, state).x;
    sw = fminf(sw, room * 0.72f);
    line_fit(dl, b.x - PAD * s - sw, y, fs * FOOT, sw + 1, on == CARD_OFF && !lit ? dim : bright, state, true);
    line_fit(dl, x, y, fs * FOOT, room - sw - fs * 0.6f, dim, m.author, true);
    if (lit) theme::chamfer_glow(dl, a, b, cut, theme::mp_bright, 2.4f * s, s);
    else theme::chamfer_line(dl, a, b, cut, theme::u32(sel ? theme::mp_bright : theme::mp_line, sel ? 0.95f : 0.5f), (sel ? 2.2f : 1.3f) * s);
    if (on != CARD_GET) theme::check_box(dl, ImVec2(b.x - 26 * s, a.y + 26 * s), 30 * s, sel, lit, false, s);
    return pressed;
}

void mods_store_rows(float s) {
    if (ImGui::IsWindowAppearing()) store_scan(), store_look(), costumes_scan();
    int n = store_count(), pic = 0;
    StoreMod m;
    CostumeJob job;
    costumes_job(&job);
    bool doors = costumes_have_doors();
    std::string remove;
    static char sure[sizeof m.id];  // (a mod with textures asks first: that deletes files)
    if (ImGui::IsWindowAppearing()) sure[0] = 0;
    auto picture = [&] {
        StoreMod &k = g_shown[pic++ % (sizeof g_shown / sizeof *g_shown)];
        k = m;
        opt_desc_picture(mod_picture, &k, true);
    };
    std::vector<StoreMod> mine, more;
    for (int i = 0; i < n; i++) {
        if (!store_info(i, &m)) continue;
        if (m.here) mine.push_back(m);
        if (!m.here || m.newer) more.push_back(m);
    }
    opt_section("Your mods");
    Cards g = cards_begin(s, mine);
    for (const StoreMod &each : mine) {
        m = each;
        bool needs = !strcmp(m.feature, "original_doors") && !doors;  // (made from the player's disc, costumes.c)
        std::string d = about(m);
        char value[64];
        snprintf(value, sizeof value, "%s", m.on ? "On" : "Off");
        if (needs && job.running) {
            snprintf(value, sizeof value, "Reading your disc: %d%%", (int)(job.f * 100));
            d += "\n\n" + std::string(job.text);
        } else if (needs && costumes_can_add()) {
            snprintf(value, sizeof value, "Needs your disc");
            d += "\n\nChoose your disc image now: ISO, GCM, CISO or RVZ. A folder with the extracted disc can be added on the Costumes tab.";
            if (job.failed && job.text[0]) d += "\n\n" + std::string(job.text);
        } else if (needs) {
            snprintf(value, sizeof value, "Made on a PC");
            d += "\n\nThe doors can't be made on this device: copy the costumes folder from a PC.";
        }
        if (m.textures) d += "\n\nIts textures come and go with the game's next start.";
        bool asked = !strcmp(sure, m.id);
        if (asked) snprintf(value, sizeof value, "Again: remove");
        if (!menu_uses_pad()) d += m.textures ? "\n\nDelete or right-click, twice: remove it, with its files." : "\n\nDelete or right-click: remove it.";
        bool pressed = card(g, m.id, m, m.on && !needs ? CARD_ON : CARD_OFF, value,
                            needs && job.running ? job.f : -1, d.c_str());
        bool del = ImGui::IsItemClicked(ImGuiMouseButton_Right);
        if (ImGui::IsItemFocused()) {
            if (!needs) g_menu_a_does = m.on ? "Switch off" : "Switch on";
            g_menu_x_does = "Remove";  // (FaceUp - X, key_from_pad - is ImGui's "activate" too: the row's here)
            ImGui::SetKeyOwner(ImGuiKey_GamepadFaceUp, ImGui::GetItemID());
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceUp, false)) del = true, pressed = false;
            del |= ImGui::IsKeyPressed(ImGuiKey_Delete, false);
        }
        picture();
        if (asked && (pressed || (!ImGui::IsItemFocused() && !ImGui::IsItemHovered()))) sure[0] = 0;
        if (del && m.textures && !asked) snprintf(sure, sizeof sure, "%s", m.id);
        else if (del) remove = m.id, sure[0] = 0;
        else if (pressed && needs) {
            if (costumes_can_add() && !job.running) store_set_on(m.id, true), settings_save(), costumes_ask_disc(false);
        } else if (pressed) store_set_on(m.id, !m.on), settings_save();
    }
    cards_end(g);
    if (mine.empty()) ImGui::TextColored(theme::mp_text_dim, "None yet. Get one below.");
    if (!remove.empty()) store_remove(remove.c_str());
    if (costumes_restart_rows()) ImGui::Dummy(ImVec2(0, 2 * s));

    opt_section("Get mods");
    g = cards_begin(s, more);
    for (const StoreMod &each : more) {
        m = each;
        std::string d = about(m);
        char size[32] = "";
        if (m.size) snprintf(size, sizeof size, m.size >= 104858 ? "%.1f MB" : "%.0f KB", m.size >= 104858 ? m.size / 1048576.0 : fmax(1, m.size / 1024.0));
        d += m.newer ? "\n\nThe site has a newer version than the one you have." : m.size ? std::string("\n\nA download of ") + size + "." : "\n\nComes with the program.";
        char value[64];
        if (m.busy) snprintf(value, sizeof value, m.size >= 1048576 ? "Downloading: %d%%" : "Downloading...", (int)(fminf(m.got, 1) * 100));
        else if (m.newer) snprintf(value, sizeof value, "Update");
        else if (m.size) snprintf(value, sizeof value, "Download: %s", size);
        else snprintf(value, sizeof value, "Install");
        std::string id = std::string(m.id) + (m.newer ? " update" : "");  // (its own card is above)
        if (card(g, id.c_str(), m, CARD_GET, value, m.busy ? m.got : -1, d.c_str()) && !m.busy) store_get(m.id);
        if (ImGui::IsItemFocused() && !m.busy) g_menu_a_does = m.newer ? "Update" : m.size ? "Download" : "Install";
        picture();
    }
    cards_end(g);
    if (more.empty() && !store_looking()) ImGui::TextColored(theme::mp_text_dim, "You have them all.");
    if (store_looking()) ImGui::TextColored(theme::mp_text_dim, "Looking for more...");
    char why[200];
    store_problem(why, sizeof why);
    if (why[0]) {
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored(theme::warn, "%s", why);
        ImGui::PopTextWrapPos();
    }
    if (opt_action("Mods website", "", "Opens the mods site in your browser: every mod with its pictures, and how to send in one of your own."))
        SDL_OpenURL(store_page());
}
