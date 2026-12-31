// Two-pane settings pages (see option_rows.h): rows on the left, the selected / hovered row's description on the right.
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>

#include "imgui.h"
#include "imgui_internal.h"  // (SetKeyOwner, NavCursorVisible)

#include "option_rows.h"
#include "osk.h"
#include "theme.h"

static float g_scale = 1;
static std::string g_desc_hover, g_desc_focus, g_desc_shown;  // this frame's hovered / selected row, and the last shown
static std::string g_desc_first;  // the page's first row (shown until a row is selected or hovered)
struct DescPic {
    OptDescDraw draw;
    void *ud;
};
static DescPic g_pic_hover, g_pic_focus, g_pic_shown, g_pic_first;  // (opt_desc_picture: as the descriptions above)
static std::string g_name_hover, g_name_focus, g_name_shown, g_name_first;  // those rows' names (the panel's heading)
static bool g_last_hov, g_last_foc, g_last_first;                   // the row just drawn: hovered, selected, the first

static const ImU32 kAccent = theme::u32(theme::mp_bright);  // (a selected choice: theme.h's pause-screen orange)
static bool g_next_disabled;
void opt_disable_next(void) { g_next_disabled = true; }
static int g_indent;
static bool g_focus_req, g_take_first;  // (opt_focus_first: requested / this page's first row takes it)
void opt_focus_first(bool on) { g_focus_req = on; }
static bool g_held;  // the last row's left / right has been held a while (steppers go faster)
void opt_indent(int step) { g_indent = g_indent + step < 0 ? 0 : g_indent + step; }

void opt_begin(const char *id, float scale) {
    g_scale = scale;
    g_take_first = g_focus_req;
    g_focus_req = false;
    if (g_take_first) ImGui::NavMoveRequestCancel();  // (this frame's Down goes to the first row instead)
    g_indent = 0;
    g_desc_hover.clear(), g_desc_focus.clear();
    g_name_hover.clear(), g_name_focus.clear(), g_name_first.clear();
    g_pic_hover = g_pic_focus = g_pic_first = DescPic{};
    static std::string page;  // another page: its own first row's description, not the last page's
    if (page != id) page = id, g_desc_shown.clear(), g_name_shown.clear(), g_pic_shown = DescPic{};
    ImVec2 avail = ImGui::GetContentRegionAvail();
    ImGui::PushID(id);
    // (the panel beside the rows: a third of the width, as wide as its text reads well; the rows get the rest)
    float fs = ImGui::GetFontSize(), side = avail.x < 58 * fs ? avail.x * 0.40f : fminf(avail.x * 0.34f, 34 * fs);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));  // (whoever's style: the start screen's has its own)
    ImGui::BeginChild("##rows", ImVec2(avail.x - side, avail.y), ImGuiChildFlags_None, ImGuiWindowFlags_NavFlattened);
    ImGui::PopStyleColor();
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, 4 * scale));  // (rows close)
    g_desc_first.clear();
}

void opt_section(const char *title) {
    std::string t = title;
    for (char &c : t) c = (char)toupper((unsigned char)c);
    if (ImGui::GetCursorPosY() > ImGui::GetStyle().WindowPadding.y + 1) ImGui::Dummy(ImVec2(0, 10 * g_scale));
    ImGui::TextColored(theme::mp_text_dim, "%s", t.c_str());
    {   // (a thin line on from the heading, as the pause screens' frames run on from their titles)
        ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        float x0 = b.x + 12 * g_scale, x1 = a.x + ImGui::GetContentRegionAvail().x, y = (a.y + b.y) * 0.5f;
        if (x1 > x0) ImGui::GetWindowDrawList()->AddLine(ImVec2(x0, y), ImVec2(x1, y), theme::u32(theme::mp_line, 0.35f), 1.0f);
    }
}

// A row's item: whether it was activated (A / click), hovered or selected, its description noted for the panel
static bool row_item(const char *label, const char *desc, ImVec2 size, bool *hovered, bool *focused) {
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));  // (the row's own border shows the selection)
    bool clicked = ImGui::InvisibleButton("##row", size, ImGuiButtonFlags_EnableNav);
    ImGui::PopStyleColor();
    if (g_take_first) {  // (opt_focus_first)
        g_take_first = false;
        ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
        ImGui::SetNavCursorVisible(true);
        ImGui::SetScrollY(0);  // (its heading too)
    }
    bool hov = ImGui::IsItemHovered(), foc = ImGui::IsItemFocused() && ImGui::GetCurrentContext()->NavCursorVisible;
    if (foc) g_desc_focus = desc ? desc : "", g_name_focus = label;
    if (hov) g_desc_hover = desc ? desc : "", g_name_hover = label;
    g_last_first = g_desc_first.empty() && desc;
    if (g_last_first) g_desc_first = desc, g_name_first = label;
    g_last_hov = hov, g_last_foc = foc;
    *hovered = hov, *focused = foc;
    return clicked;
}

bool opt_item(const char *id, const char *name, const char *desc, ImVec2 size, bool *hovered, bool *focused) {
    ImGui::PushID(id);
    bool clicked = row_item(name, desc, size, hovered, focused);
    ImGui::PopID();
    return clicked;
}

// One row: draws it, handles A / click and left / right while selected. Returns 2 (A / click), -1 / +1 (left / right) or 0.
// arrows: ◀ value ▶ (a choice of several, or a stepper): left / right step it, and the arrows click too
// check: a check box on the right (0 unticked, 1 ticked; -1 none), the value (if any) before it
static int row(const char *label, const std::string &value, bool changed, const char *desc, bool upper = true,
               bool arrows = false, int check = -1) {
    ImGui::PushID(label);
    if (g_indent) ImGui::SetCursorPosX(ImGui::GetCursorPosX() + g_indent * 28 * g_scale);  // (an option of the row above)
    ImVec2 p = ImGui::GetCursorScreenPos();
    float w = ImGui::GetContentRegionAvail().x, h = ImGui::GetFontSize() * 1.9f;
    bool hov, foc, clicked = row_item(label, desc, ImVec2(w, h), &hov, &foc);
    bool off = g_next_disabled;  // (greyed out: still selectable, so its description shows, but it can't change)
    g_next_disabled = false;
    int step = clicked && !off ? 2 : 0;
    g_held = false;
    if (foc && !off) {
        if (ImGui::IsKeyPressed(ImGuiKey_GamepadDpadLeft) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickLeft) ||
            ImGui::IsKeyPressed(ImGuiKey_LeftArrow))
            step = -1;
        if (ImGui::IsKeyPressed(ImGuiKey_GamepadDpadRight) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickRight) ||
            ImGui::IsKeyPressed(ImGuiKey_RightArrow))
            step = 1;
        for (ImGuiKey k : {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadLStickLeft,
                           ImGuiKey_GamepadLStickRight, ImGuiKey_LeftArrow, ImGuiKey_RightArrow})
            if (ImGui::GetKeyData(k)->DownDuration > 1.0f) g_held = true;
        // left / right belong to the row (navigation would otherwise try to move sideways)
        for (ImGuiKey k : {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight, ImGuiKey_LeftArrow, ImGuiKey_RightArrow})
            ImGui::SetKeyOwner(k, ImGui::GetItemID());
    }

    // (as the game's pause screen buttons: a cut-corner box, dim orange-brown; selected, lit with a glowing outline)
    ImDrawList *dl = ImGui::GetWindowDrawList();
    float pad = 16 * g_scale, fs = ImGui::GetFontSize(), cut = h * 0.26f;
    float col = w > 900 * g_scale ? fminf(w * 0.42f, 620 * g_scale) : 0;  // (the values' column; 0: a narrow list, none)
    if (col > 0 && (!arrows || ImGui::CalcTextSize(value.c_str()).x > col - 2 * pad - fs * 2.2f)) col = 0;
    ImVec2 q(p.x + w, p.y + h);
    bool lit = hov || foc;
    ImVec4 fill = lit && !off ? theme::mp_fill_hot : theme::mp_fill;
    if (off) fill.w *= 0.55f;
    theme::chamfer_fill(dl, p, q, cut, theme::u32(fill));
    if (lit) theme::chamfer_glow(dl, p, q, cut, off ? theme::mp_line : theme::mp_bright, 2.0f * g_scale, g_scale, off ? 0.5f : 1);
    else theme::chamfer_line(dl, p, q, cut, theme::u32(theme::mp_line, off ? 0.25f : 0.55f), 1.2f * g_scale);
    if (col > 0) {  // (a darker plate behind the value)
        ImVec2 ca(q.x - col, p.y + 4 * g_scale), cb(q.x - 5 * g_scale, q.y - 4 * g_scale);
        theme::chamfer_fill(dl, ca, cb, cut * 0.8f, IM_COL32(0, 0, 0, off ? 60 : 105));
    }
    std::string t = label;
    if (upper)
        for (char &c : t) c = (char)toupper((unsigned char)c);
    {   // a label too long for the room the value leaves (a RetroAchievements name): cut short with "...", the whole of
        // it in the description
        float room = w - 2 * pad - (check >= 0 ? fs * 1.45f : 0) - fs * 0.8f;
        if (col > 0) room = w - col - 2 * pad;
        else if (!value.empty())
            room -= ImGui::CalcTextSize(value.c_str()).x + (arrows ? fs * 0.42f * 2 + fs * 0.55f * 2 : 0);
        ImFont *font = ImGui::GetFont();
        if (room > fs && font->CalcTextSizeA(fs, FLT_MAX, 0, t.c_str()).x > room) {
            const char *rest = NULL;
            float dots = font->CalcTextSizeA(fs, FLT_MAX, 0, "...").x;
            font->CalcTextSizeA(fs, room - dots, 0, t.c_str(), NULL, &rest);
            t = std::string(t.c_str(), rest) + "...";
        }
    }
    float ty = p.y + (h - fs) * 0.5f;
    ImU32 label_col = off ? IM_COL32(135, 110, 90, 255) : theme::u32(theme::mp_text);  // (greyed out: clearly dim)
    dl->AddText(ImVec2(p.x + pad, ty), label_col, t.c_str());
    float right = p.x + w - pad;  // (the value's right edge)
    if (check >= 0) {  // a check box at the right end; the value (a number, say) before it
        float s = fs * 0.95f;
        theme::check_box(dl, ImVec2(right - s * 0.5f, p.y + h * 0.5f), s, check > 0, lit, off, g_scale);
        right -= s + fs * 0.5f;
    }
    if (arrows && !value.empty()) {  // ◀ value ▶, drawn (the fonts have no arrow glyphs); a click on one steps
        float aw = fs * 0.42f, gap = fs * 0.55f, cy = ty + fs * 0.52f;
        float rx = right - aw, lx = col > 0 ? q.x - col + pad : rx - gap - ImGui::CalcTextSize(value.c_str()).x - gap - aw;
        ImU32 ac = off ? IM_COL32(135, 110, 90, 255) : lit ? theme::u32(theme::mp_bright) : theme::u32(theme::mp_line);
        dl->AddTriangleFilled(ImVec2(lx, cy), ImVec2(lx + aw, cy - aw * 0.75f), ImVec2(lx + aw, cy + aw * 0.75f), ac);
        dl->AddTriangleFilled(ImVec2(rx + aw, cy), ImVec2(rx, cy - aw * 0.75f), ImVec2(rx, cy + aw * 0.75f), ac);
        if (clicked && !off) {
            float mx = ImGui::GetIO().MousePos.x, hit = gap;
            if (mx >= lx - hit && mx <= lx + aw + hit) step = -1;
            else if (mx >= rx - hit && mx <= rx + aw + hit) step = 1;
        }
        right = col > 0 ? (lx + aw + rx + ImGui::CalcTextSize(value.c_str()).x) * 0.5f : rx - gap;
    }
    if (!value.empty()) {
        float vw = ImGui::CalcTextSize(value.c_str()).x, vx = right - vw;
        dl->AddText(ImVec2(vx, ty), off ? IM_COL32(135, 110, 90, 255) : changed ? IM_COL32(255, 255, 255, 255)
                                                                                : IM_COL32(236, 214, 184, 255), value.c_str());
    }
    ImGui::PopID();
    return step;
}

// ... with captions over opt_bind's two cells
static float bind_cell_width(float w) { return fminf(w * 0.28f, 420 * g_scale); }
void opt_section_columns(const char *title, const char *first, const char *second) {
    opt_section(title);
    ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    float w = ImGui::GetContentRegionAvail().x, cw = bind_cell_width(w), x = a.x + w - 2 * cw;
    ImDrawList *dl = ImGui::GetWindowDrawList();
    for (const char *t : {first, second}) {  // (on the heading's line, over the middle of each cell)
        ImVec2 ts = ImGui::CalcTextSize(t);
        float cx = x + cw * 0.5f, pad = 10 * g_scale;
        dl->AddRectFilled(ImVec2(cx - ts.x * 0.5f - pad, a.y), ImVec2(cx + ts.x * 0.5f + pad, b.y), theme::u32(theme::mp_bg, 1));
        dl->AddText(ImVec2(cx - ts.x * 0.5f, a.y), theme::u32(theme::mp_text_dim), t);
        x += cw;
    }
}

static std::string fit(const char *t, float room) {  // cut short with "..." where it's too long
    ImFont *font = ImGui::GetFont();
    float fs = ImGui::GetFontSize();
    if (font->CalcTextSizeA(fs, FLT_MAX, 0, t).x <= room) return t;
    const char *rest = NULL;
    font->CalcTextSizeA(fs, fmaxf(room - font->CalcTextSizeA(fs, FLT_MAX, 0, "...").x, 0), 0, t, NULL, &rest);
    return std::string(t, rest) + "...";
}

int opt_bind(const char *label, const char *action, const OptCell cells[2], const char *desc) {
    static int col;  // the cell the cursor is on, kept from row to row
    ImGui::PushID(label);
    ImVec2 p = ImGui::GetCursorScreenPos();
    float w = ImGui::GetContentRegionAvail().x, h = ImGui::GetFontSize() * 1.9f, cw = bind_cell_width(w);
    bool hov, foc, clicked = row_item(label, desc, ImVec2(w, h), &hov, &foc);
    if (action && *action) {  // (the panel's heading: "B: Jump")
        std::string name = std::string(label) + ": " + action;
        if (foc) g_name_focus = name;
        if (hov) g_name_hover = name;
    }
    int cur = cells[col].on ? col : !col, over = -1, r = 0;
    for (int i = 0; i < 2; i++) {
        float x = p.x + w - (2 - i) * cw, mx = ImGui::GetIO().MousePos.x;
        if (hov && cells[i].on && mx >= x && mx < x + cw) over = i;
    }
    if (foc) {
        for (ImGuiKey k : {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadLStickLeft, ImGuiKey_LeftArrow})
            if (ImGui::IsKeyPressed(k) && cells[0].on) col = cur = 0;
        for (ImGuiKey k : {ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadLStickRight, ImGuiKey_RightArrow})
            if (ImGui::IsKeyPressed(k) && cells[1].on) col = cur = 1;
        // (left / right pick the cell; FaceUp - X, key_from_pad - is ImGui's "activate" too: the row's here)
        for (ImGuiKey k : {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight, ImGuiKey_LeftArrow, ImGuiKey_RightArrow, ImGuiKey_GamepadFaceUp})
            ImGui::SetKeyOwner(k, ImGui::GetItemID());
        if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceUp, false) || ImGui::IsKeyPressed(ImGuiKey_Delete, false)) r = -(cur + 1);
    }
    if (over >= 0 && ImGui::IsItemClicked(ImGuiMouseButton_Right)) r = -(over + 1);
    if (clicked && !r) {  // (the mouse: the cell it's on; A / Enter: the cursor's)
        bool mouse = ImGui::IsMouseReleased(ImGuiMouseButton_Left);
        if (mouse && over >= 0) col = cur = over;
        if (!mouse || over >= 0) r = cur + 1;
    }
    if ((cells[0].waiting || cells[1].waiting) && !ImGui::IsItemVisible()) ImGui::SetScrollHereY(0.5f);  // (begun by a test hook)

    ImDrawList *dl = ImGui::GetWindowDrawList();
    float pad = 16 * g_scale, fs = ImGui::GetFontSize(), cut = h * 0.26f, ty = p.y + (h - fs) * 0.5f;
    ImVec2 q(p.x + w, p.y + h);
    bool lit = hov || foc;
    theme::chamfer_fill(dl, p, q, cut, theme::u32(theme::mp_fill));
    theme::chamfer_line(dl, p, q, cut, theme::u32(lit ? theme::mp_bright : theme::mp_line, lit ? 0.9f : 0.55f), 1.2f * g_scale);
    float room = w - 2 * cw - 2 * pad, name_w = fmaxf(room * 0.36f, ImGui::CalcTextSize(label).x + fs * 0.8f);
    dl->AddText(ImVec2(p.x + pad, ty), theme::u32(theme::mp_text), fit(label, room).c_str());
    if (action && *action && room - name_w > fs * 2)
        dl->AddText(ImVec2(p.x + pad + name_w, ty), theme::u32(theme::mp_text_dim), fit(action, room - name_w).c_str());
    for (int i = 0; i < 2; i++) {
        const OptCell &c = cells[i];
        ImVec2 a(q.x - (2 - i) * cw + 3 * g_scale, p.y + 4 * g_scale), b(a.x + cw - 8 * g_scale, q.y - 4 * g_scale);
        bool sel = c.on && ((foc && cur == i) || over == i);
        ImU32 fill = c.waiting ? IM_COL32(190, 84, 20, 235) : c.clash ? IM_COL32(150, 28, 24, 220)
                     : sel ? theme::u32(theme::mp_fill_hot) : IM_COL32(0, 0, 0, c.on ? 105 : 45);
        theme::chamfer_fill(dl, a, b, cut * 0.8f, fill);
        if (sel || c.waiting) theme::chamfer_glow(dl, a, b, cut * 0.8f, theme::mp_bright, 2.0f * g_scale, g_scale);
        std::string t = fit(c.text, b.x - a.x - pad);
        ImU32 tc = !c.on ? IM_COL32(150, 118, 94, 255) : c.changed && !c.waiting ? theme::u32(theme::mp_bright) : theme::u32(theme::mp_text);
        dl->AddText(ImVec2((a.x + b.x - ImGui::CalcTextSize(t.c_str()).x) * 0.5f, ty), tc, t.c_str());
    }
    ImGui::PopID();
    return r;
}

bool opt_toggle(const char *label, bool *v, bool def, const char *desc) {
    if (!row(label, "", *v != def, desc, true, false, *v)) return false;  // (any step flips it)
    *v = !*v;
    return true;
}

bool opt_check(const char *label, bool on, const char *value, const char *desc, bool upper) {
    return row(label, value ? value : "", false, desc, upper, false, on) == 2;
}

bool opt_choice(const char *label, int *v, const char *const *names, int n, int def, const char *desc, bool wrap) {
    int cur = *v >= 0 && *v < n ? *v : 0;
    int step = row(label, names[cur], cur != def, desc, true, true);
    if (!step) return false;
    int nv = cur + (step == 2 ? 1 : step);
    nv = wrap ? (nv + n) % n : nv < 0 ? 0 : nv >= n ? n - 1 : nv;
    if (nv == cur) return false;
    *v = nv;
    return true;
}

bool opt_slider(const char *label, float *v, float lo, float hi, float step, float def, const char *fmt, const char *desc) {
    char buf[32];
    snprintf(buf, sizeof buf, fmt, *v);
    int s = row(label, buf, fabsf(*v - def) > step * 0.01f, desc, true, true);
    if (!s) return false;
    float eps = step * 0.01f, n = roundf(*v / step) * step + (s == 2 ? step : s * step);
    if (s == 2 && n > hi + eps) n = lo;  // (A / click past the top wraps to the bottom; left / right stop at the ends)
    *v = n < lo ? lo : n > hi ? hi : n;
    return true;
}

bool opt_int(const char *label, int *v, int lo, int hi, int step, int def, const char *fmt, const char *desc,
             const char *lo_name) {
    char buf[48];
    if (lo_name && *v == lo) snprintf(buf, sizeof buf, "%s", lo_name);
    else snprintf(buf, sizeof buf, fmt, *v);
    int s = row(label, buf, *v != def, desc, true, true);
    if (!s) return false;
    int d = s == 2 ? step : s * step * (g_held && hi - lo > 40 * step ? 10 : 1);
    int n = *v + d;
    if (s == 2 && n > hi) n = lo;  // (A / click past the top wraps; left / right stop at the ends)
    n = n < lo ? lo : n > hi ? hi : n;
    if (n == *v) return false;
    *v = n;
    return true;
}

bool opt_button(const char *label, const char *desc) { return row(label, "", false, desc) == 2; }

bool opt_radio(const char *label, bool selected, const char *desc) {
    bool off = g_next_disabled;
    bool chosen = row(label, "", false, desc) == 2;
    ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    float r = ImGui::GetFontSize() * 0.32f, cx = b.x - 16 * g_scale - r, cy = (a.y + b.y) * 0.5f;
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImU32 col = off ? IM_COL32(135, 110, 90, 255) : selected ? kAccent : theme::u32(theme::mp_line);
    dl->AddCircle(ImVec2(cx, cy), r, col, 0, 2.0f);
    if (selected) dl->AddCircleFilled(ImVec2(cx, cy), r * 0.55f, col);
    return chosen && !selected;
}

bool opt_action(const char *label, const char *value, const char *desc, bool upper) {
    return row(label, value ? value : "", false, desc, upper) == 2;
}

static ImGuiID g_text_editing;  // the text row turned into a field (one at a time)
bool opt_text_editing(const char *label) { return g_text_editing && g_text_editing == ImGui::GetID(label); }

static bool text_row(const char *label, char *buf, size_t cap, const char *hint, const char *desc, bool secret) {
    ImGuiID &editing = g_text_editing;
    static int focus;        // frames left to give it the keyboard focus
    ImGuiID id = ImGui::GetID(label);
    if (editing != id) {
        // (a long text: as much as fits beside the label, then "..." - the whole of it shows while it's edited)
        std::string shown = buf[0] ? (secret ? std::string(strlen(buf) < 12 ? strlen(buf) : 12, '*') : std::string(buf))
                                   : std::string(hint ? hint : "");
        float maxw = ImGui::GetContentRegionAvail().x * 0.55f, fs = ImGui::GetFontSize();
        ImFont *font = ImGui::GetFont();
        if (font->CalcTextSizeA(fs, FLT_MAX, 0, shown.c_str()).x > maxw) {
            const char *rest = NULL;
            float dots = font->CalcTextSizeA(fs, FLT_MAX, 0, "...").x;
            font->CalcTextSizeA(fs, fmaxf(maxw - dots, 0), 0, shown.c_str(), NULL, &rest);
            shown = std::string(shown.c_str(), rest) + "...";
        }
        if (row(label, shown, false, desc) == 2) editing = id, focus = 2;
        return false;
    }
    ImGui::PushID(label);
    ImGui::SetNextItemWidth(-1);
    if (focus > 0) ImGui::SetKeyboardFocusHere(), focus--;
    bool done = ui_input_text("##text", buf, cap, ImGuiInputTextFlags_EnterReturnsTrue | (secret ? ImGuiInputTextFlags_Password : 0),
                              hint, label);
    if (ImGui::IsItemFocused()) g_desc_focus = desc ? desc : "";
    if (done || ui_input_text_cancelled() || (focus == 0 && !ImGui::IsItemActive() && !osk_is_open())) editing = 0;
    ImGui::PopID();
    return done;
}

void opt_desc_picture(OptDescDraw draw, void *ud) {
    DescPic p = {draw, ud};
    if (g_last_hov) g_pic_hover = p;
    if (g_last_foc) g_pic_focus = p;
    if (g_last_first) g_pic_first = p;
}

bool opt_text(const char *label, char *buf, size_t cap, const char *hint, const char *desc) {
    return text_row(label, buf, cap, hint, desc, false);
}
bool opt_password(const char *label, char *buf, size_t cap, const char *hint, const char *desc) {
    return text_row(label, buf, cap, hint, desc, true);
}

void opt_end(void) {
    ImGui::PopStyleVar();
    if (const char *t = getenv("LARECOMP_OPT_SCROLL")) ImGui::SetScrollY(ImGui::GetScrollMaxY() * (float)atof(t));  // (test)
    ImGui::EndChild();
    // the description: the hovered row (mouse) wins, else the selected one (controller), else the last shown
    if (!g_desc_hover.empty()) g_desc_shown = g_desc_hover, g_pic_shown = g_pic_hover, g_name_shown = g_name_hover;
    else if (!g_desc_focus.empty()) g_desc_shown = g_desc_focus, g_pic_shown = g_pic_focus, g_name_shown = g_name_focus;
    else if (g_desc_shown.empty()) g_desc_shown = g_desc_first, g_pic_shown = g_pic_first, g_name_shown = g_name_first;
    ImGui::SameLine(0, 0);
    ImVec2 p = ImGui::GetCursorScreenPos(), avail = ImGui::GetContentRegionAvail();
    float gap = 24 * g_scale;
    {   // the description in a pause-screen panel: a cut-corner frame with the dot grid behind
        ImDrawList *dl = ImGui::GetWindowDrawList();
        ImVec2 a(p.x + gap, p.y + 2 * g_scale), b(p.x + avail.x - 2 * g_scale, p.y + avail.y - 2 * g_scale);
        float cut = 22 * g_scale;
        theme::chamfer_fill(dl, a, b, cut, IM_COL32(0, 0, 0, 90));
        theme::dot_grid(dl, a, b, 22 * g_scale, theme::u32(theme::mp_line, 0.10f));
        theme::chamfer_line(dl, a, b, cut, theme::u32(theme::mp_line, 0.70f), 1.5f * g_scale);
        float in = 6 * g_scale;  // (a second, fainter line inside, as the game's frames)
        theme::chamfer_line(dl, ImVec2(a.x + in, a.y + in), ImVec2(b.x - in, b.y - in), cut - in * 0.4f,
                            theme::u32(theme::mp_line, 0.22f), 1.0f);
    }
    ImGui::SetCursorScreenPos(ImVec2(p.x + gap, p.y));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(26 * g_scale, 18 * g_scale));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::BeginChild("##desc", ImVec2(0, avail.y), ImGuiChildFlags_AlwaysUseWindowPadding, ImGuiWindowFlags_NoNav);
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
    ImGui::PushTextWrapPos(0);
    if (!g_name_shown.empty()) {  // the row's name over it, with a line under it
        ImGui::SetWindowFontScale(1.45f);
        ImGui::PushStyleColor(ImGuiCol_Text, theme::mp_bright);
        ImGui::TextUnformatted(g_name_shown.c_str());
        ImGui::PopStyleColor();
        ImVec2 at = ImGui::GetCursorScreenPos();
        ImGui::GetWindowDrawList()->AddLine(at, ImVec2(at.x + ImGui::GetContentRegionAvail().x, at.y), theme::u32(theme::mp_line, 0.6f), 1.5f * g_scale);
        ImGui::Dummy(ImVec2(0, 6 * g_scale));
    }
    ImGui::SetWindowFontScale(1.2f);  // (the description reads at a glance)
    ImGui::PushStyleColor(ImGuiCol_Text, theme::mp_text);
    ImGui::TextUnformatted(g_desc_shown.c_str());
    ImGui::PopStyleColor();
    ImGui::PopTextWrapPos();
    if (g_pic_shown.draw) {  // (opt_desc_picture)
        ImGui::Dummy(ImVec2(0, 8 * g_scale));
        ImVec2 at = ImGui::GetCursorScreenPos();
        float w = ImGui::GetContentRegionAvail().x,
              h = ImGui::GetWindowPos().y + ImGui::GetWindowHeight() - ImGui::GetStyle().WindowPadding.y - at.y;
        float used = g_pic_shown.draw(ImGui::GetWindowDrawList(), at, w, h, g_pic_shown.ud);
        if (used > 0) ImGui::Dummy(ImVec2(w, used));
    }
    ImGui::SetWindowFontScale(1.0f);
    ImGui::EndChild();
    ImGui::PopID();
}
