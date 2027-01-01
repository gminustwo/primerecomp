// LAS Recomp entry: load modules, set up the kernel, run nn::init::Start on the main thread.
#include <SDL3/SDL.h>
#ifdef __ANDROID__
#include <SDL3/SDL_main.h>  // (main is SDL_main: SDL's Java activity calls it in libmain.so)
#endif
#include <stdarg.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "gamelib.h"
#include "paths.h"
#include "launcher_cli.h"
#include <signal.h>
#include "settings.h"
#include "hle.h"
#include "kernel.h"
#include "save_sync.h"

const char *g_romfs_dir;

// rtld normally passes these to nn::init::Start: run every module's init/fini arrays.
static void run_array(Cpu *c, uint64_t arr, uint64_t size) {
    for (uint64_t i = 0; i < size / 8; i++) {
        uint64_t fn = ((uint64_t *)arr)[i];
        if (fn) guest_call(c, fn);
    }
}

// nn::init::Start calls x2 right after nnosInitialize and x3 after nninitStartup, just before
// nnMain: SDK constructors run early, the game's run once nninitStartup has set up its heap.
// rtld runs a module's DT_INIT, which registers it (and its TLS template) with musl via
// __nnmusl_init_dso and then runs its init_array; fall back to the array if there is no DT_INIT.
static void module_init(Cpu *c, Module *m) {
    LOG("init %s (DT_INIT %llx, %llu init_array entries)\n", m->name, m->init, m->init_array_sz / 8);
    if (m->init) guest_call(c, m->init);
    else run_array(c, m->init_array, m->init_array_sz);
}

// Every module but main, last loaded first (the SDK before any subsdk linking against it)
static void rtld_init_sdk(Cpu *c) {
    for (int i = g_nmodules - 1; i > 0; i--) module_init(c, &g_modules[i]);
}
static void rtld_init_main(Cpu *c) { module_init(c, &g_modules[0]); }
static void rtld_fini(Cpu *c) { (void)c; }  // after nnMain returns: the process ends (finalizers not run)

// Claim the guest address range before anything else can map there. The host allocator places
// regions at random addresses in the same window; on a collision, re-exec for a fresh layout.
// Android: the app's process is forked from the zygote with its libraries already mapped, and can't re-exec - the
// range is claimed as this library loads, and a collision is reported by main (what holds the range: the log).
static bool g_guest_reserved __attribute__((unused));  // (read on Android only)
__attribute__((constructor(101))) static void reserve_guest_space(void) {
    // (the heap's shared mapping for the largest layout: before the settings say which - sparse until written)
    if (plat_reserve_guest(GUEST_LO, GUEST_HI)) { g_guest_reserved = true; plat_guest_shared(HEAP_BASE, HEAP_BASE + HEAP_MAX_LIMIT); return; }
#ifdef __ANDROID__
    return;
#endif
    const char *tries = getenv("LARECOMP_REEXEC");
    int n = tries ? atoi(tries) : 0;
    if (n >= 20) {
        fprintf(stderr, "FATAL: guest address range %llx-%llx is not free\n", GUEST_LO, GUEST_HI);
        exit(1);
    }
    char buf[16];
    snprintf(buf, sizeof buf, "%d", n + 1);
    setenv("LARECOMP_REEXEC", buf, 1);
    plat_exec(NULL);
    perror("re-exec");
    exit(1);
}

// ------------------------------------------------------------------ boot / in-place reboot
// Switching seeds (or vanilla) and going back to the start screen reboot the game inside this process: the window,
// GPU device, settings and shader caches stay. rt_request_reboot (menu, any thread) makes ui_run return on the
// main thread, which then: stops every guest thread (kernel_stop_threads: each unwinds at its next svc / HLE call /
// wait), resets the renderer (textures, address-keyed caches) and all per-boot host state (RT_ON_RESET hooks:
// services, HLE features, seed data, audio), empties the kernel, wipes guest memory, and boots again.
static _Atomic int g_reboot;
void rt_request_reboot(int kind) {
    LOG("[reboot] requested (%s)\n", kind == RT_REBOOT_TITLE ? "start screen" : "boot");
    g_reboot = kind;
}
int rt_reboot_requested(void) { return g_reboot; }

// LARECOMP_REBOOT_AT=<frame>:<game | title>[,...] (test): at that presented frame, boot the game again in place, or go
// back to the start screen (with LARECOMP_LAUNCHER_AUTOPLAY it plays again). Frames count on across reboots. Called by
// the presenter every frame.
void reboot_test_frame(uint64_t frame) {
    static const char *next;
    static int init;
    if (!init) { init = 1; next = getenv("LARECOMP_REBOOT_AT"); }
    long at;
    char what[128];
    if (!next || !*next || sscanf(next, "%ld:%127[^,]", &at, what) != 2 || (long)frame < at) return;
    next = strchr(next, ',');
    if (next) next++;
    rt_request_reboot(!strcmp(what, "title") ? RT_REBOOT_TITLE : RT_REBOOT_GAME);
}

#ifdef __APPLE__
extern const ResetFn __start_resets[] __asm__("section$start$__DATA$__rt_reset");
extern const ResetFn __stop_resets[] __asm__("section$end$__DATA$__rt_reset");
#elif defined(__linux__)
extern const ResetFn __start_resets[], __stop_resets[];  // (ELF: defined by the linker)
#else
// PE/COFF: .rst$a < .rst$m (entries, hle.h) < .rst$z (the linker sorts by the text after '$')
__attribute__((section(".rst$a"), used)) static const ResetFn __start_resets[1];
__attribute__((section(".rst$z"), used)) static const ResetFn __stop_resets[1];
#endif

void backend_reset(void);             // renderer: GPU idle, game textures and address-keyed caches dropped
void backend_guest_memory_reset(void);  // renderer: guest memory was replaced (re-wrap the heap)
void backend_clear_window(void);      // a black frame while the game is down

static void reboot_idle(void) {  // (main thread, while guest threads stop) keep the window alive
    SDL_Event e;
    while (SDL_PollEvent(&e))
        if (e.type == SDL_EVENT_QUIT) { LOG("window closed\n"); exit(0); }
}

static void teardown(void) {
    uint64_t t0 = plat_now_ns();
    kernel_stop_threads(reboot_idle);
    backend_clear_window();
    backend_reset();
    const ResetFn *start = __start_resets, *stop = __stop_resets;
    __asm__("" : "+r"(start), "+r"(stop));  // separate objects: keep the compiler from reasoning about them
    int n = 0;
    for (const ResetFn *p = start; p < stop; p++)
        if (*p) { (*p)(); n++; }
    kernel_reset();
    if (!plat_reset_guest(GUEST_LO, GUEST_HI)) FATAL("cannot reset guest memory\n");
    plat_guest_shared(HEAP_BASE, HEAP_BASE + HEAP_MAX_LIMIT);  // (the heap as dma-bufs again: platform.h)
    backend_guest_memory_reset();
    g_nmodules = 0;
    g_reboot = RT_REBOOT_NONE;
    LOG("[reboot] game torn down in %llums (%d reset hooks)\n", (unsigned long long)((plat_now_ns() - t0) / 1000000), n);
}

// false: the game code didn't load - back to the start screen, which builds it again (issue #148: a library its id file
// called current was another version's; that used to end the program at PLAY, from RecompLauncher straight past the
// start screen)
static bool boot(const char *root) {
    char exefs[1024], romfs[1024], npdm_path[1024];
    snprintf(exefs, sizeof exefs, "%s/exefs", root);
    snprintf(romfs, sizeof romfs, "%s/romfs", root);
    snprintf(npdm_path, sizeof npdm_path, "%s/main.npdm", exefs);
    if (!g_romfs_dir) g_romfs_dir = strdup(romfs);

    char why[512];
    if (!gamelib_load(root, why, sizeof why)) {
        LOG("[gamelib] the game code didn't load: %s - to the start screen\n", why);
        return false;
    }
    loader_load(exefs);
    { extern void settings_load(void); settings_load(); }
    {   // (the mods page's mods - runtime/modstore.c - and the texture files of mods/ as they are for this start)
        extern void store_scan(void), texmods_rescan(void), store_started(void);
        store_scan();
        texmods_rescan();
        store_started();
    }
    {   // the game's memory layout (Graphics tab "Game memory"): from this start on (runtime/kernel.c)
        extern void kernel_set_memory_layout(int gb);
        kernel_set_memory_layout(g_settings.game_memory);
    }
    kernel_init();
    dispatch_init();
    { extern void game_hooks_init(void); game_hooks_init(); }

    uint32_t stack_size = 0x100000;
    int prio = 44;
    FILE *f = fopen(npdm_path, "rb");
    if (f) {
        uint8_t meta[0x80];
        if (fread(meta, 1, sizeof meta, f) == sizeof meta && !memcmp(meta, "META", 4)) {
            prio = meta[0xE];
            stack_size = *(uint32_t *)(meta + 0x1C);
        }
        fclose(f);
    }
    LOG("main thread: prio %d, stack 0x%x\n", prio, stack_size);

    uint64_t start = loader_find_symbol("_ZN2nn4init5StartEmmPFvvES2_S2_");
    if (!start) FATAL("nn::init::Start not found\n");
    // SDK 12 nn::init::Start(thread_handle, args_region, init_sdk, init_main, fini): the SDK modules' constructors
    // run after nnosInitialize, main's just before nnMain, fini after nnMain returns
    uint64_t init_sdk = hle_register("<rtld_init_sdk>", rtld_init_sdk);
    uint64_t init_main = hle_register("<rtld_init_main>", rtld_init_main);
    uint64_t fini = hle_register("<rtld_fini>", rtld_fini);
    KThread *t = kernel_create_main_thread(start, stack_size, prio);
    kernel_run_main(t, t->handle, 0, init_sdk, init_main, fini);
    return true;
}

void rt_log(const char *fmt, ...) {
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n < 0) return;
    if (n < (int)sizeof buf) { fwrite(buf, 1, (size_t)n, stderr); return; }
    char *big = malloc((size_t)n + 1);  // (rare: a long line)
    if (!big) return;
    va_start(ap, fmt);
    vsnprintf(big, (size_t)n + 1, fmt, ap);
    va_end(ap);
    fwrite(big, 1, (size_t)n, stderr);
    free(big);
}

int main(int argc, char **argv) {
    PrimeLaunchOptions options;
    int parsed = prime_cli_parse(argc, argv, &options);
    if (parsed) return parsed;
    if (options.help) { prime_cli_help(); return 0; }
    prime_headless = options.prepare;
    // Started from RecompLauncher: the folder it keeps for the game (RECOMPLAUNCHER_DATA, {data}) is the data root,
    // so saves, settings, the log and the caches move, back up and uninstall with the game. --data-root and
    // LARECOMP_DATA_ROOT still win.
    const char *launcher_data = getenv("RECOMPLAUNCHER_DATA"), *env_root = getenv("LARECOMP_DATA_ROOT");
    if (!options.data_root[0] && !(env_root && *env_root) && launcher_data && *launcher_data)
        snprintf(options.data_root, sizeof options.data_root, "%s", launcher_data);
    if (options.data_root[0]) {
#ifdef _WIN32
        _putenv_s("LARECOMP_DATA_ROOT", options.data_root);
#else
        setenv("LARECOMP_DATA_ROOT", options.data_root, 1);
#endif
    }
#ifndef _WIN32
    if (prime_headless) signal(SIGPIPE, SIG_IGN);
#endif
    plat_init();
#ifdef _WIN32
    setvbuf(stderr, NULL, _IONBF, 0);  // the Windows CRT treats _IOLBF as full buffering
#else
    setvbuf(stderr, NULL, _IOLBF, 0);
#endif
    const char *root = "extracted";  // (in the data root)
    bool skip_launcher = getenv("LARECOMP_NO_LAUNCHER") || getenv("LARECOMP_INPUT");  // tests boot straight in
    if (options.root[0]) root = options.root;
    skip_launcher |= options.play;
    extern bool g_cli_preload_shaders;
    g_cli_preload_shaders = options.preload;
    if (g_cli_preload_shaders) skip_launcher = false;  // (the start screen shows the shaders' progress, then plays)
    extern const char *rt_version(void);  // runtime/ui/launcher.mm
#if defined(_WIN32)
    const char *os = "Windows";
#elif defined(__APPLE__)
    const char *os = "macOS";
#elif defined(__ANDROID__)
    const char *os = "Android";
#else
    const char *os = "Linux";
#endif
#if defined(__aarch64__)
    const char *arch = "arm64";
#else
    const char *arch = "x86-64";
#endif
    LOG("[version] Reprimed %s (%s, %s)\n", rt_version(), os, arch);  // (bug reports: tools/log_triage.py)
#ifdef __ANDROID__
    if (!g_guest_reserved) {  // (no re-exec here: what took the range, then out)
        FILE *m = fopen("/proc/self/maps", "r");
        char line[512];
        while (m && fgets(line, sizeof line, m)) {
            unsigned long long a = 0, b = 0;
            if (sscanf(line, "%llx-%llx", &a, &b) == 2 && a < GUEST_HI && b > GUEST_LO) LOG("[guest] taken: %s", line);
        }
        if (m) fclose(m);
        FATAL("guest address range %llx-%llx is not free in this process\n", GUEST_LO, GUEST_HI);
    }
    LOG("[guest] window %llx-%llx\n", GUEST_LO, GUEST_HI);
    skip_launcher = true;  // (for now: the start screen's setup builds the game code, which a phone can't)
#endif
    rt_paths_init();  // the data root becomes the working directory (runtime/paths.h)
    if (options.prepare) {
        if (!freopen("reprimed-setup.log", "w", stderr)) return 1;
        setvbuf(stderr, NULL, _IONBF, 0);
        int r = prime_prepare(options.game);
        if (r == 0 && !prime_cli_mark_done(options.done, true, rt_version())) {
            fprintf(stderr, "[setup] can't write %s (--done)\n", options.done);
            return 1;
        }
        return r;
    }
    if (options.play && !prime_game_ready(root)) {
        skip_launcher = false;
        prime_cli_mark_done(options.done, false, NULL);  // (RecompLauncher sets the game up again next time)
    }
    {   // (known from here: the start screen reads game files too - the shader list, runtime/nvn/vulkan/exec.c)
        char romfs[1024];
        snprintf(romfs, sizeof romfs, "%s/romfs", root);
        g_romfs_dir = strdup(romfs);
    }
    // save sync (runtime/save_sync.c: only with save_server.json in the data root): the server's newer save comes
    // down while the start screen shows, before the game reads it
    save_sync_start();
#ifdef __ANDROID__
    {   // (the GPU's memory is to be the game's heap: the window and the device first, before anything is in it)
        extern void ui_window_init(void), vk_heap_share(void);
        ui_window_init();
        vk_heap_share();
    }
#endif
    for (bool title = !skip_launcher;;) {
        if (title) {  // start screen (runtime/ui/launcher.mm): game files setup, seed choice, settings
            extern void launcher_run(const char *root);
            launcher_run(root);
        }
        recomp_saves_before_boot();  // (waits a few seconds at most for the server's answer; the save is the game's then)
        if (!boot(root)) {
            title = true;
            continue;
        }
        int kind = ui_run();  // window and input on the main thread; returns when a reboot is requested
        teardown();
        title = kind == RT_REBOOT_TITLE;
        if (title) recomp_saves_resume();  // (back on the start screen: asked again before the next PLAY)
    }
}
