// Samus' costumes and the original game's doors (runtime/costumes.c): packages in costumes/, made on the player's
// machine from their own Metroid Prime discs, put over the game's own models.
// Chosen on the start screen and in the menu.
#pragma once
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define COSTUMES_MAX 64
typedef struct {
    char id[64];           // its folder in costumes/, as the setting has it ("": the game's own look)
    char name[96], game[96];  // as the player reads them
    char picture[200];     // its picture's file ("": none)
    long long stamp;       // the picture's time (another one: made again)
} Costume;

void costumes_scan(void);                 // (again) what's in costumes/
int costumes_count(void);                 // the game's own look, always the first, counts too
bool costumes_info(int i, Costume *out);  // a copy
int costumes_index(const char *id);       // -1: not there
bool costumes_have_doors(void);

// For the game's RomFS as it opens (services/fs.c): the files to add for the settings as they are now, each checked,
// what's on in the log. rel: the name the game sees, host: the file.
typedef struct { char rel[64], host[200]; } CostumeFile;
int costumes_romfs_files(CostumeFile *out, int max);
bool costumes_pending(void);  // the game that runs started with other choices than the settings' now
// a mod that is on and has models of its own for some of this costume's: they win. False: none.
bool costumes_mod_over(const char *id, char *mod, size_t n);

// A disc of the player's, made into costumes by the helper program in the background
bool costumes_can_add(void);              // the helper is there (not on Android)
void costumes_ask_disc(bool folder);  // any thread: the system's file dialog opens (costumes_window_requests), then:
bool costumes_add(const char *disc);      // false: one is being read already
void costumes_cancel(void);
typedef struct {
    bool running, failed;
    float f;           // 0..1
    char text[400];    // running: what it's doing; ended: how it went ("" before the first)
    unsigned ended;    // how many have ended
} CostumeJob;
void costumes_job(CostumeJob *out);
void costumes_own_picture(void);          // the picture of the game's own look, if there's none yet (quietly)
void costumes_window_requests(void *sdl_window);  // main thread, now and then: the dialog

#ifdef __cplusplus
}
#endif
