// Command-line setup shared with the start screen, without initializing a window.
#pragma once
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    bool prepare, play, preload, help;
    char game[4096], root[4096], data_root[4096];
    char done[4096];  // --done=<file>: RecompLauncher's prepare.done marker (issue #113), "" without it
} PrimeLaunchOptions;

extern bool prime_headless;
// 0 = parsed, 2 = invalid arguments. Input paths become absolute before rt_paths_init changes cwd.
int prime_cli_parse(int argc, char **argv, PrimeLaunchOptions *out);
void prime_cli_help(void);
// The same preparation used by the start screen; rt_paths_init must have run. stdout is progress only.
int prime_prepare(const char *source);
bool prime_game_ready(const char *root);
// --done: written once --prepare has the game ready, removed by --play when it isn't any more. The game's own files
// live in a different place on each platform (next to the exe on Windows, ~/.local/share/primerecomp on Linux), and
// prepare.done takes one list of files for all of them: so RecompLauncher names a file in its own {data} folder.
// false when it can't be written.
bool prime_cli_mark_done(const char *path, bool ready, const char *version);
#ifdef __cplusplus
}
#endif
