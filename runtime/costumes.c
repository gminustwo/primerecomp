// Samus' costumes (the start screen's picker, the menu's Costumes tab; costumes.h).
//
// The game itself loads every *.pak.patch file of its RomFS over its own packages: an asset in one is used in place of
// the game's with the same id. A costume is such a package, costumes/<id>/costume.pak.patch, whose models have the ids
// of the Power, Varia, Gravity and Phazon Suits'; costumes/doors/doors.pak.patch has the original game's doors. Beside
// a costume's: picture.png, and costume.txt with its name and game ("name = ...", a line each). costumes/original has
// only the picture of the game's own look.
//
// Two packages with the same asset: the game asks them in the order of their paths (decomp/: CFileSystemCache sorts
// them, CGameStartupIOWin loads them, CResourceCollectionManager takes the first that has it). So ours are added to the
// RomFS under names that sort after everything else, and a mod's own models win over a costume's.
//
// The packages are made by tools/costumes (in a release part of primegen) from a disc of the player's: a program of its
// own, started here, which tells how far it is on its output:
//   progress <0..1> <what it's doing>    made <id>    error <text for the player>
#include "costumes.h"

#include <SDL3/SDL.h>
#include <dirent.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "game_art.h"
#include "mods.h"
#include "paths.h"
#include "platform.h"
#include "rt.h"
#include "settings.h"

#define DIR_NAME "costumes"
#define PACKAGE "costume.pak.patch"
#define DOORS DIR_NAME "/doors/doors.pak.patch"
#define JOB_LOG DIR_NAME "/last-disc.log"

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static Costume g_list[COSTUMES_MAX];
static int g_n;
static bool g_doors;

static bool file_there(const char *p, long long *stamp) {
    struct stat st;
    if (stat(p, &st) || !S_ISREG(st.st_mode) || !st.st_size) return false;
    if (stamp) *stamp = (long long)st.st_mtime;
    return true;
}

// ------------------------------------------------------------------ what's there
typedef struct { Costume c; int order; } Found;
static int by_game(const void *a, const void *b) {  // (by game, then as costume.txt's "order" has them, then by name)
    const Found *x = a, *y = b;
    int d = strcmp(x->c.game, y->c.game);
    if (!d) d = (x->order > y->order) - (x->order < y->order);
    return d ? d : strcmp(x->c.name, y->c.name);
}

static void read_text(const char *path, Found *f) {
    FILE *t = fopen(path, "rb");
    if (!t) return;
    char line[300], key[32], val[200];
    while (fgets(line, sizeof line, t)) {
        if (sscanf(line, " %31[^= ] = %199[^\r\n]", key, val) != 2) continue;
        if (!strcmp(key, "name")) snprintf(f->c.name, sizeof f->c.name, "%s", val);
        else if (!strcmp(key, "game")) snprintf(f->c.game, sizeof f->c.game, "%s", val);
        else if (!strcmp(key, "order")) f->order = atoi(val);
    }
    fclose(t);
}

void costumes_scan(void) {
    static pthread_mutex_t one = PTHREAD_MUTEX_INITIALIZER;
    static Found found[COSTUMES_MAX];  // (under `one`)
    pthread_mutex_lock(&one);
    int n = 0;
    Found *own = &found[n++];
    memset(own, 0, sizeof *own);
    snprintf(own->c.name, sizeof own->c.name, "Original");
    snprintf(own->c.game, sizeof own->c.game, "Metroid Prime Remastered");
    snprintf(own->c.picture, sizeof own->c.picture, DIR_NAME "/original/picture.png");
    if (!file_there(own->c.picture, &own->c.stamp)) own->c.picture[0] = 0;
    DIR *d = opendir(DIR_NAME);
    struct dirent *e;
    while (d && n < COSTUMES_MAX && (e = readdir(d))) {
        const char *id = e->d_name;
        size_t l = strlen(id);
        if (id[0] == '.' || l >= sizeof own->c.id || !strcmp(id, "original") || !strcmp(id, "doors") ||
            (l > 4 && (!strcmp(id + l - 4, ".new") || !strcmp(id + l - 4, ".old"))))  // (one that's being made)
            continue;
        char p[200];
        snprintf(p, sizeof p, DIR_NAME "/%s/" PACKAGE, id);
        if (!file_there(p, NULL)) continue;
        Found *f = &found[n++];
        memset(f, 0, sizeof *f);
        snprintf(f->c.id, sizeof f->c.id, "%s", id);
        snprintf(f->c.name, sizeof f->c.name, "%s", id);
        snprintf(p, sizeof p, DIR_NAME "/%s/costume.txt", id);
        read_text(p, f);
        snprintf(f->c.picture, sizeof f->c.picture, DIR_NAME "/%s/picture.png", id);
        if (!file_there(f->c.picture, &f->c.stamp)) f->c.picture[0] = 0;
    }
    if (d) closedir(d);
    qsort(found + 1, (size_t)n - 1, sizeof *found, by_game);
    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < n; i++) g_list[i] = found[i].c;
    g_n = n;
    g_doors = file_there(DOORS, NULL);
    pthread_mutex_unlock(&g_lock);
    pthread_mutex_unlock(&one);
}

static void scanned(void) {  // (once, whoever asks first)
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    pthread_once(&once, costumes_scan);
}

int costumes_count(void) {
    scanned();
    pthread_mutex_lock(&g_lock);
    int n = g_n;
    pthread_mutex_unlock(&g_lock);
    return n;
}

bool costumes_info(int i, Costume *out) {
    scanned();
    pthread_mutex_lock(&g_lock);
    bool ok = i >= 0 && i < g_n;
    if (ok) *out = g_list[i];
    pthread_mutex_unlock(&g_lock);
    return ok;
}

int costumes_index(const char *id) {
    scanned();
    pthread_mutex_lock(&g_lock);
    int at = -1;
    for (int i = 0; i < g_n && at < 0; i++)
        if (!strcmp(g_list[i].id, id)) at = i;
    pthread_mutex_unlock(&g_lock);
    return at;
}

bool costumes_have_doors(void) {
    scanned();
    pthread_mutex_lock(&g_lock);
    bool there = g_doors;
    pthread_mutex_unlock(&g_lock);
    return there;
}

// ------------------------------------------------------------------ into the game
static char g_used[sizeof g_settings.costume];  // the choices the game started with (under g_lock)
static bool g_used_doors, g_started;

static bool safe_id(const char *id) {  // (a folder's name, from a file the player may have edited)
    return id[0] != '.' && !strpbrk(id, "/\\:") && strlen(id) < sizeof ((Costume *)0)->id;
}

// The package, if the game can use it: with one that's cut short it would end as it starts
static GamePak *open_package(const char *path) {
    if (!file_there(path, NULL)) return NULL;
    GamePak *p = game_pak_open(path);
    if (p && !game_pak_whole(p)) game_pak_close(p), p = NULL;
    return p;
}

int costumes_romfs_files(CostumeFile *out, int max) {
    const struct { const char *id, *path, *rel, *what; bool on; } want[] = {
        {g_settings.costume, NULL, "~costume.pak.patch", "costume", g_settings.costume[0] != 0},
        {"doors", DOORS, "~doors.pak.patch", "original doors", g_settings.original_doors},
    };
    costumes_scan();
    pthread_mutex_lock(&g_lock);
    snprintf(g_used, sizeof g_used, "%s", g_settings.costume);
    g_used_doors = g_settings.original_doors, g_started = true;
    pthread_mutex_unlock(&g_lock);
    int n = 0;
    for (int i = 0; i < 2 && n < max; i++) {
        if (!want[i].on) continue;
        CostumeFile *f = &out[n];
        if (want[i].path) snprintf(f->host, sizeof f->host, "%s", want[i].path);
        else snprintf(f->host, sizeof f->host, DIR_NAME "/%s/" PACKAGE, want[i].id);
        GamePak *p = safe_id(want[i].id) ? open_package(f->host) : NULL;
        if (!p) {
            LOG("[costumes] %s: %s is %s - the game's own look\n", want[i].what, f->host,
                file_there(f->host, NULL) ? "damaged" : "not there");
            continue;
        }
        Costume c;
        bool named = i == 0 && costumes_info(costumes_index(want[i].id), &c);
        LOG("[costumes] on: %s%s%s%s%s (%d assets)\n", want[i].what, named ? " " : "", named ? c.name : "",
            named ? ", " : "", named ? c.game : "", game_pak_count(p));
        game_pak_close(p);
        char mod[256];
        if (i == 0 && costumes_mod_over(want[i].id, mod, sizeof mod))
            LOG("[costumes] the mod %s has models of its own for some of these: its are used\n", mod);
        snprintf(f->rel, sizeof f->rel, "%s", want[i].rel);
        n++;
    }
    return n;
}

bool costumes_pending(void) {
    pthread_mutex_lock(&g_lock);
    bool other = g_started && (strcmp(g_used, g_settings.costume) || g_used_doors != g_settings.original_doors);
    pthread_mutex_unlock(&g_lock);
    return other;
}

// dir's packages (and its folders') against p: true at the first asset both have
static bool any_shared(const char *dir, GamePak *p, int depth) {
    DIR *d = opendir(dir);
    if (!d) return false;
    bool found = false;
    struct dirent *e;
    while (!found && (e = readdir(d))) {
        if (e->d_name[0] == '.') continue;
        char path[1400];
        struct stat st;
        snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
        if (stat(path, &st)) continue;
        size_t l = strlen(path);
        if (S_ISDIR(st.st_mode)) found = depth < 8 && any_shared(path, p, depth + 1);
        else if (l > 10 && !strcmp(path + l - 10, ".pak.patch")) {
            GamePak *o = game_pak_open(path);
            for (int i = 0; o && !found && i < game_pak_count(o); i++) found = game_pak_has(p, game_pak_id(o, i));
            game_pak_close(o);
        }
    }
    closedir(d);
    return found;
}

bool costumes_mod_over(const char *id, char *mod, size_t n) {
    static char root[MODS_MAX][1100], name[MODS_MAX][256];
    static pthread_mutex_t one = PTHREAD_MUTEX_INITIALIZER;
    if (!id[0] || !safe_id(id)) return false;
    char path[200];
    snprintf(path, sizeof path, DIR_NAME "/%s/" PACKAGE, id);
    GamePak *p = open_package(path);
    if (!p) return false;
    pthread_mutex_lock(&one);
    int k = mods_romfs_roots(root, name, MODS_MAX);
    bool found = false;
    for (int i = 0; i < k && !found; i++)
        if (any_shared(root[i], p, 0)) found = true, snprintf(mod, n, "%s", name[i]);
    pthread_mutex_unlock(&one);
    game_pak_close(p);
    return found;
}

// ------------------------------------------------------------------ adding a disc
static CostumeJob g_job;          // (under g_lock)
static bool g_cancel, g_quiet;    // (g_quiet: only the game's own picture is being made: not shown)
static PlatProc g_proc;
static char g_disc[1100];

// The helper: LARECOMP_COSTUME_TOOL (tests: a program, or "python;script"), the release's primegen, or a source tree's
// Python
static bool find_helper(char *prog, char *script, size_t n) {
    script[0] = 0;
    const char *e = getenv("LARECOMP_COSTUME_TOOL");
    if (e && *e) {
        const char *bar = strchr(e, ';');
        snprintf(prog, n, "%.*s", bar ? (int)(bar - e) : (int)strlen(e), e);
        if (bar) snprintf(script, n, "%s", bar + 1);
        return true;
    }
#ifdef __ANDROID__
    return false;
#else
    if (rt_resource("primegen/primegen" PLAT_EXE_SUFFIX, NULL, prog, n)) return true;
    return (rt_resource(NULL, "build/gen-" PLAT_VENV_PYTHON, prog, n) ||
            rt_resource(NULL, "tools/" PLAT_VENV_PYTHON, prog, n)) &&
           rt_resource(NULL, "tools/costumes/__main__.py", script, n);
#endif
}

bool costumes_can_add(void) {
    static int can = -1;
    char a[1100], b[1100];
    if (can < 0) can = find_helper(a, b, sizeof a);
    return can;
}

static void end_helper(void) {  // (the program ends: the helper too)
    pthread_mutex_lock(&g_lock);
    if (g_proc) plat_proc_kill(g_proc);
    g_proc = 0, g_cancel = true;
    pthread_mutex_unlock(&g_lock);
}

// What a helper that was stopped left half made (costumes/<id>.new), or had just replaced (<id>.old: the only one there
// is if it was stopped between the two)
static void remove_unfinished(void) {
    DIR *d = opendir(DIR_NAME);
    struct dirent *e;
    while (d && (e = readdir(d))) {
        size_t l = strlen(e->d_name);
        bool old = l > 4 && !strcmp(e->d_name + l - 4, ".old");
        if (!old && (l < 5 || strcmp(e->d_name + l - 4, ".new"))) continue;
        char p[1400], q[1400];
        snprintf(p, sizeof p, "%s/" DIR_NAME "/%s", rt_data_root(), e->d_name);
        snprintf(q, sizeof q, "%s/" DIR_NAME "/%.*s", rt_data_root(), (int)l - 4, e->d_name);
        struct stat sb;
        if (old && stat(q, &sb) && !rename(p, q)) continue;
        plat_remove_tree(p);
    }
    if (d) closedir(d);
}

static int g_kept;  // (its other output, a failure's details, goes into the log: at most so much)
// One line of its output: made: the costumes finished so far, error: its text for the player
static void helper_line(char *l, int *made, bool *doors, char *error, size_t n) {
    float f;
    int at = 0;
    size_t k = strlen(l);
    while (k && (l[k - 1] == '\r' || l[k - 1] == ' ')) l[--k] = 0;
    if (sscanf(l, "progress %f%n", &f, &at) == 1) {
        while (l[at] == ' ') at++;
        pthread_mutex_lock(&g_lock);
        g_job.f = f < 0 ? 0 : f > 1 ? 1 : f;
        if (l[at]) snprintf(g_job.text, sizeof g_job.text, "%s", l + at);
        pthread_mutex_unlock(&g_lock);
    } else if (!strncmp(l, "made ", 5)) {
        LOG("[costumes] made: %s\n", l + 5);
        if (!strcmp(l + 5, "doors")) *doors = true;
        else ++*made;
        costumes_scan();
    } else if (!strncmp(l, "error ", 6)) {
        snprintf(error, n, "%s", l + 6);
    } else if (l[0] && g_kept++ < 400) {
        LOG("[costumes] | %s\n", l);
    }
}

static void *job_thread(void *arg) {
    (void)arg;
    char prog[1100], script[1100], out[1200], romfs[1200];
    find_helper(prog, script, sizeof prog);
    snprintf(out, sizeof out, "%s/" DIR_NAME, rt_data_root());
    bool absolute = g_romfs_dir[0] == '/' || g_romfs_dir[0] == '\\' || g_romfs_dir[1] == ':';
    snprintf(romfs, sizeof romfs, "%s%s%s", absolute ? "" : rt_data_root(), absolute ? "" : "/", g_romfs_dir);
    mkdir(DIR_NAME, 0755);
    g_kept = 0;
    const char *argv[12];
    int n = 0;
    argv[n++] = prog;
    if (script[0]) argv[n++] = script;
    argv[n++] = "costumes";
    if (!g_quiet) argv[n++] = "--disc", argv[n++] = g_disc;
    argv[n++] = "--romfs", argv[n++] = romfs, argv[n++] = "--out", argv[n++] = out;
    argv[n] = NULL;
    const char *base = g_disc;
    for (const char *c = g_disc; *c; c++) if (*c == '/' || *c == '\\') base = c + 1;
    LOG("[costumes] %s%s\n", g_quiet ? "the picture of the game's own look" : "reading ", g_quiet ? "" : base);
    uint64_t t0 = plat_now_ns();
    pthread_mutex_lock(&g_lock);
    PlatProc p = g_cancel ? 0 : plat_spawn(argv, JOB_LOG, false);
    if (p) plat_proc_background(p);  // (a game may be running)
    g_proc = p;
    bool started = p || g_cancel, canceled = g_cancel;
    pthread_mutex_unlock(&g_lock);

    int made = 0, code = p ? -1 : 255;
    bool doors = false;
    char error[320] = "", line[600];
    size_t len = 0;
    FILE *log = NULL;
    while (p) {
        plat_sleep_until_ns(plat_now_ns() + 100000000ull);
        pthread_mutex_lock(&g_lock);
        canceled = g_cancel;
        if (!g_proc) code = 255;  // (end_helper)
        else if (canceled) plat_proc_kill(p), g_proc = 0, code = 255;
        else if ((code = plat_proc_wait(p, false)) >= 0) g_proc = 0;
        pthread_mutex_unlock(&g_lock);
        if (!log) log = fopen(JOB_LOG, "rb");
        if (log) {
            clearerr(log);  // (at the end last time: more may have come)
            for (int c; (c = fgetc(log)) != EOF;) {
                if (c == '\n') line[len] = 0, len = 0, helper_line(line, &made, &doors, error, sizeof error);
                else if (len + 1 < sizeof line) line[len++] = (char)c;
            }
        }
        if (code >= 0) break;
    }
    if (len) line[len] = 0, helper_line(line, &made, &doors, error, sizeof error);
    if (log) fclose(log);
    if (code) remove_unfinished();
    costumes_scan();

    CostumeJob done = {.failed = !canceled && code != 0, .f = 1};
    char got[64] = "";
    if (made)
        snprintf(got, sizeof got, "%d costume%s%s added", made, made == 1 ? "" : "s",
                 doors ? " and the original doors" : "");
    else if (doors) snprintf(got, sizeof got, "The original doors were added");
    if (canceled) snprintf(done.text, sizeof done.text, "Canceled%s%s.", got[0] ? ". " : "", got);
    else if (!done.failed) snprintf(done.text, sizeof done.text, "%s.", got[0] ? got : "Nothing new in this game");
    else
        snprintf(done.text, sizeof done.text, "%s%s%s", got, got[0] ? ". " : "",
                 error[0]  ? error
                 : got[0]  ? "The rest didn't work. The log has the details."
                 : started ? "Your game couldn't be read. The log has the details."
                           : "The helper program didn't start.");
    LOG("[costumes] %s (%.0f s)\n", g_quiet ? code ? "no picture" : "picture made" : done.text,
        (double)(plat_now_ns() - t0) / 1e9);
    pthread_mutex_lock(&g_lock);
    if (g_quiet) memset(&done, 0, sizeof done), done.ended = g_job.ended;
    else done.ended = g_job.ended + 1;
    g_job = done;
    pthread_mutex_unlock(&g_lock);
    return NULL;
}

static bool start_job(const char *disc) {
    if (!costumes_can_add()) return false;
    pthread_mutex_lock(&g_lock);
    bool free_now = !g_job.running;
    if (free_now) {
        g_quiet = !disc, g_cancel = false;
        snprintf(g_disc, sizeof g_disc, "%s", disc ? disc : "");
        g_job.running = true, g_job.failed = false, g_job.f = 0;
        snprintf(g_job.text, sizeof g_job.text, "Reading your game...");
    }
    pthread_mutex_unlock(&g_lock);
    if (!free_now) return false;
    static bool registered;
    if (!registered) registered = true, atexit(end_helper);
    pthread_t t;
    if (pthread_create(&t, NULL, job_thread, NULL)) {
        pthread_mutex_lock(&g_lock);
        g_job.running = false;
        pthread_mutex_unlock(&g_lock);
        return false;
    }
    pthread_detach(t);
    return true;
}

bool costumes_add(const char *disc) {
    for (int i = 0; i < 50; i++) {  // (the game's own picture is being made: a disc comes first)
        pthread_mutex_lock(&g_lock);
        bool wait = g_job.running && g_quiet;
        if (wait) g_cancel = true;
        pthread_mutex_unlock(&g_lock);
        if (!wait) break;
        plat_sleep_until_ns(plat_now_ns() + 20000000ull);
    }
    return start_job(disc);
}

void costumes_cancel(void) {
    pthread_mutex_lock(&g_lock);
    if (g_job.running) g_cancel = true;
    pthread_mutex_unlock(&g_lock);
}

void costumes_job(CostumeJob *out) {
    pthread_mutex_lock(&g_lock);
    *out = g_job;
    if (g_quiet) out->running = false;
    pthread_mutex_unlock(&g_lock);
}

void costumes_own_picture(void) {
    static bool tried;
    if (tried) return;
    tried = true;
    if (!file_there(DIR_NAME "/original/picture.png", NULL)) start_job(NULL);
}

// ------------------------------------------------------------------ the file dialog
static _Atomic int g_ask;  // 1: a disc image or a .nup package, 2: a folder

void costumes_ask_disc(bool folder) { g_ask = folder ? 2 : 1; }

static void *add_thread(void *path) {
    costumes_add(path);
    free(path);
    return NULL;
}

static void SDLCALL picked(void *ud, const char *const *files, int filter) {  // (on any thread)
    (void)ud, (void)filter;
    if (!files) LOG("[costumes] no file dialog: %s\n", SDL_GetError());
    if (!files || !files[0]) return;
    pthread_t t;
    if (!pthread_create(&t, NULL, add_thread, strdup(files[0]))) pthread_detach(t);  // (it may wait a moment)
}

void costumes_window_requests(void *win) {
    int ask = g_ask;
    if (!ask) return;
    g_ask = 0;
    const char *test = getenv("LARECOMP_COSTUME_PICK");  // (test) as if chosen
    if (test && *test) {
        const char *const files[] = {test, NULL};
        picked(NULL, files, 0);
        return;
    }
    static const SDL_DialogFileFilter images[] = {
        {"Metroid Prime games (iso, gcm, ciso, rvz, wia, nup)", "iso;gcm;ciso;rvz;wia;nup"}};
    if (ask == 1) SDL_ShowOpenFileDialog(picked, NULL, win, images, 1, NULL, false);
    else SDL_ShowOpenFolderDialog(picked, NULL, win, NULL, false);
}
