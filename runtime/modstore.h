// The mods page's mods (runtime/modstore.c): the mods site's list (github.com/gminustwo/mods), and those that are here
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char id[41], name[41], author[41], kind[16], version[13], about[80];
    char text[1800];       // what it does, its paragraphs apart
    char feature[32];      // what it switches on in the program (modstore.c FEATURES; "": nothing, it's textures)
    bool textures;         // it has textures of its own (only known of those installed)
    char not_with[41];     // the mod it can't be on together with ("": none)
    char picture[200];     // its picture's file ("": none yet)
    long long stamp;       // the picture's time
    uint64_t size;         // of the download (0: it comes with the program)
    bool here, on, newer;  // installed; switched on; the site has a newer version than the one here
    bool busy;             // on its way:
    float got;             // ... how much of it is here, 0 to 1
} StoreMod;

void store_scan(void);               // what's in mods/ (after the settings are loaded; again when the Mods tab opens)
void store_look(void);               // asks the site for its list, in the background (once it came: not again)
bool store_looking(void);
int store_count(void);
bool store_info(int i, StoreMod *out);  // a copy
void store_problem(char *out, size_t n);  // why the list or the last download didn't come ("": nothing wrong)
void store_get(const char *id);      // installs it (or its newer version) and switches it on, in the background
void store_remove(const char *id);
void store_set_on(const char *id, bool on);  // (into the settings: saved with them)
const char *store_page(void);        // the site's page for this game

int store_textures(const char *folder);  // mods/<folder> is a mod of this kind: 1 on, 0 off; -1: it isn't one (texmods.c)
void store_started(void);            // the game starts, with the textures of those that are on now
bool store_pending(void);            // other textures are chosen than those the game started with

#ifdef __cplusplus
}
#endif
