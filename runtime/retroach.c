// RetroAchievements (retroachievements.org, issue #156): the achievements earned here (runtime/hle/achievements.c)
// sent to the player's RetroAchievements account, to the set our milestones follow: Metroid Prime for the GameCube
// (game 3154, by TheMysticalOne and Ghal416). Since 2026-12-06 RetroAchievements lets recompilations and
// decompilations use a game's existing set in Casual (softcore) mode with no approval: the set as it is, never a
// hardcore unlock, and a User-Agent of their own ("PrimeRecomp/<version> ...", user_agent below).
//
// What's sent is what achievements.txt holds: each one earned here that has its place in the set (k_ids) and isn't on
// the account yet - at the start of each game session (the server lists the account's unlocks) and then as each is
// earned. One earned offline, or before logging in, goes once the server can be reached, with the time since it was
// earned.
//
// The login: the player's name and password (the Achievements tab) are sent once, for the token the server returns; only
// that token is kept, with the name, in retroachievements.txt in the data folder (apart from primerecomp.ini, which
// players share). Logging out deletes it. The log never names the account.
//
// The requests and replies are rcheevos' (third_party/rcheevos, built in runtime/rcheevos_unity.c), sent with the
// system's curl as the updater's and bug reports' are (runtime/update.c, runtime/report.c): the token and the password
// in a curl config file in cache/ that's deleted as soon as curl is done, never on its command line. One thread
// (ra_start), woken by the tab and by each achievement earned. While a game runs (past the start screen) the server is
// told the player's playing it (a session) and, every 2 minutes, where (the world and the item percentage, as Discord
// status shows them).
//
// Not on Android (no curl there). Not in scripted test runs, unless LARECOMP_RA_HOST names a server to talk to
// instead (a stand-in on this computer: "127.0.0.1:<port>").
#include "retroach.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "../third_party/rcheevos/include/rc_api_runtime.h"
#include "../third_party/rcheevos/include/rc_api_user.h"
#include "../third_party/rcheevos/src/util/rc_version.h"
#include "achievements.h"
#include "paths.h"
#include "platform.h"
#include "rt.h"
#include "settings.h"
#include "update.h"

#define RA_GAME_ID 3154  // Metroid Prime (GameCube)

static const rc_api_host_t *host(void) {  // (LARECOMP_RA_HOST: a test server; else retroachievements.org)
    static rc_api_host_t h;
    const char *e = getenv("LARECOMP_RA_HOST");
    if (!e || !*e) return NULL;
    h.host = e;
    return &h;
}

// Each of ours (runtime/hle/achievements.c) and its achievement in the set (2026-12-09, from the set as the server
// gave it: each matched by what it asks) - all 62 of its achievements; the one left, 101000001, is its "Unknown
// Emulator" notice
static const struct {
    const char *ours;
    uint32_t id;
} k_ids[] = {
    {"queen", 403538}, {"escape", 403539}, {"hive_totem", 403540}, {"ridley", 403547}, {"prime", 437022},
    {"morph_ball", 437019}, {"charge_beam", 410522}, {"bombs", 403541}, {"varia", 432198}, {"boost_ball", 410524},
    {"space_jump", 403542},
    {"wave_beam", 437020}, {"super_missile", 410525}, {"thermal", 403543}, {"spider_ball", 432199},
    {"ice_beam", 410526}, {"gravity", 403544},
    {"power_bombs", 437021}, {"grapple", 410527}, {"xray", 403545}, {"plasma_beam", 432200}, {"phazon_suit", 410528},
    {"wavebuster", 403546},
    {"ice_spreader", 437025}, {"flamethrower", 410533}, {"artifacts", 431406},
    {"escape_fast", 420453}, {"charge_late", 437028}, {"space_jump_first", 410523}, {"nature_first", 447128},
    {"thardus_cold", 403663},
    {"fast_finish", 428437},
    {"queen_quick", 434917}, {"flaahgra_mirrors", 443049}, {"omega_armor", 434933}, {"ridley_clean", 432201},
    {"essence_quick", 434916},
    {"hard_queen", 437023}, {"hard_hive_totem", 410529}, {"hard_incinerator", 106438}, {"hard_flaahgra", 437024},
    {"hard_sheegoth", 410531},
    {"hard_thardus", 111504}, {"hard_omega_pirate", 432202}, {"hard_ridley", 410532}, {"hard_prime", 206016},
    {"map_frigate", 403548}, {"rooms_tallon", 432203}, {"map_chozo", 426349}, {"rooms_chozo", 403549},
    {"rooms_magmoor", 437027},
    {"map_phendrana", 426350}, {"rooms_phendrana", 403550}, {"map_mines", 432204}, {"rooms_mines", 426351},
    {"items_25", 437026}, {"items_50", 410530}, {"items_100", 403551}, {"scans_25", 410534}, {"scans_50", 403552},
    {"scans_100", 432205},
    {"research", 434919},
};
#define N_IDS ((int)(sizeof k_ids / sizeof *k_ids))

static uint32_t set_id_of(const char *ours) {
    // (test) LARECOMP_RA_IDS=<ours>=<id>,...: those placed there instead (with a stand-in server, LARECOMP_RA_HOST)
    const char *e = host() ? getenv("LARECOMP_RA_IDS") : NULL;
    for (const char *p = e; p && *p;) {
        const char *eq = strchr(p, '='), *end = strchr(p, ',');
        if (!end) end = p + strlen(p);
        if (eq && eq < end && (size_t)(eq - p) == strlen(ours) && !strncmp(p, ours, (size_t)(eq - p)))
            return (uint32_t)strtoul(eq + 1, NULL, 10);
        p = *end ? end + 1 : end;
    }
    for (int i = 0; i < N_IDS; i++)
        if (!strcmp(k_ids[i].ours, ours)) return k_ids[i].id;
    return 0;
}

// ------------------------------------------------------------------ shared with the tab (g_lock)
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_cond = PTHREAD_COND_INITIALIZER;
static RaStatus g_st;
static char g_token[128];                          // the login's token ("": none)
static char g_ask_user[64], g_ask_pass[256];       // a login asked for
static bool g_ask_login, g_ask_logout, g_poke, g_started;
static unsigned g_login_asked, g_login_done;       // ra_login's count; the last one done (ra_login_outcome)
static int g_login_ok;                             // ... and how it went: 1 logged in, -1 not
static char g_login_msg[256];                      // ... why not

static void set_state(int state, const char *msg) {
    pthread_mutex_lock(&g_lock);
    g_st.state = state;
    snprintf(g_st.msg, sizeof g_st.msg, "%s", msg ? msg : "");
    pthread_mutex_unlock(&g_lock);
}

// ------------------------------------------------------------------ the login kept: retroachievements.txt
static void cred_path(char *out, size_t n) { snprintf(out, n, "%s/retroachievements.txt", rt_data_root()); }

static void cred_load(void) {
    char path[1100], line[300];
    cred_path(path, sizeof path);
    FILE *f = fopen(path, "rb");
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!strncmp(line, "user ", 5)) snprintf(g_st.user, sizeof g_st.user, "%s", line + 5);
        else if (!strncmp(line, "token ", 6)) snprintf(g_token, sizeof g_token, "%s", line + 6);
    }
    fclose(f);
    if (!g_st.user[0]) g_token[0] = 0;
}

static bool cred_save(const char *user, const char *token) {
    char path[1100], tmp[1110];
    cred_path(path, sizeof path);
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    FILE *f = fopen(tmp, "wb");
    if (!f) return false;
    fprintf(f, "# PrimeRecomp: your RetroAchievements login - its token, not your password. Log out in the Achievements tab, "
               "or delete this file.\nuser %s\ntoken %s\n", user, token);
    bool ok = !ferror(f);
    if (fclose(f) || !ok) { remove(tmp); return false; }
#ifndef _WIN32
    chmod(tmp, 0600);
#endif
    remove(path);  // (Windows: rename doesn't replace)
    return rename(tmp, path) == 0;
}

static void cred_delete(void) {
    char path[1100];
    cred_path(path, sizeof path);
    remove(path);
}

// ------------------------------------------------------------------ requests (curl)
static const char *user_agent(void) {
    static char ua[200];
    if (!ua[0]) {
        extern const char *rt_version(void);  // (runtime/ui/launcher.mm: "v0.2.0")
        const char *v = rt_version();
        if (*v == 'v') v++;
#if defined(_WIN32)
        const char *os = "Windows";
#elif defined(__APPLE__)
        const char *os = "macOS";
#else
        const char *os = "Linux";
#endif
#if defined(__aarch64__)
        const char *arch = "arm64";
#else
        const char *arch = "x86-64";
#endif
        snprintf(ua, sizeof ua, "PrimeRecomp/%s (%s; %s; +https://github.com/gminustwo/primerecomp) rcheevos/%s", v, os,
                 arch, RCHEEVOS_VERSION_STRING);
    }
    return ua;
}

static void cfg_put(FILE *f, const char *opt, const char *val) {  // (curl config: quoted, \\ and \" escaped)
    fprintf(f, "%s = \"", opt);
    for (const char *c = val; *c; c++) {
        if (*c == '\\' || *c == '"') fputc('\\', f);
        fputc(*c, f);
    }
    fputs("\"\n", f);
}

static char *read_all(const char *path, size_t *len) {
    *len = 0;
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *d = n >= 0 && n < (64 << 20) ? malloc((size_t)n + 1) : NULL;
    size_t got = d ? fread(d, 1, (size_t)n, f) : 0;
    fclose(f);
    if (d) d[got] = 0, *len = got;
    return d;
}

typedef struct {
    int status;  // HTTP status (0: no reply)
    char *body;  // (malloc'd, NUL-terminated; NULL: none)
    size_t len;
} Reply;

// One request as rcheevos built it: POST when it has post data. keep: the reply's body also into cache/<keep>
static void send_request(const rc_api_request_t *rq, Reply *r, const char *keep) {
    memset(r, 0, sizeof *r);
    static int seq;
    char curl[512], dir[1100], cfg[1200], out[1200], hdr[1200], log[1200];
    if (!find_curl(curl, sizeof curl)) return;
    snprintf(dir, sizeof dir, "%s/cache", rt_data_root());
    mkdir(dir, 0755);
    int n = ++seq;
    snprintf(cfg, sizeof cfg, "%s/ra%d.curl", dir, n);
    snprintf(out, sizeof out, "%s/ra%d.reply", dir, n);
    snprintf(hdr, sizeof hdr, "%s/ra%d.headers", dir, n);
    snprintf(log, sizeof log, "%s/retroachievements.log", dir);  // (curl's own complaints)
    FILE *f = fopen(cfg, "wb");
    if (!f) return;
    fputs("silent\nshow-error\nmax-time = 30\nconnect-timeout = 10\n", f);
    cfg_put(f, "user-agent", user_agent());
    cfg_put(f, "url", rq->url);
    if (rq->post_data) {
        cfg_put(f, "data-raw", rq->post_data);
        if (rq->content_type) {
            char h[160];
            snprintf(h, sizeof h, "Content-Type: %s", rq->content_type);
            cfg_put(f, "header", h);
        }
    }
    cfg_put(f, "output", out);
    cfg_put(f, "dump-header", hdr);
    fclose(f);
    remove(out), remove(hdr);
    const char *argv[] = {curl, "-K", cfg, NULL};
    PlatProc p = plat_spawn(argv, log, true);
    int rc = p ? plat_proc_wait(p, true) : -1;
    remove(cfg);  // (the token, the password: gone at once)
    size_t hl;
    char *h = read_all(hdr, &hl);
    for (const char *l = h; l && *l;) {  // (the last status line: after a "100 Continue")
        if (!strncmp(l, "HTTP/", 5)) {
            const char *sp = strchr(l, ' ');
            if (sp) r->status = atoi(sp + 1);
        }
        const char *e = strchr(l, '\n');
        l = e ? e + 1 : NULL;
    }
    free(h);
    r->body = read_all(out, &r->len);
    if (keep && r->body && r->status == 200) {
        char kp[1200];
        snprintf(kp, sizeof kp, "%s/%s", dir, keep);
        remove(kp);
        rename(out, kp);
    }
    remove(out), remove(hdr);
    if (!r->status) LOG("[retroachievements] no reply from the server (curl %d)\n", rc);
}

static rc_api_server_response_t server_reply(const Reply *r) {
    rc_api_server_response_t s;
    s.body = r->body ? r->body : "";
    s.body_length = r->body ? r->len : 0;
    s.http_status_code = r->status > 0 ? r->status : RC_API_SERVER_RESPONSE_RETRYABLE_CLIENT_ERROR;
    return s;
}

// Worth trying again later (as rcheevos' own client decides): no reply, the server busy or down, an empty answer
static bool retryable(const Reply *r) {
    if (r->status <= 0 || !r->body || !r->len) return true;
    switch (r->status) {
    case 408: case 429: case 500: case 502: case 503: case 504:
    case 521: case 522: case 523: case 524: case 525: return true;
    default: return false;
    }
}

// A server message for the log and the tab, the account's name in it written "your account"
static void clean_msg(char *out, size_t cap, const char *msg, const char *user) {
    snprintf(out, cap, "%s", msg && *msg ? msg : "no reason given");
    size_t ul = user ? strlen(user) : 0;
    if (!ul) return;
    for (char *p = out; (p = strstr(p, user)) != NULL;) {
        const char *rep = "your account";
        size_t rl = strlen(rep), tail = strlen(p + ul);
        if ((size_t)(p - out) + rl + tail + 1 > cap) break;
        memmove(p + rl, p + ul, tail + 1);
        memcpy(p, rep, rl);
        p += rl;
    }
}

static void wipe(const rc_api_request_t *rq) {  // (the request's text held the password)
    if (rq->post_data) memset((char *)rq->post_data, 0, strlen(rq->post_data));
}

// ------------------------------------------------------------------ the thread's own
static char t_user[64], t_token[128];  // the login it uses (a copy)
static uint32_t t_set[256];            // the set's achievements (promoted ones)
static int t_nset = -1;                // (-1: not read yet)
static uint32_t t_unlocked[512];       // the account's unlocks in the set (Casual or Hardcore)
static int t_nunlocked;
static uint32_t t_refused[64];         // refused by the server this session (not sent again until the next)
static int t_nrefused;

// The set's own names and descriptions (g_lock): shown in the tab and the popups instead of ours while logged in
// (ra_names; user 2026-12-09). From the set as the server sends it - kept in cache/, so they're known offline too -
// never from our own code.
static struct {
    uint32_t id;
    char title[128], desc[256];
} g_names[128];
static int g_nnames;

static void names_from(const rc_api_fetch_game_data_response_t *resp) {
    pthread_mutex_lock(&g_lock);
    g_nnames = 0;
    for (uint32_t i = 0; i < resp->num_achievements && g_nnames < (int)(sizeof g_names / sizeof *g_names); i++) {
        const rc_api_achievement_definition_t *a = &resp->achievements[i];
        if (a->category != RC_ACHIEVEMENT_CATEGORY_PROMOTED || !a->title || !a->title[0]) continue;
        g_names[g_nnames].id = a->id;
        snprintf(g_names[g_nnames].title, sizeof g_names[g_nnames].title, "%s", a->title);
        snprintf(g_names[g_nnames].desc, sizeof g_names[g_nnames].desc, "%s", a->description ? a->description : "");
        g_nnames++;
    }
    pthread_mutex_unlock(&g_lock);
}

static void names_from_cache(void) {  // (the set kept from the last time: cache/retroachievements-set.json)
    char path[1100];
    snprintf(path, sizeof path, "%s/cache/retroachievements-set.json", rt_data_root());
    size_t len;
    char *body = read_all(path, &len);
    if (!body) return;
    rc_api_server_response_t sr = {body, len, 200};
    rc_api_fetch_game_data_response_t resp;
    if (rc_api_process_fetch_game_data_server_response(&resp, &sr) == RC_OK && resp.response.succeeded &&
        resp.id == RA_GAME_ID)
        names_from(&resp);
    rc_api_destroy_fetch_game_data_response(&resp);
    free(body);
}

static bool in_list(const uint32_t *l, int n, uint32_t id) {
    for (int i = 0; i < n; i++)
        if (l[i] == id) return true;
    return false;
}
static void add_unlock(uint32_t id) {
    if (!in_list(t_unlocked, t_nunlocked, id) && t_nunlocked < (int)(sizeof t_unlocked / sizeof *t_unlocked))
        t_unlocked[t_nunlocked++] = id;
}

enum { OK, LATER, REFUSED };  // what a request came to

static int login(const char *user, const char *pass, const char *token) {
    rc_api_login_request_t q = {user, token, pass};
    rc_api_request_t rq;
    if (rc_api_init_login_request_hosted(&rq, &q, host()) != RC_OK) return REFUSED;
    Reply r;
    send_request(&rq, &r, NULL);
    wipe(&rq);
    rc_api_destroy_request(&rq);
    rc_api_login_response_t resp;
    rc_api_server_response_t sr = server_reply(&r);
    int res = rc_api_process_login_server_response(&resp, &sr), out;
    char m[256];
    if (res == RC_OK && resp.response.succeeded && resp.api_token && resp.username) {
        snprintf(t_user, sizeof t_user, "%s", resp.username);  // (as the server writes it)
        snprintf(t_token, sizeof t_token, "%s", resp.api_token);
        pthread_mutex_lock(&g_lock);
        snprintf(g_st.user, sizeof g_st.user, "%s", t_user);
        snprintf(g_token, sizeof g_token, "%s", t_token);
        g_st.points = resp.score_casual;
        pthread_mutex_unlock(&g_lock);
        if (pass && !cred_save(t_user, t_token)) LOG("[retroachievements] retroachievements.txt couldn't be written\n");
        LOG("[retroachievements] logged in%s\n", pass ? "" : " (the login kept from before)");
        set_state(RA_ONLINE, "Logged in.");
        out = OK;
    } else if (retryable(&r)) {
        out = LATER;
    } else {
        clean_msg(m, sizeof m, resp.response.error_message, user);
        LOG("[retroachievements] the login was turned down (HTTP %d): %s\n", r.status, m);
        char t[300];
        snprintf(t, sizeof t, "RetroAchievements turned the login down: %s", m);
        set_state(pass ? RA_LOGGED_OUT : RA_REFUSED, t);
        out = REFUSED;
    }
    rc_api_destroy_login_response(&resp);
    free(r.body);
    return out;
}

static int fetch_set(int ours_placed) {
    rc_api_fetch_game_data_request_t q = {t_user, t_token, RA_GAME_ID, NULL};
    rc_api_request_t rq;
    if (rc_api_init_fetch_game_data_request_hosted(&rq, &q, host()) != RC_OK) return REFUSED;
    Reply r;
    send_request(&rq, &r, "retroachievements-set.json");  // (kept: what the set holds, for placing ours in it)
    rc_api_destroy_request(&rq);
    rc_api_fetch_game_data_response_t resp;
    rc_api_server_response_t sr = server_reply(&r);
    int res = rc_api_process_fetch_game_data_server_response(&resp, &sr), out = OK;
    if (res == RC_OK && resp.response.succeeded) {
        names_from(&resp);
        t_nset = 0;
        uint32_t points = 0;
        for (uint32_t i = 0; i < resp.num_achievements; i++) {
            const rc_api_achievement_definition_t *a = &resp.achievements[i];
            if (a->category != RC_ACHIEVEMENT_CATEGORY_PROMOTED) continue;
            if (t_nset < (int)(sizeof t_set / sizeof *t_set)) t_set[t_nset++] = a->id;
            points += a->points;
        }
        int placed = 0;
        for (int i = 0; i < N_IDS; i++) placed += set_id_of(k_ids[i].ours) && in_list(t_set, t_nset, set_id_of(k_ids[i].ours));
        LOG("[retroachievements] the set: game %u, \"%s\", %d achievements, %u points; %d of ours placed in it%s\n",
            resp.id, resp.title ? resp.title : "?", t_nset, points, placed,
            ours_placed > placed ? " (others placed at achievements it doesn't have)" : "");
    } else if (retryable(&r)) {
        out = LATER;
    } else {
        char m[256];
        clean_msg(m, sizeof m, resp.response.error_message, t_user);
        LOG("[retroachievements] the set couldn't be read (HTTP %d): %s\n", r.status, m);
        out = REFUSED;
    }
    rc_api_destroy_fetch_game_data_response(&resp);
    free(r.body);
    return out;
}

static int start_session(void) {
    rc_api_start_session_request_t q = {t_user, t_token, RA_GAME_ID, NULL, 0};
    rc_api_request_t rq;
    if (rc_api_init_start_session_request_hosted(&rq, &q, host()) != RC_OK) return REFUSED;
    Reply r;
    send_request(&rq, &r, NULL);
    rc_api_destroy_request(&rq);
    rc_api_start_session_response_t resp;
    rc_api_server_response_t sr = server_reply(&r);
    int res = rc_api_process_start_session_server_response(&resp, &sr), out = OK;
    if (res == RC_OK && resp.response.succeeded) {
        t_nunlocked = 0, t_nrefused = 0;
        for (uint32_t i = 0; i < resp.num_unlocks; i++) add_unlock(resp.unlocks[i].achievement_id);
        for (uint32_t i = 0; i < resp.num_hardcore_unlocks; i++) add_unlock(resp.hardcore_unlocks[i].achievement_id);
        pthread_mutex_lock(&g_lock);
        g_st.counted = true;
        pthread_mutex_unlock(&g_lock);
        LOG("[retroachievements] session started: the account has %d of the set's achievements\n", t_nunlocked);
    } else if (retryable(&r)) {
        out = LATER;
    } else {
        char m[256];
        clean_msg(m, sizeof m, resp.response.error_message, t_user);
        LOG("[retroachievements] the session wasn't started (HTTP %d): %s\n", r.status, m);
        out = REFUSED;
    }
    rc_api_destroy_start_session_response(&resp);
    free(r.body);
    return out;
}

static int award(uint32_t id, const char *title, int64_t earned_at) {
    int64_t ago = (int64_t)time(NULL) - earned_at;
    for (int tries = 0; tries < 2; tries++) {
        // (earned a while ago - offline, or before logging in: the time since goes with it; refused with it, once
        // more without)
        uint32_t secs = tries == 0 && ago > 10 ? (uint32_t)(ago < 0x7fffffff ? ago : 0x7fffffff) : 0;
        rc_api_award_achievement_request_t q = {t_user, t_token, id, 0, NULL, secs};
        rc_api_request_t rq;
        if (rc_api_init_award_achievement_request_hosted(&rq, &q, host()) != RC_OK) return REFUSED;
        Reply r;
        send_request(&rq, &r, NULL);
        rc_api_destroy_request(&rq);
        rc_api_award_achievement_response_t resp;
        rc_api_server_response_t sr = server_reply(&r);
        int res = rc_api_process_award_achievement_server_response(&resp, &sr), out;
        if (res == RC_OK && resp.response.succeeded) {
            add_unlock(id);
            pthread_mutex_lock(&g_lock);
            if (resp.new_player_score_casual) g_st.points = resp.new_player_score_casual;
            pthread_mutex_unlock(&g_lock);
            LOG("[retroachievements] sent \"%s\" (set achievement %u%s)\n", title, id,
                secs ? ", earned earlier" : "");
            out = OK;
        } else if (retryable(&r)) {
            out = LATER;
        } else {
            char m[256];
            clean_msg(m, sizeof m, resp.response.error_message, t_user);
            LOG("[retroachievements] \"%s\" (set achievement %u%s) refused (HTTP %d): %s\n", title, id,
                secs ? ", earned earlier" : "", r.status, m);
            out = REFUSED;
        }
        rc_api_destroy_award_achievement_response(&resp);
        free(r.body);
        if (out != REFUSED || !secs) return out;
    }
    return REFUSED;
}

static int ping(void) {
    extern bool playlog_presence(char *world, size_t cap, int *items_pct);  // (runtime/hle/playlog.c)
    char world[96], rp[160];
    int pct = -1;
    if (playlog_presence(world, sizeof world, &pct)) {
        if (pct >= 0) snprintf(rp, sizeof rp, "%s, %d%% of the items", world, pct);
        else snprintf(rp, sizeof rp, "%s", world);
    } else {
        snprintf(rp, sizeof rp, "In the menus");
    }
    rc_api_ping_request_t q = {t_user, t_token, RA_GAME_ID, rp, NULL, 0};
    rc_api_request_t rq;
    if (rc_api_init_ping_request_hosted(&rq, &q, host()) != RC_OK) return REFUSED;
    Reply r;
    send_request(&rq, &r, NULL);
    rc_api_destroy_request(&rq);
    rc_api_ping_response_t resp;
    rc_api_server_response_t sr = server_reply(&r);
    int res = rc_api_process_ping_server_response(&resp, &sr);
    int out = res == RC_OK && resp.response.succeeded ? OK : retryable(&r) ? LATER : REFUSED;
    rc_api_destroy_ping_response(&resp);
    free(r.body);
    return out;
}

// What achievements.txt holds against the account: counted for the tab; send: each one missing sent now
static int sync_earned(bool send) {
    int on = 0, waiting = 0, unplaced = 0, out = OK;
    for (int i = 0; i < ach_count(); i++) {
        int64_t when = ach_earned(i);
        if (!when) continue;
        const AchInfo *a = ach_info(i);
        uint32_t id = set_id_of(a->id);
        if (!id || (t_nset >= 0 && !in_list(t_set, t_nset, id))) { unplaced++; continue; }
        if (in_list(t_unlocked, t_nunlocked, id)) { on++; continue; }
        if (send && out == OK && !in_list(t_refused, t_nrefused, id)) {
            int r = award(id, a->title, when);
            if (r == OK) { on++; continue; }
            if (r == LATER) out = LATER;
            else if (t_nrefused < (int)(sizeof t_refused / sizeof *t_refused)) t_refused[t_nrefused++] = id;
        }
        waiting++;
    }
    pthread_mutex_lock(&g_lock);
    g_st.on_account = on, g_st.waiting = waiting, g_st.unplaced = unplaced;
    pthread_mutex_unlock(&g_lock);
    return out;
}

static void *ra_thread(void *arg) {
    (void)arg;
    extern int g_start_screen;  // (runtime/hle/game.c)
    bool verified = false, session = false;
    uint64_t next_try = 0, next_ping = 0;
    int delay_s = 30;
    LOG("[retroachievements] user agent: %s%s\n", user_agent(), host() ? " (LARECOMP_RA_HOST: a test server)" : "");
    names_from_cache();
    for (;;) {
        pthread_mutex_lock(&g_lock);
        if (!g_ask_login && !g_ask_logout && !g_poke) {
            struct timespec ts;
            clock_gettime(CLOCK_REALTIME, &ts);
            ts.tv_sec += 1;
            pthread_cond_timedwait(&g_cond, &g_lock, &ts);
        }
        bool ask_login = g_ask_login, ask_logout = g_ask_logout, poke = g_poke;
        unsigned login_n = g_login_asked;
        char user[64], pass[256];
        snprintf(user, sizeof user, "%s", g_ask_user);
        snprintf(pass, sizeof pass, "%s", g_ask_pass);
        memset(g_ask_pass, 0, sizeof g_ask_pass);
        g_ask_login = g_ask_logout = g_poke = false;
        pthread_mutex_unlock(&g_lock);
        uint64_t now = plat_now_ns();

        if (ask_logout) {
            cred_delete();
            pthread_mutex_lock(&g_lock);
            g_token[0] = 0, g_st.user[0] = 0, g_st.points = 0, g_st.session = g_st.counted = false;
            g_st.on_account = g_st.waiting = g_st.unplaced = 0;
            pthread_mutex_unlock(&g_lock);
            t_user[0] = t_token[0] = 0;
            t_nunlocked = 0;
            verified = session = false;
            LOG("[retroachievements] logged out\n");
            set_state(RA_LOGGED_OUT, "");
        }
        if (ask_login) {
            set_state(RA_WORKING, "Logging in...");
            session = false;
            t_nunlocked = 0;
            pthread_mutex_lock(&g_lock);
            g_st.session = g_st.counted = false;
            pthread_mutex_unlock(&g_lock);
            int r = login(user, pass, NULL);
            memset(pass, 0, sizeof pass);
            if (r == OK) verified = true, next_try = 0, delay_s = 30;
            else if (r == LATER) set_state(RA_LOGGED_OUT, "RetroAchievements couldn't be reached: check the connection "
                                                          "and log in again.");
            pthread_mutex_lock(&g_lock);
            g_login_done = login_n, g_login_ok = r == OK ? 1 : -1;
            snprintf(g_login_msg, sizeof g_login_msg, "%s", g_st.msg);
            pthread_mutex_unlock(&g_lock);
        }
        memset(pass, 0, sizeof pass);
        pthread_mutex_lock(&g_lock);
        bool have = g_token[0] != 0;
        if (have && !t_token[0]) {
            snprintf(t_user, sizeof t_user, "%s", g_st.user);
            snprintf(t_token, sizeof t_token, "%s", g_token);
        }
        pthread_mutex_unlock(&g_lock);
        if (!have) continue;
        if (now < next_try && !(poke && session)) continue;

        int r = OK;
        if (!verified) {  // (the login kept from before: still good?)
            r = login(t_user, NULL, t_token);
            if (r == OK) verified = true;
            else if (r == REFUSED) {
                cred_delete();
                pthread_mutex_lock(&g_lock);
                g_token[0] = 0;
                pthread_mutex_unlock(&g_lock);
                t_token[0] = 0;
                continue;
            }
        }
        bool playing = !g_start_screen;
        if (r == OK && !playing && session) {
            session = false;
            pthread_mutex_lock(&g_lock);
            g_st.session = false;
            pthread_mutex_unlock(&g_lock);
        }
        if (r == OK && t_nset < 0) {  // (once logged in, playing or not: the tab shows the set's names from then on)
            int placed = 0;
            for (int i = 0; i < N_IDS; i++) placed += set_id_of(k_ids[i].ours) != 0;
            r = fetch_set(placed);
            if (r == REFUSED) t_nset = 0;  // (nothing has its place then: nothing's sent)
            if (r == REFUSED) r = OK;
        }
        if (r == OK && playing && !session) {
            r = start_session();
            if (r == OK) {
                session = true, next_ping = 0;
                pthread_mutex_lock(&g_lock);
                g_st.session = true;
                pthread_mutex_unlock(&g_lock);
            } else if (r == REFUSED) {
                next_try = now + 300ull * 1000000000ull;  // (tried again in 5 minutes)
                continue;
            }
        }
        if (r == OK && session) r = sync_earned(true);
        else if (r == OK) sync_earned(false);
        if (r == OK && session && now >= next_ping) {
            if (ping() == LATER) r = LATER;
            next_ping = now + 120ull * 1000000000ull;
        }
        if (r == LATER) {
            char m[200];
            snprintf(m, sizeof m, "RetroAchievements can't be reached right now: trying again in %d s. What's earned "
                     "meanwhile is sent then.", delay_s);
            set_state(RA_OFFLINE, m);
            LOG("[retroachievements] the server can't be reached: trying again in %d s\n", delay_s);
            next_try = now + (uint64_t)delay_s * 1000000000ull;
            delay_s = delay_s * 2 > 300 ? 300 : delay_s * 2;
        } else {
            pthread_mutex_lock(&g_lock);
            int st = g_st.state;
            pthread_mutex_unlock(&g_lock);
            if (st != RA_ONLINE) set_state(RA_ONLINE, "Logged in.");
            delay_s = 30;
            next_try = now + 5ull * 1000000000ull;  // (between achievements earned: a look every 5 s)
        }
    }
    return NULL;
}

// ------------------------------------------------------------------ for the rest
void ra_start(void) {
    pthread_mutex_lock(&g_lock);
    bool was = g_started;
    g_started = true;
    pthread_mutex_unlock(&g_lock);
    if (was) return;
#ifdef __ANDROID__
    set_state(RA_UNAVAILABLE, "Not on Android yet.");
    return;
#else
    if ((getenv("LARECOMP_INPUT") || getenv("LARECOMP_HIDDEN")) && !host()) {
        set_state(RA_UNAVAILABLE, "Off in test runs.");
        return;
    }
    char c[512];
    if (!find_curl(c, sizeof c)) {
        set_state(RA_UNAVAILABLE, "Needs curl, which this system doesn't have.");
        LOG("[retroachievements] no curl on this system: not available\n");
        return;
    }
    pthread_mutex_lock(&g_lock);
    cred_load();
    g_st.state = g_token[0] ? RA_WORKING : RA_LOGGED_OUT;
    snprintf(g_st.msg, sizeof g_st.msg, "%s", g_token[0] ? "Logging in..." : "");
    pthread_mutex_unlock(&g_lock);
    pthread_t t;
    if (pthread_create(&t, NULL, ra_thread, NULL) == 0) pthread_detach(t);
#endif
}

unsigned ra_login(const char *user, const char *password) {
    unsigned n = 0;
    pthread_mutex_lock(&g_lock);
    if (g_st.state != RA_UNAVAILABLE) {
        snprintf(g_ask_user, sizeof g_ask_user, "%s", user);
        snprintf(g_ask_pass, sizeof g_ask_pass, "%s", password);
        g_ask_login = true;
        g_st.state = RA_WORKING;
        snprintf(g_st.msg, sizeof g_st.msg, "Logging in...");
        n = ++g_login_asked;
        pthread_cond_signal(&g_cond);
    }
    pthread_mutex_unlock(&g_lock);
    return n;
}

int ra_login_outcome(unsigned n, char *msg, size_t cap) {
    pthread_mutex_lock(&g_lock);
    int r = n && g_login_done >= n ? g_login_ok : 0;  // (a later login asked for before it began: that one's outcome)
    if (r && msg && cap) snprintf(msg, cap, "%s", r < 0 ? g_login_msg : "");
    pthread_mutex_unlock(&g_lock);
    return r;
}

void ra_logout(void) {
    pthread_mutex_lock(&g_lock);
    g_ask_logout = true;
    pthread_cond_signal(&g_cond);
    pthread_mutex_unlock(&g_lock);
}

void ra_status(RaStatus *out) {
    pthread_mutex_lock(&g_lock);
    *out = g_st;
    out->logged_in = g_token[0] != 0;
    pthread_mutex_unlock(&g_lock);
}

bool ra_names(const char *ours, char *title, size_t tcap, char *desc, size_t dcap) {
    uint32_t id = set_id_of(ours);
    bool found = false;
    pthread_mutex_lock(&g_lock);
    if (g_token[0] && id)
        for (int i = 0; i < g_nnames && !found; i++)
            if (g_names[i].id == id) {
                found = true;
                if (title && tcap) snprintf(title, tcap, "%s", g_names[i].title);
                if (desc && dcap) snprintf(desc, dcap, "%s", g_names[i].desc);
            }
    pthread_mutex_unlock(&g_lock);
    return found;
}

void ra_earned(void) {
    pthread_mutex_lock(&g_lock);
    g_poke = true;
    pthread_cond_signal(&g_cond);
    pthread_mutex_unlock(&g_lock);
}
