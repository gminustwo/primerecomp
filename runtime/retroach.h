// RetroAchievements: the achievements earned here sent to the player's account (runtime/retroach.c)
#pragma once
#include <stdbool.h>
#include <stddef.h>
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
// (the Achievements tab, the phone login) a login, done on the thread. Returns its number for ra_login_outcome (0: not
// taken - RetroAchievements isn't available here).
unsigned ra_login(const char *user, const char *password);
int ra_login_outcome(unsigned n, char *msg, size_t cap);  // 0 not done yet, 1 logged in, -1 not (msg: why)
void ra_logout(void);
void ra_status(RaStatus *out);
void ra_earned(void);                                    // (runtime/hle/achievements.c) one was just earned
// The set's own name and description for one of ours (runtime/hle/achievements.c's id), while logged in and once the
// set's known (from the server, kept in cache/): false - show ours
bool ra_names(const char *ours, char *title, size_t tcap, char *desc, size_t dcap);

// Logging in from a phone (runtime/ra_phone.c): a QR code that opens a login page this computer serves on its local
// network while the tab shows the code
enum {
    RA_PHONE_OFF,
    RA_PHONE_WAITING,     // the code shown (size 0: being made)
    RA_PHONE_LOGGING_IN,  // the phone sent a login: RetroAchievements asked
    RA_PHONE_DONE,        // logged in that way
    RA_PHONE_FAILED,      // stopped: msg says why (no network, the code ran out)
};
typedef struct {
    int state;           // RA_PHONE_*
    int size;            // the code's modules a side (0: none)
    uint8_t qr[3918];    // the code (ra_phone_dark)
    char where[48];      // this computer's address on the network (shown in the tab, never logged)
    int where_n, where_count;  // ... which of its addresses that is (pressing the row again: the next)
    char msg[300];       // what the tab says: a login turned down (a new code is shown), why it stopped
    int secs_left;       // the code works this much longer
    unsigned done;       // logins it has brought (the tab turns achievements on for each)
} RaPhone;
// shows a code (and serves the page) until logged in, 5 minutes, or the tab's closed; while one's shown: the code for
// this computer's next address
void ra_phone_start(void);
void ra_phone_stop(void);
void ra_phone_status(RaPhone *out);     // (each frame the tab is shown: also tells it the tab's still open)
bool ra_phone_dark(const RaPhone *p, int x, int y);

#ifdef __cplusplus
}
#endif
