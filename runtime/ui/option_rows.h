// Settings pages in two panes (runtime/ui/option_rows.mm): option rows on the left - plain lines, the label, the value on
// the right (brighter when it isn't the default), the selected one lit - and the selected (controller) or hovered (mouse) row's description on
// the right, instead of tooltips. A / click changes a row (toggle / next value), left / right step it.
//
//   opt_begin("##gameplay", scale);
//   opt_section("Cutscenes");
//   if (opt_toggle("Skip any cutscene", &g_settings.skippable_cutscenes, false, "...")) settings_save();
//   opt_end();
#pragma once

void opt_begin(const char *id, float scale);
void opt_section(const char *title);
bool opt_toggle(const char *label, bool *v, bool def, const char *desc);
// wrap: past the last value back to the first (and the other way); false: stops at the ends
bool opt_choice(const char *label, int *v, const char *const *names, int n, int def, const char *desc, bool wrap = true);
// steps of `step` between lo and hi; fmt formats the value (e.g. "%gx")
bool opt_slider(const char *label, float *v, float lo, float hi, float step, float def, const char *fmt, const char *desc);
// whole numbers lo..hi in steps of `step` (holding left / right speeds up); fmt formats it (e.g. "%d missiles"), lo_name
// (if given) is shown for lo instead (e.g. "Any")
bool opt_int(const char *label, int *v, int lo, int hi, int step, int def, const char *fmt, const char *desc,
             const char *lo_name = NULL);
// an action: true when activated
bool opt_button(const char *label, const char *desc);
// one of a set of choices (a ring on the right, filled when selected); true when chosen
bool opt_radio(const char *label, bool selected, const char *desc);
// an action / item row with a value on the right (none: an arrow); true when activated
bool opt_action(const char *label, const char *value, const char *desc);
// an on / off item (a mod, a cheat file's entry): a check box on the right, the value (if any) before it; true when
// activated (the caller flips it)
bool opt_check(const char *label, bool on, const char *value, const char *desc);
// a control's binding: its name, what it does, and two cells (the controller's, the keyboard's) picked with left / right or
// the mouse. Returns 1 / 2: that cell chosen (A / click), -1 / -2: back to its default (X / Delete / right-click), else 0.
struct OptCell {
    const char *text;
    bool on;       // can be bound (else its text is a plain note)
    bool changed;  // not the default
    bool clash;    // the same as another input's
    bool waiting;  // the new one is being asked for
};
int opt_bind(const char *label, const char *action, const OptCell cells[2], const char *desc);
void opt_section_columns(const char *title, const char *first, const char *second);  // a heading with the cells' captions
// text: the value shown on the right (hint when empty); A / click turns the row into a text field (the on-screen
// keyboard with a controller). True when Enter / the keyboard confirmed a change.
#include <stddef.h>
#include "imgui.h"
bool opt_text(const char *label, char *buf, size_t cap, const char *hint, const char *desc);
// ... a password: shown as stars, typed unseen (the on-screen keyboard too)
bool opt_password(const char *label, char *buf, size_t cap, const char *hint, const char *desc);
// that text row is being edited (its buffer is the user's: don't overwrite it)
bool opt_text_editing(const char *label);
// a row the caller draws itself, `size` at the cursor (not a name / value row: the costumes' cards): true when activated.
// name: the panel's heading; hovered / focused (by the controller or the keyboard): how to draw it
bool opt_item(const char *id, const char *name, const char *desc, ImVec2 size, bool *hovered, bool *focused);
// a picture under the row just drawn's description (when that description is the one shown): draw paints it at `at`
// within w x h and returns the height it used. ud: the caller's (kept past this frame: static). over: between the name
// and the description instead, in at most the upper half of the panel
typedef float (*OptDescDraw)(ImDrawList *dl, ImVec2 at, float w, float h, void *ud);
void opt_desc_picture(OptDescDraw draw, void *ud, bool over = false);
// the next row is shown greyed out and can't be changed (e.g. not used with the current choice above)
void opt_disable_next(void);
// rows after this sit one step in (+1) or back out (-1): options that belong to the row above
void opt_indent(int step);
void opt_end(void);
// the next page's first row takes the controller's cursor (Down on the tab bar: ImGui's own pick across the nested
// panes was unreliable - some tabs went to a row further down, some nowhere). Cleared by the next opt_begin / call.
void opt_focus_first(bool on);
