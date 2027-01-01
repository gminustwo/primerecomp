// Host OS layer: everything the runtime needs that differs between macOS and Windows.
// Implementations: runtime/platform/macos.c, runtime/platform/windows.c (the Makefile picks one).
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#include "platform/win_compat.h"
#elif defined(__linux__)
#include "platform/linux_compat.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

// ---- guest address space
// Claim [lo, hi) for the guest at exactly that address, readable/writable (pages may be backed lazily).
bool plat_reserve_guest(uint64_t lo, uint64_t hi);
// Make sure [addr, addr+size) inside the guest window is backed (before the OS itself writes there, e.g.
// file reads); a no-op where the whole window is backed from the start.
void plat_commit(uint64_t addr, uint64_t size);
// In-place reboot: every page of [lo, hi) back to zero (and unbacked), the window still claimed.
bool plat_reset_guest(uint64_t lo, uint64_t hi);
// Pages of [addr, addr+size) in the guest window the CPU wrote since the last call over them (write tracking: Windows
// MEM_WRITE_WATCH), their addresses into pages[] (at most max), and the tracking reset for the range. Returns the
// count (max: maybe more), or -1 where there is no tracking (macOS; Linux without plat_guest_shared). Page size: *page.
int plat_written_pages(uint64_t addr, uint64_t size, uint64_t *pages, int max, uint64_t *page);
// Linux: [lo, hi) of the claimed window backed by shareable memory (a memfd) instead, so that plat_guest_dmabuf can hand
// pieces of it to the GPU driver (exec.c: the guest heap import). Again after plat_reset_guest. false: not available
// (no /dev/udmabuf; other systems), the window stays as it was.
bool plat_guest_shared(uint64_t lo, uint64_t hi);
// Android: a mapping of the GPU driver's, moved to addr in the claimed window (exec.c vk_heap_share). It stays there:
// plat_reset_guest empties it.
bool plat_guest_move(uint64_t addr, void *from, uint64_t size);
// A dma-buf of [addr, addr+size) of that memory (page aligned), or -1. The fd is the caller's.
int plat_guest_dmabuf(uint64_t addr, uint64_t size);
// The GPU holds that memory some other way after all (a host-pointer import): plat_written_pages stops tracking it.
void plat_guest_untrack(void);
enum { PLAT_PROT_NONE = 0, PLAT_PROT_READ = 1, PLAT_PROT_RW = 3, PLAT_PROT_RX = 5, PLAT_PROT_RWX = 7 };
int plat_protect(uint64_t addr, uint64_t size, int prot);  // 0 on success
#define PLAT_PAGE 0x4000ull  // largest page size we deal with (macOS 16K; multiple of Windows' 4K)

// ---- time
uint64_t plat_now_ns(void);                // monotonic
void plat_sleep_until_ns(uint64_t t);      // precise wait for plat_now_ns() >= t
void plat_thread_realtime(uint64_t period_ns);  // periodic timing thread (vsync): don't coalesce its timers
void plat_thread_background(void);  // work that can wait (shader builds): the game's threads come first
// The calling thread is one of the frame's critical threads: on Windows, no power throttling (EcoQoS) for it and, on a
// hybrid CPU, a preference for the performance cores (selected CPU sets; LARECOMP_PCORE=0: off). Elsewhere a no-op.
enum { PLAT_PERF_GAME, PLAT_PERF_RENDER, PLAT_PERF_VSYNC };
#ifdef _WIN32
void plat_thread_perf_core(int role);
#else
static inline void plat_thread_perf_core(int role) { (void)role; }
#endif

// ---- process
void plat_init(void);                                // first thing in main()
bool plat_exe_path(char *buf, size_t size);
void plat_exec(char *const argv[]);  // replace the process (NULL = same command line); returns only on failure
void plat_terminate(void);  // end the process now, skipping DLL teardown (exit status 0)
// The log file this run writes (primerecomp.log; the run before's is primerecomp.previous.log beside it), or "" when
// what it prints goes elsewhere (a terminal, a pipe, a file of a script's)
const char *plat_log_path(void);

// Child processes (seed generator, game-file extraction). stdout + stderr go to log_path (NULL = /dev/null).
typedef intptr_t PlatProc;  // 0 = failed to start
PlatProc plat_spawn(const char *const argv[], const char *log_path, bool append_log);
int plat_proc_wait(PlatProc p, bool block);  // exit code, or -1 while still running (block = false)
void plat_proc_background(PlatProc p);       // it comes after the game: a lower priority, and what it starts too
void plat_proc_kill(PlatProc p);             // end it and what it started (then it's gone: no wait)
bool plat_remove_tree(const char *dir);      // rm -rf
int plat_open_shared(const char *path);      // open to read (a file descriptor); it can be replaced meanwhile
bool plat_replace_file(const char *from, const char *to);  // rename over an existing file in one step (a new cache file, a save's commit)
#ifdef _WIN32
#define PLAT_EXE_SUFFIX ".exe"
#define PLAT_VENV_PYTHON "venv/Scripts/python.exe"  // relative to the venv's parent
#else
#define PLAT_EXE_SUFFIX ""
#define PLAT_VENV_PYTHON "venv/bin/python"
#endif

// ---- diagnostics
// Name of the host function containing pc (guest functions are f_<addr>), NULL if unknown.
const char *plat_symbol(uint64_t pc, uint64_t *offset);
void plat_print_backtrace(void);
void plat_fatal_notice(void);  // a fatal error is about to end the process: tell the user (Windows release: message box)
void plat_crash_handler_install(void);  // per thread where the OS needs it (alternate signal stack)
// Called by the crash handler (runtime/dispatch.c): true = fault handled (watchpoint), resume.
bool rt_fault_watch(uint64_t fault_addr, uint64_t host_pc);
void rt_fault_report(const char *what, uint64_t fault_addr, uint64_t host_pc, uint64_t host_lr) __attribute__((noreturn));

#ifdef _WIN32
// ---- raw HID input reports (runtime/hle/motion.c: a controller's gyro beside Steam Input), read-only and shared,
// without the calls Steam's overlay hooks to hide the controllers it drives from the game (SetupDi*, HidD_*, raw
// input): listed through cfgmgr32, read with ReadFile. plat_hid_each calls fn with each present HID collection's
// path and vendor / product until it returns true (then true).
typedef struct PlatHid PlatHid;
bool plat_hid_each(bool (*fn)(const char *path, unsigned vid, unsigned pid, void *ud), void *ud);
PlatHid *plat_hid_open(const char *path);  // NULL: can't (a keyboard or mouse: the system's own)
int plat_hid_read(PlatHid *h, uint8_t *buf, int cap, int ms);  // a report's bytes, its id first (an unnumbered
void plat_hid_close(PlatHid *h);                               // one's 0 left out); 0 none in time; -1 gone
#endif

#ifdef __cplusplus
}
#endif
