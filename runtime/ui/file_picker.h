// Choosing a file or a folder (runtime/ui/file_picker.mm): the system's own dialog, or - on a Steam Deck, in Steam's Game
// Mode, and where the system has none - a page of the menu's that a controller works. Game Mode shows one window at a
// time and gives a desktop dialog no way back to the game.
#pragma once
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// On the window's thread. title: the page's; exts: the files to show ("iso;rvz"; NULL: choose a folder), exts_name: how
// the system's dialog names them. picked: called once, on any thread, with what was chosen (not when nothing was).
void file_pick(void *sdl_window, const char *title, const char *exts_name, const char *exts, void (*picked)(const char *path));
bool file_picker_is_open(void);
void file_picker_cancel(void);  // (any thread: the menu closed)

#ifdef __cplusplus
}
struct ImFont;
// Once per frame, after the rest of the UI, at the root (outside any window), in both menus
void file_picker_draw(ImFont *font, ImFont *big, float scale);
#endif
