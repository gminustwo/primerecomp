// Choosing a file or a folder (see file_picker.h). The page is a modal popup over the whole screen, so the menu behind
// sees "a popup is open" and B / Esc / L / R don't act on it (as the on-screen keyboard, osk.mm).
#include <SDL3/SDL.h>
#include <algorithm>
#include <atomic>
#include <dirent.h>
#include <mutex>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <sys/stat.h>
#include <vector>

#include "imgui.h"
#include "imgui_internal.h"
#include "../android_files.h"
#include "file_picker.h"
#include "option_rows.h"
#include "theme.h"
extern "C" {
#include "../rt.h"
#include "../settings.h"
}

bool menu_page_frame(float scale, ImFont *title_font, const char *title, bool can_close, ImVec2 *a, ImVec2 *size);  // menu.mm

namespace {
struct Ask {
    std::string title, exts_name, exts;
    bool folder = false;
    void (*picked)(const char *) = NULL;
};
struct Entry {
    std::string name, path;
    bool dir;
    long long size;
};
std::mutex g_lock;  // g_ask, g_asked: asked on the window's thread (or by SDL's answer), drawn on the render thread
Ask g_ask;
bool g_asked;
std::atomic<bool> g_open{false}, g_cancel{false};

// the page (the drawing thread's)
Ask ask;
std::string here;      // the folder shown ("": the places to start from)
std::string came_from; // gone up from this one: the cursor goes on it
std::vector<Entry> list;
std::string problem;
int focus_frames;
}  // namespace

static bool is_dir(const std::string &p) {
    struct stat st;
    return !stat(p.c_str(), &st) && S_ISDIR(st.st_mode);
}

static bool less_name(const Entry &a, const Entry &b) {
    if (a.dir != b.dir) return a.dir;
    int c = SDL_strcasecmp(a.name.c_str(), b.name.c_str());
    return c ? c < 0 : a.name < b.name;
}

static bool wanted(const std::string &name) {  // one of ask.exts
    size_t dot = name.rfind('.');
    if (dot == std::string::npos) return false;
    std::string ext = name.substr(dot + 1);
    for (size_t at = 0; at <= ask.exts.size();) {
        size_t end = ask.exts.find(';', at);
        if (end == std::string::npos) end = ask.exts.size();
        if (!SDL_strcasecmp(ext.c_str(), ask.exts.substr(at, end - at).c_str())) return true;
        at = end + 1;
    }
    return false;
}

static std::string join(const std::string &dir, const std::string &name) {
    return !dir.empty() && dir.back() == '/' ? dir + name : dir + "/" + name;
}

static void add_place(const std::string &name, const std::string &path) {
    if (path.empty() || !is_dir(path)) return;
    for (const Entry &e : list) if (e.path == path) return;
    list.push_back({name, path, true, 0});
}

static void read_list(void) {
    list.clear(), problem.clear();
    if (here.empty()) {  // where games are kept: the home folder, memory cards and drives, and everything
        const char *home = getenv("HOME");
#ifdef _WIN32
        if (!home) home = getenv("USERPROFILE");
#endif
        std::string h = home ? home : "";
        add_place("Home", h);
        add_place("Downloads", h + "/Downloads");
        add_place("Emulation", h + "/Emulation");
        for (const char *base : {"/run/media", "/media", "/mnt"}) {  // (/run/media/<user>/<card>, or /run/media/<card>)
            DIR *d = opendir(base);
            if (!d) continue;
            while (struct dirent *e = readdir(d)) {
                if (e->d_name[0] == '.') continue;
                std::string p = join(base, e->d_name);
                DIR *in = is_dir(p) ? opendir(p.c_str()) : NULL;
                if (!in) continue;
                struct stat up, st;
                bool mounted = !stat(base, &up) && !stat(p.c_str(), &st) && up.st_dev != st.st_dev;
                if (mounted) add_place(std::string("Drive: ") + e->d_name, p);
                else
                    while (struct dirent *c = readdir(in))
                        if (c->d_name[0] != '.') add_place(std::string("Drive: ") + c->d_name, join(p, c->d_name));
                closedir(in);
            }
            closedir(d);
        }
#ifdef _WIN32
        for (char c = 'A'; c <= 'Z'; c++) add_place(std::string(1, c) + ":", std::string(1, c) + ":/");
#else
        add_place("All files", "/");
#endif
        return;
    }
    DIR *d = opendir(here.c_str());
    if (!d) { problem = "This folder can't be opened."; return; }
    while (struct dirent *e = readdir(d)) {
        if (e->d_name[0] == '.') continue;
        std::string p = join(here, e->d_name);
        struct stat st;
        if (stat(p.c_str(), &st)) continue;
        bool dir = S_ISDIR(st.st_mode);
        if (dir || (!ask.folder && wanted(e->d_name))) list.push_back({e->d_name, p, dir, (long long)st.st_size});
    }
    closedir(d);
    std::sort(list.begin(), list.end(), less_name);
}

static void go(const std::string &to, const std::string &from) {
    here = to, came_from = from, focus_frames = 3;
    read_list();
}

static void up(void) {  // to the folder above; from a place, to the places
    std::string from = here;
    std::vector<Entry> was = list;
    here.clear();
    read_list();
    for (const Entry &e : list)
        if (e.path == from) { came_from = from, focus_frames = 3; return; }
    std::string t = from;
    while (t.size() > 1 && t.back() == '/') t.pop_back();
    size_t cut = t.rfind('/');
    if (cut == std::string::npos || t.size() <= 1) { came_from = from, focus_frames = 3; return; }
    go(cut ? t.substr(0, cut) : "/", t);
}

static std::string size_text(long long n) {
    char b[32];
    if (n >= 1000000000) SDL_snprintf(b, sizeof b, "%.1f GB", n / 1e9);
    else SDL_snprintf(b, sizeof b, "%.0f MB", n / 1e6 < 1 ? 1 : n / 1e6);
    return b;
}

static void open_page(const Ask &a) {
    std::lock_guard<std::mutex> l(g_lock);
    g_ask = a, g_asked = true, g_cancel = false, g_open = true;
}

// Ours instead of the system's. LARECOMP_FILE_PICKER=1 / 0 (test): always / never.
static bool ours(void) {
    if (const char *t = getenv("LARECOMP_FILE_PICKER")) return atoi(t) != 0;
#ifdef __linux__
    const char *desktop = getenv("XDG_CURRENT_DESKTOP"), *mode = getenv("RECOMPLAUNCHER_MODE");
    return settings_on_steam_deck() || getenv("GAMESCOPE_WAYLAND_DISPLAY") || getenv("SteamGamepadUI") ||
           (desktop && SDL_strcasestr(desktop, "gamescope")) || (mode && !strcmp(mode, "bigpicture"));
#else
    return false;
#endif
}

static void SDLCALL answered(void *ud, const char *const *files, int) {  // (the system's dialog: on any thread)
    Ask *a = (Ask *)ud;
    if (!files) {
        LOG("[files] no system dialog (%s): the menu's own\n", SDL_GetError());
        open_page(*a);
    } else if (files[0]) a->picked(files[0]);
    delete a;
}

void file_pick(void *win, const char *title, const char *exts_name, const char *exts, void (*picked)(const char *)) {
#ifdef __ANDROID__  // (the system's, which gives a "content://" address: runtime/android_files.h)
    (void)win, (void)title, (void)exts_name;
    android_pick(!exts, picked);
    return;
#endif
    Ask a;
    a.title = title, a.exts_name = exts_name ? exts_name : "", a.exts = exts ? exts : "", a.folder = !exts, a.picked = picked;
    if (ours()) {
        LOG("[files] %s: the menu's own page\n", title);
        open_page(a);
        return;
    }
    Ask *keep = new Ask(a);
    if (a.folder) { SDL_ShowOpenFolderDialog(answered, keep, (SDL_Window *)win, NULL, false); return; }
    static std::string name, pattern;  // (SDL reads the filter until the dialog has closed)
    static SDL_DialogFileFilter filter[1];
    name = a.exts_name, pattern = a.exts;
    filter[0] = {name.c_str(), pattern.c_str()};
    SDL_ShowOpenFileDialog(answered, keep, (SDL_Window *)win, filter, 1, NULL, false);
}

bool file_picker_is_open(void) { return g_open; }
void file_picker_cancel(void) { if (g_open) g_cancel = true; }

void file_picker_draw(ImFont *font, ImFont *big, float scale) {
    if (!g_open) return;
    if (g_cancel.exchange(false)) {  // (the menu was closed over it)
        if (ImGui::IsPopupOpen("##filepicker")) ImGui::ClosePopupToLevel(0, true);
        g_open = false;
        return;
    }
    ImGuiIO &io = ImGui::GetIO();
    {
        std::lock_guard<std::mutex> l(g_lock);
        if (g_asked) {
            g_asked = false, ask = g_ask;
            std::string start = here;  // (the folder the last one was chosen in)
            go(!start.empty() && is_dir(start) ? start : "", "");
        }
    }
    if (!ImGui::IsPopupOpen("##filepicker")) ImGui::OpenPopup("##filepicker");
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0, 0, 0, 1));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0);
    bool shown = ImGui::BeginPopupModal("##filepicker", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                                                  ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor();
    if (!shown) { g_open = false; return; }
    ImGui::PushFont(font);
    ImVec2 at, size;
    bool back = menu_page_frame(scale, big, ask.title.c_str(), true, &at, &size), close = false;
    std::string chosen, into;
    bool go_up = false;
    ImGui::SetCursorScreenPos(at);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));  // (the frame draws it)
    ImGui::BeginChild("##list", size, ImGuiChildFlags_None, ImGuiWindowFlags_NavFlattened | ImGuiWindowFlags_NoScrollbar);
    ImGui::PopStyleColor();
    if (focus_frames > 0 && came_from.empty()) opt_focus_first(true);
    // (the folder's path is the page's name too: another folder starts at its top, with its own first row)
    opt_begin(here.empty() ? "##places" : here.c_str(), ImGui::GetFontSize() / 34);
    const char *what = ask.folder ? "Open the folder with the game's files, then choose \"Use this folder\"."
                                  : "Find your file and choose it. Only files that can be used are listed.";
    opt_section(here.empty() ? "Where is it?" : here.c_str());
    if (!here.empty()) {
        if (ask.folder && problem.empty() && opt_action("Use this folder", "", here.c_str())) chosen = here;
        if (opt_action("Up one folder", "", what)) go_up = true;
    }
    for (const Entry &e : list) {
        std::string d = e.path + "\n\n" + (e.dir ? what : "Use this file.");
        if (opt_action(e.name.c_str(), e.dir ? "" : size_text(e.size).c_str(), d.c_str())) (e.dir ? into : chosen) = e.path;
        if (focus_frames > 0 && !came_from.empty() && e.path == came_from) {  // (back up: on the folder just left)
            ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
            ImGui::SetNavCursorVisible(true);
            ImGui::SetScrollHereY(0.5f);
        }
    }
    if (!problem.empty()) ImGui::TextColored(theme::warn, "%s", problem.c_str());
    else if (list.empty()) ImGui::TextColored(theme::mp_text_dim, ask.folder ? "No folders in here." : "No folders in here, and no file that can be used.");
    opt_end();
    ImGui::EndChild();
    if (focus_frames > 0) focus_frames--;
    // B (Back below): up, and from the places back to the menu
    if (back || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) || ImGui::IsKeyPressed(ImGuiKey_Escape, false))
        (here.empty() ? close : go_up) = true;
    if (!chosen.empty()) {
        LOG("[files] chosen\n");
        if (ask.picked) ask.picked(chosen.c_str());
        close = true;
    } else if (!into.empty()) go(into, "");
    else if (go_up) up();
    if (close) {
        ImGui::CloseCurrentPopup();
        g_open = false;
    }
    ImGui::PopFont();
    ImGui::EndPopup();
}
