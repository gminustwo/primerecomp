// The menu's Costumes page, and the costumes' pictures for it and for the start screen's picker (launcher.mm).
//
// Pictures are read on a thread of their own, one at a time, and handed to the graphics card by whichever screen draws
// them: the start screen and the in-game menu each have an ImGui context, with textures of their own.
#include <SDL3/SDL.h>
#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <atomic>
#include <string>
#include <vector>

#include "imgui.h"
#include "imgui_internal.h"  // (SetKeyOwner, SetFocusID)
#include "costumes_ui.h"
#include "option_rows.h"
#include "theme.h"

extern "C" {
#include "../rt.h"
#include "../settings.h"
#include "../mods.h"
#include "../modstore.h"
uint64_t vk_imgui_picture(const uint8_t *const *level, int levels, int w, int h);  // runtime/nvn/vulkan/imgui_glue.cpp
void vk_imgui_pictures_drop(const uint64_t *id, int n, bool wait);
}

// ------------------------------------------------------------------ pictures
typedef std::vector<std::vector<uint8_t>> Levels;
struct Pic {
    ImGuiContext *ctx;
    std::string file;
    long long stamp, tried;  // the file's time: of the texture, of the last read
    uint64_t tex;
    int w, h, used;          // (used: the last frame it was drawn)
    double since;
};
struct Dropped { ImGuiContext *ctx; uint64_t tex; int frame; };
static std::vector<Pic> g_pics;       // (whoever draws: never two threads at once)
static std::vector<Dropped> g_drop;   // no longer drawn: freed when the frames that had them are done
static struct {
    std::atomic<int> state;  // 0 idle, 1 reading, 2 read
    std::string file;
    long long stamp;
    int w, h;
    Levels level;
} g_load;

// A picture cut off by its frame ends softly there: at each side it touches, over so much of its size
static void soften_edges(std::vector<uint8_t> &px, int w, int h) {
    auto touches = [&](int x0, int y0, int dx, int dy, int n) {
        int solid = 0;
        for (int i = 0; i < n; i++) solid += px[((size_t)(y0 + dy * i) * w + x0 + dx * i) * 4 + 3] > 40;
        return solid > n / 60;
    };
    bool left = touches(0, 0, 0, 1, h), right = touches(w - 1, 0, 0, 1, h), bottom = touches(0, h - 1, 1, 0, w);
    float side = w * 0.14f, low = h * 0.20f;
    auto smooth = [](float t) { return t >= 1 ? 1.0f : t <= 0 ? 0.0f : t * t * (3 - 2 * t); };
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float a = 1;
            if (left) a *= smooth(x / side);
            if (right) a *= smooth((w - 1 - x) / side);
            if (bottom) a *= smooth((h - 1 - y) / low);
            if (a < 1) px[((size_t)y * w + x) * 4 + 3] = (uint8_t)(px[((size_t)y * w + x) * 4 + 3] * a + 0.5f);
        }
}

// Each level half the one before, its colors weighed by their alpha; then the see-through pixels get the color beside
// them (from the smaller level), so no dark rim shows around her
static void make_levels(Levels &lv, int w, int h) {
    for (int lw = w, lh = h; lw > 32 && lh > 32 && lv.size() < 8;) {
        const std::vector<uint8_t> &p = lv.back();
        int nw = lw / 2, nh = lh / 2;
        std::vector<uint8_t> n((size_t)nw * nh * 4);
        for (int y = 0; y < nh; y++)
            for (int x = 0; x < nw; x++) {
                unsigned c[3] = {0, 0, 0}, a = 0;
                for (int k = 0; k < 4; k++) {
                    const uint8_t *s = &p[((size_t)(y * 2 + k / 2) * lw + x * 2 + k % 2) * 4];
                    for (int i = 0; i < 3; i++) c[i] += s[i] * s[3];
                    a += s[3];
                }
                uint8_t *d = &n[((size_t)y * nw + x) * 4];
                for (int i = 0; i < 3; i++) d[i] = a ? (uint8_t)((c[i] + a / 2) / a) : 0;
                d[3] = (uint8_t)((a + 2) / 4);
            }
        lv.push_back(std::move(n));
        lw = nw, lh = nh;
    }
    for (int l = (int)lv.size() - 2; l >= 0; l--) {
        int lw = w >> l, lh = h >> l, nw = w >> (l + 1), nh = h >> (l + 1);
        for (int y = 0; y < lh; y++)
            for (int x = 0; x < lw; x++) {
                uint8_t *d = &lv[l][((size_t)y * lw + x) * 4];
                if (d[3]) continue;
                int sx = x / 2 < nw ? x / 2 : nw - 1, sy = y / 2 < nh ? y / 2 : nh - 1;
                memcpy(d, &lv[l + 1][((size_t)sy * nw + sx) * 4], 3);
            }
    }
}

static void *load_thread(void *) {
    g_load.level.clear();
    SDL_Surface *s = SDL_LoadPNG(g_load.file.c_str()), *c = s ? SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32) : NULL;
    if (!c || c->w < 64 || c->h < 64 || c->w > 4096 || c->h > 4096) {
        LOG("[costumes] the picture %s can't be read%s%s\n", g_load.file.c_str(), c ? "" : ": ",
            c ? "" : SDL_GetError());
    } else {
        g_load.w = c->w, g_load.h = c->h;
        std::vector<uint8_t> px((size_t)c->w * c->h * 4);
        for (int y = 0; y < c->h; y++)
            memcpy(&px[(size_t)y * c->w * 4], (const uint8_t *)c->pixels + (size_t)y * c->pitch, (size_t)c->w * 4);
        if (g_load.file.compare(0, 11, "cache/mods/")) soften_edges(px, c->w, c->h);  // (a mod's picture: whole, mods_ui.mm)
        g_load.level.push_back(std::move(px));
        make_levels(g_load.level, c->w, c->h);
    }
    SDL_DestroySurface(c);
    SDL_DestroySurface(s);
    g_load.state = 2;
    return NULL;
}

static void drop(Pic &p) {
    if (p.tex) g_drop.push_back({p.ctx, p.tex, ImGui::GetFrameCount()});
    p.tex = 0;
}

static void pictures_pump(void) {  // once a frame
    static int frame;
    static ImGuiContext *last;
    ImGuiContext *ctx = ImGui::GetCurrentContext();
    int now = ImGui::GetFrameCount();
    if (frame == now && last == ctx) return;
    frame = now, last = ctx;
    for (size_t i = 0; i < g_drop.size();)
        if (g_drop[i].ctx == ctx && now - g_drop[i].frame > 8) {
            vk_imgui_pictures_drop(&g_drop[i].tex, 1, false);
            g_drop.erase(g_drop.begin() + i);
        } else i++;
    if (g_load.state == 2) {
        for (Pic &p : g_pics)
            if (p.ctx == ctx && p.file == g_load.file && !g_load.level.empty()) {
                std::vector<const uint8_t *> lv;
                for (auto &l : g_load.level) lv.push_back(l.data());
                bool first = !p.tex;
                drop(p);
                p.tex = vk_imgui_picture(lv.data(), (int)lv.size(), g_load.w, g_load.h);
                p.w = g_load.w, p.h = g_load.h, p.stamp = g_load.stamp;
                if (first) p.since = ImGui::GetTime();
            }
        g_load.level.clear();
        g_load.state = 0;
    }
    // more than anyone looks at: the one not drawn the longest goes (ImGui's backend has room for 64)
    int n = 0, oldest = -1;
    for (int i = 0; i < (int)g_pics.size(); i++) {
        if (g_pics[i].ctx != ctx || !g_pics[i].tex) continue;
        n++;
        if (now - g_pics[i].used > 60 && (oldest < 0 || g_pics[i].used < g_pics[oldest].used)) oldest = i;
    }
    if (n > 32 && oldest >= 0) drop(g_pics[oldest]), g_pics.erase(g_pics.begin() + oldest);
}

static Pic *picture(const Costume &c) {
    if (!c.picture[0]) return NULL;
    pictures_pump();
    ImGuiContext *ctx = ImGui::GetCurrentContext();
    Pic *p = NULL;
    for (Pic &q : g_pics) if (q.ctx == ctx && q.file == c.picture) p = &q;
    if (!p) g_pics.push_back({ctx, c.picture, 0, 0, 0, 0, 0, 0, 0}), p = &g_pics.back();
    p->used = ImGui::GetFrameCount();
    if (p->tried != c.stamp && g_load.state == 0) {
        p->tried = c.stamp;
        g_load.file = c.picture, g_load.stamp = c.stamp, g_load.state = 1;
        pthread_t t;
        if (pthread_create(&t, NULL, load_thread, NULL)) g_load.level.clear(), g_load.state = 0;
        else pthread_detach(t);
    }
    return p->tex ? p : NULL;
}

bool costume_picture(const Costume &c, ImDrawList *dl, ImVec2 a, ImVec2 b, float alpha, float cut) {
    Pic *p = picture(c);
    if (!p) return false;
    float k = fminf((b.x - a.x) / p->w, (b.y - a.y) / p->h), w = p->w * k, h = p->h * k, x = (a.x + b.x - w) * 0.5f;
    alpha *= fminf(1.0f, (float)(ImGui::GetTime() - p->since) / 0.2f);
    ImVec2 p0(x, b.y - h), p1(x + w, b.y);
    ImU32 col = IM_COL32(255, 255, 255, (int)(255 * fmaxf(0, fminf(1, alpha))));
    if (cut <= 0) {
        dl->AddImage((ImTextureID)p->tex, p0, p1, ImVec2(0, 0), ImVec2(1, 1), col);
        return true;
    }
    dl->PushTextureID((ImTextureID)p->tex);  // (as AddImageRounded does it)
    int from = dl->VtxBuffer.Size;
    dl->PathLineTo(ImVec2(p0.x + cut, p0.y));
    dl->PathLineTo(ImVec2(p1.x, p0.y));
    dl->PathLineTo(p1);
    dl->PathLineTo(ImVec2(p0.x, p1.y));
    dl->PathLineTo(ImVec2(p0.x, p0.y + cut));
    dl->PathFillConvex(col);
    ImGui::ShadeVertsLinearUV(dl, from, dl->VtxBuffer.Size, p0, p1, ImVec2(0, 0), ImVec2(1, 1), true);
    dl->PopTextureID();
    return true;
}

void costume_pictures_end(void) {
    ImGuiContext *ctx = ImGui::GetCurrentContext();
    std::vector<uint64_t> gone;
    for (size_t i = 0; i < g_pics.size();)
        if (g_pics[i].ctx == ctx) {
            if (g_pics[i].tex) gone.push_back(g_pics[i].tex);
            g_pics.erase(g_pics.begin() + i);
        } else i++;
    for (size_t i = 0; i < g_drop.size();)
        if (g_drop[i].ctx == ctx) gone.push_back(g_drop[i].tex), g_drop.erase(g_drop.begin() + i);
        else i++;
    vk_imgui_pictures_drop(gone.data(), (int)gone.size(), true);
}

// ------------------------------------------------------------------ drawn
void costume_disc(ImDrawList *dl, ImVec2 c, float r, float alpha) {
    auto col = [&](const ImVec4 &v, float a) { return theme::u32(v, a * alpha); };
    for (int i = 4; i >= 1; i--) dl->AddCircle(c, r + i * r * 0.02f, col(theme::mp_line, 0.06f), 96, i * r * 0.035f);
    dl->AddCircleFilled(c, r, IM_COL32(74, 62, 60, (int)(255 * alpha)), 96);
    // its surface: light in fans from the middle, a wide pale one and a narrow warm one, each on both sides, and shade
    // between them
    static const struct { float at, wide; ImVec4 c; float a; } fans[] = {
        {-0.10f, 1.10f, {0.02f, 0.01f, 0.01f, 1}, 0.62f}, {-0.95f, 0.95f, {1, 0.93f, 0.88f, 1}, 0.60f},
        {-1.42f, 0.34f, {1, 0.50f, 0.20f, 1}, 0.50f}, {-0.48f, 0.30f, {1, 0.36f, 0.30f, 1}, 0.38f}};
    float hub = r * 0.33f, rim = r * 0.975f;
    for (auto &f : fans)
        for (int side = 0; side < 2; side++)
            for (int i = 0; i < 28; i++) {
                float a0 = f.at + side * IM_PI + (i / 28.0f - 0.5f) * f.wide, a1 = a0 + f.wide / 28,
                      s = sinf((i + 0.5f) / 28 * IM_PI);
                ImVec2 d0(cosf(a0), sinf(a0)), d1(cosf(a1), sinf(a1));
                dl->AddQuadFilled(ImVec2(c.x + d0.x * hub, c.y + d0.y * hub),
                                  ImVec2(c.x + d0.x * rim, c.y + d0.y * rim),
                                  ImVec2(c.x + d1.x * rim, c.y + d1.y * rim),
                                  ImVec2(c.x + d1.x * hub, c.y + d1.y * hub), col(f.c, f.a * s * s));
            }
    dl->AddCircle(c, r * 0.94f, IM_COL32(20, 10, 8, (int)(110 * alpha)), 96, r * 0.012f);
    dl->AddCircle(c, r, col(theme::mp_line, 0.95f), 96, r * 0.022f);
    dl->AddCircle(c, r * 0.40f, IM_COL32(20, 10, 8, (int)(130 * alpha)), 64, r * 0.014f);
    dl->AddCircleFilled(c, hub, IM_COL32(12, 6, 5, (int)(255 * alpha)), 64);
    dl->AddCircle(c, hub, col(theme::mp_line, 0.9f), 64, r * 0.016f);
    float u = r * 0.17f, t = r * 0.035f;
    dl->AddRectFilled(ImVec2(c.x - u, c.y - t), ImVec2(c.x + u, c.y + t), col(theme::mp_bright, 1));
    dl->AddRectFilled(ImVec2(c.x - t, c.y - u), ImVec2(c.x + t, c.y + u), col(theme::mp_bright, 1));
}

void costume_progress(ImDrawList *dl, ImVec2 a, ImVec2 b, float f, float k) {
    float cut = (b.y - a.y) * 0.35f, in = 3 * k;
    theme::chamfer_fill(dl, a, b, cut, IM_COL32(0, 0, 0, 170));
    float x = a.x + in + (b.x - a.x - 2 * in) * fmaxf(0, fminf(1, f));
    if (x > a.x + in + 1) {
        dl->PushClipRect(ImVec2(a.x, a.y), ImVec2(x, b.y), true);
        theme::chamfer_fill(dl, ImVec2(a.x + in, a.y + in), ImVec2(b.x - in, b.y - in), cut * 0.7f,
                            theme::u32(theme::mp_line));
        dl->PopClipRect();
    }
    theme::chamfer_line(dl, a, b, cut, theme::u32(theme::mp_line, 0.8f), 1.4f * k);
}

void line_fit(ImDrawList *dl, float x, float y, float px, float room, ImU32 col, const char *t, bool left) {
    ImFont *font = ImGui::GetFont();
    float w = font->CalcTextSizeA(px, FLT_MAX, 0, t).x, small = px;
    if (w > room) small = fmaxf(px * 0.72f, px * room / w);
    std::string s = t;
    if (font->CalcTextSizeA(small, FLT_MAX, 0, t).x > room + 1) {
        const char *rest = NULL;
        font->CalcTextSizeA(small, fmaxf(1, room - font->CalcTextSizeA(small, FLT_MAX, 0, "...").x), 0, t, NULL, &rest);
        s = std::string(t, rest) + "...";
    }
    w = font->CalcTextSizeA(small, FLT_MAX, 0, s.c_str()).x;
    dl->AddText(font, small, ImVec2(left ? x : x - w * 0.5f, y + (px - small) * 0.5f), col, s.c_str());
}

// ------------------------------------------------------------------ the page
static Costume g_panel;  // the one beside the rows (static: option_rows draws it after them)
static float panel_picture(ImDrawList *dl, ImVec2 at, float w, float h, void *) {
    if (h < 60) return 0;
    float bottom = at.y + h - 4;
    if (!costume_picture(g_panel, dl, at, ImVec2(at.x + w, bottom), 1) && !g_panel.picture[0])
        line_fit(dl, at.x + w * 0.5f, at.y + h * 0.4f, ImGui::GetFontSize(), w, theme::u32(theme::mp_text_dim),
                 "No picture");
    return h - 4;
}

// A mod that is on and has models for the same suits (looked up again when the choice or the mods change)
static const char *mod_over(void) {
    static std::string key, name;
    std::string now = std::string(g_settings.costume) + "|" + g_settings.mods_order + "|" + g_settings.mods_disabled;
    if (now != key) {
        char mod[256] = "";
        key = now;
        name = g_settings.costume[0] && costumes_mod_over(g_settings.costume, mod, sizeof mod) ? mod : "";
    }
    return name.c_str();
}

static void focus_here(void) {  // (the row that was under the cursor is gone; or costumes_tab_cursor)
    ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
    ImGui::SetNavCursorVisible(true);
}
static int g_open_at, g_open_frames;  // 1: the costumes, 2: "Add a disc image or .nup"
void costumes_tab_cursor(bool add) { g_open_at = add ? 2 : 1, g_open_frames = 0; }
// (for some frames: the page's window appearing makes ImGui pick a widget once it's laid out)
static void open_here(int at) {
    if (g_open_at != at) return;
    focus_here();
    if (++g_open_frames >= 4) g_open_at = 0;
}

static int g_cursor = -1;  // the card the controller is on
static void cards(float s) {
    int n = costumes_count(), chosen = costumes_index(g_settings.costume);
    if (chosen < 0) chosen = 0;  // (its folder is gone: the game's own look is what they get)
    static int n_was;
    static char cursor_id[64];
    bool moved = n != n_was;  // (a disc brought more: the cursor stays on its card, in sight)
    if (moved && g_cursor >= 0) g_cursor = costumes_index(cursor_id);
    if (g_cursor < 0 || g_cursor >= n) g_cursor = chosen;
    n_was = n;
    float room = ImGui::GetContentRegionAvail().x, most_h = ImGui::GetWindowHeight() * 0.41f;
    float fs = ImGui::GetFontSize(), fit = fminf(1, most_h / (368 * s + fs * 2.55f));  // (room for the rows under them)
    s *= fit, fs *= fit;
    float gap = 14 * s, margin = 6 * s;
    float ph = 356 * s, cw = 240 * s, h = ph + fs * 2.55f + 2 * margin;
    float total = n * (cw + gap) - gap, most = fmaxf(0, total - (room - 2 * margin)), edge = 46 * s;
    static float scroll = 0, to = -1;
    if (ImGui::IsWindowAppearing() || to < 0) {
        to = scroll = fmaxf(0, fminf(most, g_cursor * (cw + gap) + cw * 0.5f - room * 0.5f));
    }
    ImVec2 p = ImGui::GetCursorScreenPos(), mouse = ImGui::GetIO().MousePos;
    // which card the mouse is on, or which end's arrow
    int over = -1, arrow = 0;
    if (mouse.y >= p.y && mouse.y < p.y + h && mouse.x >= p.x && mouse.x < p.x + room) {
        if (mouse.x < p.x + edge && to > 1) arrow = -1;
        else if (mouse.x > p.x + room - edge && to < most - 1) arrow = 1;
        else {
            float x = mouse.x - p.x - margin + scroll;
            int i = (int)floorf(x / (cw + gap));
            if (i >= 0 && i < n && x - i * (cw + gap) < cw) over = i;
        }
    }
    static bool by_mouse;  // (the panel shows the mouse's card while it's on one)
    static int over_was = -1;
    if (over_was != over) by_mouse = over >= 0, over_was = over;
    if (!costumes_info(by_mouse && over >= 0 ? over : g_cursor, &g_panel)) return;
    bool own = !g_panel.id[0], on = !strcmp(g_panel.id, chosen ? g_settings.costume : "");
    char d[900];
    if (own)
        snprintf(d, sizeof d, "Samus as %s has her. The colors of her suit can be changed below.%s",
                 g_panel.game, on ? "" : "\n\nA or click: her look again.");
    else {
        const char *mod = on ? mod_over() : "";
        snprintf(d, sizeof d,
                 "From %s, made from your own copy. She wears it wherever the game shows her, in place of all "
                 "four of its suits.%s%s%s",
                 g_panel.game, on ? "" : "\n\nA or click: wear it.",
                 *mod ? "\n\nNot seen now: this mod has suits of its own and goes first: " : "", mod);
    }
    bool hov, foc, clicked = opt_item("##cards", g_panel.name, d, ImVec2(room, h), &hov, &foc);
    opt_desc_picture(panel_picture, NULL);
    open_here(1);
    int pick = -1;
    if (foc) {
        int step = 0;
        for (ImGuiKey k : {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadLStickLeft, ImGuiKey_LeftArrow})
            if (ImGui::IsKeyPressed(k)) step = -1;
        for (ImGuiKey k : {ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadLStickRight, ImGuiKey_RightArrow})
            if (ImGui::IsKeyPressed(k)) step = 1;
        for (ImGuiKey k :
             {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight, ImGuiKey_LeftArrow, ImGuiKey_RightArrow})
            ImGui::SetKeyOwner(k, ImGui::GetItemID());
        int c = g_cursor + step < 0 ? 0 : g_cursor + step >= n ? n - 1 : g_cursor + step;
        if (step) by_mouse = false;
        if (c != g_cursor) g_cursor = c, moved = true;
    }
    if (moved) {  // (it stays in sight, and the one after it)
        float x = g_cursor * (cw + gap), lead = cw * 0.6f;
        if (x - lead < to) to = fmaxf(0, x - lead);
        if (x + cw + lead > to + room - 2 * margin) to = fminf(most, x + cw + lead - (room - 2 * margin));
    }
    if (clicked) {
        if (!ImGui::IsMouseReleased(ImGuiMouseButton_Left)) pick = g_cursor;
        else if (over >= 0) pick = g_cursor = over;
        else if (arrow) to = fmaxf(0, fminf(most, to + arrow * (cw + gap) * 2));
    }
    if (hov && ImGui::GetIO().MouseWheelH != 0)
        to = fmaxf(0, fminf(most, to - ImGui::GetIO().MouseWheelH * (cw + gap)));
    to = fminf(to, most);
    scroll += (to - scroll) * fminf(1, ImGui::GetIO().DeltaTime * 14);
    if (fabsf(to - scroll) < 0.5f) scroll = to;
    Costume c;
    if (costumes_info(g_cursor, &c)) snprintf(cursor_id, sizeof cursor_id, "%s", c.id);
    if (pick >= 0 && costumes_info(pick, &c) && strcmp(c.id, g_settings.costume)) {
        snprintf(g_settings.costume, sizeof g_settings.costume, "%s", c.id);
        settings_save();
        chosen = pick;
    }

    ImDrawList *dl = ImGui::GetWindowDrawList();
    dl->PushClipRect(p, ImVec2(p.x + room, p.y + h), true);
    for (int i = 0; i < n; i++) {
        ImVec2 a(p.x + margin + i * (cw + gap) - scroll, p.y + margin), b(a.x + cw, p.y + h - margin);
        if (b.x < p.x || a.x > p.x + room || !costumes_info(i, &c)) continue;
        bool lit = (foc && i == g_cursor) || (hov && i == over), sel = i == chosen;
        float cut = 18 * s;
        theme::chamfer_fill(dl, a, b, cut,
                            lit   ? IM_COL32(96, 36, 8, 235)
                            : sel ? IM_COL32(62, 24, 7, 225)
                                  : IM_COL32(26, 12, 6, 215));
        // (a light from behind her, over the pause screens' dots)
        ImVec2 q(b.x - 3 * s, a.y + ph);
        theme::dot_grid(dl, ImVec2(a.x + cut, a.y + cut * 0.5f), q, 18 * s, theme::u32(theme::mp_line, 0.10f));
        ImU32 z = theme::u32(theme::mp_line, 0), g = theme::u32(theme::mp_line, lit ? 0.34f : 0.20f);
        dl->AddRectFilledMultiColor(ImVec2(a.x + 3 * s, a.y + ph * 0.45f), q, z, z, g, g);
        if (!costume_picture(c, dl, ImVec2(a.x + 4 * s, a.y + 6 * s), ImVec2(b.x - 4 * s, a.y + ph),
                             lit || sel ? 1 : 0.86f) &&
            !c.picture[0])
            line_fit(dl, (a.x + b.x) * 0.5f, a.y + ph * 0.45f, fs * 0.8f, cw - 20 * s, theme::u32(theme::mp_text_dim),
                     "No picture");
        dl->AddLine(ImVec2(a.x + 2 * s, a.y + ph), ImVec2(b.x - 2 * s, a.y + ph),
                    theme::u32(theme::mp_line, lit || sel ? 0.9f : 0.45f), 1.5f * s);
        float cx = (a.x + b.x) * 0.5f, ty = a.y + ph + fs * 0.22f;
        line_fit(dl, cx, ty, fs * 0.98f, cw - 20 * s, theme::u32(lit || sel ? theme::mp_bright : theme::mp_text),
                 c.name);
        line_fit(dl, cx, ty + fs * 1.12f, fs * 0.72f, cw - 16 * s, theme::u32(theme::mp_text_dim), c.game);
        if (lit) theme::chamfer_glow(dl, a, b, cut, theme::mp_bright, 2.4f * s, s);
        else
            theme::chamfer_line(dl, a, b, cut, theme::u32(sel ? theme::mp_bright : theme::mp_line, sel ? 0.95f : 0.5f),
                                (sel ? 2.2f : 1.3f) * s);
        if (sel) theme::check_box(dl, ImVec2(b.x - 26 * s, a.y + 26 * s), 30 * s, true, true, false, s);
    }
    for (int side = -1; side <= 1; side += 2) {  // (more that way)
        if (side < 0 ? to <= 1 : to >= most - 1) continue;
        ImU32 dark = IM_COL32(8, 6, 6, 235), none = IM_COL32(8, 6, 6, 0);
        float x0 = side < 0 ? p.x : p.x + room - edge * 1.6f, x1 = x0 + edge * 1.6f, y1 = p.y + h, cy = p.y + h * 0.45f;
        dl->AddRectFilledMultiColor(ImVec2(x0, p.y), ImVec2(x1, y1), side < 0 ? dark : none, side < 0 ? none : dark,
                                    side < 0 ? none : dark, side < 0 ? dark : none);
        float t = 15 * s, tip = side < 0 ? p.x + 10 * s : p.x + room - 10 * s;
        dl->AddTriangleFilled(ImVec2(tip, cy), ImVec2(tip - side * t, cy - t), ImVec2(tip - side * t, cy + t),
                              theme::u32(hov && arrow == side ? theme::mp_bright : theme::mp_line));
    }
    dl->PopClipRect();
}

static void disc_rows(float s, bool in_game) {
    CostumeJob job;
    costumes_job(&job);
    static bool cancel_had_cursor;
    static unsigned seen_end;
    opt_section("Your Metroid Prime games");
    const char *what =
        "Costumes are made from your own copies of Metroid Prime, Metroid Prime 2: Echoes, Metroid Prime 3: Corruption, "
        "the Metroid Prime Trilogy or Metroid Prime 4: Beyond: their suits are read from your copy and put on Samus "
        "here. Metroid Prime also has the doors for the Original Doors mod (Mods tab). Your copy is only read, and it's "
        "needed just once.\n\n";
    std::string image = std::string(what) +
                        "A GameCube disc image: ISO, GCM, CISO or RVZ. A Wii disc has to be in Dolphin's "
                        "RVZ format. Metroid Prime 4: a .nup package. Or a folder with the game's files: the row below.";
    std::string folder =
        std::string(what) + "The folder that Dolphin's \"Extract Entire Disc\" made, of a GameCube or a Wii disc. "
                            "Metroid Prime 4: the folder with its extracted romfs.";
    if (job.running) opt_disable_next();
    if (opt_action("Add a disc image or .nup", job.running ? "Working..." : "Choose...", image.c_str()))
        costumes_ask_disc(false);
    open_here(2);
    if (cancel_had_cursor && !job.running) cancel_had_cursor = false, focus_here();
    if (job.running) opt_disable_next();
    if (opt_action("Add an extracted game", job.running ? "Working..." : "Choose...", folder.c_str()))
        costumes_ask_disc(true);
    if (!job.running && !job.text[0]) return;
    float fs = ImGui::GetFontSize();
    if (job.running) {
        if (opt_action("Cancel", "", "Stops reading your game. The costumes that are finished stay."))
            costumes_cancel();
        cancel_had_cursor = ImGui::IsItemFocused();
        ImGui::Dummy(ImVec2(0, 4 * s));
        ImVec2 p = ImGui::GetCursorScreenPos();
        float w = ImGui::GetContentRegionAvail().x, bh = 20 * s;
        costume_progress(ImGui::GetWindowDrawList(), p, ImVec2(p.x + w, p.y + bh), job.f, s);
        ImGui::Dummy(ImVec2(w, bh + fs * 0.15f));
        ImGui::TextColored(theme::mp_text, "%s", job.text);
        char pc[16];
        snprintf(pc, sizeof pc, "%d%%", (int)(job.f * 100));
        ImGui::SameLine(w - ImGui::CalcTextSize(pc).x);
        ImGui::TextColored(theme::mp_bright, "%s", pc);
        ImGui::TextColored(theme::mp_text_dim,
                           in_game ? "It goes on while you play." : "You can leave this page, or play: it goes on.");
    } else {
        ImGui::Dummy(ImVec2(0, 4 * s));
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored(job.failed ? theme::bad : theme::good, "%s", job.text);
        ImGui::PopTextWrapPos();
        if (seen_end != job.ended && ImGui::IsItemVisible()) seen_end = job.ended;
    }
    if (seen_end != job.ended) ImGui::SetScrollHereY(1);  // (how it went: in sight once)
}

// What was chosen here or on the Mods page (the original doors) is used from the game's next start: the rows for it, if
// something waits. True: they were there.
bool costumes_restart_rows(void) {
    static bool ask, ask_moved, asked_before;  // "Restart the game now" asks first
    if (ImGui::IsWindowAppearing()) ask = false;
    if (!costumes_pending() && !store_pending()) { ask = false; return false; }
    opt_section("Used from the game's next start");
    const char *why =
        "Starts the game again, back at its title screen, with what you chose here.\n\nProgress since "
        "your last save is lost.";
    if (!ask) {
        if (opt_action("Restart the game now", "", why)) ask = ask_moved = true;
        else if (asked_before) focus_here();
        asked_before = false;
        return true;
    }
    if (opt_action("Yes, restart the game", "", why)) {
        settings_save();
        ask = false;
        rt_request_reboot(RT_REBOOT_GAME);
        extern void menu_close(void);
        menu_close();
    }
    bool back = opt_action("Cancel", "", "Plays on. Your choices count when the game starts the next time.");
    if (ask_moved) ask_moved = false, focus_here();  // (not on "Yes": one press too many would lose progress)
    if (back) ask = false, asked_before = true;
    return true;
}

void menu_suit_rows(void);  // menu.mm
void costumes_tab(float s, bool in_game) {
    if (ImGui::IsWindowAppearing()) costumes_scan(), costumes_own_picture(), g_cursor = -1;
    opt_begin("##costumes", s);
    opt_section("Samus");
    cards(s);
    costumes_restart_rows();
    menu_suit_rows();
    if (costumes_can_add()) disc_rows(s, in_game);
    else if (costumes_count() < 2)
        ImGui::TextColored(theme::mp_text_dim, "Costumes made on a PC go in the costumes folder.");
    opt_end();
}
