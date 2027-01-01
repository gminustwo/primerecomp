// The menu's Mods page, its first half: the mods site's mods (runtime/modstore.c) - those that are here, and those to get
// from it. (Emulator mods, and texture files put into the mods folder by hand: menu.mm tab_mods.)
#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string>

#include "imgui.h"
#include "imgui_internal.h"  // (SetKeyOwner)
#include "costumes_ui.h"
#include "option_rows.h"
#include "theme.h"

extern "C" {
#include "../modstore.h"
#include "../settings.h"
}

bool menu_uses_pad(void);              // menu.mm
extern const char *g_menu_x_does;      // (the same) what X does to the row selected: in the bar at the bottom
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

void mods_store_rows(float s) {
    if (ImGui::IsWindowAppearing()) store_scan(), store_look(), costumes_scan();
    int n = store_count(), here = 0, pic = 0;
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
    opt_section("Your mods");
    for (int i = 0; i < n; i++) {
        if (!store_info(i, &m) || !m.here) continue;
        here++;
        bool needs = !strcmp(m.feature, "original_doors") && !doors;  // (made from the player's disc, costumes.c)
        std::string d = about(m);
        char value[64] = "";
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
        bool pressed = opt_check(m.name, m.on && !needs, value, d.c_str());
        bool del = ImGui::IsItemClicked(ImGuiMouseButton_Right);
        if (ImGui::IsItemFocused()) {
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
    if (!here) ImGui::TextColored(theme::mp_text_dim, "None yet. Get one below.");
    if (!remove.empty()) store_remove(remove.c_str());
    if (costumes_restart_rows()) ImGui::Dummy(ImVec2(0, 2 * s));

    opt_section("Get mods");
    int left = 0;
    for (int i = 0; i < n; i++) {
        if (!store_info(i, &m) || (m.here && !m.newer)) continue;
        left++;
        std::string d = about(m);
        if (*kind_name(m.kind)) d = std::string(kind_name(m.kind)) + ". " + d;
        char size[32] = "";
        if (m.size) snprintf(size, sizeof size, m.size >= 104858 ? "%.1f MB" : "%.0f KB", m.size >= 104858 ? m.size / 1048576.0 : fmax(1, m.size / 1024.0));
        d += m.newer ? "\n\nThe site has a newer version than the one you have." : m.size ? std::string("\n\nA download of ") + size + "." : "\n\nComes with the program.";
        char busy[32];
        snprintf(busy, sizeof busy, m.size >= 1048576 ? "Downloading: %d%%" : "Downloading...", (int)(fminf(m.got, 1) * 100));
        if (m.busy) opt_disable_next();
        if (opt_action(m.name, m.busy ? busy : m.newer ? "Update" : m.size ? "Download" : "Install", d.c_str())) store_get(m.id);
        picture();
    }
    if (!left && !store_looking()) ImGui::TextColored(theme::mp_text_dim, "You have them all.");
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
