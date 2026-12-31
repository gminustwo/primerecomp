// Samus' costumes as the player sees them (runtime/ui/costumes_ui.mm; what they are: runtime/costumes.c)
#pragma once
#include "imgui.h"
extern "C" {
#include "../costumes.h"
}

void costumes_tab(float scale, bool in_game);  // the menu's Costumes page
void costumes_tab_cursor(bool add);  // it opens next: the controller's cursor on the costumes, or on "Add a disc image"
// The costume's picture in a..b, as large as fits, standing on b.y. False: there's none (yet).
bool costume_picture(const Costume &c, ImDrawList *dl, ImVec2 a, ImVec2 b, float alpha);
void costume_pictures_end(void);  // before this ImGui context's Vulkan backend ends
void costume_disc(ImDrawList *dl, ImVec2 c, float r, float alpha);  // a disc with a plus: "Add a disc"
// The disc being read: its bar and what's happening
void costume_progress(ImDrawList *dl, ImVec2 a, ImVec2 b, float f, float k);
