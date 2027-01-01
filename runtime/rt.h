// Runtime-internal declarations.
#pragma once
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>

#include "cpu.h"
#include "platform.h"

// The log (stderr, unbuffered so nothing is lost on a crash): each LOG formatted first, then written in one go - the
// Windows CRT writes an unbuffered fprintf in pieces, ~0.4 ms a line (the 2-second stats line cost a frame 8 ms:
// a stutter every 2 s, plainest in the main menu).
void rt_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#define LOG(...) rt_log(__VA_ARGS__)
#define FATAL(...) (fprintf(stderr, "FATAL: " __VA_ARGS__), rt_fatal_trace())

// ---- address space layout (guest addresses == host addresses)
// The guest lives in a 12.5 GB window claimed at startup (see main.c); guest addresses must fit in 39 bits. macOS
// reserves 0x2_0000_0000-0x70_0000_0000, so on a computer the window is at 0x70_0000_0000. Android: a phone with a
// 39-bit address space (512 GB) has its system libraries mapped down from 0x80_0000_0000 through all of that before
// the app starts (issue #20), so there it is at 0x10_0000_0000. The game code is generated for the window it runs in
// (the Makefile's GUEST_WINDOW, which matches this; runtime/gamelib.c refuses a library made for another).
#ifndef GUEST_WINDOW
#ifdef __ANDROID__
#define GUEST_WINDOW 0x1000000000ull
#else
#define GUEST_WINDOW 0x7000000000ull
#endif
#endif
#define GUEST_LO     GUEST_WINDOW
#define GUEST_HI     (GUEST_WINDOW + 0x410000000ull)  // (room for the largest heap, HEAP_MAX_LIMIT: address space only)
#define MAIN_BASE    GUEST_WINDOW
#define SDK_BASE     (GUEST_WINDOW + 0x6000000ull)   // (main is ~75 MB in memory: past LA's sdk at main + 0x4000000)
// The code modules, in Horizon's load (and symbol lookup) order. subsdk0 (nnMedia, the movie:: library) is not
// loaded: movie:: is host code on FFmpeg (runtime/hle/movie.c), as in LAS Recomp; main + 0x5000000 is kept for it.
#define GAME_NMODULES 2
#define GAME_MODULES {{"main", MAIN_BASE}, {"sdk", SDK_BASE}}
#define HLE_BASE     (GUEST_WINDOW + 0x80000000ull)   // fake addresses for host-implemented functions
#define HLE_SIZE     0x0000100000ull
#define TLS_BASE     (GUEST_WINDOW + 0x90000000ull)
#define TLS_SIZE     0x0000100000ull
#define HLE_HEAP     (GUEST_WINDOW + 0x92000000ull)   // guest-visible memory owned by host code
#define HLE_HEAP_SIZE 0x000E000000ull
#define ALIAS_BASE   (GUEST_WINDOW + 0x100000000ull)  // alias region (svcMapMemory targets)
#define ALIAS_SIZE   0x0100000000ull
#define HEAP_BASE    (GUEST_WINDOW + 0x240000000ull)
// The game's largest heap (its startup takes as much as it can get): 3.25 GB in the Switch's 4 GB memory layout, 5 / 7
// GB in the 6 / 8 GB ones (Graphics tab "Game memory", runtime/kernel.c kernel_set_memory_layout: from the start).
// HEAP_MAX_LIMIT: the 8 GB layout's, for what is sized before the setting is read.
#define HEAP_MAX_LIMIT 0x01C0000000ull
extern uint64_t g_heap_max;
#define HEAP_MAX     g_heap_max

// ---- loader.c
typedef struct Module {
    const char *name;
    uint64_t base, size;
    uint64_t text_off, text_size, ro_off, ro_size, data_off, data_size;
    uint64_t dynamic, init, fini, init_array, init_array_sz, fini_array, fini_array_sz;
    uint64_t symtab, strtab, nsyms;
} Module;

extern Module g_modules[4];
extern int g_nmodules;
void loader_load(const char *exefs_dir);  // (again after a reboot: modules are reloaded into wiped memory)
bool loader_decompiled(void);  // the game runs the program built from decomp/, not the console's own main
// An NSO file's memory image without .bss (malloc'd; NULL: unreadable). seg: file offset, image offset, size of each
uint8_t *loader_nso_image(const char *path, uint64_t *size, uint32_t seg[3][3]);
// The decompiled program with the player's own few tables of game data in it, written to out (runtime/gamebuild.c)
bool loader_fill_decomp(const char *tmpl, const char *game_main, const char *out, char *why, size_t why_size);
uint64_t loader_find_symbol(const char *name);
const char *loader_symbol_at(uint64_t addr, uint64_t *offset);

// ---- dispatch.c
typedef void (*HostFn)(Cpu *c);
void dispatch_init(void);
GuestFn dispatch_lookup(uint64_t addr);
uint64_t hle_register(const char *name, HostFn fn);  // returns fake guest address
uint64_t hle_alias(const char *name, uint64_t target);  // such an address for one of the guest's own functions
HostFn hle_lookup_impl(const char *name);
void hle_override(uint64_t guest_addr, HostFn fn, const char *name);
void rt_fatal_trace(void) __attribute__((noreturn));
void crash_handler_install(void);  // per thread (alternate signal stack)

// ---- kernel.c
typedef struct KThread KThread;
void kernel_init(void);
void kernel_stop_threads(void (*idle)(void));  // reboot: unwind every guest thread and join it (idle: called while waiting)
void kernel_reset(void);                       // reboot: empty handle table, memory map, thread list
KThread *kernel_create_main_thread(uint64_t entry, uint64_t stack_size, int prio);
void kernel_run_main(KThread *t, uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3, uint64_t x4);
Cpu *kernel_current_cpu(void);
uint64_t kernel_stack_top(const Cpu *c);  // where the stack of the thread began

// ---- ipc.c
typedef struct Service Service;
int ipc_handle_request(Cpu *c, uint32_t handle);
uint32_t ipc_connect_named_port(const char *name);

// ---- in-place reboot (main.c): switch seeds or go back to the start screen without leaving the process
enum { RT_REBOOT_NONE, RT_REBOOT_GAME, RT_REBOOT_TITLE };  // GAME: boot the game again at once; TITLE: start screen
void rt_request_reboot(int kind);  // any thread; the window loop (ui_run) returns it and main() carries it out
int rt_reboot_requested(void);
extern volatile int g_rt_unwind;   // set while guest threads are being stopped (kernel.c)
void rt_unwind_point(void);        // guest threads: unwind to thread_main if a reboot is stopping them

// ---- ui (runtime/nvn/vulkan/device.c)
int ui_run(void);  // window loop; returns the reboot kind requested (the window stays open)

// ---- helpers
void guest_call(Cpu *c, uint64_t addr);   // call guest function at addr (saves/restores x30)
uint64_t guest_sym(const char *name);     // cached loader_find_symbol, fatal if missing
void *hle_alloc(uint64_t size);           // zeroed guest-visible memory (never freed)
extern const char *g_romfs_dir;
