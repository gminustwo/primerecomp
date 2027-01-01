// Start screen, shown before the game boots (user 2026-10-08, styled after Dusklight's launcher; Metroid Prime's look
// since 2026-10-23 - theme.h): PLAY, SETTINGS, QUIT, game-files status at the lower left. Nothing of the game ships
// with Reprimed: on first launch the user picks the folder with their own game files (v1.0.0), we check the main
// module's build id, copy the files and build the game's data image; PLAY stays disabled until that worked. The
// background is the game's own movie of Tallon IV turning in space (from the user's files), on a loop.
//
// Skipped with --play, LARECOMP_NO_LAUNCHER=1, or any scripted test run (LARECOMP_INPUT): tests boot straight in.
// The in-game menu's "Quit to Start Screen" comes back here without leaving the process (runtime/main.c reboots the game).
#include <SDL3/SDL.h>
#include <ctype.h>
#include <dirent.h>
#include <pthread.h>
#include <string>
#include <sys/stat.h>
#ifdef __ANDROID__
#include <sys/statvfs.h>
#endif
#include <unistd.h>
#include <vector>
#include <algorithm>
#include <atomic>

#include "imgui.h"
#include "imgui_internal.h"  // (SetKeyOwner)
#include "costumes_ui.h"
#include "option_rows.h"
#include "osk.h"
#include "../android_files.h"
#include "file_picker.h"
#include "theme.h"
#include "menu.h"
#include "imgui_impl_vulkan.h"
#include "imgui_impl_sdl3.h"

extern "C" void display_rate_update(SDL_Window *w);  // runtime/nvn/vulkan/device.c: for "Frame rate: Match display"
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include "platform.h"
#include "paths.h"
#include "gamebuild.h"
#include "launcher_cli.h"
#include "gamelib.h"
extern "C" const char *gamelib_failure(void);  // (runtime/gamelib.c; not in gamelib.h: that's part of the game code's id)
#include "romfs_build.h"
#include "nup.h"
#include "saveimport.h"
#include "settings.h"
#include "update.h"
#include "game_art.h"
#include "input_bind.h"
#include "save_sync.h"
void ui_window_init(void);
SDL_Window *ui_window(void);
// runtime/nvn/vulkan: window frames and ImGui plumbing
bool vk_frame_begin(const float clear[4]);
void vk_frame_end(const char *shot_path);
void *vk_frame_cmd(void);
bool vk_imgui_backend_init(void);
void vk_imgui_backend_shutdown(void);
uint64_t vk_imgui_texture_rgba(const void *rgba, int w, int h);
void vk_imgui_texture_update(uint64_t id, const void *rgba, int w, int h);
void vk_preload_start(void);  // runtime/nvn/vulkan/exec.c: Graphics > Pre-load shaders
bool vk_preload_progress(int *done, int *total);
void vk_preload_seed_progress(int *done, int *total);  // (its first step: the shipped shader list's programs found)
}

static const uint8_t BUILD_ID[8] = {0x67, 0xc9, 0xca, 0x14, 0x28, 0x22, 0x27, 0x52};  // Metroid Prime Remastered v1.0.0 main
// The release tag this build is (also names the release files; Makefile / tools/bundle_macos.sh / make_dmg.sh read
// it): v<major>.<minor>.<patch>. (LAS Recomp's start screen asked its GitHub releases for updates; Reprimed has none yet,
// so nothing is asked.)
#define LARECOMP_VERSION "v1.0.1"
extern "C" const char *rt_version(void) { return LARECOMP_VERSION; }  // (the log's first line: runtime/main.c)
extern "C" void input_gamecube_update(void);  // runtime/hle/input.c
// The project's Discord server (the README's invite): Settings > Prelaunch, "Links" (on the start screen itself until
// 2026-12-31). Chat and news only - bug reports go on GitHub Issues (Settings: Report bugs)
#define DISCORD_INVITE "https://discord.gg/CdwFjGCEGf"
// Where players can support the project (the README's Buy Me a Coffee badge): next to it
#define SUPPORT_URL "https://buymeacoffee.com/rengar"

// "Alpha 1" / "Beta 2" / "Version 1.0.0"
static std::string tag_label(const std::string &t) {
    int n;
    char end;
    if (sscanf(t.c_str(), "alpha_%d%c", &n, &end) == 1) return "Alpha " + std::to_string(n);
    if (sscanf(t.c_str(), "beta_%d%c", &n, &end) == 1) return "Beta " + std::to_string(n);
    return "Version " + (t.size() > 1 && t[0] == 'v' ? t.substr(1) : t);
}

// ------------------------------------------------------------------ game files
static std::string g_root;  // extracted game: <root>/exefs, <root>/romfs

static bool file_exists(const std::string &p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0;
}

// The copied game files alone ("" = there), without the game code built from them
static std::string check_copied_files(const std::string &root) {
    FILE *f = fopen((root + "/exefs/main").c_str(), "rb");
    if (!f) return "No game files";
    uint8_t id[8] = {0};
    fseek(f, 0x40, SEEK_SET);
    size_t n = fread(id, 1, 8, f);
    fclose(f);
    if (n != 8 || memcmp(id, BUILD_ID, 8)) return "Wrong game version (needs v1.0.0)";
    if (!file_exists(root + "/romfs/Worlds")) return "Game data missing";
    return "";
}

// The game's own data files all in a romfs folder (runtime/romfs_files.h; 341 stat calls, so not every frame): "" =
// yes, else how many are missing, with the first few (issue #34: a romfs 20 files short crashed as the game started)
static std::string missing_game_data(const std::string &romfs) {
    struct Ctx { std::string names; int n; } c = {"", 0};
    int missing = romfs_check_files(romfs.c_str(), NULL, [](void *p, const char *path, long long have, unsigned long long) {
        Ctx *c = (Ctx *)p;
        if (have >= 0 || c->n++ >= 3) return;
        c->names += (c->names.empty() ? "" : ", ") + std::string(path);
    }, &c);
    if (!missing) return "";
    return std::to_string(missing) + " of the game's " + std::to_string(romfs_game_file_count()) + " files missing: " +
           c.names + (missing > 3 ? "..." : "");
}

static const char *const FILES_INCOMPLETE = "Game files incomplete";  // (check_game_files)

// "" = ready to play, else what is wrong (detail: for FILES_INCOMPLETE, which files)
static std::string check_game_files(const std::string &root, std::string *detail = NULL) {
    std::string why = check_copied_files(root);
    if (why.empty()) {
        std::string m = missing_game_data(root + "/romfs");
        if (!m.empty()) {
            if (detail) *detail = m;
            return FILES_INCOMPLETE;
        }
    }
    if (why.empty() && !gamelib_present(root.c_str())) return "Game code not built yet";
    return why;
}

// v0.0.7 - v0.0.10 could set up from a game package (NSP / XCI), its game data read from the package as the game
// played. That's gone: what such a setup left (romfs.src, which said how to read the package) is deleted, and the start
// screen asks for the extracted folders instead. true: there was one.
static bool remove_package_setup(void) {
    bool had = false;
    for (const char *n : {"romfs.src", "romfs.src.tmp"})
        if (file_exists(g_root + "/" + n)) {
            had = true;
            if (rt_remove_game_file(g_root.c_str(), n)) fprintf(stderr, "[launcher] removed %s (a game package setup)\n", n);
        }
    return had;
}

// Updates keep the game files: in the same data root (macOS, Linux; on Windows a copy unpacked over the earlier one)
// only the game code is built again, by itself on the start screen (an update changes what it's built from); a
// Windows copy unpacked into another folder takes an earlier copy's files instead (paths.h rt_earlier_copies), and
// its saves and settings.
static std::string g_earlier;  // that copy's data root ("" = none: this one has game files, or there's none)
static void find_earlier_copy(void) {
    g_earlier.clear();
    if (check_copied_files(g_root) != "No game files") return;
    char roots[8][1100];
    int n = rt_earlier_copies(roots, 8);
    for (int i = 0; i < n && g_earlier.empty(); i++)
        if (check_copied_files(std::string(roots[i]) + "/extracted").empty()) g_earlier = roots[i];
}

static std::string parent_dir(const std::string &p) {
    size_t i = p.find_last_of("/\\");
    return i == std::string::npos ? "." : p.substr(0, i);
}

// ------------------------------------------------------------------ setup (background thread)
// The player brings their own game files: a folder holding exefs/ and romfs/. They're copied into the data root (APFS
// clones / hard links where the file system allows); the game reads romfs/ in place (runtime/services/fs.c).
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static std::string g_src;           // the picked folder
static std::string g_job;           // current setup step / result for the status line
static std::string g_job_hint;      // a failure: what to do about it (shown under it)
static bool g_busy, g_job_failed;
static bool g_confirm_delete;       // game-files page: "Delete the game files?" shown

static void set_job(const std::string &s, bool failed = false, const std::string &hint = "") {
    pthread_mutex_lock(&g_lock);
    g_job = s;
    g_job_failed = failed;
    g_job_hint = hint;
    pthread_mutex_unlock(&g_lock);
}

// Setup failures: a short headline and what to do next (also LARECOMP_LAUNCHER_SHOT=<f>:fail<1-11>, screenshots);
// detail: which files, after the hint
enum { FAIL_NOT_FOUND = 1, FAIL_UNUSABLE, FAIL_COPY, FAIL_VERSION, FAIL_MISSING, FAIL_BUILD, FAIL_NO_EXEFS, FAIL_NO_ROMFS,
       FAIL_PACKAGE, FAIL_BUILD_ALL_CORES, FAIL_CUT_SHORT, FAIL_COUNT };
#ifdef __ANDROID__  // (an app sees only the folder chosen, not the one beside it)
#define EITHER
#else
#define EITHER "either one, or "
#endif
static void set_failure(int k, const std::string &detail = "") {
    static const char *const head[] = {"", "No game files found in that folder", "Those files can't be used",
                                       "Setup didn't finish", "Wrong version of the game", "Game files incomplete",
                                       "The game code didn't build", "Found the romfs, but no exefs",
                                       "Found the exefs, but no romfs", "That game package can't be read",
                                       "The game code didn't build", "Setup didn't finish last time"};
    static const char *const hint[] = {
        "",
        "Choose the folder that holds the game's extracted exefs and romfs folders.",
        "Game packages (NSP, XCI) can't be used: choose the folder that holds the game's extracted exefs and romfs "
        "folders, or a .nup package of the game.",
        "Make sure there's about 16 GB free and try again.",
        "Reprimed needs version 1.0.0 of the game, without updates.",
        "Some of the game's files are missing. Extract the game's romfs again (in Ryujinx: right-click the game, "
        "Extract Data -> RomFS) and choose that folder.",
        "Make sure there's about 2 GB free and try again. If it keeps happening, report it on GitHub.",
        // (issue #8: a romfs alone chosen, "no game files" didn't say what was missing)
        "The game's code is in its exefs folder (main, main.npdm), extracted apart from the romfs: in Ryujinx, "
        "right-click the game, Extract Data -> ExeFS. Put the exefs and romfs folders side by side and choose " EITHER
        "the folder holding both.",
        "The game's data is in its romfs folder (with Worlds inside), extracted apart from the exefs: in Ryujinx, "
        "right-click the game, Extract Data -> RomFS. Put the exefs and romfs folders side by side and choose " EITHER
        "the folder holding both.",
        "It may be incomplete or damaged: copy it again, or choose the folder with the game's extracted exefs and "
        "romfs instead.",
        // (all cores at full load: what an unstable processor fails under - build_game_code)
        "Setup used all of your processor's cores, which some PCs can't keep up. Turn off \"Use all processor cores\" "
        "and set up again: it takes longer but is easier on the processor. If it still fails, make sure there's about "
        "2 GB free, and report it on GitHub.",
        "Reprimed closed while setup was using all of your processor's cores. If your PC froze, restarted or shut "
        "down, turn off \"Use all processor cores\" and set up again: it takes longer but is easier on the processor."};
    static_assert(sizeof head / sizeof *head == FAIL_COUNT && sizeof hint / sizeof *hint == FAIL_COUNT, "a line each");
    if (k >= 1 && k < FAIL_COUNT) set_job(head[k], true, detail.empty() ? hint[k] : std::string(hint[k]) + " (" + detail + ")");
}

static bool is_dir(const std::string &p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

// exefs: the folder with main and main.npdm; romfs: the folder with Worlds (the game's data root). Found
// in the picked folder or a few levels below it (some folder layouts nest them). unusable: game packages there (NSP,
// XCI, NSZ, XCZ, NCA), which Reprimed doesn't read.
static void find_game(const std::string &dir, int depth, std::string &exefs, std::string &romfs, bool &unusable) {
    if (depth > 4 || (!exefs.empty() && !romfs.empty())) return;
    if (exefs.empty() && file_exists(dir + "/main") && file_exists(dir + "/main.npdm")) exefs = dir;
    if (romfs.empty() && is_dir(dir + "/Worlds")) romfs = dir;
    DIR *d = opendir(dir.c_str());
    if (!d) return;
    std::vector<std::string> sub;
    while (struct dirent *e = readdir(d)) {
        std::string n = e->d_name;
        if (n[0] == '.') continue;
        std::string ext = n.size() > 4 ? n.substr(n.size() - 4) : "";
        for (auto &ch : ext) ch = (char)tolower((unsigned char)ch);
        if (ext == ".xci" || ext == ".nsp" || ext == ".nca" || ext == ".nsz" || ext == ".xcz") unusable = true;
        if (n != "Worlds" && is_dir(dir + "/" + n)) sub.push_back(dir + "/" + n);
    }
    closedir(d);
    std::sort(sub.begin(), sub.end());
    for (auto &s : sub) find_game(s, depth + 1, exefs, romfs, unusable);
}

// The ExeFS's own files (main, main.npdm, rtld, sdk, subsdk0-9): an exefs and a romfs extracted into one folder are
// told apart by them (issue #25: setup copied the whole folder as both, 7 GB twice where nothing is shared)
static bool is_exefs_file(const char *n, bool dir) {
    return !dir && (!strcmp(n, "main") || !strcmp(n, "main.npdm") || !strcmp(n, "rtld") || !strcmp(n, "sdk") ||
                    (!strncmp(n, "subsdk", 6) && n[6] >= '0' && n[6] <= '9' && !n[7]));
}
static bool not_exefs_file(const char *n, bool dir) { return !is_exefs_file(n, dir); }

static bool build_id_ok(const std::string &main_path) {
    FILE *f = fopen(main_path.c_str(), "rb");
    if (!f) return false;
    uint8_t id[8] = {0};
    fseek(f, 0x40, SEEK_SET);
    size_t n = fread(id, 1, 8, f);
    fclose(f);
    return n == 8 && !memcmp(id, BUILD_ID, 8);
}

// progress (the overlay's bar): the romfs copy (bytes)
static std::atomic<unsigned long long> g_done, g_total;
// The bar: copying is a tenth, building the game code (runtime/gamebuild.c) the rest (the two can run at once)
static std::atomic<unsigned long long> g_phase_base;
static std::atomic<float> g_build_frac{-1};  // -1: not building
static std::atomic<bool> g_copy_skipped;                  // (only the game code to build: the bar is all of that)
static std::atomic<float> g_copy_share{0.1f};            // (1: an earlier copy's game code is used, nothing to build)
// what the setup does, for the overlay's words: from the player's folder, the game code again after an update, an
// earlier copy's files (find_earlier_copy, or such a folder picked)
enum { SETUP_NEW, SETUP_UPDATE, SETUP_EARLIER };
static std::atomic<int> g_setup_kind{SETUP_NEW};
static void setup_progress(uint64_t done, uint64_t) { g_done = g_phase_base + done; }
static void build_progress(double f, const char *step) {
    g_build_frac = (float)f;
    static const char *last;
    if (step != last) last = step, set_job(step);
}
static float extract_progress(void) {  // (the copy and the build can run at once: copy_romfs)
    unsigned long long t = g_total, d = g_done;
    float s = g_copy_share, b = g_build_frac < 0 ? 0 : g_build_frac.load();
    float copied = t ? (float)((double)d / (double)t) : g_build_frac >= 0 ? 1 : 0;
    float f = g_copy_skipped ? b : s * copied + (1 - s) * b;
    return f < 0 ? 0 : f > 0.99f ? 0.99f : f;
}

// Builds the game code from the copied files (a few minutes); false = failed (the job line says so).
// Compiles at once, a GB of RAM each with 2 left over: with "Use all processor cores" (on by default: the Setup page,
// Settings > Prelaunch) one per logical core - a 9950X3D's setup 96 s -> 64 s (2026-12-10) - else half of them, about
// one per physical core, at most 16: every core at full load for minutes is what brings down a PC with an unstable CPU
// (2026-10-31, an i9-14900K on a 2023 BIOS: 32 compiles, corrected machine-check errors all through, then a fatal one
// and a reboot, twice), and the PC stays usable meanwhile. LARECOMP_BUILD_JOBS=<n> sets it.
// A build on all cores leaves ALL_CORES_MARK until it ends or Reprimed quits: still there at the next start, that
// setup was cut short (a crash, a freeze, a restart), and the start screen says to turn the option off instead of
// setting up again by itself; a headless setup (--prepare) takes half the cores that once.
static const char *const ALL_CORES_MARK = ".reprimed-setup-all-cores";  // (in the data root)
static void remove_all_cores_mark(void) { remove(ALL_CORES_MARK); }
static bool g_half_cores_once;  // (--prepare after a setup on all cores was cut short)
static std::string g_prepare_source;  // headless setup's validated source
static bool note_setup_source(void) {
    if (g_prepare_source.empty()) return true;
    FILE *f = fopen(".reprimed-setup-source.tmp", "wb");
    if (!f) return false;
    bool ok = fwrite(g_prepare_source.data(), 1, g_prepare_source.size(), f) == g_prepare_source.size();
    ok = fclose(f) == 0 && ok;
    return ok && plat_replace_file(".reprimed-setup-source.tmp", ".reprimed-setup-source");
}

static bool build_game_code(void) {
    // Only record a source after its staged files passed validation. A failed pick must never certify old files.
    if (!note_setup_source()) { set_failure(FAIL_COPY); return false; }
    int cores = SDL_GetNumLogicalCPUCores(), ram_gb = SDL_GetSystemRAM() / 1024;
    const char *e = getenv("LARECOMP_BUILD_JOBS");
#ifdef __ANDROID__  // (as many as the memory allows; cut short by Android, the next start takes it up again by itself)
    const bool all = false;
    int jobs = cores;
#else
    bool all = g_settings.setup_all_cores && !g_half_cores_once && !e;
    int jobs = all ? cores : cores / 2 > 16 ? 16 : cores / 2;
#endif
    if (jobs > ram_gb - 2) jobs = ram_gb - 2;
    if (e) jobs = atoi(e);
    if (jobs < 1) jobs = 1;
    fprintf(stderr, "[launcher] game code: %d compiles at once (%s; %d logical cores, %d GB of RAM)\n", jobs,
            e ? "LARECOMP_BUILD_JOBS" : all ? "all processor cores" : jobs * 2 <= cores ? "half the processor cores"
                                                                                 : "as the memory allows", cores, ram_gb);
    remove_all_cores_mark();  // (an earlier setup's, cut short: this one is under way)
    if (all) {
        static bool registered;
        if (!registered) registered = true, atexit(remove_all_cores_mark);  // (quitting mid-setup isn't a crash)
        if (FILE *f = fopen(ALL_CORES_MARK, "wb")) fprintf(f, "%d compiles\n", jobs), fclose(f);
    }
    GameBuildOpts o = {build_progress, jobs};
    char why[256] = "";
    g_build_frac = 0;
    bool ok = gamebuild_run(g_root.c_str(), &o, why, sizeof why);
    if (all) remove_all_cores_mark();
    if (!ok) {
        fprintf(stderr, "[launcher] game code: %s\n", why);
        set_failure(all ? FAIL_BUILD_ALL_CORES : FAIL_BUILD);
    }
    return ok;
}

#ifdef __ANDROID__
// What the system's picker chose: an address only Android can open, not a path (runtime/android_files.h)
static bool from_picker(const std::string &src) { return !src.compare(0, 10, "content://"); }
#endif

// A romfs copied into this copy's (the exefs first, by the caller); with build, the game code built meanwhile: the
// generator reads only the exefs, and the copy is disk work while the build is processor work, so a setup takes about as
// long as the build alone (the copy is seconds from an NVMe drive, minutes from a hard disk or an SD card).
// false = failed (the job line says which).
static bool copy_romfs(const std::string &from, bool (*keep)(const char *, bool), bool build) {
    struct Copy {
        std::string from, to;
        bool (*keep)(const char *, bool);
        bool ok;
        std::atomic<bool> done;
    } c{from, g_root + "/romfs", keep, false, {false}};
    auto run = [](void *p) -> void * {
        Copy *c = (Copy *)p;
        uint64_t t0 = plat_now_ns();
#ifdef __ANDROID__
        if (from_picker(c->from)) c->ok = android_tree_copy(true, c->to.c_str(), setup_progress);
        else
#endif
        c->ok = romfs_copy_tree_filtered(c->from.c_str(), c->to.c_str(), setup_progress, c->keep);
        fprintf(stderr, "[launcher] romfs %s in %.1f s (%.1f GB)\n", c->ok ? "copied" : "copy failed",
                (double)(plat_now_ns() - t0) / 1e9, (double)g_done / 1e9);
        c->done = true;
        return NULL;
    };
    pthread_t th;
    bool apart = build && pthread_create(&th, NULL, run, &c) == 0;
    if (!apart) run(&c);  // (no thread: one after the other)
    bool built = !build || ((apart || c.ok) && build_game_code());
    if (apart) {
        if (built && !c.done) set_job("Copying the game files...");  // (the build done first: a slow disk)
        pthread_join(th, NULL);
    }
    if (!c.ok) {
        set_failure(FAIL_COPY);
        return false;
    }
    return built;  // (else build_game_code said why)
}

// The game files of another copy (an earlier version's game dir, `from`) as they were set up there: hard links where
// the file system allows (no second copy; that copy stays as it was), and its game code when this build can load it.
// (Not an older version's romfs.bin: the game reads romfs/ itself.)
static bool take_copy(const std::string &from) {
    g_setup_kind = SETUP_EARLIER;
    std::string lib = from + "/" GAMELIB_NAME;
    bool reuse_code = gamelib_current(lib.c_str());
    g_copy_share = reuse_code ? 1.0f : 0.1f;
    rt_remove_game_files(g_root.c_str());  // (an interrupted setup's)
    mkdir(g_root.c_str(), 0755);
    unsigned long long rbytes = romfs_dir_bytes((from + "/romfs").c_str());
    g_total = rbytes;
    set_job("Bringing over your game files...");
    fprintf(stderr, "[launcher] game files from %s%s\n", from.c_str(), reuse_code ? " (game code too)" : "");
    if (!romfs_copy_tree((from + "/exefs").c_str(), (g_root + "/exefs").c_str(), NULL)) {
        set_failure(FAIL_COPY);
        return false;
    }
    if (!copy_romfs(from + "/romfs", NULL, !reuse_code)) return false;
    g_phase_base = rbytes, g_done = rbytes;
    if (!reuse_code) return true;  // (built meanwhile)
    if (romfs_copy_file(lib.c_str(), (g_root + "/" GAMELIB_NAME).c_str(), NULL) &&
        romfs_copy_file((lib + ".id").c_str(), (g_root + "/" GAMELIB_NAME ".id").c_str(), NULL))
        return true;
    g_copy_share = 0.1f;
    return build_game_code();
}

// A .nup game package (runtime/nup.c: the game's files packed, nothing encrypted) chosen instead of the folders: its
// v1.0.0 title's exefs and romfs unpacked into Reprimed's copy, as a folder's are copied, then the same checks
static void nup_progress(uint64_t done, uint64_t total) { g_total = total, g_done = done; }
static bool take_package(const std::string &path) {
    rt_remove_game_files(g_root.c_str());  // (an earlier or interrupted setup's; removes the folder too)
    mkdir(g_root.c_str(), 0755);
    set_job("Unpacking the game package...");
    fprintf(stderr, "[launcher] game files from the package %s\n", path.c_str());
    char why[300] = "";
    int r = nup_extract(path.c_str(), BUILD_ID, sizeof BUILD_ID, (g_root + "/exefs").c_str(), (g_root + "/romfs").c_str(),
                        nup_progress, why, sizeof why);
    if (r != NUP_OK) {
        fprintf(stderr, "[launcher] the package: %s\n", why);
        set_failure(r == NUP_VERSION ? FAIL_VERSION : r == NUP_WRITE ? FAIL_COPY : FAIL_PACKAGE, why);
        return false;
    }
    std::string m = missing_game_data(g_root + "/romfs");
    if (!m.empty()) { set_failure(FAIL_MISSING, m); return false; }
    g_phase_base = g_total.load(), g_done = g_total.load();
    return build_game_code();
}

// The one .nup package in a folder, top level ("" = none, or more than one)
static std::string package_in(const std::string &dir) {
    DIR *d = opendir(dir.c_str());
    if (!d) return "";
    std::string found;
    int n = 0;
    while (struct dirent *e = readdir(d)) {
        std::string name = e->d_name, path = dir + "/" + name;
        if (name[0] != '.' && !is_dir(path) && nup_is_package(path.c_str())) found = path, n++;
    }
    closedir(d);
    return n == 1 ? found : "";
}

#ifdef __ANDROID__
// The player's own files as the system's picker gave them: a package, or the folder with the exefs and romfs (looked
// through and copied by Java: the same checks as a folder's on a computer)
static bool take_picked_file(const std::string &uri) {
    int fd = android_open(uri.c_str());
    if (fd < 0) { set_failure(FAIL_COPY); return false; }
    std::string path = "fd:" + std::to_string(fd);
    bool package = nup_is_package(path.c_str());
    if (!package) set_failure(FAIL_UNUSABLE);
    bool ok = package && take_package(path);
    close(fd);
    return ok;
}
static bool take_picked(const std::string &uri) {
    if (uri.find("/tree/") == std::string::npos) return take_picked_file(uri);
    set_job("Looking for the game files...");
    AndroidTree t;
    if (!android_tree_open(uri.c_str(), &t)) { set_failure(FAIL_NOT_FOUND); return false; }
    fprintf(stderr, "[launcher] the chosen folder: exefs %s, romfs %s, %.1f GB%s\n", t.exefs ? "yes" : "no",
            t.romfs ? "yes" : "no", (double)t.bytes / 1e9, t.package[0] ? ", a package" : "");
    if (!t.exefs && !t.romfs && t.package[0]) return take_picked_file(t.package);
    if (!t.exefs || !t.romfs) {
        set_failure(t.unusable && !t.exefs && !t.romfs ? FAIL_UNUSABLE : !t.exefs && t.romfs ? FAIL_NO_EXEFS :
                    !t.romfs && t.exefs ? FAIL_NO_ROMFS : FAIL_NOT_FOUND);
        return false;
    }
    {
        uint8_t id[8] = {0};
        int fd = android_tree_main();
        bool right = fd >= 0 && pread(fd, id, 8, 0x40) == 8 && !memcmp(id, BUILD_ID, 8);
        if (fd >= 0) close(fd);
        if (!right) { set_failure(FAIL_VERSION); return false; }
    }
    rt_remove_game_files(g_root.c_str());  // (an earlier or interrupted setup's; removes the folder too)
    mkdir(g_root.c_str(), 0755);
    struct statvfs fs;
    uint64_t need = t.bytes + 1000000000ull;  // (and the game code's build)
    if (statvfs(g_root.c_str(), &fs) == 0 && (uint64_t)fs.f_bavail * fs.f_frsize < need) {
        char m[120];
        snprintf(m, sizeof m, "Setup needs %.1f GB, and %.1f GB are free: free some space and try again.",
                 (double)need / 1e9, (double)fs.f_bavail * (double)fs.f_frsize / 1e9);
        set_job("Not enough space on this phone", true, m);
        return false;
    }
    g_total = t.bytes;
    set_job("Copying the game files...");
    if (!android_tree_copy(false, (g_root + "/exefs").c_str(), NULL)) { set_failure(FAIL_COPY); return false; }
    if (!copy_romfs(uri, NULL, true)) return false;  // (and the game code built meanwhile)
    g_phase_base = t.bytes, g_done = t.bytes;
    return true;
}
#endif

static void prepare_game(void) {
    std::string src;
    pthread_mutex_lock(&g_lock);
    src = g_src;
    pthread_mutex_unlock(&g_lock);
    g_done = 0, g_total = 0, g_phase_base = 0, g_build_frac = -1, g_copy_skipped = false, g_copy_share = 0.1f;
    g_setup_kind = SETUP_NEW;
    std::string exefs, romfs;
    bool unusable = false;  // (game packages rather than its files)
    if (src.empty() && check_copied_files(g_root).empty()) {  // copied already (an update needs new game code)
        {
            std::string detail;  // (short of files: no use building the game code for them)
            if (check_game_files(g_root, &detail) == FILES_INCOMPLETE) { set_failure(FAIL_MISSING, detail); goto done; }
        }
        g_copy_skipped = true;
        if (file_exists(g_root + "/" GAMELIB_NAME ".id")) g_setup_kind = SETUP_UPDATE;  // (else a first setup cut short)
        if (!build_game_code()) goto done;
        goto check;
    }
    if (src.empty() && !g_earlier.empty()) {  // none here, an earlier copy's (find_earlier_copy)
        if (!take_copy(g_earlier + "/extracted")) goto done;
        goto check;
    }
#ifdef __ANDROID__
    if (from_picker(src)) {
        if (!take_picked(src)) goto done;
        goto check;
    }
#endif
    if (!src.empty() && !is_dir(src)) {  // a file chosen: a game package
        if (!nup_is_package(src.c_str())) { set_failure(FAIL_UNUSABLE); goto done; }
        if (!take_package(src)) goto done;
        goto check;
    }
    set_job("Looking for the game files...");
    find_game(src, 0, exefs, romfs, unusable);
    if (exefs.empty() && romfs.empty()) {  // no folders there, but a package (.nup)
        std::string pkg = package_in(src);
        if (!pkg.empty()) {
            if (!take_package(pkg)) goto done;
            goto check;
        }
    }
    // one of the two chosen itself (romfs/ or exefs/): the other is usually beside it (not another game's beside it)
    if (exefs.empty() != romfs.empty()) {
        std::string e = exefs, r = romfs;
        bool u = false;
        find_game(parent_dir(src), 3, e, r, u);
        if (exefs.empty() && !e.empty() && build_id_ok(e + "/main")) exefs = e;
        if (romfs.empty()) romfs = r;
    }
    if (exefs.empty() || romfs.empty()) {
        set_failure(unusable && exefs.empty() && romfs.empty() ? FAIL_UNUSABLE : exefs.empty() && !romfs.empty() ? FAIL_NO_EXEFS :
                    romfs.empty() && !exefs.empty() ? FAIL_NO_ROMFS : FAIL_NOT_FOUND);
        goto done;
    }
    if (!build_id_ok(exefs + "/main")) { set_failure(FAIL_VERSION); goto done; }
    {
        std::string m = missing_game_data(romfs);  // (the chosen romfs short of files: said before copying any)
        if (!m.empty()) { set_failure(FAIL_MISSING, m); goto done; }
    }
    {
        // (the picked folder can't be Reprimed's own copy: setting up again deletes that first)
        char a[4096], b[4096];
        mkdir(g_root.c_str(), 0755);
        if (realpath(exefs.c_str(), a) && realpath(g_root.c_str(), b) && !strncmp(a, b, strlen(b)) &&
            (a[strlen(b)] == '/' || a[strlen(b)] == '\\' || !a[strlen(b)])) {
            set_failure(FAIL_NOT_FOUND);
            goto done;
        }
        // another Reprimed's folder picked (an earlier version unpacked elsewhere): its files as set up there, and its
        // saves where this copy has none (its settings were read already: the window's)
        std::string dir = parent_dir(exefs);
        if (parent_dir(romfs) == dir && check_copied_files(dir).empty()) {
            if (!take_copy(dir)) goto done;
            rt_copy_saves(parent_dir(dir).c_str(), false);
            goto check;
        }
        rt_remove_game_files(g_root.c_str());  // (an earlier or interrupted setup's; removes the folder too)
        mkdir(g_root.c_str(), 0755);
        unsigned long long rbytes = romfs_dir_bytes(romfs.c_str());
        g_total = rbytes;
        set_job("Copying the game files...");
        char re[4096], rr[4096];  // (the exefs and romfs extracted into one folder: each copy only its own files)
        bool one = realpath(exefs.c_str(), re) && realpath(romfs.c_str(), rr) && !strcmp(re, rr);
        if (one) fprintf(stderr, "[launcher] the exefs and romfs are one folder: copied apart\n");
        if (!romfs_copy_tree_filtered(exefs.c_str(), (g_root + "/exefs").c_str(), NULL, one ? is_exefs_file : NULL)) {
            set_failure(FAIL_COPY);
            goto done;
        }
        if (!copy_romfs(romfs, one ? not_exefs_file : NULL, true)) goto done;  // (and the game code built meanwhile)
        g_phase_base = rbytes, g_done = rbytes;
    }
check:
    {
        std::string detail, why = check_game_files(g_root, &detail);
        if (why.empty()) set_job("Game files ready."), rt_note_copy();
        else set_failure(why.find("version") != std::string::npos ? FAIL_VERSION : FAIL_MISSING, detail);
    }
done:
    pthread_mutex_lock(&g_lock);
    g_busy = false;
    pthread_mutex_unlock(&g_lock);
}

static void *extract_thread(void *) {
#ifdef __ANDROID__  // (kept going while another app is open or the screen is off, with a notification that says how far)
    pthread_t shown;
    bool showing = pthread_create(&shown, NULL, [](void *) -> void * {
        for (;;) {
            pthread_mutex_lock(&g_lock);
            bool busy = g_busy;
            std::string job = g_job;
            pthread_mutex_unlock(&g_lock);
            if (!busy) break;
            android_work(job.c_str(), (int)(extract_progress() * 100));
            SDL_Delay(1000);
        }
        return NULL;
    }, NULL) == 0;
    prepare_game();
    if (showing) pthread_join(shown, NULL);
    android_work_over(check_game_files(g_root).empty() ? "The game is ready to play." : "Setup didn't finish.");
#else
    prepare_game();
#endif
    return NULL;
}

extern "C" bool prime_game_ready(const char *root) { return check_game_files(root).empty(); }

// Reuse the UI's setup state and progress, but never initialize its SDL window, Vulkan, audio or dialogs.
static std::string setup_source(const char *source) {
    std::string path = source ? source : "", result = std::to_string(path.size()) + ":" + path + "\n";
    struct stat st;
    const char *names[] = {"", "/exefs/main", "/exefs/sdk", "/exefs/main.npdm", "/main", "/sdk", "/main.npdm"};
    for (const char *name : names)
        if (!path.empty() && !stat((path + name).c_str(), &st))
            result += std::string(name) + ":" + std::to_string((long long)st.st_size) + ":" +
                      std::to_string((long long)st.st_mtime) + "\n";
    return result + "0:\n0:\n";  // (two empty fields: a stamp written by an earlier version still matches)
}

extern "C" int prime_prepare(const char *source) {
    g_root = "extracted";
    g_src = source ? source : "";
    g_job_failed = false;
    g_job.clear();
    g_job_hint.clear();
    remove_package_setup();
    if (file_exists(ALL_CORES_MARK)) {  // (no one to ask here: half of them, once - build_game_code)
        remove_all_cores_mark();
        g_half_cores_once = true;
        fprintf(stderr, "[launcher] the last setup, on all processor cores, didn't finish: this one uses half of them\n");
    }
    std::string stamp = setup_source(source), previous;
    rename(".primerecomp-setup-source", ".reprimed-setup-source");  // (its name before v1.0.0)
    if (FILE *f = fopen(".reprimed-setup-source", "rb")) {
        char buf[1024]; size_t n;
        while ((n = fread(buf, 1, sizeof buf, f))) previous.append(buf, n);
        fclose(f);
    }
    if (previous == stamp && check_copied_files(g_root).empty() &&
        (!is_dir(g_root + "/romfs") || missing_game_data(g_root + "/romfs").empty())) {
        if (prime_game_ready(g_root.c_str())) {
            const char *ini = getenv("LARECOMP_SETTINGS");
            if (!ini || !*ini) ini = "reprimed.ini";
            if (!file_exists(ini)) { settings_load(); settings_save(); }
            if (!file_exists(ini)) return 1;
            return printf("progress 1.0000 Game files ready.\n") < 0 || fflush(stdout) ? 1 : 0;
        }
        g_src.clear();  // retry/rebuild game code from the already validated files
    }
    g_prepare_source = stamp;
    g_busy = true;
    pthread_t worker;
    if (pthread_create(&worker, NULL, extract_thread, NULL)) return 1;
    float last = -1;
    std::string last_job;
    uint64_t last_time = 0;
    for (;;) {
        pthread_mutex_lock(&g_lock);
        bool busy = g_busy, failed = g_job_failed;
        std::string job = g_job, hint = g_job_hint;
        pthread_mutex_unlock(&g_lock);
        float progress = extract_progress();
        uint64_t now = plat_now_ns();
        if (progress > last + 0.001f || job != last_job || now - last_time > 1000000000ull || !busy) {
            if (progress < last) progress = last;
            // A disconnected launcher's pipe means cancellation too (Linux SIGPIPE is ignored in main).
            if (printf("progress %.4f %s\n", progress, job.c_str()) < 0 || fflush(stdout))
                exit(130);  // gamebuild's atexit handler ends its subprocess groups
            last = progress, last_job = job, last_time = now;
        }
        if (!busy) {
            pthread_join(worker, NULL);
            if (failed) fprintf(stderr, "[setup] %s: %s\n", job.c_str(), hint.c_str());
            if (failed || !prime_game_ready(g_root.c_str()) || !note_setup_source()) return 1;
            const char *ini = getenv("LARECOMP_SETTINGS");
            if (!ini || !*ini) ini = "reprimed.ini";
            if (!file_exists(ini)) { settings_load(); settings_save(); }
            if (!file_exists(ini)) return 1;
            return printf("progress 1.0000 Game files ready.\n") < 0 || fflush(stdout) ? 1 : 0;
        }
        plat_sleep_until_ns(now + 100000000ull);
    }
}

// ------------------------------------------------------------------ folder dialog (file_picker.h: answers on any thread)
static void picked(const char *path) {
    pthread_mutex_lock(&g_lock);
    g_src = path;
    pthread_mutex_unlock(&g_lock);
}

// ------------------------------------------------------------------ background: the game's title screen
// Metroid Prime's movies are plain MP4s in its paks. The start screen plays the game's own title screen (the title
// loop: the logo over the Phazon, 4.8 s, 1600 x 900 - FMV0 in Worlds/FrontEnd/UI_FrontEnd.pak, copied once to
// cache/start_title.mp4) at 1600 x 900 (1280 x 720 where it shows that small or smaller), with the front end's own
// buttons and font (title_art_load). Without those (LARECOMP_NO_GAME_ART) it plays the one of Tallon IV turning in
// space (12.7 s, 1600 x 900; romfs/UI/MPR1/UIMP1.pak, found by its MP4 boxes and its size, about 16 MB, copied once to
// cache/start_bg.mp4) at 960 x 540 under the title as text. Either on a loop, muted, at its own 60 frames a second (at
// 30, every other frame, it stuttered: issues #18, #33).
static uint64_t g_bg;  // ImGui texture id (Vulkan descriptor set)
#define BG_TEXID ((ImTextureID)g_bg)
static int BG_W = 960, BG_H = 540;  // the size frames are decoded to
static int g_bg_w, g_bg_h;
static bool g_title;  // the background is the title loop (the logo in it): the start screen laid out around it
static SDL_Window *g_launcher_win;
static bool title_art_load(void);
static std::string title_movie_file(void);
static struct {
    AVFormatContext *fmt;
    AVCodecContext *cc;
    SwsContext *sws;
    AVPacket *pkt;
    AVFrame *fr;
    int si;
    double t0, shown;  // when the loop started (seconds), the frame time on screen
    double frame;      // a frame's time (the stream's frame rate)
    std::vector<uint8_t> rgba;
} g_mv;

// cache/start_bg.mp4, copied out of the UI archive the first time ("" if it isn't there)
static std::string bg_movie_file(void) {
    std::string out = std::string(rt_data_root()) + "/cache/start_bg.mp4";
    struct stat st;
    if (stat(out.c_str(), &st) == 0 && st.st_size > 1000000) return out;
    std::vector<uint8_t> d;
    FILE *f = fopen((g_root + "/romfs/UI/MPR1/UIMP1.pak").c_str(), "rb");
    if (!f) return "";
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n > 0 && n < (512l << 20)) {
        d.resize((size_t)n);
        if (fread(d.data(), 1, d.size(), f) != d.size()) d.clear();
    }
    fclose(f);
    auto be32 = [&](size_t o) { return (uint32_t)d[o] << 24 | (uint32_t)d[o + 1] << 16 | (uint32_t)d[o + 2] << 8 | d[o + 3]; };
    for (size_t i = 4; i + 8 <= d.size(); i++) {
        if (memcmp(&d[i], "ftypisom", 8)) continue;
        size_t start = i - 4, off = start;  // top-level boxes: ftyp, moov, mdat, free...
        while (off + 8 <= d.size()) {
            uint32_t sz = be32(off);
            const char *ty = (const char *)&d[off + 4];
            if (sz < 8 || (memcmp(ty, "ftyp", 4) && memcmp(ty, "moov", 4) && memcmp(ty, "mdat", 4) && memcmp(ty, "free", 4)))
                break;
            off += sz;
        }
        size_t len = off - start;
        if (len > 15000000 && len < 18000000 && off <= d.size()) {  // (Tallon IV: 16.3 MB; the others differ a lot)
            mkdir((std::string(rt_data_root()) + "/cache").c_str(), 0755);
            FILE *o = fopen(out.c_str(), "wb");
            bool ok = o && fwrite(&d[start], 1, len, o) == len;
            if (o) fclose(o);
            fprintf(stderr, "[launcher] background movie: %zu bytes at %#zx of UIMP1.pak%s\n", len, start, ok ? "" : " (not saved)");
            return ok ? out : "";
        }
        i = off > i ? off - 1 : i;
    }
    fprintf(stderr, "[launcher] background movie not found in UIMP1.pak\n");
    return "";
}

static void bg_close(void) {
    if (g_mv.sws) sws_freeContext(g_mv.sws);
    if (g_mv.fr) av_frame_free(&g_mv.fr);
    if (g_mv.pkt) av_packet_free(&g_mv.pkt);
    if (g_mv.cc) avcodec_free_context(&g_mv.cc);
    if (g_mv.fmt) avformat_close_input(&g_mv.fmt);
    g_mv.sws = NULL;
}

static void load_background(void) {
    bg_close();
    std::string path;
    g_title = title_art_load() && !(path = title_movie_file()).empty();
    if (!g_title) path = bg_movie_file();
    BG_W = 960, BG_H = 540;
    if (g_title) {  // (the logo is the picture: as sharp as the window shows it - 16:9, as wide as it allows)
        int ww = 0, wh = 0;
        SDL_GetWindowSizeInPixels(g_launcher_win, &ww, &wh);
        if (fminf((float)wh, ww * 9 / 16.0f) > 760) BG_W = 1600, BG_H = 900;
        else BG_W = 1280, BG_H = 720;
    }
    if (g_bg && (g_bg_w != BG_W || g_bg_h != BG_H)) g_bg = 0;  // (a texture of the other size: a new one)
    fprintf(stderr, "[launcher] start screen: %s at %dx%d\n", g_title ? "the game's title screen" : "the Tallon IV movie",
            BG_W, BG_H);
    if (path.empty() || avformat_open_input(&g_mv.fmt, path.c_str(), NULL, NULL) < 0) return;
    g_mv.si = av_find_best_stream(g_mv.fmt, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
    const AVCodec *codec = g_mv.si >= 0 && avformat_find_stream_info(g_mv.fmt, NULL) >= 0
                               ? avcodec_find_decoder(g_mv.fmt->streams[g_mv.si]->codecpar->codec_id) : NULL;
    if (!codec) { bg_close(); return; }
    g_mv.cc = avcodec_alloc_context3(codec);
    avcodec_parameters_to_context(g_mv.cc, g_mv.fmt->streams[g_mv.si]->codecpar);
    if (avcodec_open2(g_mv.cc, codec, NULL) != 0) { bg_close(); return; }
    g_mv.pkt = av_packet_alloc();
    g_mv.fr = av_frame_alloc();
    g_mv.rgba.assign((size_t)BG_W * BG_H * 4, 0);
    AVStream *st = g_mv.fmt->streams[g_mv.si];
    double fps = av_q2d(st->avg_frame_rate) > 0 ? av_q2d(st->avg_frame_rate) : av_q2d(st->r_frame_rate);
    g_mv.frame = 1.0 / (fps >= 10 && fps <= 120 ? fps : 30);
    g_mv.t0 = SDL_GetTicksNS() / 1e9;
    g_mv.shown = -1;
}

// One decoded frame into g_mv.rgba (false at the end)
static bool bg_decode(double *t) {
    AVStream *st = g_mv.fmt->streams[g_mv.si];
    for (;;) {
        if (avcodec_receive_frame(g_mv.cc, g_mv.fr) == 0) {
            *t = g_mv.fr->best_effort_timestamp * av_q2d(st->time_base);
            return true;
        }
        if (av_read_frame(g_mv.fmt, g_mv.pkt) < 0) return false;
        if (g_mv.pkt->stream_index == g_mv.si) avcodec_send_packet(g_mv.cc, g_mv.pkt);
        av_packet_unref(g_mv.pkt);
    }
}

// Each start-screen frame: the movie frame for now, at most the movie's frame rate (from the start at the end)
static void bg_update(void) {
    if (!g_mv.cc) return;
    double now = SDL_GetTicksNS() / 1e9 - g_mv.t0, t = 0;
    // (the next frame from half a frame before its time: at 60 Hz a frame's own time would fall on the refresh, and
    // the timer's jitter held one and skipped the next now and then)
    if (g_mv.shown >= 0 && now < g_mv.shown + g_mv.frame / 2) return;
    bool got = false;
    for (int guard = 0; guard < 8; guard++) {  // (catch up: skip frames older than now)
        if (!bg_decode(&t)) {
            av_seek_frame(g_mv.fmt, g_mv.si, 0, AVSEEK_FLAG_BACKWARD);
            avcodec_flush_buffers(g_mv.cc);
            g_mv.t0 = SDL_GetTicksNS() / 1e9, now = 0, g_mv.shown = -1;
            got = false;  // (reaching the end emptied g_mv.fr: on the last try the scaler got a picture of no size and no
            continue;     // format, and its assertion ended the program - issue #203)
        }
        got = true;
        if (t >= now - g_mv.frame / 2) break;
    }
    if (!got) return;
    g_mv.shown = t;
    g_mv.sws = sws_getCachedContext(g_mv.sws, g_mv.fr->width, g_mv.fr->height, (AVPixelFormat)g_mv.fr->format, BG_W, BG_H,
                                    AV_PIX_FMT_RGBA, SWS_BILINEAR, NULL, NULL, NULL);
    uint8_t *dst[1] = {g_mv.rgba.data()};
    int dst_ls[1] = {BG_W * 4};
    sws_scale(g_mv.sws, g_mv.fr->data, g_mv.fr->linesize, 0, g_mv.fr->height, dst, dst_ls);
    if (!g_bg) g_bg = vk_imgui_texture_rgba(g_mv.rgba.data(), BG_W, BG_H);
    else vk_imgui_texture_update(g_bg, g_mv.rgba.data(), BG_W, BG_H);
    g_bg_w = BG_W, g_bg_h = BG_H;
}

// ------------------------------------------------------------------ the game's own title screen
// From the player's romfs (runtime/game_art.h), Metroid Prime Remastered 1.0.0's front end: its title loop (the logo
// over the Phazon, as the game shows it before its menu), its menu buttons - dim brackets; lit brackets on a red fill
// in a red glow for the selected one; a grey fill for one that can't be chosen - and its menu font, Deface (a signed
// distance field: drawn here at 3 times its size, and softly at twice for a halo). The pictures and glyphs share one
// texture. Without them the start screen is drawn as before: the Tallon IV movie, the title as text.
static const uint8_t k_title_loop[16] = {0xfd, 0xec, 0x78, 0x62, 0x9c, 0x6c, 0x6d, 0x40,
                                         0xb8, 0x45, 0xfc, 0xe4, 0xe9, 0x2d, 0xe8, 0xfb};  // FMV0, UI_FrontEnd.pak
static const uint8_t k_deface[16] = {0xca, 0xb5, 0x3b, 0x04, 0xa7, 0x9f, 0x21, 0x49,
                                     0x93, 0x09, 0x75, 0x93, 0x7f, 0xd2, 0x38, 0xd5};  // FONT_Deface, PreloadFrontEndMPT.pak
enum { ART_FRAME, ART_LIT, ART_FILL, ART_OFF, ART_GLOW, ART_N };
static const struct { uint8_t id[16]; int cap; } k_pics[ART_N] = {  // TXTR, UI_FrontEnd.pak; cap: its ends (pixels)
    {{0x72, 0x68, 0x42, 0xee, 0x40, 0x0c, 0x65, 0x43, 0x8a, 0x87, 0xf4, 0xb0, 0x20, 0x12, 0xdc, 0x74}, 44},   // 360 x 100
    {{0x2d, 0x14, 0xb2, 0xbb, 0xdc, 0x70, 0xfe, 0x44, 0x83, 0xf8, 0x55, 0x3e, 0x6a, 0x8e, 0x4d, 0x73}, 44},   // 360 x 100
    {{0xc9, 0xae, 0x00, 0x55, 0x6e, 0x01, 0x35, 0x48, 0x9f, 0xb1, 0xa4, 0x9f, 0xde, 0x28, 0x91, 0x5b}, 44},   // 360 x 100
    {{0xb1, 0x1b, 0x83, 0x14, 0x8c, 0x55, 0x72, 0x44, 0xb0, 0x6f, 0x6d, 0x7a, 0x2c, 0x64, 0x53, 0x6a}, 44},   // 360 x 100
    {{0x73, 0x08, 0xb8, 0x23, 0x44, 0x8b, 0xab, 0x45, 0x8f, 0x8e, 0x87, 0xa5, 0x88, 0x50, 0x56, 0xc0}, 140},  // 468 x 208
};
struct ArtRect { float u0, v0, u1, v1; int w, h; };
struct ArtGlyph { ArtRect crisp, soft; float left, top, w, h, adv; };
static struct {
    bool ok;
    std::vector<uint8_t> px;  // the texture's pixels (kept: a "Quit to Start Screen" makes it again)
    int w, h;
    ArtRect pic[ART_N];
    ArtGlyph g[256];
    bool has[256];
    float cap_top, cap_bottom;  // the capitals' top and bottom above the baseline (font pixels: a 32-pixel em)
} g_art;
static uint64_t g_art_tex;
#define ART_TEX ((ImTextureID)g_art_tex)

static bool title_art_build(void) {
    if (g_art.ok) return true;
    if (getenv("LARECOMP_NO_GAME_ART")) return false;  // (test: the start screen without them)
    uint64_t t0 = plat_now_ns();
    GamePak *fe = game_pak_open((g_root + "/romfs/Worlds/FrontEnd/UI_FrontEnd.pak").c_str());
    GamePak *pre = game_pak_open((g_root + "/romfs/Preload/MPRT/PreloadFrontEndMPT.pak").c_str());
    GameArt pics[ART_N] = {};
    GameFont font = {};
    bool ok = fe && pre && game_pak_font(pre, k_deface, &font);
    for (int i = 0; ok && i < ART_N; i++) ok = game_pak_texture(fe, k_pics[i].id, &pics[i]);
    game_pak_close(fe);
    game_pak_close(pre);
    if (ok) {
        // the glyphs: the distance field sampled (bilinear, inside the glyph's own box) at 3x, its 0.5 outline
        // anti-aliased over about a pixel; the halo at 2x, from well outside the outline in
        const float F = 3, FS = 2;
        int pw = font.page.w, ph = font.page.h;
        auto field = [&](const GameGlyph &g, float x, float y) {
            x = fminf(fmaxf(x, g.x0), g.x1 - 1), y = fminf(fmaxf(y, g.y0), g.y1 - 1);
            int ix = (int)x, iy = (int)y, ix1 = ix + 1 < pw ? ix + 1 : ix, iy1 = iy + 1 < ph ? iy + 1 : iy;
            float fx = x - ix, fy = y - iy;
            auto at = [&](int X, int Y) { return (float)font.page.rgba[((size_t)Y * pw + X) * 4]; };
            float top = at(ix, iy) + (at(ix1, iy) - at(ix, iy)) * fx, bot = at(ix, iy1) + (at(ix1, iy1) - at(ix, iy1)) * fx;
            return top + (bot - top) * fy;
        };
        auto smooth = [](float a, float b, float v) {
            float t = fminf(fmaxf((v - a) / (b - a), 0.0f), 1.0f);
            return t * t * (3 - 2 * t);
        };
        struct Item { int w, h, x, y; std::vector<uint8_t> px; ArtRect *rect; };
        std::vector<Item> items;
        for (int i = 0; i < ART_N; i++) {  // (the pictures with their edge pixels repeated around: the slices' edges)
            Item it{pics[i].w + 4, pics[i].h + 4, 0, 0, {}, &g_art.pic[i]};
            it.px.resize((size_t)it.w * it.h * 4);
            for (int y = 0; y < it.h; y++)
                for (int x = 0; x < it.w; x++) {
                    int sx = std::min(std::max(x - 2, 0), pics[i].w - 1), sy = std::min(std::max(y - 2, 0), pics[i].h - 1);
                    memcpy(&it.px[((size_t)y * it.w + x) * 4], &pics[i].rgba[((size_t)sy * pics[i].w + sx) * 4], 4);
                }
            items.push_back(std::move(it));
        }
        memset(g_art.has, 0, sizeof g_art.has);
        for (int i = 0; i < font.n; i++) {
            const GameGlyph &g = font.g[i];
            if (g.cp >= 256) continue;
            ArtGlyph &a = g_art.g[g.cp];
            a = {};
            a.left = g.left, a.top = g.top, a.w = g.w, a.h = g.h, a.adv = g.advance;
            g_art.has[g.cp] = true;
            if (g.w < 1 || g.h < 1) continue;  // (the space)
            for (int soft = 0; soft < 2; soft++) {
                float f = soft ? FS : F;
                int w = (int)ceilf(g.w * f), h = (int)ceilf(g.h * f);
                Item it{w + 4, h + 4, 0, 0, {}, soft ? &a.soft : &a.crisp};
                it.px.assign((size_t)it.w * it.h * 4, 0);
                for (int y = 0; y < h; y++)
                    for (int x = 0; x < w; x++) {
                        float v = field(g, g.x0 + (x + 0.5f) / f - 0.5f, g.y0 + (y + 0.5f) / f - 0.5f);
                        float k = 0.75f * 52 / f;  // (the field falls about 52 a pixel)
                        float al = soft ? smooth(0, 150, v) * 0.9f : smooth(128 - k, 128 + k, v);
                        uint8_t *o = &it.px[((size_t)(y + 2) * it.w + x + 2) * 4];
                        o[0] = o[1] = o[2] = 255, o[3] = (uint8_t)(al * 255 + 0.5f);
                    }
                if (!soft && g.cp == 'H') {  // the capitals' height, from H as drawn
                    int y_first = -1, y_last = -1;
                    for (int y = 0; y < h; y++)
                        for (int x = 0; x < w; x++)
                            if (it.px[((size_t)(y + 2) * it.w + x + 2) * 4 + 3] >= 128) {
                                if (y_first < 0) y_first = y;
                                y_last = y;
                            }
                    g_art.cap_top = g.top - y_first / f, g_art.cap_bottom = g.top - (y_last + 1) / f;
                }
                items.push_back(std::move(it));
            }
        }
        if (!g_art.has['H'] || g_art.cap_top <= g_art.cap_bottom) g_art.cap_top = 22, g_art.cap_bottom = 0;
        // packed in rows, tallest first, 1024 wide (each with a 2-pixel border inside its item)
        std::vector<Item *> order;
        for (auto &it : items) order.push_back(&it);
        std::sort(order.begin(), order.end(), [](Item *a, Item *b) { return a->h > b->h; });
        const int AW = 1024;
        int x = 0, y = 0, row = 0;
        for (Item *it : order) {
            if (x + it->w > AW) x = 0, y += row, row = 0;
            it->x = x, it->y = y;
            x += it->w, row = std::max(row, it->h);
        }
        g_art.w = AW, g_art.h = y + row;
        g_art.px.assign((size_t)g_art.w * g_art.h * 4, 0);
        for (Item &it : items) {
            for (int r = 0; r < it.h; r++)
                memcpy(&g_art.px[((size_t)(it.y + r) * AW + it.x) * 4], &it.px[(size_t)r * it.w * 4], (size_t)it.w * 4);
            *it.rect = {(it.x + 2.0f) / AW, (it.y + 2.0f) / g_art.h, (it.x + it.w - 2.0f) / AW, (it.y + it.h - 2.0f) / g_art.h,
                        it.w - 4, it.h - 4};
        }
        g_art.ok = true;
    }
    for (auto &p : pics) game_art_free(&p);
    game_font_free(&font);
    if (ok) fprintf(stderr, "[launcher] the game's title screen: buttons, %d glyphs, a %dx%d texture (%.0f ms)\n",
                    (int)std::count(g_art.has, g_art.has + 256, true), g_art.w, g_art.h, (plat_now_ns() - t0) / 1e6);
    else fprintf(stderr, "[launcher] the game's title screen isn't in the game files: the start screen as before\n");
    return ok;
}

// The pictures and glyphs on the GPU (once per start screen: its ImGui context's backend owns the texture)
static bool title_art_load(void) {
    if (!title_art_build()) return false;
    if (!g_art_tex) g_art_tex = vk_imgui_texture_rgba(g_art.px.data(), g_art.w, g_art.h);
    return g_art_tex != 0;
}

// cache/start_title.mp4: the title loop, copied out of the front end's pak the first time ("" if it isn't there)
static std::string title_movie_file(void) {
    std::string out = std::string(rt_data_root()) + "/cache/start_title.mp4", tmp = out + ".part";
    struct stat st;
    if (stat(out.c_str(), &st) == 0 && st.st_size > 1000000) return out;
    mkdir((std::string(rt_data_root()) + "/cache").c_str(), 0755);
    GamePak *p = game_pak_open((g_root + "/romfs/Worlds/FrontEnd/UI_FrontEnd.pak").c_str());
    bool ok = p && game_pak_movie(p, k_title_loop, tmp.c_str());
    game_pak_close(p);
    if (ok) {
        remove(out.c_str());
        ok = rename(tmp.c_str(), out.c_str()) == 0;
    }
    fprintf(stderr, "[launcher] title loop%s\n", ok ? " copied to cache/start_title.mp4" : " not found in UI_FrontEnd.pak");
    return ok ? out : "";
}

// Deface: a glyph's advance, and a line's width at an em of `em` pixels (`spacing` more between letters)
static float art_adv(unsigned cp) {
    if (cp < 256 && g_art.has[cp]) return g_art.g[cp].adv;
    return cp == 0xB7 ? 10 : g_art.has['?'] ? g_art.g['?'].adv : 16;
}
static float art_text_w(const char *t, float em, float spacing) {
    float x = 0;
    for (const char *c = t; *c;) {
        unsigned cp = 0;
        c += ImTextCharFromUtf8(&cp, c, NULL);
        x += art_adv(cp) * em / 32 + (*c ? spacing : 0);
    }
    return x;
}
// ... drawn: x the pen's start, cap_y where the capitals' tops are; soft: the halo
static void art_text(ImDrawList *dl, float x, float cap_y, float em, ImU32 col, const char *t, float spacing, bool soft) {
    float k = em / 32, base = cap_y + g_art.cap_top * k;
    for (const char *c = t; *c;) {
        unsigned cp = 0;
        c += ImTextCharFromUtf8(&cp, c, NULL);
        const ArtGlyph *g = cp < 256 && g_art.has[cp] ? &g_art.g[cp] : cp == 0xB7 ? NULL : g_art.has['?'] ? &g_art.g['?'] : NULL;
        if (g && g->w >= 1) {
            const ArtRect &r = soft ? g->soft : g->crisp;
            ImVec2 a(x + g->left * k, base - g->top * k);
            dl->AddImage(ART_TEX, a, ImVec2(a.x + g->w * k, a.y + g->h * k), ImVec2(r.u0, r.v0), ImVec2(r.u1, r.v1), col);
        } else if (cp == 0xB7) {  // (Deface has no middle dot)
            dl->AddCircleFilled(ImVec2(x + 5 * k, base - 9 * k), (soft ? 3.5f : 2.0f) * k, col);
        }
        x += art_adv(cp) * k + spacing;
    }
}

// A picture of the front end's stretched to a..b: its ends (k_pics' cap) kept in shape, the middle stretched
static void art_slices(ImDrawList *dl, int pic, ImVec2 a, ImVec2 b, ImU32 col) {
    const ArtRect &r = g_art.pic[pic];
    float h = b.y - a.y, cw = k_pics[pic].cap * h / r.h, uc = (r.u1 - r.u0) * k_pics[pic].cap / r.w;
    if (2 * cw > b.x - a.x) uc *= (b.x - a.x) / (2 * cw), cw = (b.x - a.x) / 2;
    dl->AddImage(ART_TEX, a, ImVec2(a.x + cw, b.y), ImVec2(r.u0, r.v0), ImVec2(r.u0 + uc, r.v1), col);
    dl->AddImage(ART_TEX, ImVec2(a.x + cw, a.y), ImVec2(b.x - cw, b.y), ImVec2(r.u0 + uc, r.v0), ImVec2(r.u1 - uc, r.v1), col);
    dl->AddImage(ART_TEX, ImVec2(b.x - cw, a.y), b, ImVec2(r.u1 - uc, r.v0), ImVec2(r.u1, r.v1), col);
}

// A start-screen button as the game's menus draw theirs, its label in Deface: the lit ones (selected, or under the
// mouse) on the red fill in the red glow, the others in dim brackets, one that can't be chosen greyed. True: chosen.
static bool art_button(const char *label, ImVec2 a, ImVec2 b, bool enabled, bool *hovered) {
    ImGui::PushID(label);
    ImGui::SetCursorScreenPos(a);
    ImGui::BeginDisabled(!enabled);
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));  // (the lit button shows the selection)
    bool clicked = ImGui::InvisibleButton("##b", ImVec2(b.x - a.x, b.y - a.y), ImGuiButtonFlags_EnableNav);
    ImGui::PopStyleColor();
    bool hot = enabled && (ImGui::IsItemFocused() || ImGui::IsItemHovered());
    ImGui::EndDisabled();
    ImGui::PopID();
    if (hovered) *hovered = hot;
    ImDrawList *dl = ImGui::GetWindowDrawList();
    float h = b.y - a.y;
    if (hot) {
        float m = h * 0.54f;  // (the glow's margin around a button: 54 of its 208 pixels, the button 100)
        art_slices(dl, ART_GLOW, ImVec2(a.x - m, a.y - m), ImVec2(b.x + m, b.y + m), IM_COL32_WHITE);
        art_slices(dl, ART_FILL, a, b, IM_COL32_WHITE);
        art_slices(dl, ART_LIT, a, b, IM_COL32_WHITE);
    } else {
        if (!enabled) art_slices(dl, ART_OFF, a, b, IM_COL32(255, 255, 255, 80));
        art_slices(dl, ART_FRAME, a, b, IM_COL32(255, 255, 255, enabled ? 255 : 140));
    }
    float em = h * 0.5f, sp = em * 0.06f, tw = art_text_w(label, em, sp);
    float x = (a.x + b.x - tw) * 0.5f, cy = (a.y + b.y - (g_art.cap_top - g_art.cap_bottom) * em / 32) * 0.5f;
    ImU32 col = !enabled ? IM_COL32(170, 150, 150, 150) : hot ? IM_COL32(255, 255, 255, 255) : IM_COL32(236, 222, 214, 255);
    art_text(dl, x, cy, em, IM_COL32(16, 0, 0, enabled ? 170 : 90), label, sp, true);
    art_text(dl, x, cy, em, col, label, sp, false);
    return clicked;
}

// ------------------------------------------------------------------ screen
static ImFont *g_font_title, *g_font_menu, *g_font_small;
enum Page { MAIN, SETTINGS, SETUP };  // SETTINGS: the in-game menu's tabs (runtime/ui/menu.mm)
static int g_refocus = MAIN;  // back on the main page: select the item of the page we came from (controllers)

// A big menu line: cyan + a marker when focused / hovered (keyboard, gamepad or mouse), grey when disabled
static bool g_menu_small;  // sub pages: buttons in the small font
bool menu_tabs_draw(float scale, ImFont *font, ImFont *font_big, bool in_game, void (*prelaunch)(float));  // menu.mm
bool menu_page_frame(float scale, ImFont *title_font, const char *title, bool can_close, ImVec2 *a, ImVec2 *size);  // menu.mm
bool menu_key_event(const SDL_Event *e, void (*emit)(ImGuiKey key, bool down, void *ctx), void *ctx);  // menu.mm
bool menu_uses_pad(void);  // menu.mm
extern "C" int input_pad_family(void);  // runtime/hle/input.c
void menu_tabs_focus(bool first_tab);
extern int g_tab_request_ext;
extern "C" void menu_apply_window_requests(void *sdl_window);
extern "C" int g_start_screen;  // runtime/hle/game.c: the start screen is up (no game loaded: don't read its memory)
static float g_menu_gap = 0.35f;  // space under each item, in line heights

// The first PLAY ever (settings.menu_tip_seen): a note on opening the Reprimed menu in game (it isn't obvious),
// OK starts the game. Returns true once OK is pressed. (LAS Recomp asked "authentic 16:9 or unlocked?" first; the
// Aspect ratio setting only matters on windows of another shape than 16:9, so that isn't asked.)
static bool g_tip_test;  // (LARECOMP_LAUNCHER_SHOT=<frame>:tip)
static bool g_update_test;  // (LARECOMP_LAUNCHER_SHOT=<frame>:update)
static bool menu_tip(float s) {
    bool go = false;
    ImVec2 ds = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(ds.x * 0.5f, ds.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(fminf(ds.x * 0.8f, 760 * s), 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(36 * s, 28 * s));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 16 * s);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, theme::panel);
    bool open = ImGui::BeginPopupModal("##menutip", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);
    if (open) {
        ImGui::SetWindowFontScale(1.25f);
        // both sticks pressed in first (Steam keeps the home button for its overlay), then the home button
        static const char *const home[] = {"Home button", "Xbox button", "PlayStation button"};  // (bind_label_family)
        static const char *const sticks[] = {"both sticks pressed in", "LS + RS pressed in", "L3 + R3"};
        ImGui::PushTextWrapPos(0);
        ImGui::TextUnformatted("Reprimed has its own menu: field of view, gyro aiming, resolution, controls and more.");
        ImGui::Spacing();
        int fam = bind_label_family() % 3;
        ImGui::Text("Open it in game with F1, or on a controller with %s (or the %s).", sticks[fam], home[fam]);
        ImGui::PopTextWrapPos();
        ImGui::Dummy(ImVec2(0, 14 * s));
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 180 * s) * 0.5f);
        ImGui::SetItemDefaultFocus();
        if (ImGui::Button("OK", ImVec2(180 * s, 44 * s)) || ImGui::IsKeyPressed(ImGuiKey_Enter) ||
            ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown)) {
            g_settings.menu_tip_seen = true;
            settings_save();
            ImGui::CloseCurrentPopup();
            go = true;
        }
        ImGui::EndPopup();
    }
    return go;
}

// The start screen's UPDATE item (issue #36, runtime/update.c): what's new, then Update now (installed here, then
// restarted) or, where this copy can't install it, the release page
static void update_popup(float s) {
    ImVec2 ds = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(ds.x * 0.5f, ds.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(fminf(ds.x * 0.85f, 900 * s), 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(36 * s, 28 * s));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 16 * s);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, theme::panel);
    bool open = ImGui::BeginPopupModal("##update", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);
    if (!open) return;
    UpdateInfo u;
    char msg[300];
    int st = update_state(&u, NULL, msg, sizeof msg);
    ImGui::SetWindowFontScale(1.15f);
    ImGui::PushFont(g_font_menu);
    ImGui::TextColored(theme::heading, "Reprimed %s", u.tag[0] == 'v' ? u.tag + 1 : u.tag);
    ImGui::PopFont();
    ImGui::PushTextWrapPos(0);
    if (u.name[0]) ImGui::TextUnformatted(u.name);
    ImGui::Spacing();
    if (st == UPD_FAILED) {
        ImGui::TextColored(theme::warn, "%s", msg);
        ImGui::TextDisabled("Reprimed is as it was. The release page has the download.");
    } else {
        for (int i = 0; i < u.nnews; i++) ImGui::BulletText("%s", u.news[i]);
        ImGui::Spacing();
        ImGui::TextDisabled(u.installs ? "Your game files, saves and settings stay. Reprimed restarts by itself."
                                       : "Download it from the release page (this copy can't update itself).");
    }
    ImGui::PopTextWrapPos();
    ImGui::Dummy(ImVec2(0, 14 * s));
    float bw = 260 * s, bh = 44 * s;
    if (st == UPD_AVAILABLE && u.installs) {
        ImGui::SetItemDefaultFocus();
        if (ImGui::Button("Update now", ImVec2(bw, bh))) update_install_start(), ImGui::CloseCurrentPopup();
        ImGui::SameLine();
    }
    if (ImGui::Button(u.installs && st != UPD_FAILED ? "Release notes" : "Open the release page", ImVec2(bw, bh)))
        SDL_OpenURL(u.page);
    ImGui::SameLine();
    if (ImGui::Button("Not now", ImVec2(bw * 0.7f, bh)) || ImGui::IsKeyPressed(ImGuiKey_Escape, false) ||
        ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false))
        ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
}

// Start-screen text: a soft drop shadow, then the text with a top-to-bottom colour gradient (top == bottom: flat)
static void text_fx(ImDrawList *dl, ImFont *font, float size, ImVec2 p, ImU32 top, ImU32 bottom, const char *t,
                    float shadow) {
    if (shadow > 0)
        for (float d : {shadow, shadow * 0.5f}) dl->AddText(font, size, ImVec2(p.x + d, p.y + d), IM_COL32(0, 6, 14, 130), t);
    int v0 = dl->VtxBuffer.Size;
    dl->AddText(font, size, p, top, t);
    if (top == bottom) return;
    float y0 = p.y + size * 0.2f, y1 = p.y + size * 0.85f;
    for (int i = v0; i < dl->VtxBuffer.Size; i++) {
        float f = (dl->VtxBuffer[i].pos.y - y0) / (y1 - y0);
        f = f < 0 ? 0 : f > 1 ? 1 : f;
        ImVec4 a = ImGui::ColorConvertU32ToFloat4(top), b = ImGui::ColorConvertU32ToFloat4(bottom);
        dl->VtxBuffer[i].col = ImGui::ColorConvertFloat4ToU32(ImVec4(a.x + (b.x - a.x) * f, a.y + (b.y - a.y) * f,
                                                                     a.z + (b.z - a.z) * f, a.w + (b.w - a.w) * f));
    }
}

// Text with extra space between the letters (the title's REMASTERED / REPRIMED), shadowed; returns its width
static float text_spaced(ImDrawList *dl, ImFont *font, float size, ImVec2 p, ImU32 col, const char *t, float spacing,
                         float shadow) {
    float x = p.x;
    for (const char *c = t; *c; c++) {
        char ch[2] = {*c, 0};
        if (shadow > 0) dl->AddText(font, size, ImVec2(x + shadow, p.y + shadow), IM_COL32(0, 6, 14, 150), ch);
        dl->AddText(font, size, ImVec2(x, p.y), col, ch);
        x += font->CalcTextSizeA(size, FLT_MAX, 0, ch).x + (c[1] ? spacing : 0);
    }
    return x - p.x;
}

// split .. split_end: that part of the label in its own colour (PLAY's choice: Vanilla in vanilla cream)
static bool menu_item(const char *label, bool enabled, bool *hovered = NULL, const char *split = NULL, ImU32 col2 = 0,
                      const char *split_end = NULL) {
    ImGui::PushFont(g_menu_small ? g_font_small : g_font_menu);
    ImGui::BeginDisabled(!enabled);
    ImVec2 at = ImGui::GetCursorScreenPos();
    // (the ID from the label's fixed part: PLAY's changes with the seed shown, and a new ID loses the selection)
    ImGui::PushID(label, split ? split : label + strlen(label));
    ImVec2 sz = ImGui::CalcTextSize(label);
    // (EnableNav: otherwise an InvisibleButton can't be reached with the d-pad / arrow keys - ImGui 1.91)
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));  // (the hover band shows the selection, no box)
    bool clicked = ImGui::InvisibleButton("##b", ImVec2(sz.x + 40, sz.y + 6), ImGuiButtonFlags_EnableNav);
    ImGui::PopStyleColor();
    bool hot = ImGui::IsItemFocused() || ImGui::IsItemHovered();
    ImGui::PopID();
    if (hovered) *hovered = hot;
    ImU32 col = !enabled ? IM_COL32(150, 165, 180, 140) : hot ? theme::u32(theme::accent) : IM_COL32(236, 244, 250, 255);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    if (hot && enabled) {  // a shadow band behind the item (like the version corner's), feathered, with a visor-cyan glow
        float x0 = ImGui::GetWindowPos().x, x1 = at.x + sz.x * 0.75f, x2 = at.x + sz.x + sz.y * 3.5f;
        float f = sz.y * 0.22f, y0 = at.y - f * 0.4f, y1 = y0 + f, y3 = at.y + sz.y + f * 0.2f, y2 = y3 - f;
        ImU32 c = IM_COL32(0, 8, 18, 160), g = theme::u32(theme::accent, 0.13f), n = IM_COL32(0, 8, 18, 0), ng = theme::u32(theme::accent, 0);
        for (int pass = 0; pass < 2; pass++) {  // dark band, then the glow over it
            ImU32 a = pass ? g : c, z = pass ? ng : n;
            dl->AddRectFilledMultiColor(ImVec2(x0, y1), ImVec2(x1, y2), a, a, a, a);
            dl->AddRectFilledMultiColor(ImVec2(x1, y1), ImVec2(x2, y2), a, z, z, a);
            dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), z, z, a, a);  // (feathered top / bottom)
            dl->AddRectFilledMultiColor(ImVec2(x1, y0), ImVec2(x2, y1), z, z, z, a);
            dl->AddRectFilledMultiColor(ImVec2(x0, y2), ImVec2(x1, y3), a, a, z, z);
            dl->AddRectFilledMultiColor(ImVec2(x1, y2), ImVec2(x2, y3), a, z, z, z);
        }
        // the HUD's chevron left of the item
        float cx = at.x - sz.y * 0.42f, cy = at.y + sz.y * 0.52f, ch = sz.y * 0.17f;
        dl->AddTriangleFilled(ImVec2(cx - ch * 0.8f, cy - ch), ImVec2(cx + ch * 0.6f, cy), ImVec2(cx - ch * 0.8f, cy + ch),
                              theme::u32(theme::accent));
    }
    ImU32 col_b = hot && enabled ? IM_COL32(150, 235, 255, 255) : col;
    if (split && enabled) {
        std::string head(label, split - label);
        text_fx(dl, ImGui::GetFont(), ImGui::GetFontSize(), at, col, col_b, head.c_str(), sz.y * 0.05f);
        std::string mid = split_end ? std::string(split, split_end - split) : std::string(split);
        ImVec2 p2(at.x + ImGui::CalcTextSize(label, split).x, at.y);
        text_fx(dl, ImGui::GetFont(), ImGui::GetFontSize(), p2, col2, col2, mid.c_str(), sz.y * 0.05f);
        if (split_end)
            text_fx(dl, ImGui::GetFont(), ImGui::GetFontSize(), ImVec2(at.x + ImGui::CalcTextSize(label, split_end).x, at.y),
                    col, col, split_end, sz.y * 0.05f);
    } else
        text_fx(dl, ImGui::GetFont(), ImGui::GetFontSize(), at, col, col_b, label, enabled ? sz.y * 0.05f : 0);
    if (g_menu_gap >= 0) ImGui::Dummy(ImVec2(0, sz.y * g_menu_gap));  // line spacing
    else ImGui::SetCursorPosY(ImGui::GetCursorPosY() + sz.y * g_menu_gap);  // (tighter than the font's line height)
    ImGui::EndDisabled();
    ImGui::PopFont();
    return clicked;
}

// Controllers, as in the in-game menu (runtime/ui/menu.mm): read straight from SDL; A confirms, B goes back (the face
// buttons as the Face buttons setting has them: bind_face_label); d-pad / left stick move.
// (ImGui's own SDL gamepad handling is switched off: it used the Xbox layout and, per the user, didn't work on the
// start screen.)
static ImGuiKey launcher_pad_key(SDL_JoystickID which, Uint8 b) {
    switch (bind_face_label(which, b)) {
    case BIND_A: return ImGuiKey_GamepadFaceDown;   // activate
    case BIND_B: return ImGuiKey_GamepadFaceRight;  // back
    case BIND_X: return ImGuiKey_GamepadFaceUp;
    case BIND_Y: return ImGuiKey_GamepadR3;  // (not FaceLeft: ImGui's window-switching key - menu.mm key_from_pad)
    default: break;
    }
    switch (b) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return ImGuiKey_GamepadDpadUp;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return ImGuiKey_GamepadDpadDown;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return ImGuiKey_GamepadDpadLeft;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return ImGuiKey_GamepadDpadRight;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return ImGuiKey_GamepadL1;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return ImGuiKey_GamepadR1;
    case SDL_GAMEPAD_BUTTON_START: return ImGuiKey_GamepadStart;
    case SDL_GAMEPAD_BUTTON_BACK: return ImGuiKey_GamepadBack;
    default: return ImGuiKey_None;
    }
}

static void launcher_pad_open_all(void) {
    int n = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    for (int i = 0; ids && i < n; i++) SDL_OpenGamepad(ids[i]);
    SDL_free(ids);
}

// true when the event was a controller event (handled here)
static bool launcher_pad_event(const SDL_Event &e) {
    ImGuiIO &io = ImGui::GetIO();
    switch (e.type) {
    case SDL_EVENT_GAMEPAD_ADDED:
        SDL_OpenGamepad(e.gdevice.which);
        io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
        return true;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN: case SDL_EVENT_GAMEPAD_BUTTON_UP: {
        ImGuiKey k = launcher_pad_key(e.gbutton.which, e.gbutton.button);
        if (k != ImGuiKey_None) io.AddKeyEvent(k, e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN);
        return true;
    }
    case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
        float v = e.gaxis.value / 32767.0f;
        // the left stick also works as the d-pad (ImGui moves between items with the d-pad only; the stick scrolls):
        // pressed past half way, released under 0.3
        if (e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) {
            static bool held[4];  // left, right, up, down
            bool x = e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX;
            int neg = x ? 0 : 2, pos = neg + 1;
            const ImGuiKey keys[4] = {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadDpadUp,
                                      ImGuiKey_GamepadDpadDown};
            for (int i : {neg, pos}) {
                float m = i == neg ? -v : v;
                bool now = held[i] ? m > 0.3f : m > 0.5f;
                if (now != held[i]) { held[i] = now; io.AddKeyEvent(keys[i], now); }
            }
        }
        if (e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX) {
            io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickLeft, v < -0.3f, v < -0.3f ? -v : 0);
            io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickRight, v > 0.3f, v > 0.3f ? v : 0);
        } else if (e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) {
            io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickUp, v < -0.3f, v < -0.3f ? -v : 0);
            io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickDown, v > 0.3f, v > 0.3f ? v : 0);
        }
        return true;
    }
    default: return false;
    }
}

// Returns when PLAY is chosen; QUIT exits.
// Settings' first tab, on the start screen only: the extracted game files (size, delete) and the user's own Switch
// fonts (import / back to the substitute)
// Open a folder in Finder / Explorer (relative paths are in the data root, the working directory)
static void reveal_folder(const std::string &dir) {
    std::string path = dir;
    bool abs = !path.empty() && (path[0] == '/' || path[0] == '\\' || (path.size() > 1 && path[1] == ':'));
    if (!abs) path = std::string(rt_data_root()) + "/" + path;
    std::string url = "file://";
    if (path[0] != '/') url += "/";  // (Windows: file:///C:/...)
    for (char ch : path) {
        if (ch == '\\') ch = '/';
        if (ch == ' ') url += "%20";
        else if (ch == '%') url += "%25";
        else if (ch == '#') url += "%23";
        else url += ch;
    }
    SDL_OpenURL(url.c_str());
}

static bool g_files_deleted;  // set here: the start screen goes back to setting the game files up
// Prelaunch, "Saves": where Reprimed's save is, and a save imported from a Switch emulator or a folder
// (runtime/saveimport.c) - the current one moved aside as a backup, listed with the others to go back to.
// LARECOMP_LAUNCHER_SHOT=<frame>:askimport (test): the list; :askimport<n> the question for its n-th; :import<n> that
// one imported, as if Import was chosen.
static std::string g_save_pick;  // (the folder dialog's pick, on any thread: under g_lock)
static void picked_save_folder(const char *path) {
    pthread_mutex_lock(&g_lock);
    g_save_pick = path;
    pthread_mutex_unlock(&g_lock);
}

static std::string when(long long t) {  // "Feb 6, 2026, 23:00"
    time_t tt = (time_t)t;
    struct tm *tm = localtime(&tt);
    char b[64];
    if (!tm || !strftime(b, sizeof b, "%b %d, %Y, %H:%M", tm)) return "?";
    if (b[4] == '0') memmove(b + 4, b + 5, strlen(b + 5) + 1);  // (Feb 6, not Feb 06)
    return b;
}

static std::string save_label(const FoundSave &s) {  // "Eden (joe) - Feb 6, 2026, 23:00 - 266 KB"
    std::string l = !strcmp(s.from, "Backup") ? "Your save before an import" : s.from;
    if (s.user[0]) l += std::string(" (") + s.user + ")";
    char sz[32];
    snprintf(sz, sizeof sz, "%.0f KB", s.bytes / 1024.0 < 1 ? 1 : s.bytes / 1024.0);
    return l + " - " + when(s.mtime) + " - " + sz;
}

static bool own_save(void) {  // (Reprimed has a save: what an import moves aside)
    std::string d = std::string(saves_dir()) + "/save_0";
    DIR *dir = opendir(d.c_str());
    bool any = false;
    struct dirent *e;
    while (dir && !any && (e = readdir(dir))) any = e->d_name[0] != '.';
    if (dir) closedir(dir);
    return any;
}

// Prelaunch, "Saves": the rows, and the windows they open (after the rows: a popup belongs to where it's opened)
static struct {
    FoundSave found[24], chosen;
    int nfound;
    std::string result;
    bool result_failed, list, ask, has_own;
} g_imp;
static void import_chosen(void) {
    char backup[1200], msg[600];
    bool ok = saves_import(&g_imp.chosen, backup, sizeof backup, msg, sizeof msg);
    g_imp.result = msg, g_imp.result_failed = !ok;
    if (ok && backup[0]) {
        const char *base = strrchr(backup, '/');
        g_imp.result += std::string(" The save you had is kept (") + (base ? base + 1 : backup) +
                        "): Import a save lists it as \"Your save before an import\".";
    }
}
static void saves_rows(void) {
    static const char *shot = getenv("LARECOMP_LAUNCHER_SHOT") ? strchr(getenv("LARECOMP_LAUNCHER_SHOT"), ':') : NULL;
    static bool shot_list = shot && !strcmp(shot, ":askimport");
    static int shot_ask = shot && !strncmp(shot, ":askimport", 10) && shot[10] ? atoi(shot + 10) + 1 : 0;
    static int shot_import = shot && !strncmp(shot, ":import", 7) ? atoi(shot + 7) + 1 : 0;
    if (opt_action("Show save folder", "", (std::string("Reprimed's save is in ") + saves_dir()).c_str())) {
        mkdir(saves_dir(), 0755);
        reveal_folder(saves_dir());
    }
    std::string d = "Brings in a Metroid Prime Remastered save from an emulator on this computer, or from a folder you choose (a "
                    "save backup from a Switch, such as JKSV's). Asks before it replaces yours, and keeps the one you had.";
    if (!g_imp.result.empty()) d = g_imp.result + "\n\n" + d;
    if (opt_action("Import a save", g_imp.result.empty() ? "" : g_imp.result_failed ? "Failed" : "Imported", d.c_str()) ||
        shot_list || shot_ask || shot_import) {
        g_imp.nfound = saves_find(g_imp.found, 24);
        if (shot_ask || shot_import) {  // (test: the n-th found)
            int k = (shot_ask ? shot_ask : shot_import) - 1;
            if (k < g_imp.nfound) {
                g_imp.chosen = g_imp.found[k], g_imp.has_own = own_save();
                if (shot_import) import_chosen();
                else g_imp.ask = true;
            }
        } else {
            g_imp.list = true;
        }
        shot_list = false, shot_ask = shot_import = 0;
    }
    // a folder picked (Choose a folder): its save, then the question
    pthread_mutex_lock(&g_lock);
    std::string pick = g_save_pick;
    g_save_pick.clear();
    pthread_mutex_unlock(&g_lock);
    if (!pick.empty()) {
        if (saves_from_folder(pick.c_str(), &g_imp.chosen)) g_imp.ask = true, g_imp.has_own = own_save();
        else g_imp.result = "No Metroid Prime Remastered save in " + pick + " (its save.bin).", g_imp.result_failed = true;
    }
}
static void saves_popups(float sc) {
    if (g_imp.list) ImGui::OpenPopup("##importsave"), g_imp.list = false;
    ImVec2 vs = ImGui::GetMainViewport()->Size;
    ImGui::SetNextWindowSizeConstraints(ImVec2(fminf(760 * sc, vs.x * 0.9f), 0), ImVec2(vs.x * 0.9f, vs.y * 0.85f));
    if (ImGui::BeginPopupModal("##importsave", NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar)) {
        ImGui::PushFont(g_font_menu);
        ImGui::TextColored(theme::heading, "Import a save");
        ImGui::PopFont();
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + fminf(760 * sc, vs.x * 0.85f));
        if (!g_imp.nfound)
            ImGui::TextDisabled("No Metroid Prime Remastered saves found in Ryujinx, yuzu, suyu, Sudachi, Citron, Eden or "
                                "torzu.");
        else
            ImGui::TextDisabled("Metroid Prime Remastered saves found on this computer, latest first:");
        ImGui::Spacing();
        for (int i = 0; i < g_imp.nfound; i++) {
            ImGui::PushID(i);
            if (ImGui::Selectable(save_label(g_imp.found[i]).c_str())) {
                g_imp.chosen = g_imp.found[i], g_imp.ask = true, g_imp.has_own = own_save();
                ImGui::CloseCurrentPopup();
            }
            if (i == 0) ImGui::SetItemDefaultFocus();
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused()) ImGui::SetItemTooltip("%s", g_imp.found[i].dir);
            ImGui::PopID();
        }
        ImGui::Spacing();
        ImGui::TextDisabled("From a Switch (a save backup, such as JKSV's) or a portable emulator: choose its folder.");
        ImGui::PopTextWrapPos();
        ImGui::Spacing();
        if (ImGui::Button("Choose a folder...", ImVec2(260 * sc, 0))) {
            file_pick(g_launcher_win, "Choose your save's folder", NULL, NULL, picked_save_folder);
            ImGui::CloseCurrentPopup();
        }
        if (!g_imp.nfound) ImGui::SetItemDefaultFocus();
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(220 * sc, 0)) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
            ImGui::IsKeyPressed(ImGuiKey_Escape, false))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    if (g_imp.ask) ImGui::OpenPopup("##importask"), g_imp.ask = false;
    if (ImGui::BeginPopupModal("##importask", NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar)) {
        ImGui::PushFont(g_font_menu);
        ImGui::TextColored(theme::warn, "Import this save?");
        ImGui::PopFont();
        ImGui::Text("%s", save_label(g_imp.chosen).c_str());
        ImGui::TextDisabled("%s", g_imp.chosen.dir);
        ImGui::Spacing();
        if (g_imp.has_own) {
            ImGui::Text("It replaces Reprimed's save - every slot in it.");
            ImGui::TextDisabled("Yours is kept: moved aside, and listed under Import a save to go back to.");
        } else {
            ImGui::Text("Reprimed has no save yet: this becomes it.");
        }
        ImGui::Spacing();
        if (ImGui::Button("Import", ImVec2(220 * sc, 0))) {
            import_chosen();
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(220 * sc, 0)) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
            ImGui::IsKeyPressed(ImGuiKey_Escape, false))
            ImGui::CloseCurrentPopup();
        ImGui::SetItemDefaultFocus();  // (Cancel, the button just drawn)
        ImGui::EndPopup();
    }
}

// The start screen's line about save sync, above the game files' (NULL: it's off). In words the game's font has.
static const char *save_sync_line(bool *warn) {
    RecompSavesStatus ss;
    recomp_saves_status(&ss);
    *warn = ss.phase == RECOMP_SAVES_CONFLICT || ss.phase == RECOMP_SAVES_FAILED;
    switch (ss.phase) {
    case RECOMP_SAVES_CHECKING: return "Save sync \xc2\xb7 asking the server";
    case RECOMP_SAVES_SYNCED: return "Save sync \xc2\xb7 up to date";
    case RECOMP_SAVES_UPLOADING: return "Save sync \xc2\xb7 uploading";
    case RECOMP_SAVES_DOWNLOADING: return "Save sync \xc2\xb7 downloading";
    case RECOMP_SAVES_CONFLICT: return "Save sync \xc2\xb7 two saves \xc2\xb7 choose one in Settings";
    case RECOMP_SAVES_OFFLINE: return "Save sync \xc2\xb7 server not reachable";
    case RECOMP_SAVES_FAILED: return "Save sync failed \xc2\xb7 see Settings";
    default: return NULL;
    }
}

// Prelaunch "Save sync" (runtime/save_sync.c), while it's on: where the save stands with the save server; when this
// device and another both changed it, the two saves and the two answers, each asked again in a popup (as Import's)
static bool g_sync_keep, g_sync_ask;  // the popup's question: keep this device's save (else use the server's); asked now
static void save_sync_rows(const RecompSavesStatus &ss) {
    bool conflict = ss.phase == RECOMP_SAVES_CONFLICT, trouble = ss.phase == RECOMP_SAVES_OFFLINE || ss.phase == RECOMP_SAVES_FAILED;
    static const char *const states[] = {"Off", "Asking", "Up to date", "Uploading", "Downloading", "Two saves", "Not reachable", "Failed"};
    opt_action("Save server", ss.phase >= 0 && ss.phase < 8 ? states[ss.phase] : "?", ss.text);
    if (trouble && opt_action("Try again", "", "Asks the save server again now.")) recomp_saves_retry();
    if (!conflict) return;
    char server[200];
    snprintf(server, sizeof server, "%s, %s", ss.server_device[0] ? ss.server_device : "Another device", ss.server_when);
    opt_action("This device", ss.local_when[0] ? ss.local_when : "Unknown", "This device's save, and when it last changed.");
    opt_action("Server", server, (std::string("The newest save on the save server: the device that saved it, and when.") +
                                  (ss.server_note[0] ? std::string("\n\n") + ss.server_note : "")).c_str());
    if (opt_action("Keep this device's save", "", "This device's save goes up to the save server; the other devices get it at their "
                                                  "next start. Asks first."))
        g_sync_keep = g_sync_ask = true;
    if (opt_action("Use the server's save", "", "The server's save replaces this device's, which is backed up first. Asks first."))
        g_sync_keep = false, g_sync_ask = true;
}
static void save_sync_popup(float sc, const RecompSavesStatus &ss) {
    bool conflict = ss.phase == RECOMP_SAVES_CONFLICT, &keep = g_sync_keep;
    if (g_sync_ask) ImGui::OpenPopup("##syncask"), g_sync_ask = false;
    if (ImGui::BeginPopupModal("##syncask", NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar)) {
        if (!conflict) ImGui::CloseCurrentPopup();  // (no longer a question)
        ImGui::PushFont(g_font_menu);
        ImGui::TextColored(theme::warn, keep ? "Keep this device's save?" : "Use the server's save?");
        ImGui::PopFont();
        if (keep) {
            ImGui::Text("This device's save goes up to the save server; the other devices get it at their next start.");
            ImGui::TextDisabled("The server keeps the other save in its history.");
        } else {
            ImGui::Text("The server's save (from %s) replaces this device's%s.",
                        ss.server_device[0] ? ss.server_device : "another device",
                        ss.booted ? " when the game next starts" : "");
            ImGui::TextDisabled("This device's save is backed up first: save-sync/backups in Reprimed's folder.");
        }
        ImGui::Spacing();
        if (ImGui::Button(keep ? "Keep it" : "Use it", ImVec2(220 * sc, 0))) {
            if (keep) recomp_saves_keep_local();
            else recomp_saves_use_server();
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(220 * sc, 0)) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
            ImGui::IsKeyPressed(ImGuiKey_Escape, false))
            ImGui::CloseCurrentPopup();
        ImGui::SetItemDefaultFocus();  // (Cancel, the button just drawn)
        ImGui::EndPopup();
    }
}

static void prelaunch_tab(float sc) {
    static double gb = -1;
    if (gb < 0) gb = rt_game_files_size(g_root.c_str()) / 1e9;
    bool ask_delete = false;
    char v[64], d[900];
    opt_begin("##prelaunch", ImGui::GetFontSize() / 34);  // (as the other tabs)
    opt_section("Game files");
#ifdef _WIN32
    static const char *const show = "Show in Explorer";
#elif defined(__linux__)
    static const char *const show = "Open folder";
#else
    static const char *const show = "Show in Finder";
#endif
    if (opt_action(show, "", "Opens the folder with Reprimed's copy of the game files.")) reveal_folder(g_root);
    snprintf(v, sizeof v, "%.1f GB", gb);
    if (opt_action("Delete game files", v, "Frees the space Reprimed's copy of the game files takes. Asks first.\n\nSaves and "
                                           "settings are kept, and your own game files aren't touched."))
        ask_delete = true;
#ifndef __ANDROID__
    if (opt_toggle("Use all processor cores to set up", &g_settings.setup_all_cores, true,
                   "Setup finishes sooner.\n\nTurn it off if setup fails, or your PC freezes or restarts during it."))
        settings_save();
#endif
    opt_section("Saves");
    saves_rows();
    RecompSavesStatus ss;
    recomp_saves_status(&ss);
    if (ss.phase != RECOMP_SAVES_OFF) {
        opt_section("Save sync");
        save_sync_rows(ss);
    }
    opt_section("Updates");  // (runtime/update.c)
    {
        UpdateInfo u;
        char msg[300];
        int st = update_state(&u, NULL, msg, sizeof msg);
        if (opt_toggle("Check for updates at start", &g_settings.check_updates, true,
                       "Asks GitHub for the latest release when Reprimed starts; nothing else is sent.")) {
            settings_save();
            if (g_settings.check_updates) update_check_start(false);
        }
        bool working = st == UPD_CHECKING || st == UPD_DOWNLOADING || st == UPD_INSTALLING;
        std::string tag = tag_label(u.tag);
        snprintf(v, sizeof v, "%s", st == UPD_CHECKING ? "Checking..." : working ? "Working..." : st == UPD_AVAILABLE ? (tag + " is out").c_str()
                                    : st == UPD_FAILED ? "Failed" : st == UPD_NONE && u.tag[0] ? "Up to date" : "");
        snprintf(d, sizeof d, "Asks GitHub for the latest release now.%s%s", st == UPD_FAILED ? "\n\n" : "", st == UPD_FAILED ? msg : "");
        if (working) opt_disable_next();
        if (opt_action("Check now", v, d)) update_check_start(true);
        if (st == UPD_AVAILABLE) {
            snprintf(d, sizeof d, "%s is out: %s", tag.c_str(), u.name);
            if (opt_action(u.installs ? "Update now" : "Open the download page", tag.c_str(), d)) {
                if (u.installs) update_install_start();
                else SDL_OpenURL(u.page);
            }
        }
    }
    opt_section("Links");
    if (opt_action("Discord", "", "Opens the project's Discord server in your browser: chat and news.\n\nBug reports go on GitHub: "
                                  "the Report bugs tab.")) {
        fprintf(stderr, "[launcher] opening the Discord invite\n");
        SDL_OpenURL(DISCORD_INVITE);
    }
    if (opt_action("Support this project", "", "Opens the project's support page (Buy Me a Coffee) in your browser.")) {
        fprintf(stderr, "[launcher] opening the support page\n");
        SDL_OpenURL(SUPPORT_URL);
    }
    opt_section("About");
    opt_action("Reprimed", tag_label(LARECOMP_VERSION).c_str(),
               "Metroid Prime Remastered, running natively on this computer.\n\nBuilt from your own copy of the game (Nintendo "
               "Switch, v1.0.0); nothing of the game is included.");
    opt_end();

    // the questions, over the page
    saves_popups(sc);
    if (ss.phase != RECOMP_SAVES_OFF) save_sync_popup(sc, ss);
    static bool shot_del = getenv("LARECOMP_LAUNCHER_SHOT") && strstr(getenv("LARECOMP_LAUNCHER_SHOT"), ":askdelete");
    if (ask_delete || shot_del) ImGui::OpenPopup("##delfiles"), shot_del = false;  // (test: :askdelete)
    if (ImGui::BeginPopupModal("##delfiles", NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar)) {
        ImGui::PushFont(g_font_menu);
        ImGui::TextColored(theme::warn, "Are you sure?");
        ImGui::PopFont();
        ImGui::Text("This deletes Reprimed's copy of the game files (%.1f GB).", gb);
        ImGui::TextDisabled("Saves and settings are kept. Your own game files aren't touched.");
        if (rt_dev_mode()) {  // (a source checkout: the files are the project's own extracted/)
            bool abs = !g_root.empty() && (g_root[0] == '/' || (g_root.size() > 1 && g_root[1] == ':'));
            std::string where = abs ? g_root : std::string(rt_data_root()) + "/" + g_root;
            ImGui::TextColored(ImVec4(1, 0.5f, 0.4f, 1), "Dev checkout: this is %s", where.c_str());
        }
        ImGui::Spacing();
        if (ImGui::Button("Delete", ImVec2(220 * sc, 0))) {
            bool ok = rt_remove_game_files(g_root.c_str());  // (runtime/paths.c: only what the extraction made)
            set_job(ok ? "Game files deleted." : "Could not delete the game files (not in Reprimed's data folder?).", !ok);
            g_files_deleted = true, gb = -1;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(220 * sc, 0)) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
            ImGui::IsKeyPressed(ImGuiKey_Escape, false))
            ImGui::CloseCurrentPopup();
        ImGui::SetItemDefaultFocus();  // (Cancel, the button just drawn)
        ImGui::EndPopup();
    }
}

// ------------------------------------------------------------------ Samus' costume
// Beside the logo: Samus in the costume she'll wear, its name between two arrows, its game under it
// (runtime/costumes.c). The arrows, L1 / R1 (Q / E) and the mouse wheel go through them; the last one is "Add a game".
// Up from the buttons selects it: left / right then step, A opens Settings > Costumes.
struct PickPlace { float cx, w, top, bottom, k; };  // the column: its middle and width, and what 1080 lines would be
static struct {
    int cur, from, dir;   // shown now, the one before it and which way it went
    double moved, step;   // when (moved 0: not yet)
    bool focused, dirty, away;  // selected; a choice not saved yet; Settings > Costumes was opened from here
    ImGuiID row;          // the button the cursor was on
} g_pick = {-1, -1, 0, -1, 0, false, false, false, 0};

static int pick_count(void) { return costumes_count() + (costumes_can_add() ? 1 : 0); }
static bool pick_there(void) { return pick_count() > 1; }  // (Android without any costume: nothing to pick)

static void pick_save(void) {
    if (g_pick.dirty) g_pick.dirty = false, settings_save();
}

static void pick_step(int by) {
    int n = pick_count(), to = (g_pick.cur + by + n) % n;
    if (to == g_pick.cur) return;
    g_pick.from = g_pick.cur, g_pick.cur = to, g_pick.dir = by, g_pick.moved = g_pick.step = ImGui::GetTime();
    Costume c;
    if (costumes_info(to, &c) && strcmp(g_settings.costume, c.id)) {  // ("Add a game" leaves her as she is)
        snprintf(g_settings.costume, sizeof g_settings.costume, "%s", c.id);
        g_pick.dirty = true;
    }
}

// Light fading out to nothing from the middle
static void pick_light(ImDrawList *dl, ImVec2 c, float rx, float ry, ImU32 in, ImU32 out) {
    const int n = 48;
    ImVec2 uv = ImGui::GetFontTexUvWhitePixel();
    dl->PrimReserve(n * 3, n + 1);
    ImDrawIdx at = (ImDrawIdx)dl->_VtxCurrentIdx;
    dl->PrimWriteVtx(c, uv, in);
    for (int i = 0; i < n; i++) {
        float a = i * 2 * IM_PI / n;
        dl->PrimWriteVtx(ImVec2(c.x + cosf(a) * rx, c.y + sinf(a) * ry), uv, out);
    }
    for (int i = 0; i < n; i++)
        dl->PrimWriteIdx(at), dl->PrimWriteIdx((ImDrawIdx)(at + 1 + i)),
            dl->PrimWriteIdx((ImDrawIdx)(at + 1 + (i + 1) % n));
}

// A line of the picker's in the game's font (without its art: ours), centered on cx, no wider than `room`
static float pick_text(ImDrawList *dl, float cx, float cap_y, float em, float room, ImU32 col, const char *t) {
    float al = (col >> IM_COL32_A_SHIFT & 255) / 255.0f;
    if (g_title) {
        float w = art_text_w(t, em, 0), fit = w > room ? room / w : 1;
        float cap = (g_art.cap_top - g_art.cap_bottom) / 32, y = cap_y + em * cap * (1 - fit) * 0.5f;
        art_text(dl, cx - w * fit * 0.5f, y, em * fit, IM_COL32(0, 0, 0, (int)(200 * al)), t, 0, true);
        art_text(dl, cx - w * fit * 0.5f, y, em * fit, col, t, 0, false);
        return w * fit;
    }
    ImFont *f = g_font_small;
    float px = em * 1.15f, w = f->CalcTextSizeA(px, FLT_MAX, 0, t).x, fit = w > room ? room / w : 1;
    ImVec2 p(cx - w * fit * 0.5f, cap_y - px * 0.18f);
    dl->AddText(f, px * fit, ImVec2(p.x + 1.5f, p.y + 1.5f), IM_COL32(0, 6, 14, (int)(200 * al)), t);
    dl->AddText(f, px * fit, p, col, t);
    return w * fit;
}

// What one of them is, its picture at an offset (sliding in or out)
static void pick_draw(ImDrawList *dl, const PickPlace &pl, int i, float dx, float alpha) {
    if (alpha <= 0.01f) return;
    Costume c;
    ImVec2 a(pl.cx - pl.w * 0.5f + dx, pl.top), b(pl.cx + pl.w * 0.5f + dx, pl.bottom);
    if (costumes_info(i, &c)) costume_picture(c, dl, a, b, alpha);
    else costume_disc(dl, ImVec2((a.x + b.x) * 0.5f, a.y + (b.y - a.y) * 0.54f), pl.w * 0.33f, alpha);
}

// The whole of it; busy: a panel in front has the input. True: open Settings > Costumes.
static bool costume_picker(const PickPlace &pl, bool enabled) {
    ImGuiIO &io = ImGui::GetIO();
    ImDrawList *dl = ImGui::GetWindowDrawList();
    double now = ImGui::GetTime();
    int n = pick_count(), chosen = costumes_index(g_settings.costume);
    if (g_pick.cur < 0) g_pick.cur = chosen < 0 ? 0 : chosen;
    if (g_pick.cur >= n) g_pick.cur = n - 1;
    static int count;  // (a costume was added or its folder removed: on the chosen one again)
    if (count && count != costumes_count() && g_pick.cur < costumes_count())
        g_pick.cur = chosen < 0 ? 0 : chosen, g_pick.moved = -1;
    count = costumes_count();

    bool open = false;
    bool popup = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId);
    if (enabled && !popup) {
        if (ImGui::IsKeyPressed(ImGuiKey_GamepadL1) || ImGui::IsKeyPressed(ImGuiKey_Q)) pick_step(-1);
        if (ImGui::IsKeyPressed(ImGuiKey_GamepadR1) || ImGui::IsKeyPressed(ImGuiKey_E)) pick_step(1);
    }
    // the plate with the name, and under it the game; the arrows at its ends
    float ph = 62 * pl.k, py = pl.bottom + 4 * pl.k, aw = 58 * pl.k;
    ImVec2 pa(pl.cx - pl.w * 0.5f + aw, py), pb(pl.cx + pl.w * 0.5f - aw, py + ph);
    ImGui::BeginDisabled(!enabled);
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));
    bool hot[2];
    for (int side = 0; side < 2; side++) {
        ImGui::SetCursorScreenPos(ImVec2(side ? pb.x : pa.x - aw, pa.y - 6 * pl.k));
        ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
        if (ImGui::InvisibleButton(side ? "##next costume" : "##costume before", ImVec2(aw, ph + 12 * pl.k)))
            pick_step(side ? 1 : -1);
        ImGui::PopItemFlag();
        hot[side] = ImGui::IsItemHovered();
    }
    // Samus and the plate are one button. Up from the buttons gets there by hand, so that left and right along them
    // don't end up here
    ImGui::SetCursorScreenPos(ImVec2(pa.x, pl.top));
    ImGui::PushItemFlag(ImGuiItemFlags_NoNav, !g_pick.focused);
    bool clicked = ImGui::InvisibleButton("##costume", ImVec2(pb.x - pa.x, pb.y - pl.top), ImGuiButtonFlags_EnableNav);
    ImGui::PopItemFlag();
    ImGuiID id = ImGui::GetItemID();
    bool hov = ImGui::IsItemHovered();
    if (clicked) open = true;
    if (g_pick.away && enabled) {  // (back from there)
        g_pick.away = false, g_pick.focused = true;
        g_pick.cur = chosen < 0 ? 0 : chosen, g_pick.moved = -1;
        ImGui::SetFocusID(id, ImGui::GetCurrentWindow());
    }
    const ImGuiKey up[] = {ImGuiKey_GamepadDpadUp, ImGuiKey_UpArrow},
                   down[] = {ImGuiKey_GamepadDpadDown, ImGuiKey_DownArrow},
                   left[] = {ImGuiKey_GamepadDpadLeft, ImGuiKey_LeftArrow},
                   right[] = {ImGuiKey_GamepadDpadRight, ImGuiKey_RightArrow};
    auto pressed = [](const ImGuiKey (&k)[2]) { return ImGui::IsKeyPressed(k[0]) || ImGui::IsKeyPressed(k[1]); };
    auto own = [&](const ImGuiKey(&k)[2], ImGuiID who) {
        ImGui::SetKeyOwner(k[0], who), ImGui::SetKeyOwner(k[1], who);
    };
    ImGuiContext &g = *ImGui::GetCurrentContext();
    bool here = g_pick.focused;
    if (enabled && !popup) {
        if (g_pick.focused) {
            if (g.NavId != id && g.NavId) g_pick.focused = false;  // (the mouse took the cursor elsewhere)
            if (pressed(left)) pick_step(-1);
            if (pressed(right)) pick_step(1);
            own(left, id), own(right, id), own(up, id), own(down, id);
            // (without the title art the buttons are a list at the left: Up and Down go there too)
            if (pressed(down) || (!g_title && pressed(up)) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
                ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
                g_pick.focused = false;
                if (g_pick.row) ImGui::SetFocusID(g_pick.row, ImGui::GetCurrentWindow());
                ImGui::SetNavCursorVisible(true);
            }
        } else if (g.NavId && g.NavId != id && g.NavWindow == ImGui::GetCurrentWindow()) {
            g_pick.row = g.NavId;
            const ImGuiKey(&go)[2] = g_title ? up : right;
            own(go, id);
            if (pressed(go)) {
                g_pick.focused = true;
                ImGui::SetFocusID(id, ImGui::GetCurrentWindow());
                ImGui::SetNavCursorVisible(true);
            }
        }
        if (io.MouseWheel != 0 && (hov || hot[0] || hot[1])) pick_step(io.MouseWheel > 0 ? -1 : 1);
    }
    ImGui::PopStyleColor();
    ImGui::EndDisabled();
    if (g_pick.dirty && now - g_pick.step > 0.8) pick_save();

    // her, in a red light; the one before slides out
    bool lit = here || hov;
    float t = g_pick.moved < 0 ? 1 : (float)((now - g_pick.moved) / 0.26), h = pl.bottom - pl.top;
    if (t >= 1) t = 1, g_pick.moved = -1;
    float e = 1 - (1 - t) * (1 - t) * (1 - t), far = pl.w * 0.30f;
    ImVec2 mid(pl.cx, pl.top + h * 0.52f);
    pick_light(dl, mid, pl.w * 0.72f, h * 0.60f, IM_COL32(150, 26, 6, lit ? 150 : 105), IM_COL32(150, 26, 6, 0));
    pick_light(dl, ImVec2(pl.cx, pl.top + h * 0.34f), pl.w * 0.34f, h * 0.30f, IM_COL32(255, 96, 44, lit ? 96 : 66),
               IM_COL32(255, 96, 44, 0));
    if (t < 1) pick_draw(dl, pl, g_pick.from, -g_pick.dir * far * e, 1 - e);
    pick_draw(dl, pl, g_pick.cur, g_pick.dir * far * (1 - e), e);
    Costume c;
    for (int by : {1, n - 1})  // (the ones beside it: read now, so they're there when they slide in)
        if (costumes_info((g_pick.cur + by) % n, &c)) costume_picture(c, dl, mid, mid, 0);

    // the plate
    bool add = !costumes_info(g_pick.cur, &c);
    const char *name = add ? "Add a game" : c.name, *game = add ? "Costumes from your own copies" : c.game;
    if (g_title) {
        if (lit) {
            float m = ph * 0.54f;
            art_slices(dl, ART_GLOW, ImVec2(pa.x - m, pa.y - m), ImVec2(pb.x + m, pb.y + m), IM_COL32_WHITE);
            art_slices(dl, ART_FILL, pa, pb, IM_COL32_WHITE);
        } else
            dl->AddRectFilled(ImVec2(pa.x + ph * 0.1f, pa.y + ph * 0.1f), ImVec2(pb.x - ph * 0.1f, pb.y - ph * 0.1f),
                              IM_COL32(10, 1, 0, 130));
        art_slices(dl, lit ? ART_LIT : ART_FRAME, pa, pb, IM_COL32_WHITE);
    } else {
        theme::chamfer_fill(dl, pa, pb, ph * 0.26f, IM_COL32(4, 14, 24, 215));
        theme::chamfer_line(dl, pa, pb, ph * 0.26f, theme::u32(theme::accent, lit ? 1 : 0.5f),
                            (lit ? 2.2f : 1.4f) * pl.k);
    }
    float cap = g_title ? (g_art.cap_top - g_art.cap_bottom) / 32 : 0.72f, em = 33 * pl.k;
    ImU32 warm = g_title ? IM_COL32(255, 156, 120, 255) : theme::u32(theme::accent);
    pick_text(dl, pl.cx, (pa.y + pb.y - cap * em) * 0.5f, em, pb.x - pa.x - ph * 0.5f,
              lit ? IM_COL32_WHITE : IM_COL32(236, 222, 214, 255), name);
    bool pad = menu_uses_pad();
    for (int side = 0; side < 2; side++) {
        bool down_now = enabled && (side ? ImGui::IsKeyDown(ImGuiKey_GamepadR1) || ImGui::IsKeyDown(ImGuiKey_E)
                                         : ImGui::IsKeyDown(ImGuiKey_GamepadL1) || ImGui::IsKeyDown(ImGuiKey_Q));
        bool on = hot[side] || down_now;
        float s = side ? 1 : -1, x = side ? pb.x : pa.x, cy = (pa.y + pb.y) * 0.5f, r = (on ? 15 : 13) * pl.k;
        float nudge = here ? 3 * pl.k * (0.5f + 0.5f * sinf((float)now * 5)) : 0;
        float tip = x + s * (38 * pl.k + nudge);
        ImU32 col = on || here ? IM_COL32(255, 236, 222, 255) : warm;
        dl->AddTriangleFilled(ImVec2(tip + s * 2 * pl.k, cy), ImVec2(tip - s * r * 1.25f, cy - r * 1.2f),
                              ImVec2(tip - s * r * 1.25f, cy + r * 1.2f), IM_COL32(0, 0, 0, 120));
        dl->AddTriangleFilled(ImVec2(tip, cy), ImVec2(tip - s * r * 1.2f, cy - r), ImVec2(tip - s * r * 1.2f, cy + r),
                              col);
        int fam = input_pad_family();
        const char *key =
            !pad ? (side ? "E" : "Q")
                 : bind_pad_label(side ? SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER : SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, fam);
        pick_text(dl, tip - s * r * 0.55f, pb.y + 13 * pl.k, 19 * pl.k, aw,
                  on ? IM_COL32_WHITE : IM_COL32(190, 160, 148, 255), key);
    }
    // its game - or the disc being read, and for a while how that went
    CostumeJob job;
    costumes_job(&job);
    static unsigned ended;
    static double ended_at = -100;
    static bool first = true;
    if (first) ended = job.ended, first = false;
    if (job.ended != ended) ended = job.ended, ended_at = now;
    float ly = pb.y + 13 * pl.k, room = pl.w - 2 * aw - 8 * pl.k, sem = 24 * pl.k;
    if (job.running) {
        float bw = room * 0.5f;
        costume_progress(dl, ImVec2(pl.cx - bw, ly + 1 * pl.k), ImVec2(pl.cx + bw, ly + 15 * pl.k), job.f, pl.k);
        char line[440];
        snprintf(line, sizeof line, "%s  %d%%", job.text, (int)(job.f * 100));
        pick_text(dl, pl.cx, ly + 27 * pl.k, 21 * pl.k, pl.w, IM_COL32(236, 214, 200, 255), line);
        return open;
    }
    pick_text(dl, pl.cx, ly, sem, room, IM_COL32(214, 196, 190, 255), game);
    if (now - ended_at < 12 && job.text[0]) {
        pick_text(dl, pl.cx, ly + 27 * pl.k, 21 * pl.k, pl.w,
                  job.failed ? theme::u32(theme::warn) : IM_COL32(150, 235, 150, 255),
                  job.failed ? "The disc didn't work: see Settings, Costumes" : job.text);
        return open;
    }
    float dots = 15 * pl.k, x = pl.cx - (n - 1) * dots * 0.5f, dy = ly + 36 * pl.k;  // (which of how many)
    for (int i = 0; i < n; i++, x += dots) {
        bool at = i == g_pick.cur;
        ImU32 col = at ? IM_COL32(255, 236, 222, 255) : (warm & ~IM_COL32_A_MASK) | IM_COL32(0, 0, 0, 120);
        if (i == n - 1 && add) at = true;
        dl->AddCircleFilled(ImVec2(x, dy), (at ? 4.2f : 3.2f) * pl.k, col, 16);
    }
    return open;
}

// Everything dimmed, a panel in front: a title, a progress bar (f: 0..1), a line under it and notes under that
static void progress_panel(ImVec2 ds, float sc, const char *title, const char *line, const char *const *notes, int nnotes,
                           float f) {
    ImDrawList *fg = ImGui::GetForegroundDrawList();
    ImVec2 o = ImGui::GetMainViewport()->Pos;
    fg->AddRectFilled(o, ImVec2(o.x + ds.x, o.y + ds.y), IM_COL32(0, 0, 0, 170));
    float tfs = g_font_menu->FontSize * 0.75f, sfs = g_font_small->FontSize * 0.85f;
    ImVec2 ts = g_font_menu->CalcTextSizeA(tfs, FLT_MAX, 0, title);
    float line_h = g_font_small->CalcTextSizeA(sfs, FLT_MAX, 0, "A").y;
    float pw = fminf(ds.x * 0.6f, 900 * sc), bar_y = 36 * sc + ts.y + 30 * sc;
    for (int i = 0; i < nnotes; i++)  // (wide enough for its text, within the window)
        pw = fmaxf(pw, g_font_small->CalcTextSizeA(sfs, FLT_MAX, 0, notes[i]).x + 96 * sc);
    pw = fminf(fmaxf(pw, ts.x + 96 * sc), ds.x - 32 * sc);
    float ph = bar_y + 24 * sc + 26 * sc + line_h + (nnotes ? 14 * sc + nnotes * line_h : 0) + 40 * sc;
    ImVec2 a(o.x + (ds.x - pw) * 0.5f, o.y + (ds.y - ph) * 0.5f), b(a.x + pw, a.y + ph);
    fg->AddRectFilled(a, b, theme::u32(theme::panel, 0.98f), 14 * sc);
    fg->AddRect(a, b, theme::u32(theme::accent, 0.55f), 14 * sc, 0, 1.5f * sc);
    fg->AddText(g_font_menu, tfs, ImVec2((a.x + b.x - ts.x) * 0.5f, a.y + 36 * sc), theme::u32(theme::heading), title);
    ImVec2 ba(a.x + 48 * sc, a.y + bar_y), bb(b.x - 48 * sc, a.y + bar_y + 24 * sc);
    fg->AddRectFilled(ba, bb, IM_COL32(255, 255, 255, 25), 12 * sc);
    if (f > 0) fg->AddRectFilled(ba, ImVec2(ba.x + (bb.x - ba.x) * fminf(f, 1), bb.y), theme::u32(theme::accent), 12 * sc);
    ImVec2 ls = g_font_small->CalcTextSizeA(sfs, FLT_MAX, 0, line);
    fg->AddText(g_font_small, sfs, ImVec2((a.x + b.x - ls.x) * 0.5f, bb.y + 26 * sc), theme::u32(theme::text), line);
    for (int i = 0; i < nnotes; i++) {
        ImVec2 ns = g_font_small->CalcTextSizeA(sfs, FLT_MAX, 0, notes[i]);
        fg->AddText(g_font_small, sfs, ImVec2((a.x + b.x - ns.x) * 0.5f, bb.y + 26 * sc + (i + 1) * line_h + 14 * sc),
                    theme::u32(theme::text_dim), notes[i]);
    }
}

extern "C" void launcher_run(const char *root) {
    g_root = root;
    g_start_screen = 1;
    find_earlier_copy();
    if (!g_earlier.empty()) rt_copy_saves(g_earlier.c_str(), true);  // (before the window reads the settings)
    ui_window_init();
    SDL_Window *win = ui_window();
    g_launcher_win = win;

    IMGUI_CHECKVERSION();
    ImGuiContext *prev_ctx = ImGui::GetCurrentContext();  // the in-game menu's, when back here after a reboot
    ImGuiContext *ctx = ImGui::CreateContext();
    ImGui::SetCurrentContext(ctx);
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    io.IniFilename = NULL;
    // fonts belong to this context: back here via "Quit to Start Screen" (in-place reboot) the previous run's are gone with
    // its context, so load them again (a stale pointer here aborted in PushFont - user, 0.1 RC)
    g_font_small = g_font_menu = g_font_title = NULL;
    // Baloo 2 SemiBold (OFL, shipped: third_party/fonts/Baloo2) - rounded, game-like; it runs small, hence the sizes
    char baloo[1024];
    std::string own = rt_resource("Baloo2-SemiBold.ttf", "third_party/fonts/Baloo2/Baloo2-SemiBold.ttf", baloo, sizeof baloo) ? baloo : "";
    const char *fonts[] = {getenv("LARECOMP_LAUNCHER_FONT") ? getenv("LARECOMP_LAUNCHER_FONT") : "",  // (test)
                           own.c_str(), "/System/Library/Fonts/Avenir Next.ttc",
                           "/System/Library/Fonts/Helvetica.ttc", "C:/Windows/Fonts/segoeui.ttf"};
    static const ImWchar ranges[] = {0x20, 0xFF, 0x2039, 0x203A, 0x2192, 0x2192, 0x2713, 0x2713, 0x25B8, 0x25B8, 0};  // + ‹ › → ✓ ▸
    for (const char *p : fonts) {
        if (g_font_menu || !*p || !file_exists(p)) continue;
        bool b2 = p == own.c_str() || getenv("LARECOMP_LAUNCHER_FONT");
        g_font_small = io.Fonts->AddFontFromFileTTF(p, 30 * (b2 ? 1.75f : 1), NULL, ranges);
        g_font_menu = io.Fonts->AddFontFromFileTTF(p, 52 * (b2 ? 1.85f : 1), NULL, ranges);
        g_font_title = io.Fonts->AddFontFromFileTTF(p, 92 * (b2 ? 2.3f : 1), NULL, ranges);
    }
    if (!g_font_menu) g_font_small = g_font_menu = g_font_title = io.Fonts->AddFontDefault();
    if (own.size() && !getenv("LARECOMP_LAUNCHER_FONT")) {
        // its text in the game's own font, as the in-game menu's (menu.mm), once the game is set up
        ImFont *mine[] = {g_font_small, g_font_menu, g_font_title};
        menu_deface_fonts(io, mine, 3, "start screen");
    }
    ImGuiStyle &st = ImGui::GetStyle();
    theme::apply(st);  // (theme.h: buttons, popups, their dimming)
    st.Colors[ImGuiCol_Header] = ImVec4(0, 0, 0, 0);
    st.Colors[ImGuiCol_HeaderHovered] = ImVec4(1, 1, 1, 0.08f);
    st.Colors[ImGuiCol_HeaderActive] = ImVec4(1, 1, 1, 0.14f);
    st.Colors[ImGuiCol_NavCursor] = theme::accent;
    st.FrameRounding = st.WindowRounding = 10;
    ImGui_ImplSDL3_InitForVulkan(win);
    vk_imgui_backend_init();
    ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_Manual, NULL, 0);  // (controllers: launcher_pad_event)
    launcher_pad_open_all();
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;

    update_cleanup();               // (an update's old program files: runtime/update.c)
    // a newer release: the UPDATE item (not in screenshot tests, unless they pretend an older version)
    if (!getenv("LARECOMP_LAUNCHER_SHOT") || getenv("LARECOMP_UPDATE_FROM")) update_check_start(false);
    // an older version's game data image: the game reads the romfs/ folder itself now - 6.8 GB back (issues #11, #15)
    if (check_copied_files(g_root).empty() && file_exists(g_root + "/romfs.bin") &&
        rt_remove_game_file(g_root.c_str(), "romfs.bin"))
        fprintf(stderr, "[launcher] removed the old game data image (romfs.bin)\n");
    bool was_package = remove_package_setup();
    std::string incomplete, status = check_game_files(g_root, &incomplete);
    if (status.empty()) load_background(), rt_note_copy();
    Page page = status.empty() ? MAIN : SETUP;
    if (was_package && !status.empty())
        set_job("Game packages can't be used anymore", true, "Reprimed takes the game's extracted exefs and romfs "
                "folders now: choose the folder that holds them, then Set up. Your saves and settings stay.");
    if (status == FILES_INCOMPLETE) set_failure(FAIL_MISSING, incomplete);  // (not set up by itself: it'd fail the same)
    if (*gamelib_failure() && !status.empty())  // (back from PLAY: the game code didn't load - issue #148)
        set_job("The game code has to be built again", true,
                std::string("It didn't load (") + gamelib_failure() + "). Set up builds it again from your game files, "
                "already here: nothing to choose.");
    // the last setup on all processor cores was cut short (build_game_code's mark, kept until a setup starts again):
    // said, and not set up by itself again (a PC that restarted under full load would restart again)
    bool cut_short = file_exists(ALL_CORES_MARK);
    if (cut_short && status.empty()) remove_all_cores_mark(), cut_short = false;  // (set up since: stale)
    if (cut_short) {
        fprintf(stderr, "[launcher] the last setup, on all processor cores, didn't finish: not started again by itself\n");
        set_failure(FAIL_CUT_SHORT);
    }
    bool play = false;
    // LARECOMP_LAUNCHER_SHOT=<frame>[:<page>] (test): save build/launcher.png at that frame and exit; page: settings[:<tab>] / askdelete / setup
    long shot_at = getenv("LARECOMP_LAUNCHER_SHOT") ? atol(getenv("LARECOMP_LAUNCHER_SHOT")) : 0, frame = 0;
    if (shot_at) {
        const char *pg = strchr(getenv("LARECOMP_LAUNCHER_SHOT"), ':');
        if (pg && (!strncmp(pg + 1, "settings", 8) || !strcmp(pg + 1, "askdelete") || !strncmp(pg + 1, "askimport", 9) ||
                   !strncmp(pg + 1, "import", 6)))
            page = SETTINGS, menu_tabs_focus(true);
        if (pg && !strcmp(pg + 1, "setup")) page = SETUP;
        if (const char *p = getenv("LARECOMP_LAUNCHER_PICK")) g_src = p;  // (as if chosen)
        if (pg && !strncmp(pg + 1, "fail", 4)) page = SETUP, set_failure(atoi(pg + 5));  // (the failure messages)
        if (pg && !strncmp(pg + 1, "settings", 8) && pg[9] == ':') g_tab_request_ext = atoi(pg + 10);  // settings:<tab>
        if (pg && !strcmp(pg + 1, "delete")) page = SETUP, g_confirm_delete = true;
        if (pg && !strcmp(pg + 1, "tip")) g_settings.menu_tip_seen = false, g_tip_test = true;
        if (pg && !strcmp(pg + 1, "update")) g_update_test = true;  // (the UPDATE dialog, once the check has found one)
    }
    // PLAY chosen while the shader pre-load runs (Graphics > Pre-load shaders): its progress until it's done, then the game
    bool wait_shaders = false;
    bool wait_test = shot_at && strstr(getenv("LARECOMP_LAUNCHER_SHOT"), ":shaders");  // (test: that panel)

    static int runs;  // (test: =once - only the first time, so a "Quit to Start Screen" reboot lands here)
    const char *ap = getenv("LARECOMP_LAUNCHER_AUTOPLAY");
    // (test: PLAY at once - in the first frame, so it waits for a shader pre-load as PLAY does; --preload-shaders,
    // runtime/main.c: so too, the first time only - a "Quit to Start Screen" lands on the start screen as it is)
    extern bool g_cli_preload_shaders;
    bool autoplay = (ap || (g_cli_preload_shaders && !runs)) && status.empty() && !(runs && ap && !strcmp(ap, "once"));
    runs++;
    // an update (game files there, the game code not built for this version) or an earlier copy found: set up by itself
    bool auto_setup = !cut_short && ((check_copied_files(g_root).empty() && !status.empty() && status != FILES_INCOMPLETE) ||
                                     !g_earlier.empty());
    if (const char *t = getenv("LARECOMP_LAUNCHER_EXTRACT")) {  // (test) <folder>, or auto: what the start screen
        g_src = strcmp(t, "auto") ? t : "";                     // starts by itself; set the game files up, log, exit
        g_busy = true;
        extract_thread(NULL);
        fprintf(stderr, "[launcher] setup: %s -> %s\n", g_job.c_str(), check_game_files(g_root).empty() ? "READY" : "NOT READY");
        exit(0);
    }
    const char *setup_env = getenv("LARECOMP_LAUNCHER_SETUP");  // (test) <folder>: Set up started on the start screen
    if (setup_env || auto_setup) {
        g_src = setup_env ? setup_env : "";
        g_busy = true;
        page = SETUP;
        pthread_t th;
        pthread_create(&th, NULL, extract_thread, NULL);
        pthread_detach(th);
    }
    if (getenv("LARECOMP_LAUNCHER_DELETE")) {  // (test) what DELETE GAME FILES does, logged; then the start screen
        double gb = rt_game_files_size(g_root.c_str()) / 1e9;
        bool ok = rt_remove_game_files(g_root.c_str());
        status = check_game_files(g_root);
        fprintf(stderr, "[launcher] delete %.1f GB: %s -> %s\n", gb, ok ? "ok" : "refused", status.c_str());
        if (!status.empty()) { bg_close(); g_bg = 0; page = SETUP; }
    }
    while (!play) {
        menu_apply_window_requests(win);  // (the Display tab's Fullscreen)
        if (status.empty() && page == MAIN && !wait_shaders)
            costumes_own_picture();  // (hers as the game has her: once)
        // (on from the start, or just turned on in Settings: starts now, once. Not before the game files are all there:
        // the shipped shader list is looked up in them. Until v1.0.0 it ran at the program's start alone, so in the
        // session that had just set the game up nothing was pre-loaded, and a shader that took the driver 6 s stopped
        // the game for as long - issue #222)
        if (status.empty()) vk_preload_start();
        if (g_files_deleted) {  // (Settings > Prelaunch deleted them)
            g_files_deleted = false;
            status = check_game_files(g_root);
            if (!status.empty()) { bg_close(); g_bg = 0; bind_capture_cancel(); settings_save(); page = SETUP; }
        }
        SDL_Event e;
        input_gamecube_update();  // (the GameCube layout for a GameCube controller here too: its Controls page)
        while (SDL_PollEvent(&e)) {
            if (page == SETTINGS && bind_capture_event(&e)) continue;  // (waiting for a new binding: controls_ui.mm)
            // the keyboard's menu keys as bound (Space accepts, Left Alt goes back: menu.mm), not while typing
            if (!io.WantTextInput && menu_key_event(&e, [](ImGuiKey k, bool down, void *) { ImGui::GetIO().AddKeyEvent(k, down); }, NULL))
                continue;
            if (!launcher_pad_event(e)) ImGui_ImplSDL3_ProcessEvent(&e);
            if (e.type == SDL_EVENT_QUIT) pick_save(), exit(0);
        }
        // extraction finished: re-check, load the background
        pthread_mutex_lock(&g_lock);
        bool busy = g_busy;
        pthread_mutex_unlock(&g_lock);
        static bool was_busy;
        if (was_busy && !busy) {
            status = check_game_files(g_root);
            if (status.empty()) { load_background(); page = MAIN; }
        }
        was_busy = busy;

        {
            // one frame per refresh of the window's display: the swapchain presents without waiting (mailbox, for the
            // game's own pacing: device.c), so the start screen alone would draw as fast as the GPU goes
            static uint64_t next_frame;
            display_rate_update(win);
            const SDL_DisplayMode *dm = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
            uint64_t period = (uint64_t)(1e9 / (dm && dm->refresh_rate > 1 ? dm->refresh_rate : 60.0f)), now = plat_now_ns();
            bool on_time = next_frame > now && next_frame - now <= period;  // (else late, or the rate changed: start over)
            if (on_time) plat_sleep_until_ns(next_frame);
            next_frame = (on_time ? next_frame : now) + period;
            static const float clear_col[4] = {0.0f, 0.02f, 0.04f, 1};
            if (!vk_frame_begin(clear_col)) { SDL_Delay(16); continue; }
            ImGui_ImplVulkan_NewFrame();
            ImGui_ImplSDL3_NewFrame();
            // the backend (manual mode, no gamepads of its own) clears HasGamepad every frame, and ImGui then drops the
            // controller presses launcher_pad_event fed in and turns gamepad navigation off: set it again while a
            // controller is connected
            if (SDL_HasGamepad()) io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
            {   // (test) LARECOMP_LAUNCHER_KEYS=<frame>:<key>[,...]: a controller press at that start-screen frame,
                // let go the frame after (key: up, down, left, right, a, b, x, l1, r1); or a keyboard key as SDL events
                // (space, lalt, enter, esc, del, kk - the letter K: through the event loop, as typed); m<x>x<y> moves
                // the mouse there, click presses it, wup / wdown turn its wheel
                static struct { long at; ImGuiKey k; int sc; char mouse; int x, y; } tk[32];
                static int ntk = -1;
                static long tframe;
                static ImGuiKey held = ImGuiKey_None;
                static int held_sc;
                auto key_ev = [win](int sc, bool down) {  // (the window's: ImGui's backend drops other windows' keys)
                    SDL_Event ev = {};
                    ev.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
                    ev.key.scancode = (SDL_Scancode)sc, ev.key.down = down, ev.key.windowID = SDL_GetWindowID(win);
                    ev.key.key = SDL_GetKeyFromScancode((SDL_Scancode)sc, SDL_KMOD_NONE, false);
                    SDL_PushEvent(&ev);
                };
                if (ntk < 0) {
                    ntk = 0;
                    for (const char *e = getenv("LARECOMP_LAUNCHER_KEYS"); e && *e && ntk < 32;) {
                        char name[16] = "";
                        long at = 0;
                        if (sscanf(e, "%ld:%15[a-z0-9]", &at, name) == 2) {
                            int x = 0, y = 0;
                            char m = sscanf(name, "m%dx%d", &x, &y) == 2 ? 'm' : !strcmp(name, "click") ? 'c'
                                     : !strcmp(name, "wup") ? 'u' : !strcmp(name, "wdown") ? 'd' : 0;
                            if (m)
                                tk[ntk].at = at, tk[ntk].k = ImGuiKey_None, tk[ntk].mouse = m, tk[ntk].x = x,
                                tk[ntk++].y = y;
                            static const struct { const char *n; ImGuiKey k; } map[] = {
                                {"up", ImGuiKey_GamepadDpadUp}, {"down", ImGuiKey_GamepadDpadDown},
                                {"left", ImGuiKey_GamepadDpadLeft}, {"right", ImGuiKey_GamepadDpadRight},
                                {"a", ImGuiKey_GamepadFaceDown}, {"b", ImGuiKey_GamepadFaceRight},
                                {"l1", ImGuiKey_GamepadL1}, {"r1", ImGuiKey_GamepadR1}, {"x", ImGuiKey_GamepadFaceUp}};
                            static const struct { const char *n; int sc; } kmap[] = {
                                {"space", SDL_SCANCODE_SPACE}, {"lalt", SDL_SCANCODE_LALT}, {"enter", SDL_SCANCODE_RETURN},
                                {"esc", SDL_SCANCODE_ESCAPE}, {"del", SDL_SCANCODE_DELETE}, {"kk", SDL_SCANCODE_K}};
                            for (auto &m : map) if (!strcmp(name, m.n)) tk[ntk].at = at, tk[ntk].sc = 0, tk[ntk++].k = m.k;
                            for (auto &m : kmap) if (!strcmp(name, m.n)) tk[ntk].at = at, tk[ntk].k = ImGuiKey_None, tk[ntk++].sc = m.sc;
                        }
                        e = strchr(e, ',');
                        e = e ? e + 1 : NULL;
                    }
                }
                tframe++;
                if (held != ImGuiKey_None) io.AddKeyEvent(held, false), held = ImGuiKey_None;
                if (held_sc) key_ev(held_sc, false), held_sc = 0;
                static bool held_mouse;
                if (held_mouse) io.AddMouseButtonEvent(0, false), held_mouse = false;
                for (int i = 0; i < ntk; i++)
                    if (tk[i].at == tframe) {
                        if (tk[i].mouse == 'm') io.AddMousePosEvent((float)tk[i].x, (float)tk[i].y);
                        else if (tk[i].mouse == 'c') io.AddMouseButtonEvent(0, true), held_mouse = true;
                        else if (tk[i].mouse) io.AddMouseWheelEvent(0, tk[i].mouse == 'u' ? 1 : -1);
                        else if (tk[i].sc) key_ev(tk[i].sc, true), held_sc = tk[i].sc;
                        else io.AddKeyEvent(tk[i].k, true), held = tk[i].k;
                    }
                if (ntk > 0) io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
            }
            ImGui::NewFrame();

            ImVec2 ds = io.DisplaySize;
            float s = ds.y / 720.0f;  // layout scale (fonts are built for ~2x)
            ImGui::GetIO().FontGlobalScale = s * 0.5f;
            ImDrawList *bg = ImGui::GetBackgroundDrawList();
            bg_update();
            // the title loop's place: 16:9 as wide as the window allows (wider windows: black at the sides), its top
            // a tenth above the window's - the logo higher, room under it for the menu. In the picture the logo
            // reaches down to REMASTERED's bottom at 0.73 of its height.
            float mh = fminf(ds.y, ds.x * 9 / 16), mw = mh * 16 / 9, mx = (ds.x - mw) * 0.5f, my = -0.10f * mh;
            // with Samus beside it (costume_picker): the logo and she are centered together, the picture further left
            bool picks = page == MAIN && status.empty() && !busy && pick_there();
            PickPlace pick = {ds.x * 0.80f, 0.42f * ds.y, 0.07f * ds.y, 0.66f * ds.y, s / 1.5f};
            if (picks && g_title) {
                mx = ds.x * 0.5f - 0.6156f * mw;
                pick = {mx + 0.967f * mw, 0.225f * mw, -0.015f * mh, 0.625f * mh, mh / 1080};
            }
            if (g_bg && g_title) {
                ImU32 black = IM_COL32(0, 0, 0, 255), clear = IM_COL32(0, 0, 0, 0), dim = IM_COL32(0, 0, 0, 175);
                bg->AddRectFilled(ImVec2(0, 0), ds, black);
                bg->AddImage(BG_TEXID, ImVec2(mx, my), ImVec2(mx + mw, my + mh));
                if (picks) {  // (on behind her: its right end mirrored, as far as the logo isn't in it, into the black)
                    float w = 0.15f * mw, x = mx + mw;
                    bg->AddImage(BG_TEXID, ImVec2(x, my), ImVec2(x + w, my + mh), ImVec2(1, 0), ImVec2(0.85f, 1));
                    bg->AddRectFilledMultiColor(ImVec2(x, 0), ImVec2(x + w, ds.y), clear, black, black, clear);
                    if (mx > 0.5f)
                        bg->AddRectFilledMultiColor(ImVec2(mx, 0), ImVec2(mx + mw * 0.06f, ds.y), black, clear, clear,
                                                    black);
                } else if (mx > 0.5f) {  // (its sides fade into the black)
                    float f = mw * 0.06f;
                    bg->AddRectFilledMultiColor(ImVec2(mx, 0), ImVec2(mx + f, ds.y), black, clear, clear, black);
                    bg->AddRectFilledMultiColor(ImVec2(mx + mw - f, 0), ImVec2(mx + mw, ds.y), clear, black, black, clear);
                }
                // under the logo, darker toward the menu; black under the picture
                float y0 = my + 0.76f * mh, y1 = my + 0.86f * mh, y2 = my + mh;
                bg->AddRectFilledMultiColor(ImVec2(0, y0), ImVec2(ds.x, y1), clear, clear, dim, dim);
                bg->AddRectFilledMultiColor(ImVec2(0, y1), ImVec2(ds.x, y2), dim, dim, black, black);
                bg->AddRectFilled(ImVec2(0, y2), ds, black);
            } else if (g_bg) {  // cover the window, keep the aspect
                float ia = (float)g_bg_w / g_bg_h, wa = ds.x / ds.y;
                ImVec2 uv0(0, 0), uv1(1, 1);
                if (wa > ia) { float v = ia / wa; uv0.y = (1 - v) / 2; uv1.y = 1 - uv0.y; }
                else { float u = wa / ia; uv0.x = (1 - u) / 2; uv1.x = 1 - uv0.x; }
                bg->AddImage(BG_TEXID, ImVec2(0, 0), ds, uv0, uv1);
            } else {
                bg->AddRectFilledMultiColor(ImVec2(0, 0), ds, IM_COL32(4, 12, 24, 255), IM_COL32(10, 30, 48, 255),
                                            IM_COL32(4, 10, 18, 255), IM_COL32(0, 2, 6, 255));
            }
            if (!g_title) {  // a shadow banner fading in from the left behind the menu, and one from the right behind the version
                const float stops[][2] = {{0.0f, 225}, {0.3f, 215}, {0.44f, 165}, {0.55f, 95}, {0.64f, 35}, {0.74f, 0}};
                for (int i = 0; i + 1 < (int)(sizeof stops / sizeof stops[0]); i++) {
                    ImU32 a = IM_COL32(0, 6, 14, (int)stops[i][1]), b = IM_COL32(0, 6, 14, (int)stops[i + 1][1]);
                    bg->AddRectFilledMultiColor(ImVec2(ds.x * stops[i][0], 0), ImVec2(ds.x * stops[i + 1][0], ds.y), a, b, b, a);
                }
                float y0 = ds.y - 190 * s, y1 = ds.y - 135 * s, y2 = ds.y - 40 * s, y3 = ds.y, x0r = ds.x * 0.5f;
                ImU32 c0 = IM_COL32(0, 6, 14, 0), c1 = IM_COL32(0, 6, 14, 235);
                bg->AddRectFilledMultiColor(ImVec2(x0r, y0), ImVec2(ds.x, y1), c0, c0, c1, c0);  // (feathered top)
                bg->AddRectFilledMultiColor(ImVec2(x0r, y1), ImVec2(ds.x, y2), c0, c1, c1, c0);
                bg->AddRectFilledMultiColor(ImVec2(x0r, y2), ImVec2(ds.x, y3), c0, c1, c0, c0);  // (feathered bottom)
            }

            ImGui::SetNextWindowPos(ImVec2(0, 0));
            ImGui::SetNextWindowSize(ds);
            ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
            ImGui::Begin("##launcher", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                                 ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus);
            ImGui::SetScrollX(0);  // (the start screen never scrolls: a stray nav move mustn't shift it)
            ImGui::SetScrollY(0);
            float x0 = 90 * s;
            ImGui::SetCursorPos(ImVec2(x0, 120 * s));
            ImGui::PushFont(g_font_title);
            if (page == MAIN && g_title) {
                // the logo is the title loop's; under its REMASTERED, REPRIMED in the front end's lit brackets,
                // spaced out as REMASTERED is
                ImDrawList *dl = ImGui::GetWindowDrawList();
                float th = 0.05f * mh, em = th * 0.5f, sp = em * 0.55f, tw = art_text_w("REPRIMED", em, sp);
                float cx = mx + mw * 0.5f, ty = my + 0.745f * mh, pad = th * 1.1f;
                ImVec2 a(cx - tw * 0.5f - pad, ty), b(cx + tw * 0.5f + pad, ty + th);
                art_slices(dl, ART_FRAME, a, b, IM_COL32_WHITE);
                art_slices(dl, ART_LIT, a, b, IM_COL32(255, 255, 255, 230));
                float cy = ty + (th - (g_art.cap_top - g_art.cap_bottom) * em / 32) * 0.5f;
                art_text(dl, cx - tw * 0.5f, cy, em, IM_COL32(40, 4, 0, 200), "REPRIMED", sp, true);
                art_text(dl, cx - tw * 0.5f, cy, em, IM_COL32(255, 156, 120, 255), "REPRIMED", sp, false);
            } else if (page == MAIN) {  // (not behind the Settings / Game Files windows)
                // METROID PRIME in brushed silver, REMASTERED in Samus's orange under it, a cyan rule, REPRIMED in
                // the visor's cyan
                ImDrawList *dl = ImGui::GetWindowDrawList();
                ImFont *f = ImGui::GetFont();
                float fs = ImGui::GetFontSize() * 0.92f;
                const char *t = "METROID PRIME";
                ImVec2 p = ImGui::GetCursorScreenPos();
                text_fx(dl, f, fs, p, IM_COL32(255, 255, 255, 255), IM_COL32(150, 172, 196, 255), t, 3 * s);
                ImVec2 tsz = f->CalcTextSizeA(fs, FLT_MAX, 0, t);
                float sub = fs * 0.36f, y = p.y + tsz.y * 0.86f;
                float wr = text_spaced(dl, f, sub, ImVec2(p.x + 4 * s, y), theme::u32(theme::heading), "REMASTERED", sub * 0.42f,
                                       1.5f * s);
                float ry = y + sub * 1.25f;
                dl->AddRectFilledMultiColor(ImVec2(p.x + 4 * s, ry), ImVec2(p.x + 4 * s + fmaxf(wr, tsz.x * 0.62f), ry + 2 * s),
                                            theme::u32(theme::accent, 0.9f), theme::u32(theme::accent, 0.0f),
                                            theme::u32(theme::accent, 0.0f), theme::u32(theme::accent, 0.9f));
                text_spaced(dl, f, sub * 0.62f, ImVec2(p.x + 4 * s, ry + 8 * s), theme::u32(theme::accent), "REPRIMED",
                            sub * 0.5f, 1.0f * s);
                ImGui::Dummy(ImVec2(tsz.x, ry + 8 * s + sub - p.y));
            }
            ImGui::PopFont();
            ImGui::SetCursorPos(ImVec2(x0, 285 * s));
            // typing in a text field / the on-screen keyboard (osk.h): B / Esc are for it, not "back" (from the frame
            // before too, so the Esc that ends the typing doesn't also leave the page)
            static bool typed_before;
            bool typing = typed_before || ui_text_busy();

            UpdateInfo upd;  // (runtime/update.c: a newer release, or one being installed)
            float upd_f = 0;
            int upd_s = update_state(&upd, &upd_f, NULL, 0);
            bool updating = upd_s == UPD_DOWNLOADING || upd_s == UPD_INSTALLING || upd_s == UPD_DONE;
            if (page == MAIN) {
                // (waiting for the shaders or an update: the panel in front has the input)
                ImGui::BeginDisabled(wait_shaders || updating);
                bool upd_item = upd_s == UPD_AVAILABLE || (upd_s == UPD_FAILED && upd.tag[0]);
                bool setup_item = !status.empty() || busy;
                std::string upd_label = std::string("UPDATE TO ") + (upd.tag[0] == 'v' ? upd.tag + 1 : upd.tag);
                // With the title loop: the items in a row under the logo, as the game's buttons, in the window's middle
                // (narrowed to fit the window). Otherwise a list down the left.
                std::vector<std::pair<ImVec2, ImVec2>> slots;
                if (g_title) {
                    std::vector<const char *> labels = {"PLAY"};
                    if (upd_item) labels.push_back(upd_label.c_str());
                    labels.push_back("SETTINGS");
                    if (setup_item) labels.push_back("SET UP GAME FILES");
                    labels.push_back("QUIT");
                    float bh = 0.062f * mh, gap = bh * 0.32f, total = gap * (labels.size() - 1);
                    std::vector<float> w;
                    for (const char *l : labels)
                        w.push_back(fmaxf(bh * 3.6f, art_text_w(l, bh * 0.5f, bh * 0.03f) + bh * 1.5f)), total += w.back();
                    float fit = fminf(1.0f, fminf(ds.x, mw) * 0.92f / total);
                    float x = ds.x * 0.5f - total * fit * 0.5f, y = my + 0.865f * mh - bh * fit * 0.5f;
                    for (float wi : w)
                        slots.push_back({ImVec2(x, y), ImVec2(x + wi * fit, y + bh * fit)}), x += (wi + gap) * fit;
                } else {  // the items close together, the block anchored where QUIT always was (the gap to the status
                          // line stays). Above QUIT: PLAY, SETTINGS, and UPDATE / SET UP GAME FILES when they're shown -
                          // closer together then, rather than the block up into the title
                    ImGui::PushFont(g_font_menu);
                    float h = ImGui::CalcTextSize("A").y, sp = ImGui::GetStyle().ItemSpacing.y;
                    ImGui::PopFont();
                    auto pitch = [&](float gap) { return h + 6 + gap * h + (gap >= 0 ? 2 : 1) * sp; };
                    int above = 2 + upd_item + setup_item;
                    // (the room under the title: four and a half items)
                    float room = 4.5f * pitch(-0.18f), step = fminf(pitch(0.35f), room / above);
                    g_menu_gap = (step - h - 6 - 2 * sp) / h;  // (pitch() solved for the gap)
                    if (g_menu_gap < 0) g_menu_gap = fminf((step - h - 6 - sp) / h, -0.001f);
                    ImGui::SetCursorPosY(285 * s + 3 * pitch(0.35f) - above * step);
                }
                size_t slot = 0;
                auto item = [&](const char *label, bool enabled, bool *hovered = NULL) {
                    if (!g_title) {
                        ImGui::SetCursorPosX(x0);
                        return menu_item(label, enabled, hovered);
                    }
                    if (slot >= slots.size()) return false;
                    auto r = slots[slot++];
                    return art_button(label, r.first, r.second, enabled, hovered);
                };
                bool hov = false;
                static bool focused_once;
                if (!focused_once) { ImGui::SetKeyboardFocusHere(); focused_once = true; }
                ImGui::SetCursorPosX(x0);
                ImVec2 play_at = ImGui::GetCursorScreenPos();
                bool pressed = item("PLAY", status.empty(), &hov);
                if (g_title && status.empty() && !hov && !slots.empty()) {  // PLAY: a light sweeping across it now and
                    ImVec2 a = slots[0].first, b = slots[0].second;          // then while the game is ready
                    float t = fmodf((float)ImGui::GetTime(), 3.2f) / 0.9f;
                    if (t < 1) {
                        float bw = (b.y - a.y) * 0.8f, x = a.x - bw + (b.x - a.x + bw) * t, al = 0.28f * sinf(t * 3.14159265f);
                        ImU32 z = IM_COL32(255, 150, 120, 0), c = IM_COL32(255, 150, 120, (int)(255 * al));
                        ImDrawList *dl = ImGui::GetWindowDrawList();
                        dl->PushClipRect(ImVec2(a.x + 4, a.y + 4), ImVec2(b.x - 4, b.y - 4), true);
                        dl->AddRectFilledMultiColor(ImVec2(x, a.y), ImVec2(x + bw * 0.5f, b.y), z, c, c, z);
                        dl->AddRectFilledMultiColor(ImVec2(x + bw * 0.5f, a.y), ImVec2(x + bw, b.y), c, z, z, c);
                        dl->PopClipRect();
                    }
                } else if (!g_title && status.empty() && !hov) {  // PLAY pulses softly while the game is ready (a scan line across it)
                    ImGui::PushFont(g_font_menu);
                    ImVec2 psz = ImGui::CalcTextSize("PLAY");
                    ImGui::PopFont();
                    float t = fmodf((float)ImGui::GetTime(), 3.2f) / 0.9f;
                    if (t < 1) {
                        float x = play_at.x - psz.y * 0.2f + (psz.x + psz.y * 0.4f) * t, a = sinf(t * 3.14159265f);
                        ImDrawList *dl = ImGui::GetWindowDrawList();
                        dl->AddRectFilledMultiColor(ImVec2(x - psz.y * 0.35f, play_at.y + psz.y * 0.12f),
                                                    ImVec2(x, play_at.y + psz.y * 0.92f), theme::u32(theme::accent, 0),
                                                    theme::u32(theme::accent, 0.30f * a), theme::u32(theme::accent, 0.30f * a),
                                                    theme::u32(theme::accent, 0));
                    }
                }
                // first PLAY ever: how to reach our menu, then the game
                if (pressed) {
                    if (!g_settings.menu_tip_seen) ImGui::OpenPopup("##menutip");
                    else play = true;
                }
                if (g_tip_test) ImGui::OpenPopup("##menutip"), g_tip_test = false;
                if (menu_tip(s)) play = true;
                if (upd_item) {  // (a newer release: issue #36)
                    if (item(upd_label.c_str(), true) || g_update_test) ImGui::OpenPopup("##update"), g_update_test = false;
                }
                {   // (an install that failed: the dialog again, saying so)
                    static int was = UPD_IDLE;
                    if (upd_s == UPD_FAILED && (was == UPD_DOWNLOADING || was == UPD_INSTALLING)) ImGui::OpenPopup("##update");
                    was = upd_s;
                }
                update_popup(s);
                if (g_refocus == SETTINGS) ImGui::SetKeyboardFocusHere(), g_refocus = MAIN;  // (back from Settings: it
                if (item("SETTINGS", true)) {                                                //  stays selected)
                    static bool opened;
                    menu_tabs_focus(!opened);  // (first time this session: Prelaunch; later: the selected tab)
                    opened = true;
                    page = SETTINGS;
                }
                if (setup_item) {  // (once set up, the game files are kept up in Settings > Prelaunch)
                    if (g_refocus == SETUP) ImGui::SetKeyboardFocusHere(), g_refocus = MAIN;
                    if (item("SET UP GAME FILES", !busy)) page = SETUP;
                }
                if (item("QUIT", true)) pick_save(), exit(0);
                g_menu_gap = 0.35f;
                if (picks && costume_picker(pick, !wait_shaders && !updating)) {
                    pick_save();
                    g_tab_request_ext = 16;  // (Costumes)
                    costumes_tab_cursor(g_pick.cur >= costumes_count());
                    g_pick.away = true;
                    page = SETTINGS;
                }
                ImGui::EndDisabled();
            } else if (page == SETTINGS) {
                // the in-game menu (runtime/ui/menu.mm), over the whole screen; tabs that need a loaded game say so
                float sc = ds.y / 1080.0f;
                ImGui::SetCursorScreenPos(ImGui::GetWindowPos());
                ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));  // (menu_backdrop draws it)
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
                ImGui::BeginChild("##settings", ds, ImGuiChildFlags_AlwaysUseWindowPadding,
                                  ImGuiWindowFlags_NavFlattened | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                ImGui::PopStyleVar();
                ImGui::PopStyleColor();
                ImGui::PushFont(g_font_small);
                bool popup = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId);  // (before the pages run, like the menu)
                bool back = menu_tabs_draw(sc, g_font_small, g_font_menu, false, prelaunch_tab);  // (B / Esc too)
                int cap_dev;
                bind_capture_active(&cap_dev, NULL, NULL);
                if (!popup && !typing && cap_dev < 0 && ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) &&
                    (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
                    back = true;
                ImGui::PopFont();
                ImGui::EndChild();
                if (back) {
                    bind_capture_cancel();
                    settings_save();
                    page = MAIN, g_refocus = g_pick.away ? MAIN : SETTINGS;
                }
            } else {
                // SETUP: the game files, over the whole screen like Settings (option rows: runtime/ui/option_rows.h) - choose the
                // folder with the game files, set up; once set up, delete. Each row's explanation on the right.
                float sc = ds.y / 1080.0f;
                ImGui::SetCursorScreenPos(ImGui::GetWindowPos());
                ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
                ImGui::BeginChild("##setup", ds, ImGuiChildFlags_AlwaysUseWindowPadding,
                                  ImGuiWindowFlags_NavFlattened | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                ImGui::PopStyleVar();
                ImGui::PushFont(g_font_small);
                ImVec2 pa, ps;
                bool back = menu_page_frame(sc, g_font_menu, "Game files", !busy, &pa, &ps);
                ImGui::SetCursorScreenPos(pa);
                ImGui::BeginChild("##files", ps, ImGuiChildFlags_None, ImGuiWindowFlags_NavFlattened);
                ImGui::PopStyleColor();

                pthread_mutex_lock(&g_lock);
                std::string src = g_src, job = g_job, job_hint = g_job_hint;
                bool failed = g_job_failed;
                pthread_mutex_unlock(&g_lock);
                bool ready = status.empty() && !busy;  // (set up: the window offers to delete them)
                static double files_gb = -1;
                // chosen: "Selected" with a green check (long paths ran over the label); the path is in the
                // explanation, and choosing again opens the picker again
                std::string src_v = src.empty() ? "Choose..." : "Selected";
                auto check_left_of_value = [&](const std::string &v) {
                    if (v != "Selected") return;
                    ImVec2 rb = ImGui::GetItemRectMax(), ra = ImGui::GetItemRectMin();
                    float fs = ImGui::GetFontSize(), vw = ImGui::CalcTextSize(v.c_str()).x;
                    float x = rb.x - 16 * sc - vw - fs * 0.95f, cy = (ra.y + rb.y) * 0.5f, u = fs * 0.62f;
                    ImU32 g = IM_COL32(120, 220, 120, 255);
                    ImDrawList *dl = ImGui::GetWindowDrawList();
                    dl->AddLine(ImVec2(x, cy), ImVec2(x + u * 0.35f, cy + u * 0.35f), g, fs * 0.11f);
                    dl->AddLine(ImVec2(x + u * 0.35f, cy + u * 0.35f), ImVec2(x + u, cy - u * 0.4f), g, fs * 0.11f);
                };
                bool src_pkg = !src.empty() && !is_dir(src);  // (a package chosen, not a folder)
                std::string src_name = src;
#ifdef __ANDROID__
                if (from_picker(src)) {
                    char label[300];
                    android_label(src.c_str(), label, sizeof label);
                    src_pkg = src.find("/tree/") == std::string::npos, src_name = label;
                }
#endif
                std::string src_d = "The folder with your own game folders (exefs/romfs) of Metroid Prime Remastered for "
                                    "Nintendo Switch, version 1.0.0. The game isn't included with Reprimed."
#ifdef __ANDROID__
                                    "\n\nPut both in a folder of their own first: Android doesn't hand over the whole "
                                    "Download folder."
#endif
                                    ;
                std::string pkg_d = "Or your own game package (.nup) of Metroid Prime Remastered for Nintendo Switch, "
                                    "version 1.0.0: the game files are unpacked from it.";
                if (!src.empty()) (src_pkg ? pkg_d : src_d) += "\n\nChosen: " + src_name;
                // the step that's running / its result, under the rows and in the Set up row's explanation
                const std::string &job_line = job;
                std::string ex_d = "Copies the game files Reprimed needs and builds the game from them. This only "
                                   "needs to be done once and may take a while. Your own files aren't changed.";
                if (src.empty() && !g_earlier.empty())
                    ex_d = "Uses the game files of your earlier copy of Reprimed, in " + g_earlier + " (that copy stays "
                           "as it is), and brings over its saves and settings.";
                else if (src.empty() && status == FILES_INCOMPLETE)
                    ex_d = "Choose your game files folder above first: some of the game's files are missing from "
                           "Reprimed's copy.";
                else if (src.empty() && check_copied_files(g_root).empty())
                    ex_d = "Builds the game again for this version of Reprimed. Your game files and saves stay as they are.";
                if (!job.empty()) ex_d += "\n\n" + job + (job_hint.empty() ? "" : ".\n" + job_hint);

                // the controller's cursor starts on the first row (not the X), a few frames while the window lays out
                static int seen_frame = -10, focus_first;  // (not drawn last frame: the window has just opened)
                if (seen_frame != ImGui::GetFrameCount() - 1) focus_first = 4;
                seen_frame = ImGui::GetFrameCount();
                auto first_row = [&] {
                    if (focus_first > 0 && focus_first--) ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
                };
                opt_begin("##files", ImGui::GetFontSize() / 34);
                if (!ready) {
                    opt_section("Your copy of the game");
                    if (busy) opt_disable_next();
                    std::string folder_v = src_pkg ? "Choose..." : src_v, pkg_v = src_pkg ? src_v : "Choose...";
                    if (opt_action("Game files folder", folder_v.c_str(), src_d.c_str()))
                        file_pick(win, "Choose your game files folder", NULL, NULL, picked);
                    check_left_of_value(folder_v);
                    first_row();
                    if (busy) opt_disable_next();
                    if (opt_action("Game package (.nup)", pkg_v.c_str(), pkg_d.c_str()))
                        file_pick(win, "Choose your game package", "Switch game package (.nup)", "nup", picked);
                    check_left_of_value(pkg_v);
                    opt_section("Set up");
#ifndef __ANDROID__  // (there the memory decides: build_game_code)
                    if (busy) opt_disable_next();
                    if (opt_toggle("Use all processor cores", &g_settings.setup_all_cores, true,
                                   "Builds on every core of your processor, so setup finishes sooner.\n\nTurn it off "
                                   "if setup fails, or your PC freezes or restarts during it: half the cores, slower but "
                                   "easier on the processor."))
                        settings_save();
#endif
                    if (busy || (src.empty() && g_earlier.empty() &&
                                 (!check_copied_files(g_root).empty() || status == FILES_INCOMPLETE)))
                        opt_disable_next();
                    if (opt_action("Set up game files", busy ? "Working..." : "", ex_d.c_str())) {
                        pthread_mutex_lock(&g_lock);
                        g_busy = true;
                        pthread_mutex_unlock(&g_lock);
                        pthread_t t;
                        pthread_create(&t, NULL, extract_thread, NULL);
                        pthread_detach(t);
                    }
                    files_gb = -1;  // (re-measured after a setup)
                } else {
                    // DELETE: frees Reprimed's copy (runtime/paths.c removes only what the setup made, only inside
                    // the data root). Saves, settings and the user's own files stay.
                    if (files_gb < 0) files_gb = rt_game_files_size(g_root.c_str()) / 1e9;
                    char gb[32];
                    snprintf(gb, sizeof gb, "%.1f GB", files_gb);
                    opt_section("Game files");
                    if (!g_confirm_delete) {
                        if (opt_action("Delete game files", gb, "Frees the space Reprimed's copy of the game files takes. "
                                       "Saves and settings are kept, and your own game files aren't touched: you can "
                                       "set the game files up again from them."))
                            g_confirm_delete = true;
                        first_row();
                    } else {
                        if (opt_action("Yes, delete them", gb, "Deletes the extracted game files now.")) {
                            bool ok = rt_remove_game_files(g_root.c_str());
                            status = check_game_files(g_root);
                            if (ok) set_job("Game files deleted.");
                            else set_job("Couldn't delete the game files", true, "They aren't in Reprimed's data folder, "
                                         "so they were left alone.");
                            if (!status.empty()) bg_close(), g_bg = 0, g_title = false;
                            g_confirm_delete = false, files_gb = -1;
                        }
                        if (opt_action("Cancel", "", "Keeps the game files.")) g_confirm_delete = false;
                    }
                }
                if (!job_line.empty()) {  // the current step / result
                    ImGui::Dummy(ImVec2(0, 14 * sc));
                    ImGui::PushTextWrapPos(0);
                    ImGui::TextColored(failed ? theme::bad : busy ? theme::accent : theme::good, "%s", job_line.c_str());
                    if (failed && !job_hint.empty())  // (what to do next, in the rows' own text colour)
                        ImGui::TextColored(ImVec4(0.86f, 0.85f, 0.80f, 1), "%s", job_hint.c_str());
                    ImGui::PopTextWrapPos();
                }
                opt_end();
                if (g_confirm_delete && (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
                                         ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
                    g_confirm_delete = false;  // (B / Esc: back out of the question first)
                else if (!busy && !typing && !file_picker_is_open() &&
                         (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
                                              ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
                    back = true;
                ImGui::EndChild();
                ImGui::PopFont();
                ImGui::EndChild();
                if (back && !busy) {
                    settings_save();
                    g_confirm_delete = false;
                    page = MAIN, g_refocus = SETUP;
                }
                static bool test_busy = getenv("LARECOMP_LAUNCHER_SHOT") && strstr(getenv("LARECOMP_LAUNCHER_SHOT"), ":extracting");
                if (busy || test_busy) {  // extracting: everything dimmed, a progress bar in front (input waits)
                    float f = test_busy ? 0.42f : extract_progress();
                    // (while the game code is built: what's happening, on whose files - runtime/gamebuild.c)
                    bool recompiling = g_build_frac >= 0;
                    int kind = test_busy ? SETUP_NEW : (int)g_setup_kind;
                    const char *title = recompiling ? (kind == SETUP_NEW ? "Building the game" : "Updating the game")
                                        : kind == SETUP_EARLIER ? "Bringing over your game files" : "Setting up the game files";
                    const char *notes[] = {
                        !recompiling ? "From your earlier copy of Reprimed, which stays as it is."
                        : kind == SETUP_NEW ? "This only needs to be done once and may take a while."
                                            : "Once for this version; it may take a while. Your game files and saves stay."};
                    char line[200];
                    snprintf(line, sizeof line, "%s   %d%%", test_busy ? "Setting up the game files..." : job.c_str(),
                             (int)(f * 100));
                    progress_panel(ds, sc, title, line, notes, recompiling || kind == SETUP_EARLIER ? 1 : 0, f);
                }
            }

            // status (lower left) and version (lower right) - not under the Settings / Game Files windows
            if (page == MAIN && g_title) {  // (in Deface, within the picture's width)
                ImDrawList *dl = ImGui::GetWindowDrawList();
                float left = (ds.x - mw) * 0.5f, l = left + mw * 0.045f, r = left + mw - mw * 0.045f;
                float em = 0.032f * mh, ch = (g_art.cap_top - g_art.cap_bottom) * em / 32;
                float y1 = ds.y - 0.115f * mh, y2 = y1 + ch * 2.1f;  // (the two lines' capitals' tops)
                auto line = [&](float x, float y, float size, ImU32 col, const char *t) {
                    art_text(dl, x, y, size, IM_COL32(0, 0, 0, 200), t, 0, true);
                    art_text(dl, x, y, size, col, t, 0, false);
                };
                if (status.empty()) {
                    float u = ch * 1.1f;  // (a drawn check mark)
                    ImVec2 p(l, y1 - ch * 0.05f);
                    ImU32 g = IM_COL32(140, 230, 140, 255);
                    dl->AddLine(ImVec2(p.x + u * 0.1f, p.y + u * 0.55f), ImVec2(p.x + u * 0.38f, p.y + u * 0.85f), g, u * 0.16f);
                    dl->AddLine(ImVec2(p.x + u * 0.38f, p.y + u * 0.85f), ImVec2(p.x + u * 0.95f, p.y + u * 0.1f), g, u * 0.16f);
                    line(l + u * 1.4f, y1, em, IM_COL32(150, 235, 150, 255), "Game files ready.");
                    line(l, y2, em, IM_COL32(214, 196, 190, 255), "Nintendo Switch \xc2\xb7 v1.0.0");
                } else {
                    std::string st = std::string("!  ") + (busy ? "Setting up the game files..." : status.c_str());
                    line(l, y1, em, theme::u32(theme::warn), st.c_str());
                    line(l, y2, em, IM_COL32(190, 170, 165, 210), "Set up the game files to play.");
                }
                bool sync_warn;
                if (const char *t = save_sync_line(&sync_warn))  // (above them: save sync, while it's on)
                    line(l, y1 - ch * 2.1f, em, sync_warn ? theme::u32(theme::warn) : IM_COL32(214, 196, 190, 255), t);
                std::string ver = tag_label(LARECOMP_VERSION);  // Reprimed's version, larger, on the first line's baseline
                float vem = em * 1.5f, vw = art_text_w(ver.c_str(), vem, 0), nw = art_text_w("Reprimed", em, 0);
                line(r - vw, y1 + ch - ch * 1.5f, vem, IM_COL32(255, 255, 255, 255), ver.c_str());
                line(r - nw, y2, em, IM_COL32(255, 156, 120, 255), "Reprimed");
            } else if (page == MAIN) {
            ImGui::PushFont(g_font_small);
            bool sync_warn;
            if (const char *t = save_sync_line(&sync_warn)) {  // (above the status: save sync, while it's on)
                ImGui::SetCursorPos(ImVec2(x0, ds.y - 118 * s - ImGui::GetTextLineHeightWithSpacing()));
                ImGui::TextColored(sync_warn ? theme::warn : theme::text_dim, "%s", t);
            }
            ImGui::SetCursorPos(ImVec2(x0, ds.y - 118 * s));
            if (status.empty()) {
                {  // a drawn check mark (the Switch font has no ✓)
                    ImVec2 p = ImGui::GetCursorScreenPos();
                    float u = ImGui::GetTextLineHeight();
                    ImU32 g = IM_COL32(140, 230, 140, 255);
                    ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x + u * 0.1f, p.y + u * 0.55f), ImVec2(p.x + u * 0.35f, p.y + u * 0.8f), g, u * 0.12f);
                    ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x + u * 0.35f, p.y + u * 0.8f), ImVec2(p.x + u * 0.85f, p.y + u * 0.2f), g, u * 0.12f);
                    ImGui::SetCursorPosX(x0 + u * 1.3f);
                }
                ImGui::TextColored(theme::good, "Game files ready.");
                ImGui::SetCursorPosX(x0);
                ImGui::TextColored(ImVec4(0.62f, 0.80f, 0.95f, 1), "Nintendo Switch  \xc2\xb7  v1.0.0");
            } else {
                ImGui::TextColored(theme::warn, "!  %s", busy ? "Setting up the game files..." : status.c_str());
                ImGui::SetCursorPosX(x0);
                ImGui::TextDisabled("Set up the game files to play.");
            }
            if (const char *f = getenv("LARECOMP_LAUNCHER_FONT")) {  // (test) which typeface this window shows
                const char *b = strrchr(f, '/');
                ImGui::GetWindowDrawList()->AddText(ImVec2(ImGui::GetWindowPos().x + 20 * s, ImGui::GetWindowPos().y + 16 * s),
                                                    IM_COL32(255, 255, 255, 255), b ? b + 1 : f);
            }
            {  // Reprimed and the build (lower right), on the shadow banner from the right
                ImDrawList *dl = ImGui::GetWindowDrawList();
                ImFont *font = ImGui::GetFont();
                float fs = ImGui::GetFontSize(), right = ImGui::GetWindowPos().x + ds.x - 60 * s;
                auto text = [&](ImVec2 p, float size, ImU32 col, const char *t) {
                    for (float d : {2.5f, 1.5f, 0.8f}) dl->AddText(font, size, ImVec2(p.x + d * s, p.y + d * s), IM_COL32(0, 6, 14, 150), t);
                    dl->AddText(font, size, p, col, t);
                };
                std::string ver = tag_label(LARECOMP_VERSION);
                float vs = fs * 1.4f, y = ImGui::GetWindowPos().y + ds.y - 134 * s;
                ImVec2 vsz = font->CalcTextSizeA(vs, FLT_MAX, 0, ver.c_str());
                text(ImVec2(right - vsz.x, y), vs, IM_COL32(255, 255, 255, 255), ver.c_str());
                const char *name = "Reprimed";
                ImVec2 nsz = font->CalcTextSizeA(fs, FLT_MAX, 0, name);
                text(ImVec2(right - nsz.x, y + vsz.y + 2 * s), fs, theme::u32(theme::accent), name);
            }
            ImGui::PopFont();
            }
            ImGui::End();
            ImGui::PopStyleColor();
            osk_draw(g_font_menu, s * 0.7f);  // (a text field activated with the controller)
            file_picker_draw(g_font_small, g_font_menu, ds.y / 1080.0f);  // (a file or folder to choose: Game Mode)
            typed_before = ui_text_busy();

            {   // PLAY while the shader pre-load runs: wait for it (B / back: play now, the game takes what's ready)
                int done = 0, total = 0;
                bool loading = vk_preload_progress(&done, &total);
                if (autoplay) play = true, autoplay = false;
                if (play && loading) play = false, wait_shaders = true;
                if (wait_shaders && !loading) play = true, wait_shaders = false;
                if (wait_shaders && (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
                                     ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
                    play = true, wait_shaders = false;
                if (wait_shaders || wait_test) {
                    if (wait_test) done = 1234, total = 2900;
                    char line[160];
                    int sdone, stotal;
                    vk_preload_seed_progress(&sdone, &stotal);
                    if (total) snprintf(line, sizeof line, "%d of %d   %d%%", done, total, (int)(100.0 * done / total));
                    else if (stotal) snprintf(line, sizeof line, "Finding the game's shaders: %d of %d", sdone, stotal);
                    else snprintf(line, sizeof line, "Reading the shader record...");
                    char now_line[96];  // (back as bound on the keyboard: Left Alt by default, menu.mm menu_key_event)
                    snprintf(now_line, sizeof now_line, "B / %s: play now - the rest loads while you play.",
                             bind_key_label(g_bind_key[BIND_MENU_BACK]));
                    const char *notes[] = {"The game's shaders, so nothing pops in or hitches the first time you see it.",
                                           now_line};
                    progress_panel(ds, ds.y / 1080.0f, "Loading shaders", line, notes, 2, total ? (float)done / total : 0);
                }
            }

            {   // an update being installed (runtime/update.c): its progress in front
                if (updating) {
                    char line[160], title[80];
                    snprintf(title, sizeof title, "Updating to %s", upd.tag[0] == 'v' ? upd.tag + 1 : upd.tag);
                    if (upd_s == UPD_DOWNLOADING && upd.size)
                        snprintf(line, sizeof line, "Downloading: %.0f of %.0f MB", upd_f * upd.size / 1e6, upd.size / 1e6);
                    else snprintf(line, sizeof line, upd_s == UPD_DOWNLOADING ? "Downloading..." :
                                                     upd_s == UPD_INSTALLING ? "Installing..." : "Restarting...");
                    const char *notes[] = {"Your game files, saves and settings stay."};
                    progress_panel(ds, ds.y / 1080.0f, title, line, notes, 1, upd_s == UPD_DOWNLOADING ? upd_f : 1);
                }
            }

            ImGui::Render();
            ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), (VkCommandBuffer)vk_frame_cmd());
            bool shot = shot_at && ++frame == shot_at;
            vk_frame_end(shot ? getenv("LARECOMP_SHOT_PATH") ? getenv("LARECOMP_SHOT_PATH") : "build/launcher.png" : NULL);
            if (shot) exit(0);
            static int restart_in = 3;  // (installed: "Restarting..." on screen, then the new version)
            if (upd_s == UPD_DONE && --restart_in <= 0) {
                settings_save();
                update_restart();
            }
        }
    }
    // play: hand the window to the game
    settings_save();
    bg_close();
    costume_pictures_end();
    vk_imgui_backend_shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext(ctx);
    ImGui::SetCurrentContext(prev_ctx);
    g_bg = 0, g_art_tex = 0;  // (the textures belonged to this start screen's backend)
    g_start_screen = 0;
}
