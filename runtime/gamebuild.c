// Builds the game code library on the player's machine (runtime/gamebuild.h).
#include "codepatch.h"
#include "gamebuild.h"

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "android_files.h"
#include "gamelib.h"
#include "mods.h"
#include "paths.h"
#include "platform.h"
#include "rt.h"

// From the Makefile: the flags the game code is compiled and linked with (as `make` builds it in a source checkout)
#ifndef GAMELIB_CFLAGS
#define GAMELIB_CFLAGS "-O1 -fno-strict-aliasing -fvisibility=hidden"
#endif
#ifndef GAMELIB_SHARED
#define GAMELIB_SHARED "-shared"
#endif

#ifdef _WIN32
#define SEP "\\"
#else
#define SEP "/"
#endif

// ------------------------------------------------------------------ child processes
// Every one running, so that quitting mid-build ends them too (atexit) instead of leaving compilers behind.
#define MAX_PROCS 80
static pthread_mutex_t g_plock = PTHREAD_MUTEX_INITIALIZER;
static PlatProc g_procs[MAX_PROCS];
static int g_nprocs;
static bool g_quitting;

static void end_all(void) {
    pthread_mutex_lock(&g_plock);
    g_quitting = true;
    for (int i = 0; i < g_nprocs; i++) plat_proc_kill(g_procs[i]);
    g_nprocs = 0;
    pthread_mutex_unlock(&g_plock);
}

static PlatProc spawn(char **argv, const char *log) {
    pthread_mutex_lock(&g_plock);
    PlatProc p = g_quitting ? 0 : plat_spawn((const char *const *)argv, log, false);
    if (p && g_nprocs < MAX_PROCS) g_procs[g_nprocs++] = p;
    pthread_mutex_unlock(&g_plock);
    return p;
}

// plat_proc_wait without blocking, then forgotten once it has ended
static int finished(PlatProc p) {
    pthread_mutex_lock(&g_plock);
    int r = plat_proc_wait(p, false);
    if (r >= 0)
        for (int i = 0; i < g_nprocs; i++)
            if (g_procs[i] == p) { g_procs[i] = g_procs[--g_nprocs]; break; }
    pthread_mutex_unlock(&g_plock);
    return r;
}

static void stop(PlatProc p) {  // ends one that is still running, then forgotten
    pthread_mutex_lock(&g_plock);
    bool ours = false;
    for (int i = 0; i < g_nprocs; i++)
        if (g_procs[i] == p) { g_procs[i] = g_procs[--g_nprocs]; ours = true; break; }
    pthread_mutex_unlock(&g_plock);
    if (ours) plat_proc_kill(p);
}

static void sleep_ms(int ms) { plat_sleep_until_ns(plat_now_ns() + (uint64_t)ms * 1000000ull); }

static int wait_for(PlatProc p) {
    int r;
    while ((r = finished(p)) < 0) sleep_ms(20);
    return r;
}

// ------------------------------------------------------------------ argument lists
typedef struct { char **v; int n, cap; } Args;
static void add(Args *a, const char *s) {
    if (a->n + 2 > a->cap) {
        a->cap = a->cap ? a->cap * 2 : 32;
        a->v = (char **)realloc(a->v, sizeof *a->v * a->cap);
    }
    a->v[a->n++] = strdup(s);
    a->v[a->n] = NULL;
}
static void add_split(Args *a, const char *flags) {  // (space-separated, no quoting)
    char buf[1024];
    snprintf(buf, sizeof buf, "%s", flags);
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) add(a, t);
}
static void args_free(Args *a) {
    for (int i = 0; i < a->n; i++) free(a->v[i]);
    free(a->v);
    memset(a, 0, sizeof *a);
}

// ------------------------------------------------------------------ the tools
typedef struct {
    char gen[1100], gen_script[1100];  // generator: primegen, or (source checkout) the venv's python + tools/gen.py
    char cc[1100];                     // compiler: zig (as `zig cc`), or LARECOMP_CC / clang
    bool zig;
    char inc[1100], entry[1100], hle[1100];  // headers the game code includes, tools/gamelib_entry.c, HLE names
    char program[1100];                      // the decompiled game, its few tables of game data left empty
#ifdef _WIN32
    char implib[1100];  // the .exe's import library (the runtime functions the game code calls)
    char zig_rt[1100];  // the release's zig: its runtime built ahead of time (zig/rt, tools/zig_slim.sh), "" = none
#endif
} Tools;

static bool file_exists(const char *p) {
    struct stat st;
    return stat(p, &st) == 0;
}

#ifdef __ANDROID__
// The app's own tools (tools/android/phone_tools.sh): programs among its libraries, the rest unpacked from there into the
// app's private folder for as long as the build takes. kit: that folder.
static bool find_tools(Tools *t) {
    memset(t, 0, sizeof *t);
    char files[1100];
    const char *own = android_private_dir();
    if (!own || !android_app_library("libprimegen.so", t->gen, sizeof t->gen) ||
        !android_app_library("libprimegen_files.so", files, sizeof files) ||
        !android_app_library("libprimezig.so", t->cc, sizeof t->cc) ||
        !android_app_library("libprimemain_program.so", t->program, sizeof t->program))
        return false;
    t->zig = true;
    snprintf(t->gen_script, sizeof t->gen_script, "%s/build-tools/kit", own);
    snprintf(t->inc, sizeof t->inc, "%s/gamelib-src", t->gen_script);
    snprintf(t->entry, sizeof t->entry, "%s/gamelib_entry.c", t->inc);
    snprintf(t->hle, sizeof t->hle, "%s/hle_symbols.txt", t->inc);
    return true;
}
#else
static bool find_tools(Tools *t) {
    memset(t, 0, sizeof *t);
    const char *e = getenv("LARECOMP_GEN");
    if (e && *e) snprintf(t->gen, sizeof t->gen, "%s", e);
    else if (!rt_resource("primegen" SEP "primegen" PLAT_EXE_SUFFIX, NULL, t->gen, sizeof t->gen) &&
             !(rt_resource(NULL, "tools/" PLAT_VENV_PYTHON, t->gen, sizeof t->gen) &&
               rt_resource(NULL, "tools/gen.py", t->gen_script, sizeof t->gen_script)))
        return false;
    e = getenv("LARECOMP_CC");
    if (e && *e) snprintf(t->cc, sizeof t->cc, "%s", e);
    else if (rt_resource("zig" SEP "zig" PLAT_EXE_SUFFIX, NULL, t->cc, sizeof t->cc)) t->zig = true;
#ifndef _WIN32
    else if (rt_dev_mode() && file_exists("/usr/bin/clang")) snprintf(t->cc, sizeof t->cc, "/usr/bin/clang");
#endif
    else return false;
    if (!rt_resource("gamelib-src" SEP "cpu.h", "runtime/cpu.h", t->inc, sizeof t->inc) ||
        !rt_resource("gamelib-src" SEP "gamelib_entry.c", "tools/gamelib_entry.c", t->entry, sizeof t->entry) ||
        !rt_resource("gamelib-src" SEP "hle_symbols.txt", "runtime/hle/hle_symbols.txt", t->hle, sizeof t->hle) ||
        !rt_resource("gamelib-src" SEP "main.decomp", "build/decomp/main.template", t->program, sizeof t->program))
        return false;
    char *s = strrchr(t->inc, '/'), *b = strrchr(t->inc, '\\');
    if (b > s) s = b;
    if (s) *s = 0;
#ifdef _WIN32
    if (!rt_resource("reprimed.dll.a", "build/reprimed.dll.a", t->implib, sizeof t->implib)) return false;
    t->zig_rt[0] = 0;
    if (t->zig && rt_resource("zig" SEP "rt" SEP "link.rsp", NULL, t->zig_rt, sizeof t->zig_rt)) {
        char *s = strrchr(t->zig_rt, '/'), *b = strrchr(t->zig_rt, '\\');
        if (b > s) s = b;
        if (s) *s = 0;
        else t->zig_rt[0] = 0;
    }
#endif
    return true;
}

#endif

static void compiler(Args *a, const Tools *t) {
    add(a, t->cc);
    if (t->zig) add(a, "cc");
#ifdef __ANDROID__  // (any 64-bit ARM phone; Zig's own C headers: the game code calls nothing of the system's C library)
    add_split(a, "-target aarch64-linux-musl -mcpu=generic");
#endif
}

// ------------------------------------------------------------------ generator progress (its log)
typedef struct {
    const char *name;
    char log[1100], out[1100];
    PlatProc p;
    int exit;                // -1 while running
    int files;               // chunk files written so far (complete)
    unsigned long long ci, n;  // functions written / all
    // functions written when file k (1-based) was, +1 (0: not seen): file k holds fns_after[k] - fns_after[k - 1] of
    // them - 0 or 1 for a file of one big function (tools/gen.py --big-fn; its count was taken before the file before)
    unsigned fns_after[4096];
} Gen;

static void read_gen_log(Gen *g) {
    FILE *f = fopen(g->log, "rb");
    if (!f) return;
    static char buf[1 << 16];
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    long from = size > (long)sizeof buf - 1 ? size - (long)sizeof buf + 1 : 0;
    fseek(f, from, SEEK_SET);
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[n] = 0;
    const char *last = NULL;
    unsigned long long ci, all;
    int files;
    for (const char *p = strstr(buf, ": progress "); p; p = strstr(p + 1, ": progress ")) {
        last = p;
        if (sscanf(p, ": progress %llu/%llu files %d", &ci, &all, &files) == 3 && files >= 1 && files < 4096)
            g->fns_after[files] = (unsigned)ci + 1;
    }
    if (last && sscanf(last, ": progress %llu/%llu files %d", &ci, &all, &files) == 3) {
        g->ci = ci, g->n = all;
        if (files > g->files) g->files = files;
    }
}

static void log_tail(const char *path, char *out, size_t n) {  // the last line of a log (an error message)
    out[0] = 0;
    FILE *f = fopen(path, "rb");
    if (!f) return;
    char buf[4096];
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, size > (long)sizeof buf - 1 ? size - (long)sizeof buf + 1 : 0, SEEK_SET);
    size_t k = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[k] = 0;
    while (k && (buf[k - 1] == '\n' || buf[k - 1] == '\r')) buf[--k] = 0;
    char *nl = strrchr(buf, '\n');
    snprintf(out, n, "%s", nl ? nl + 1 : buf);
}

static void log_errors(const char *path) {  // a failed link's error lines (the last one alone is only where, not what)
    FILE *f = fopen(path, "rb");
    if (!f) return;
    char line[600];
    for (int n = 0; n < 4 && fgets(line, sizeof line, f);) {
        line[strcspn(line, "\r\n")] = 0;
        if (strstr(line, "error") || strstr(line, "undefined")) n++, LOG("[gamebuild]   %s\n", line);
    }
    fclose(f);
}

// ------------------------------------------------------------------ compiling
typedef struct {
    char src[1100], obj[1100], log[1100];
    unsigned long long bytes;
    int tries;  // compiles started again after a failure
    bool heavy;    // one big function: compiled before the files queued ahead of it (gamebuild_run)
    bool started;  // its compile was started
} Unit;

typedef struct {
    Unit *u;
    int n, cap;
} Units;

static void add_unit(Units *us, const char *src, const char *work, const char *stem) {
    if (us->n == us->cap) {
        us->cap = us->cap ? us->cap * 2 : 64;
        us->u = (Unit *)realloc(us->u, sizeof *us->u * us->cap);
    }
    Unit *u = &us->u[us->n++];
    snprintf(u->src, sizeof u->src, "%s", src);
    snprintf(u->obj, sizeof u->obj, "%s" SEP "%s.o", work, stem);
    snprintf(u->log, sizeof u->log, "%s" SEP "%s.log", work, stem);
    u->tries = 0;
    u->heavy = u->started = false;
    struct stat st;
    u->bytes = stat(src, &st) == 0 ? (unsigned long long)st.st_size : 0;
}

static int unit_by_obj(const void *a, const void *b) {
    return strcmp(((const Unit *)a)->obj, ((const Unit *)b)->obj);
}

int gamebuild_x86_level(void) {
#if defined(__x86_64__)
    static int level;
    if (!level) {
        const char *e = getenv("LARECOMP_CPU_LEVEL");
        __builtin_cpu_init();
        level = e && atoi(e) == 2 ? 2
              : __builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma") && __builtin_cpu_supports("bmi2") ? 3 : 2;
    }
    return level;
#else
    return 0;
#endif
}

// The mods' code patches built in (mods_code_patches: .ips / .pchtxt in the exefs folders of the mods switched on;
// none on Android, whose game code is built on a computer), and a hash of their names and contents in order - part
// of the game code's id (gamebuild_expected_id), so switching such a mod on or off has the start screen build the
// game code again, as after an update. The game code can't take a code patch any other way: it is compiled ahead of
// time from the game's code, and a patch changes that code. Once a run: a change counts from the next start.
//
// Only the system library (exefs/sdk) can take one: the game itself is built from decomp/, so a patch for the console's
// own main has no place here - its instructions aren't this program's. Those are left out, and don't have it built again.
#define MAX_PATCHES 64
static const uint8_t CONSOLE_MAIN[32] = {0x67, 0xc9, 0xca, 0x14, 0x28, 0x22, 0x27, 0x52, 0xf9, 0x51,
                                         0x02, 0x14, 0x64, 0xa7, 0xb3, 0x59, 0x7e, 0xb9, 0x8f, 0xec};  // (v1.0.0)
static char g_patch[MAX_PATCHES][1100];
static int g_npatch = -1;
static uint64_t g_patch_hash;
static void code_patches(void) {
    if (g_npatch >= 0) return;
#ifdef __ANDROID__
    g_npatch = 0;
#else
    int found = mods_code_patches(g_patch, MAX_PATCHES);
    g_npatch = 0;
    for (int i = 0; i < found; i++) {
        uint8_t none[1];
        int changes;
        size_t bytes;
        char msg[160];
        if (codepatch_apply(g_patch[i], CONSOLE_MAIN, none, 0, &changes, &bytes, msg, sizeof msg)) {  // (asks: for it?)
            LOG("[mods] code patch not used: %s changes the console's own program, and this version runs the decompiled "
                "game\n", g_patch[i]);
            continue;
        }
        if (g_npatch != i) memcpy(g_patch[g_npatch], g_patch[i], sizeof g_patch[i]);
        g_npatch++;
    }
#endif
    uint64_t h = 0xcbf29ce484222325ull;  // (FNV-1a)
    for (int i = 0; i < g_npatch; i++) {
        for (const char *p = g_patch[i];; p++) {
            h = (h ^ (uint8_t)*p) * 0x100000001b3ull;
            if (!*p) break;
        }
        FILE *f = fopen(g_patch[i], "rb");
        for (int c; f && (c = fgetc(f)) != EOF;) h = (h ^ (uint8_t)c) * 0x100000001b3ull;
        if (f) fclose(f);
        LOG("[gamebuild] code patch from a mod (%d of %d): %s\n", i + 1, g_npatch, g_patch[i]);
    }
    g_patch_hash = h;
}

int gamebuild_code_patches(const char **paths, int max) {
    code_patches();
    for (int i = 0; i < g_npatch && i < max; i++) paths[i] = g_patch[i];
    return g_npatch;
}

// ------------------------------------------------------------------ the game compiled for this PC's own processor
// Releases for x86-64 carry the decompiled game compiled for it (gamelib-src/main.x86_64, without the few tables of game
// data: tools/decomp_main.py --arch x86_64, runtime/native.c). On a CPU with AVX2 that is the game's program, and the
// game code library only holds the system library (exefs/sdk): Setup has a third as much to compile, and an update that
// changes the game alone compiles nothing (GAMELIB_SDK_ID leaves the game's program out). Other CPUs, and the test
// switch LARECOMP_NATIVE=0, get the whole library as before.
// Android's app carries the decompiled game as a library as well (libprimemain.so: the C made from the same program,
// compiled for the phone; Makefile game-lib), which gamelib.c joins with the system library Setup builds on the phone.
#ifdef __ANDROID__
#define NATIVE_PROGRAM "main.decomp"
static bool native_template(char *out, size_t n) {
    return android_app_library("libprimemain.so", out, n) && android_app_library("libprimemain_program.so", out, n);
}
#else
#define NATIVE_PROGRAM "main.x86_64"
static bool native_template(char *out, size_t n) {
    return rt_resource("gamelib-src" SEP NATIVE_PROGRAM, "build/native/main.x86_64.template", out, n);
}
#endif

bool gamebuild_native(void) {
    static int on = -1;
    if (on < 0) {
        char t[1100];
        const char *e = getenv("LARECOMP_NATIVE");
#ifdef __ANDROID__
        on = !(e && *e == '0') && native_template(t, sizeof t);
#else
        on = !(e && *e == '0') && gamebuild_x86_level() == 3 && native_template(t, sizeof t);
#endif
    }
    return on;
}

#ifdef __ANDROID__
// (this program has none in its header: GAMELIB_ID, which covers it, is kept beside the one made from it)
static bool program_id(const char *program, bool write) {
    char p[1300], id[64] = "";
    snprintf(p, sizeof p, "%s.id", program);
    FILE *f = fopen(p, write ? "wb" : "rb");
    if (!f) return false;
    bool ok = write ? fputs(GAMELIB_ID, f) >= 0 : fgets(id, sizeof id, f) && !strcmp(id, GAMELIB_ID);
    return fclose(f) == 0 && ok;
}
static bool same_program(const char *a, const char *b) { (void)a; return file_exists(b) && program_id(b, false); }
#else
// Each build of the program has an id of its own in its header (+0x40 to +0x60, kept by loader_fill_decomp)
static bool same_program(const char *a, const char *b) {
    uint8_t h[2][0x60];
    const char *p[2] = {a, b};
    for (int i = 0; i < 2; i++) {
        FILE *f = fopen(p[i], "rb");
        size_t n = f ? fread(h[i], 1, sizeof h[i], f) : 0;
        if (f) fclose(f);
        if (n != sizeof h[i]) return false;
    }
    return !memcmp(h[0] + 0x40, h[1] + 0x40, 0x20);
}
#endif

// exefs/main.x86_64 from this version's program and the player's own main, if it isn't there yet or is another version's
bool gamebuild_native_program(const char *exefs, char *why, size_t why_size) {
    char t[1100], game_main[1100], out[1200], part[1210];
    if (!gamebuild_native() || !native_template(t, sizeof t)) return false;
    snprintf(game_main, sizeof game_main, "%s/main", exefs);
    snprintf(out, sizeof out, "%s/" NATIVE_PROGRAM, exefs);
    if (same_program(t, out)) return true;
    snprintf(part, sizeof part, "%s.part", out);  // (never a half-written program under its real name)
    if (!loader_fill_decomp(t, game_main, part, why, why_size)) { remove(part); return false; }
    remove(out);
    if (rename(part, out) != 0) {
        snprintf(why, why_size, "the game's program couldn't be saved");
        return false;
    }
#ifdef __ANDROID__
    program_id(out, true);
#endif
    LOG("[gamebuild] the game's program for this processor: %s\n", out);
    return true;
}

static const char *build_id(void) { return gamebuild_native() ? GAMELIB_SDK_ID : GAMELIB_ID; }

// (and "+mods-<hash>" with code patches from mods: a library built with other ones is built again)
static void library_id(char *id, size_t n, const char *base) {
    code_patches();
    if (g_npatch > 0) snprintf(id, n, "%s+mods-%016llx", base, (unsigned long long)g_patch_hash);
    else snprintf(id, n, "%s", base);
}

const char *gamebuild_expected_id(void) {
    static char id[96];
    if (!id[0]) library_id(id, sizeof id, gamebuild_native() ? GAMELIB_SDK_ID "-sdk"
                                          : gamebuild_x86_level() == 2 ? GAMELIB_ID "-v2" : GAMELIB_ID);
    return id;
}

// (a whole library serves the native game as well: its game part is left unused)
bool gamebuild_id_fits(const char *id) {
    char whole[96];
    if (!strcmp(id, gamebuild_expected_id())) return true;
    if (!gamebuild_native()) return false;
    library_id(whole, sizeof whole, GAMELIB_ID);
    return !strcmp(id, whole);
}
bool gamebuild_own_id_fits(const char *id) {  // (the one compiled into the library: GameLibTables)
    return !strcmp(id, GAMELIB_ID) || (gamebuild_native() && !strcmp(id, GAMELIB_SDK_ID));
}

// the generator's lines about code patches (applied, or for another build) into the log: its own log is deleted
static void log_gen_patches(const char *gen_log) {
    FILE *f = fopen(gen_log, "rb");
    if (!f) return;
    char line[1600];
    while (fgets(line, sizeof line, f))
        if (strstr(line, ": code patch ")) LOG("[gamebuild] %s%s", line, strchr(line, '\n') ? "" : "\n");
    fclose(f);
}

// The flags the game code was built with (GAMELIB_CFLAGS, part of its id) - on a CPU without AVX2 its x86-64-v3
// becomes x86-64-v2 (gamebuild_x86_level). zig cc reads -march=<cpu> with its own CPU names (x86_64_v3) and takes
// "-<feature>" off the end, so x86-64-v3 would be CPU "x86": the same CPU as -mcpu there.
static void add_cflags(Args *a, const Tools *t) {
    char buf[1024];
    snprintf(buf, sizeof buf, "%s", GAMELIB_CFLAGS);
    for (char *f = strtok(buf, " "); f; f = strtok(NULL, " ")) {
        static char v2[] = "-march=x86-64-v2";
        if (!strcmp(f, "-march=x86-64-v3") && gamebuild_x86_level() == 2) f = v2;
        if (t->zig && !strncmp(f, "-march=", 7)) {
            char cpu[128];
            snprintf(cpu, sizeof cpu, "-mcpu=%s", f + 7);
            for (char *c = cpu + 6; *c; c++) if (*c == '-') *c = '_';
            add(a, cpu);
        } else {
            add(a, f);
        }
    }
}

static PlatProc start_compile(const Tools *t, const Unit *u) {
    Args a = {0};
    compiler(&a, t);
    add_cflags(&a, t);
    // No debug info: zig cc adds it by default (CodeView on Windows, DWARF elsewhere), a sixth of each compile's time
    // and three quarters of its object, all of it dropped or unused (the link keeps none; crash reports name game
    // functions from their own table: runtime/dispatch.c). The machine code is the same but for one function of
    // 145,000 (2026-12-10: a register choice in one block of the sdk's - debug info nudges clang's choices).
    add(&a, "-g0");
#ifdef __ANDROID__
    add(&a, "-fPIC");  // (the NDK's compiler's default, not zig's; not in GAMELIB_CFLAGS: that would change the id)
#endif
    char inc[1200];
    snprintf(inc, sizeof inc, "-I%s", t->inc);
    add(&a, inc);
    char def[96];
    snprintf(def, sizeof def, "-DGAMELIB_ID=\"%s\"", build_id());
    add(&a, def);
    add(&a, "-c");
    static int flaky = -1;  // (test) LARECOMP_GAMEBUILD_FLAKY=1: each file's first compile fails (the retry)
    if (flaky < 0) flaky = getenv("LARECOMP_GAMEBUILD_FLAKY") != NULL;
    add(&a, flaky && u->tries == 0 ? "flaky_test_missing.c" : u->src);
    add(&a, "-o");
    add(&a, u->obj);
    PlatProc p = spawn(a.v, u->log);
    args_free(&a);
    return p;
}

// ------------------------------------------------------------------ the build
bool gamebuild_run(const char *game_dir, const GameBuildOpts *o, char *why, size_t why_size) {
    uint64_t t0 = plat_now_ns();
    static bool registered;
    if (!registered) registered = true, atexit(end_all);
    Tools t;
    if (!find_tools(&t)) {
        snprintf(why, why_size, "the game code builder is missing from this copy of Reprimed");
        return false;
    }
    char work[1100], lib[1100], tmp[1100];
    rt_remove_game_file(game_dir, ".gamebuild");
    rt_remove_game_file(game_dir, GAMELIB_NAME);
    rt_remove_game_file(game_dir, GAMELIB_NAME ".id");
#ifdef __ANDROID__
    // all of it in the app's private folder: the shared storage holds no links or programs, and is slower
    char tools_dir[1100];
    snprintf(tools_dir, sizeof tools_dir, "%s/build-tools", android_private_dir());
    snprintf(work, sizeof work, "%s/work", tools_dir);
    snprintf(lib, sizeof lib, "%s/%s", android_private_dir(), GAMELIB_NAME);
    plat_remove_tree(tools_dir);  // (a build that was cut short)
    mkdir(tools_dir, 0755);
#else
    snprintf(work, sizeof work, "%s" SEP ".gamebuild", game_dir);
    snprintf(lib, sizeof lib, "%s" SEP "%s", game_dir, GAMELIB_NAME);
#endif
    snprintf(tmp, sizeof tmp, "%s" SEP "%s.tmp", work, GAMELIB_NAME);
    mkdir(work, 0755);
#ifdef __ANDROID__
    {
        char zl[1200], log[1200], last[300];
        snprintf(zl, sizeof zl, "%s/zig/lib", t.gen_script);
        snprintf(log, sizeof log, "%s/unpack.log", work);
        setenv("ZIG_LIB_DIR", zl, 1);
        setenv("TMPDIR", work, 1);
        if (o->progress) o->progress(0, "Unpacking the build tools...");
        uint64_t at = plat_now_ns();
        const char *argv[] = {t.gen, "--unpack", t.gen_script, NULL};
        PlatProc p = spawn((char **)argv, log);
        int r = p ? wait_for(p) : 255;
        log_tail(log, last, sizeof last);
        LOG("[gamebuild] build tools unpacked: %s (exit %d) in %.1f s\n", last, r, (double)(plat_now_ns() - at) / 1e9);
        if (r != 0) {
            snprintf(why, why_size, "the build tools couldn't be unpacked");
            plat_remove_tree(tools_dir);
            return false;
        }
    }
#endif
    if (t.zig) {  // its caches in the work folder too (deleted below), not ~/.cache: hundreds of MB, used once
        char zc[1200];
        snprintf(zc, sizeof zc, "%s" SEP "zig-cache", work);
#ifdef _WIN32
        _putenv_s("ZIG_GLOBAL_CACHE_DIR", zc);
        _putenv_s("ZIG_LOCAL_CACHE_DIR", zc);
#else
        setenv("ZIG_GLOBAL_CACHE_DIR", zc, 1);
        setenv("ZIG_LOCAL_CACHE_DIR", zc, 1);
#endif
    }
    LOG("[gamebuild] generator %s%s%s, compiler %s%s, %d jobs\n", t.gen, t.gen_script[0] ? " " : "", t.gen_script,
        t.cc, t.zig ? " cc" : "", o->jobs);

    // the game's program: the decompiled one, with the few tables of game data it lacks taken from the player's own main
    const int first = gamebuild_native() ? 1 : 0;  // the first module the library needs (1: the sdk, the game is native)
    char game_main[1100], program[1200], exefs[1100];
    snprintf(exefs, sizeof exefs, "%s" SEP "exefs", game_dir);
    snprintf(game_main, sizeof game_main, "%s" SEP "main", exefs);
    snprintf(program, sizeof program, "%s.decomp", game_main);
    if (first ? !gamebuild_native_program(exefs, why, why_size)
              : !loader_fill_decomp(t.program, game_main, program, why, why_size)) {
        LOG("[gamebuild] %s (%s)\n", why, first ? "the native game" : t.program);
        return false;
    }
#ifndef __ANDROID__
    if (first) remove(program);  // (an earlier setup's, of no use without its part of the library)
#endif

    // 1. the generator, every module at once; their finished files are compiled while it goes on
    static const struct { const char *name; uint64_t base; } mods[] = GAME_MODULES;
    Gen gens[GAME_NMODULES] = {0};
    char base[GAME_NMODULES][24];
    bool ok = true;
    for (int i = first; i < GAME_NMODULES && ok; i++) {
        Gen *g = &gens[i];
        g->name = mods[i].name;
        snprintf(base[i], sizeof base[i], "0x%llx", (unsigned long long)mods[i].base);
        g->exit = -1;
        snprintf(g->log, sizeof g->log, "%s" SEP "gen_%s.log", work, g->name);
        snprintf(g->out, sizeof g->out, "%s" SEP "%s", work, g->name);
        char nso[1100];
        snprintf(nso, sizeof nso, "%s" SEP "exefs" SEP "%s", game_dir, g->name);
        Args a = {0};
        add(&a, t.gen);
        if (t.gen_script[0]) add(&a, t.gen_script);
        add(&a, g->name);
        add(&a, i == 0 ? program : nso);
        add(&a, base[i]);
        add(&a, g->out);
        if (!strcmp(g->name, "sdk")) { add(&a, "--hle"); add(&a, t.hle); }
        else add(&a, "--decomp");
        code_patches();
        for (int k = 0; k < g_npatch; k++) { add(&a, "--patch"); add(&a, g_patch[k]); }  // (each module takes its own)
        g->p = spawn(a.v, g->log);
        args_free(&a);
        if (!g->p) { snprintf(why, why_size, "the game code builder didn't start"); ok = false; }
    }

    Units units = {0};
    int queued[GAME_NMODULES] = {0};  // chunk files of each module put in units so far
    bool tables[GAME_NMODULES] = {0};
    int next = 0, jobs = o->jobs < 1 ? 1 : o->jobs > 64 ? 64 : o->jobs;
    struct { PlatProc p; int unit; uint64_t t; } run[64];
    int nrun = 0;
    unsigned long long done_bytes = 0;
    // (for the log: when each step ran, in ns since t0)
    uint64_t gen_end[GAME_NMODULES] = {0}, first_compile = 0, last_compile = 0, compile_sum = 0, longest = 0;
    char longest_name[64] = "-";
    int heavy_n = 0;  // files of one big function (compiled first)
    double shown = 0;
    add_unit(&units, t.entry, work, "gamelib_entry");
    if (first) {  // (the entry file's table for main, empty)
        char src[1100];
        snprintf(src, sizeof src, "%s" SEP "main_none.c", work);
        FILE *f = fopen(src, "wb");
        if (f) {
            fputs("#include \"gamelib.h\"\nconst uint64_t main_fn_addrs[1] = {0}, main_fn_count = 0;\n"
                  "const GuestFn main_fn_ptrs[1] = {0};\nconst unsigned char main_fn_resumable[1] = {0};\n", f);
            fclose(f);
        }
        add_unit(&units, src, work, "main_none");
    }
    while (ok) {
        // generator progress, newly finished files
        bool gens_done = true;
        double gen_frac = 0;
        unsigned long long written = 0;
        for (int i = first; i < GAME_NMODULES; i++) {
            Gen *g = &gens[i];
            if (g->exit < 0) {
                read_gen_log(g);
                int r = finished(g->p);
                if (r >= 0) {
                    g->exit = r;
                    gen_end[i] = plat_now_ns() - t0;
                    read_gen_log(g);
                    if (g_npatch > 0) log_gen_patches(g->log);
                    if (r != 0) {
                        char last[300];
                        log_tail(g->log, last, sizeof last);
                        LOG("[gamebuild] generator (%s) failed: %s\n", g->name, last);
                        snprintf(why, why_size, "the game code couldn't be prepared");
                        ok = false;
                    }
                }
            }
            if (g->exit != 0) gens_done = false;
            for (; queued[i] < g->files; queued[i]++) {
                char src[1100], stem[64];
                snprintf(stem, sizeof stem, "%s_%03d", g->name, queued[i]);
                snprintf(src, sizeof src, "%s" SEP "%s.c", g->out, stem);
                add_unit(&units, src, work, stem);
                int k = queued[i] + 1;  // (its progress line's file count)
                unsigned before = k == 1 ? 1 : k - 1 < 4096 ? g->fns_after[k - 1] : 0, after = k < 4096 ? g->fns_after[k] : 0;
                if (before && after && after - before <= 1) units.u[units.n - 1].heavy = true, heavy_n++;
            }
            if (g->exit == 0 && !tables[i]) {
                char src[1100], stem[64];
                snprintf(stem, sizeof stem, "%s_table", g->name);
                snprintf(src, sizeof src, "%s" SEP "%s.c", g->out, stem);
                add_unit(&units, src, work, stem);
                tables[i] = true;
            }
            gen_frac += (g->exit == 0 ? 1.0 : g->n ? (double)g->ci / (double)g->n : 0) / (GAME_NMODULES - first);
        }
        if (!ok) break;
        for (int k = 0; k < units.n; k++) written += units.u[k].bytes;

        // compiles: files of one big function first, the biggest first, then the rest in order (next: the first not
        // started). One such function can take longer than a file of hundreds: Origami King's main_411.c, 133 s, waited
        // 70 s behind 400 files and was the setup's last two minutes (2026-12-10, 32 compiles at once); taken in order
        // of writing, it still came after 200 others of one function (the generator writes all of main's in 6 s).
        while (nrun < jobs && next < units.n) {
            int pick = next;
            for (int k = next; k < units.n; k++) {
                const Unit *c = &units.u[k], *b = &units.u[pick];
                if (c->heavy && !c->started && (!b->heavy || c->bytes > b->bytes)) pick = k;
            }
            PlatProc p = start_compile(&t, &units.u[pick]);
            if (!p) { snprintf(why, why_size, "the compiler didn't start"); ok = false; break; }
            units.u[pick].started = true;
            run[nrun].p = p, run[nrun].unit = pick, run[nrun].t = plat_now_ns() - t0;
            if (pick > 0 && !first_compile) first_compile = run[nrun].t;  // (the first generated file's)
            nrun++;
            while (next < units.n && units.u[next].started) next++;
        }
        for (int k = 0; k < nrun; k++) {
            int r = finished(run[k].p);
            if (r < 0) continue;
            Unit *u = &units.u[run[k].unit];
            if (r != 0) {
                char last[300];
                log_tail(u->log, last, sizeof last);
                // Four more tries before the setup fails: compilers crash at random on CPUs that are unstable under
                // full load (fresh setups on an i9-14900K, 32 compiles at once: about one compile in a hundred
                // crashed - access violations at random addresses, or clang's crash report, which ends in a row of
                // asterisks - and twice in a row on one file once; every such file then compiled cleanly).
                bool crashed = last[0] == '*' || strstr(last, "<unknown module>");
                if (u->tries < 4) {
                    u->tries++;
                    LOG("[gamebuild] compiling %s failed (%s), trying again (%d of 4)\n", u->src,
                        crashed ? "the compiler crashed" : last, u->tries);
                    PlatProc p = start_compile(&t, u);
                    if (p) { run[k].p = p, run[k].t = plat_now_ns() - t0; continue; }
                }
                LOG("[gamebuild] compiling %s failed: %s\n", u->src, crashed ? "the compiler crashed" : last);
                snprintf(why, why_size, "the game code didn't compile");
                ok = false;
            }
            done_bytes += u->bytes;
            uint64_t now = plat_now_ns() - t0, took = now - run[k].t;
            if (run[k].unit > 0) {  // (unit 0 is the shipped entry file: not timed, not removed)
                compile_sum += took, last_compile = now;
                if (took > longest) {
                    const char *b = strrchr(u->src, SEP[0]);
                    longest = took;
                    snprintf(longest_name, sizeof longest_name, "%s", b ? b + 1 : u->src);
                }
                remove(u->src);  // (generated C, done with: not kept)
            }
            run[k--] = run[--nrun];
        }
        if (!ok) break;
        if (gens_done && next == units.n && nrun == 0) break;

        // progress: the generator's share (its functions written), the compiler's (bytes of C compiled, of an
        // estimate of all of it while the generator still writes)
        double est_total = gens_done ? (double)written : gen_frac > 0.02 ? (double)written / gen_frac : 0;
        double comp_frac = est_total > 0 ? (double)done_bytes / est_total : 0;
        if (comp_frac > 1) comp_frac = 1;
        double f = 0.2 * gen_frac + 0.75 * comp_frac;
        double secs = (double)(plat_now_ns() - t0) / 1e9;
        if (gen_frac == 0) f = 0.05 * (secs / (secs + 20));  // (the generator's first pass: no count yet)
        if (f > shown) shown = f;
        if (o->progress) o->progress(shown, gen_frac < 1 && !gens_done ? "Reading the game code..." : "Building the game...");
        sleep_ms(50);
    }
    for (int k = 0; k < nrun; k++) stop(run[k].p);  // (a failure: the rest is of no use - the failure shows at once)
    for (int i = first; i < GAME_NMODULES; i++)
        if (gens[i].p && gens[i].exit < 0) stop(gens[i].p);

    // 2. link
    uint64_t link_start = plat_now_ns();
    if (ok) {
        if (o->progress) o->progress(shown > 0.95 ? shown : 0.95, "Finishing...");
        char rsp[1100], log[1100];
        snprintf(rsp, sizeof rsp, "%s" SEP "link.rsp", work);
        snprintf(log, sizeof log, "%s" SEP "link.log", work);
        // in name order, not the order the files were compiled in (which the generators' timing decides): the same
        // game code makes the same library, so a crash's offset in it means the same function in every player's
        qsort(units.u, units.n, sizeof *units.u, unit_by_obj);
        FILE *f = fopen(rsp, "wb");
        if (f) {
            for (int k = 0; k < units.n; k++) {  // (forward slashes: the response file's backslashes are escapes)
                fputc('"', f);
                for (const char *c = units.u[k].obj; *c; c++) fputc(*c == '\\' ? '/' : *c, f);
                fputs("\"\n", f);
            }
            fclose(f);
        }
        Args a = {0};
        char at[1200];
        snprintf(at, sizeof at, "@%s", rsp);
#ifdef _WIN32
        if (t.zig_rt[0]) {  // the linker itself, with the runtime built ahead of time (its flags and libraries: link.rsp)
            char opt[1200];
            add(&a, t.cc);
            add(&a, "lld-link");
            snprintf(opt, sizeof opt, "@%s" SEP "link.rsp", t.zig_rt);
            add(&a, opt);
            snprintf(opt, sizeof opt, "-LIBPATH:%s", t.zig_rt);
            add(&a, opt);
            snprintf(opt, sizeof opt, "-OUT:%s", tmp);
            add(&a, opt);
            add(&a, at);
            add(&a, t.implib);
        } else
#endif
        {
            compiler(&a, &t);
            add_split(&a, GAMELIB_SHARED);
            add(&a, "-o");
            add(&a, tmp);
            add(&a, at);
#ifdef __ANDROID__  // (the runtime functions it calls: the app's own; 16 KB pages: newer phones)
            char app[1100];
            add_split(&a, "-nostdlib -s -Wl,-z,max-page-size=16384 -Wl,-soname," GAMELIB_NAME);
            if (android_app_library("libmain.so", app, sizeof app)) add(&a, app);
#endif
#ifdef _WIN32
            add(&a, t.implib);
#endif
        }
        PlatProc p = f ? spawn(a.v, log) : 0;
        args_free(&a);
        int r = p ? wait_for(p) : 255;
        if (r != 0) {
            char last[300];
            log_tail(log, last, sizeof last);
            LOG("[gamebuild] linking failed: %s\n", last);
            log_errors(log);
            snprintf(why, why_size, "the game code didn't link");
            ok = false;
        }
    }
    if (ok) {
        remove(lib);
        char idp[1100];
        snprintf(idp, sizeof idp, "%s.id", lib);
        FILE *f = NULL;
        if (rename(tmp, lib) != 0 || !(f = fopen(idp, "wb")) || fprintf(f, "%s\n", gamebuild_expected_id()) < 0) {
            snprintf(why, why_size, "the game code couldn't be saved");
            ok = false;
        }
        if (f) fclose(f);
    }
    double link_secs = (double)(plat_now_ns() - link_start) / 1e9;
#ifdef __ANDROID__
    plat_remove_tree(tools_dir);  // the tools, the C, the objects, the logs
#else
    rt_remove_game_file(game_dir, ".gamebuild");  // the C, the objects, the logs
#endif
    LOG("[gamebuild] %s in %.0fs\n", ok ? "done" : "failed", (double)(plat_now_ns() - t0) / 1e9);
    if (ok) {  // where the time went (a slow setup's log shows which step)
        char gens_s[200] = "";
        for (int i = first, n = 0; i < GAME_NMODULES; i++)
            n += snprintf(gens_s + n, sizeof gens_s - n, "%s%s %.1f s", i > first ? ", " : "", gens[i].name,
                          (double)gen_end[i] / 1e9);
        LOG("[gamebuild] generator done at: %s; %d files compiled from %.1f s to %.1f s (%d of one function first; %.0f s "
            "of compiling, longest %.1f s: %s); linked in %.1f s\n", gens_s, units.n - 1, (double)first_compile / 1e9,
            (double)last_compile / 1e9, heavy_n, (double)compile_sum / 1e9, (double)longest / 1e9, longest_name,
            link_secs);
    }
    free(units.u);
    if (ok && o->progress) o->progress(1, "Finishing...");
    return ok;
}
