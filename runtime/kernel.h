// Kernel object types shared by kernel.c and the IPC/service layer.
#pragma once
#include <setjmp.h>

#include "rt.h"

#define STACK_BASE (GUEST_WINDOW + 0x200000000ull)  // (rt.h)
#define STACK_SIZE 0x0040000000ull

typedef enum { KOBJ_THREAD = 1, KOBJ_EVENT, KOBJ_SESSION, KOBJ_SHMEM, KOBJ_TMEM } KType;
typedef enum { WAIT_NONE = 0, WAIT_MUTEX, WAIT_CONDVAR, WAIT_ARBITER } WaitKind;

typedef struct KObject {
    KType type;
    int refs;
    bool signaled;
} KObject;

typedef KObject KEvent;

#if defined(_WIN32) && defined(__x86_64__)
int rt_setjmp(uint64_t *buf) __attribute__((returns_twice));
void rt_longjmp(uint64_t *buf) __attribute__((noreturn));
#endif
struct KThread {
    KObject obj;  // signaled when the thread exits
    Cpu cpu;
#ifdef _WIN32
    uintptr_t host;  // (platform/windows_threads.h: a stack reserved, not committed)
#else
    pthread_t host;
#endif
    uint64_t entry, tlr, id, stack_top;
    uint32_t handle;
    int prio, core;
    bool cancel, in_sync_wait;
    // wait state (protected by g_klock)
    WaitKind wait_kind;
    uint64_t wait_addr, wait_mutex;
    uint32_t wait_tag, wait_result;
    KThread *wnext;
    KThread *snext;        // in WaitSynchronization (g_syncwaiters)
    pthread_cond_t cond;   // each thread sleeps on its own condition; wakers signal it directly
    // in-place reboot (kernel_stop_threads): thread_main's setjmp point, where the thread unwinds to and ends
#if defined(_WIN32) && defined(__x86_64__)  // (our own, kernel.c: the C library's longjmp looks for handlers on the way back,
                                            // and the native game's code has no tables for that: runtime/native.h)
    uint64_t unwind[32];
#define thread_setjmp(t) rt_setjmp((t)->unwind)
#define thread_longjmp(t) rt_longjmp((t)->unwind)
#else
    jmp_buf unwind;
#define thread_setjmp(t) setjmp((t)->unwind)
#define thread_longjmp(t) longjmp((t)->unwind, 1)
#endif
    bool started, finished;
    KThread *anext;        // every thread of this boot (g_klock)
    uint64_t last_fn, last_fn_lr;  // (debug, with the function profiler on: the last guest function entered)
};

typedef struct KSharedMem {
    KObject obj;
    uint64_t size, guest_addr;  // guest_addr: where the guest mapped it (0 if not mapped)
    void (*on_map)(struct KSharedMem *s);  // HLE owner fills initial contents
    void *owner;
} KSharedMem;

KSharedMem *kernel_create_shared_memory(uint64_t size, void (*on_map)(KSharedMem *), uint32_t *handle);

typedef struct {
    KObject obj;
    uint64_t addr, size;
} KTransferMem;

extern pthread_mutex_t g_klock;
extern KThread *g_waitlist;

KObject *handle_get(uint32_t h);
uint32_t kernel_new_handle(KObject *o);
void kernel_signal(KObject *o);  // caller holds g_klock
KEvent *kernel_create_event_pair(uint32_t *writable, uint32_t *readable);
KThread *kernel_current_thread(void);
uint64_t kernel_heap_size(void);  // bytes from HEAP_BASE set by SetHeapSize
