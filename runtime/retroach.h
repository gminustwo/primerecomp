// RetroAchievements: the achievements earned here sent to the player's account (runtime/retroach.c)
#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    RA_UNAVAILABLE,  // can't be used here (msg says why: Android, no curl, a test run)
    RA_LOGGED_OUT,
    RA_WORKING,      // logging in
    RA_ONLINE,       // logged in, the server reached
    RA_OFFLINE,      // logged in, the server not reached now: tried again in a while
    RA_REFUSED,      // the server turned the login (or the kept token) down: log in again
};

typedef struct {
    int state;           // RA_*
    bool logged_in;      // a login is kept (its token): RA_WORKING, RA_ONLINE or RA_OFFLINE
    char user[64];       // the account's name (shown in the tab, never logged)
    char msg[256];       // what the tab says about it
    uint32_t points;     // the account's casual points (0: not known)
    bool session;        // a game session is open on the server (a game is running)
    bool counted;        // the counts below are known: a session listed the account's unlocks since the login
    int on_account;      // achievements earned here that the account has
    int waiting;         // ... earned here, not on the account yet
    int unplaced;        // ... earned here that have no place in the set (not sent)
} RaStatus;

void ra_start(void);                                     // once the settings are loaded: the thread
void ra_login(const char *user, const char *password);   // (the Progress tab) a login, done on the thread
void ra_logout(void);
void ra_status(RaStatus *out);
void ra_earned(void);                                    // (runtime/hle/achievements.c) one was just earned

#ifdef __cplusplus
}
#endif
