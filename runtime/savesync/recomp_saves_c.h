/* Save sync for a port written in C: the same engine as recomp_saves_sync.h (compile
 * recomp_saves_client.cpp and recomp_saves_sync.cpp with the port's C++ compiler, C++17), for a
 * save that is a folder of files. What each call does: recomp_saves_sync.h. */
#ifndef RECOMP_SAVES_C_H
#define RECOMP_SAVES_C_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RecompSavesSetup {
    const char* game;          /* the server's name for the game: "bros35" */
    const char* set;           /* NULL: "saves" */
    const char* user_dir;      /* the port's user folder: save_server.json, and save-sync/ for the state */
    const char* save_dir;      /* every file under it is the save */
    const char* const* skip;   /* NULL, or NULL-terminated patterns of files under save_dir that are not ("*.bak") */
    const char* port_version;  /* "Bros 35 1.2.0" */
    void (*log)(const char* line);    /* NULL: stderr, "[sync] " first */
    const char* (*note)(void);        /* NULL, or where the player is ("World 2-3") */
    int checked_by_launcher;          /* the port's launcher (another process) did the start check */
} RecompSavesSetup;

enum {
    RECOMP_SAVES_OFF,
    RECOMP_SAVES_CHECKING,
    RECOMP_SAVES_SYNCED,
    RECOMP_SAVES_UPLOADING,
    RECOMP_SAVES_DOWNLOADING,
    RECOMP_SAVES_CONFLICT,
    RECOMP_SAVES_OFFLINE,
    RECOMP_SAVES_FAILED
};

typedef struct RecompSavesStatus {
    int phase;   /* RECOMP_SAVES_... */
    int booted;  /* the game has its save: the server's can only come at the next start */
    int server_rev;
    char text[320];         /* one line for the menu */
    char local_when[32];    /* a conflict: this device's save, last changed */
    char server_device[64]; /* and the server's newest */
    char server_when[32];
    char server_note[128];
} RecompSavesStatus;

int recomp_saves_start(const RecompSavesSetup* setup); /* 1: on */
int recomp_saves_active(void);
void recomp_saves_before_boot(void);
void recomp_saves_write_begin(void);
void recomp_saves_write_end(void);
void recomp_saves_saved(void);
void recomp_saves_finish(void);
void recomp_saves_status(RecompSavesStatus* out);
void recomp_saves_keep_local(void);
void recomp_saves_use_server(void);
void recomp_saves_retry(void);
void recomp_saves_pause(void);
void recomp_saves_resume(void);

#ifdef __cplusplus
}
#endif

#endif
