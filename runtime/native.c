// See native.h. The console's calling convention and the one the native program is compiled with (System V, on Windows too)
// both pass whole numbers and pointers in registers in the order of the arguments and fractions in vector registers in
// theirs, and the rest on the stack in steps of 8 bytes: one adapter each way carries every call between the two, except
// functions that return a big structure (the console passes its address in x8, not as the first argument: kSret).
#include <stdlib.h>
#include <string.h>

#include "hle.h"
#include "kernel.h"
#include "native.h"

uint64_t g_native_lo, g_native_hi;

#if defined(__x86_64__)
#define SYSV __attribute__((sysv_abi))
typedef struct { uint64_t r[6], pad[2]; __uint128_t v[8]; } OutFrame;              // native_out's registers
typedef struct { uint64_t r[6], st[8], pc, rax, rdx, pad; __uint128_t v[8]; } InFrame;  // native_enter's
_Static_assert(offsetof(OutFrame, v) == 64 && sizeof(OutFrame) == 192, "OutFrame");
_Static_assert(offsetof(InFrame, st) == 48 && offsetof(InFrame, pc) == 112 && offsetof(InFrame, v) == 144, "InFrame");

SYSV void native_out_c(OutFrame *f, uint64_t pc, const uint64_t *st);
SYSV void native_out(void);
SYSV void native_enter(InFrame *f);

__asm__(
    ".text\n.p2align 4\n.globl native_out\nnative_out:\n"  // r11: the address that was called
    "pushq %rbp\nmovq %rsp, %rbp\nsubq $192, %rsp\n"
    "movq %rdi, 0(%rsp)\nmovq %rsi, 8(%rsp)\nmovq %rdx, 16(%rsp)\nmovq %rcx, 24(%rsp)\nmovq %r8, 32(%rsp)\nmovq %r9, 40(%rsp)\n"
    "vmovaps %xmm0, 64(%rsp)\nvmovaps %xmm1, 80(%rsp)\nvmovaps %xmm2, 96(%rsp)\nvmovaps %xmm3, 112(%rsp)\n"
    "vmovaps %xmm4, 128(%rsp)\nvmovaps %xmm5, 144(%rsp)\nvmovaps %xmm6, 160(%rsp)\nvmovaps %xmm7, 176(%rsp)\n"
    "movq %rsp, %rdi\nmovq %r11, %rsi\nleaq 16(%rbp), %rdx\ncall native_out_c\n"
    "movq 0(%rsp), %rax\nmovq 8(%rsp), %rdx\nvmovaps 64(%rsp), %xmm0\nvmovaps 80(%rsp), %xmm1\n"
    "leave\nret\n"
    ".p2align 4\n.globl native_enter\nnative_enter:\n"
    "pushq %rbp\nmovq %rsp, %rbp\npushq %rbx\nsubq $8, %rsp\nmovq %rdi, %rbx\n"
    "pushq 104(%rbx)\npushq 96(%rbx)\npushq 88(%rbx)\npushq 80(%rbx)\npushq 72(%rbx)\npushq 64(%rbx)\npushq 56(%rbx)\npushq 48(%rbx)\n"
    "vmovaps 144(%rbx), %xmm0\nvmovaps 160(%rbx), %xmm1\nvmovaps 176(%rbx), %xmm2\nvmovaps 192(%rbx), %xmm3\n"
    "vmovaps 208(%rbx), %xmm4\nvmovaps 224(%rbx), %xmm5\nvmovaps 240(%rbx), %xmm6\nvmovaps 256(%rbx), %xmm7\n"
    "movq 0(%rbx), %rdi\nmovq 8(%rbx), %rsi\nmovq 16(%rbx), %rdx\nmovq 24(%rbx), %rcx\nmovq 32(%rbx), %r8\nmovq 40(%rbx), %r9\n"
    "movl $8, %eax\ncall *112(%rbx)\n"
    "movq %rax, 120(%rbx)\nmovq %rdx, 128(%rbx)\nvmovaps %xmm0, 144(%rbx)\nvmovaps %xmm1, 160(%rbx)\n"
    "movq -8(%rbp), %rbx\nleave\nret\n");

// Functions that return a big structure: the library's that the game calls, the game's that the port calls.
static const char *const kSret[] = {"_ZNK2nn3hid15VibrationPlayer11GetFileInfoEv", "_ZNK17CScriptTriggerMP118GetTriggerBoundsWREv"};
#define NSRET (sizeof kSret / sizeof *kSret)
static uint64_t sret_at[NSRET];
static bool is_sret(uint64_t pc) {
    for (unsigned i = 0; i < NSRET; i++) if (sret_at[i] == pc) return true;
    return false;
}

#define MAX_ORIG 128
static uint64_t hook_at[MAX_ORIG];
static GuestFn hook_fn[MAX_ORIG];
static int hook_n;

static __thread Cpu *t_cpu;  // whose registers the native code running on this thread was called with

static void enter(Cpu *c, uint64_t pc, uint64_t fn) {
    InFrame f;
    memcpy(f.r, c->x, sizeof f.r);
    f.st[0] = c->x[6], f.st[1] = c->x[7];
    bool sret = __builtin_expect(is_sret(fn), 0);
    if (sret) f.r[0] = c->x[8], memcpy(f.r + 1, c->x, 40), f.st[0] = c->x[5], f.st[1] = c->x[6];
    uint64_t top = kernel_stack_top(c);  // (nothing above the thread's first frame)
    for (int i = 0; i < 6; i++) f.st[2 + i] = c->sp + 8 * i + 8 <= top ? LD64(c->sp + 8 * i) : 0;
    memcpy(f.v, c->v, sizeof f.v);
    f.pc = pc;
    Cpu *prev = t_cpu;
    t_cpu = c;
    native_enter(&f);
    t_cpu = prev;
    c->x[0] = f.rax, c->x[1] = f.rdx;
    c->v[0] = f.v[0], c->v[1] = f.v[1];
}

void native_in(Cpu *c) { enter(c, c->pc, c->pc); }

SYSV void native_out_c(OutFrame *f, uint64_t pc, const uint64_t *st) {
    Cpu *c = t_cpu;
    GuestFn hook = NULL;
    if (pc < MAX_ORIG) hook = hook_fn[pc], pc = hook_at[pc];
    if (__builtin_expect(!c, 0)) FATAL("native code on a thread that isn't the game's called %llx\n", (unsigned long long)pc);
    bool sret = __builtin_expect(is_sret(pc), 0);
    if (sret) {
        memcpy(c->x, f->r + 1, 40), c->x[5] = st[0], c->x[6] = st[1], c->x[7] = st[2], c->x[8] = f->r[0];
    } else {
        memcpy(c->x, f->r, 48), c->x[6] = st[0], c->x[7] = st[1];
    }
    memcpy(c->v, f->v, sizeof f->v);
    uint64_t sp = c->sp, lr = c->x[30];
    c->sp = sp - 64;
    memcpy((void *)(uintptr_t)c->sp, st + 2, 64);
    c->x[30] = 0;
    c->pc = pc;
    if (hook) hook(c);
    else rt_dispatch(c);
    c->x[30] = lr;
    c->sp = sp;
    t_cpu = c;
    f->r[0] = sret ? f->r[0] : c->x[0];
    f->r[1] = c->x[1];
    f->v[0] = c->v[0], f->v[1] = c->v[1];
}

// ---- the port's hooks: every function starts with 8 bytes that do nothing (-fpatchable-function-entry), which become a jump
// to a stub that goes out with the hook's number. native_original enters behind them.
static uint64_t orig_at[MAX_ORIG];
static int orig_n;
#define O1(n) static void orig_##n(Cpu *c) { enter(c, orig_at[0x##n] + 8, orig_at[0x##n]); }
#define O16(h) O1(h##0) O1(h##1) O1(h##2) O1(h##3) O1(h##4) O1(h##5) O1(h##6) O1(h##7) O1(h##8) O1(h##9) O1(h##a) O1(h##b) O1(h##c) O1(h##d) O1(h##e) O1(h##f)
O16(0) O16(1) O16(2) O16(3) O16(4) O16(5) O16(6) O16(7)
#define P16(h) orig_##h##0, orig_##h##1, orig_##h##2, orig_##h##3, orig_##h##4, orig_##h##5, orig_##h##6, orig_##h##7, \
               orig_##h##8, orig_##h##9, orig_##h##a, orig_##h##b, orig_##h##c, orig_##h##d, orig_##h##e, orig_##h##f
static const GuestFn orig_fn[MAX_ORIG] = {P16(0), P16(1), P16(2), P16(3), P16(4), P16(5), P16(6), P16(7)};

GuestFn native_original(uint64_t addr) {
    for (int i = 0; i < orig_n; i++) if (orig_at[i] == addr) return orig_fn[i];
    if (orig_n == MAX_ORIG) FATAL("too many hooks into the native game\n");
    orig_at[orig_n] = addr;
    return orig_fn[orig_n++];
}

#define HOOK_STUBS (HLE_BASE + HLE_SIZE - 0x2000)  // (behind the import stubs: dispatch.c MAX_HLE * 16 bytes)

static void hook_write(int i) {
    uint64_t at = HOOK_STUBS + 32ull * i, fn = hook_at[i], k = (uint64_t)i;
    // mov r11, i; jmp *[rip + 0]; native_out
    uint8_t s[32] = {0x49, 0xBB, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0x25, 0, 0, 0, 0};
    uint64_t out = (uint64_t)(uintptr_t)native_out;
    memcpy(s + 2, &k, 8), memcpy(s + 16, &out, 8);
    plat_protect(at & ~4095ull, 4096, PLAT_PROT_RWX);
    memcpy((void *)(uintptr_t)at, s, 24);
    plat_protect(at & ~4095ull, 4096, PLAT_PROT_RX);
    static const uint8_t nop[8] = {0x0F, 0x1F, 0x84, 0, 0, 2, 0, 0};
    if (memcmp((void *)(uintptr_t)fn, nop, 8) && memcmp((void *)(uintptr_t)fn, "\x0F\x1F\x84\0\0\0\0\0", 8))
        FATAL("native: no room for a hook at %llx\n", (unsigned long long)fn);
    uint64_t jump = 0xE9ull | (uint64_t)(uint32_t)(at - (fn + 5)) << 8 | 0x909090ull << 40;
    plat_protect(fn & ~4095ull, 4096, PLAT_PROT_RWX);
    __atomic_store_n((uint64_t *)(uintptr_t)fn, jump, __ATOMIC_SEQ_CST);  // (functions are 16-byte aligned)
    plat_protect(fn & ~4095ull, 4096, PLAT_PROT_RX);
}

void native_hook(uint64_t addr, GuestFn fn) {
    for (int i = 0; i < hook_n; i++) if (hook_at[i] == addr) { hook_fn[i] = fn; return; }
    if (hook_n == MAX_ORIG) FATAL("too many hooks into the native game\n");
    hook_at[hook_n] = addr, hook_fn[hook_n] = fn;
    hook_write(hook_n++);
}

// ---- imports: the stub at each address of dispatch.c's host functions (16 bytes apart), for native code that calls it
static void write_stubs(void) {
    plat_commit(HLE_BASE, HLE_SIZE);
    plat_protect(HLE_BASE, HLE_SIZE, PLAT_PROT_RW);
    uint64_t cell = HLE_BASE + HLE_SIZE - 0x1000, n = (HOOK_STUBS - HLE_BASE) / 16;
    *(uint64_t *)(uintptr_t)cell = (uint64_t)(uintptr_t)native_out;
    for (uint64_t i = 0; i < n; i++) {
        uint64_t at = HLE_BASE + 16 * i;
        uint8_t s[16] = {0x4C, 0x8D, 0x1D, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF, 0x25};  // lea r11, [rip - 7]; jmp *[rip + ..]
        int32_t d = (int32_t)(cell - (at + 13));
        memcpy(s + 9, &d, 4);
        memcpy((void *)(uintptr_t)at, s, 16);
    }
    plat_protect(HLE_BASE, HLE_SIZE, PLAT_PROT_RX);
}

// vsnprintf: the two conventions keep the arguments of a va_list differently. Each conversion is given to the host's own
// snprintf with its one argument.
static uint64_t va_int(uint32_t *ap) {  // {gp_offset, fp_offset, overflow_arg_area, reg_save_area}
    uint64_t *over = (uint64_t *)(ap + 2), at;
    if (ap[0] < 48) at = over[1] + ap[0], ap[0] += 8;
    else at = over[0], over[0] += 8;
    return LD64(at);
}
static double va_dbl(uint32_t *ap) {
    uint64_t *over = (uint64_t *)(ap + 2), at;
    if (ap[1] < 176) at = over[1] + ap[1], ap[1] += 16;
    else at = over[0], over[0] += 8;
    double d;
    memcpy(&d, (void *)(uintptr_t)at, 8);
    return d;
}
static void native_vsnprintf(Cpu *c) {
    char *out = (char *)(uintptr_t)c->x[0];
    size_t size = c->x[1], n = 0;
    const char *p = (const char *)(uintptr_t)c->x[2];
    uint32_t ap[6];
    memcpy(ap, (void *)(uintptr_t)c->x[3], 24);
    char part[512], spec[48], *big = NULL;
#define PUT(s, len) do { size_t l_ = (len); if (n < size) memcpy(out + n, s, l_ < size - n ? l_ : size - n); n += l_; } while (0)
    while (*p) {
        const char *q = strchr(p, '%');
        if (!q) q = p + strlen(p);
        PUT(p, (size_t)(q - p));
        p = q;
        if (!*p) break;
        size_t k = 0;
        int stars[2], ns = 0, lng = 0, prec = -1;
        spec[k++] = *p++;
        while (*p && strchr("-+ #0123456789.*", *p) && k < 30) {
            if (*p == '*') {
                stars[ns < 2 ? ns : 1] = (int)va_int(ap);
                k += (size_t)snprintf(spec + k, 14, "%d", stars[ns < 2 ? ns : 1]);
                ns++, p++;
            } else spec[k++] = *p++;
        }
        spec[k] = 0;
        const char *dot = strchr(spec, '.');
        if (dot) prec = atoi(dot + 1);
        while (*p && strchr("hlLqjzt", *p)) {
            if (*p == 'h') lng--; else lng = lng > 0 ? 2 : *p == 'l' ? 1 : 2;
            p++;
        }
        char v = *p ? *p++ : 0;
        int len = 0;
        const char *from = part;
        switch (v) {
        case 'd': case 'i': {
            int64_t x = (int64_t)va_int(ap);
            x = lng > 0 ? x : lng == 0 ? (int32_t)x : lng == -1 ? (int16_t)x : (int8_t)x;
            strcpy(spec + k, "lld"), len = snprintf(part, sizeof part, spec, (long long)x);
            break;
        }
        case 'u': case 'x': case 'X': case 'o': {
            uint64_t x = va_int(ap);
            x = lng > 0 ? x : lng == 0 ? (uint32_t)x : lng == -1 ? (uint16_t)x : (uint8_t)x;
            spec[k] = 'l', spec[k + 1] = 'l', spec[k + 2] = v, spec[k + 3] = 0;
            len = snprintf(part, sizeof part, spec, (unsigned long long)x);
            break;
        }
        case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': case 'a': case 'A':
            spec[k] = v, spec[k + 1] = 0, len = snprintf(part, sizeof part, spec, va_dbl(ap));
            break;
        case 'c': spec[k] = 'c', spec[k + 1] = 0, len = snprintf(part, sizeof part, spec, (int)va_int(ap)); break;
        case 'p': len = snprintf(part, sizeof part, "0x%llx", (unsigned long long)va_int(ap)); break;
        case 's': {
            const char *s = (const char *)(uintptr_t)va_int(ap);
            if (!s) s = "(null)";
            if (k == 1) { from = s, len = (int)strlen(s); break; }
            spec[k] = 's', spec[k + 1] = 0;
            size_t room = (prec >= 0 ? strnlen(s, (size_t)prec) : strlen(s)) + 512;
            if (room > sizeof part) from = big = malloc(room);
            len = snprintf(big ? big : part, room > sizeof part ? room : sizeof part, spec, s);
            break;
        }
        case '%': part[0] = '%', len = 1; break;
        default: FATAL("native vsnprintf: conversion '%c' in \"%s\"\n", v, (const char *)(uintptr_t)c->x[2]);
        }
        PUT(from, len > 0 ? (size_t)len : 0);
        free(big), big = NULL;
    }
    if (size) out[n < size ? n : size - 1] = 0;
    c->x[0] = (uint64_t)(int64_t)(int32_t)n;
}

uint64_t native_import(const char *name, GuestFn fn, uint64_t guest) {
    if (!strcmp(name, "vsnprintf")) fn = native_vsnprintf;
    uint64_t at = fn ? hle_register(name, fn) : guest ? hle_alias(name, guest) : hle_register(name, NULL);
    for (unsigned i = 0; i < NSRET; i++) if (!strcmp(kSret[i], name)) sret_at[i] = at;
    return at;
}

void native_loaded(uint64_t text, uint64_t size) {
    g_native_lo = text, g_native_hi = text + size;
    write_stubs();
}

void native_ready(void) {
    for (unsigned i = 0; i < NSRET; i++) {
        uint64_t a = loader_find_symbol(kSret[i]);
        if (native_has(a)) sret_at[i] = a;
    }
    int e = plat_protect(g_native_lo & ~4095ull, (g_native_hi - (g_native_lo & ~4095ull) + 4095) & ~4095ull, PLAT_PROT_RX);
    for (int i = 0; i < hook_n; i++) hook_write(i);  // (started again in place: the program was read anew)
    if (e) FATAL("native: the code could not be made executable\n");
    LOG("[native] the game runs as this processor's own code, %.1f MB at %llx\n", (g_native_hi - g_native_lo) / 1048576.0,
        (unsigned long long)g_native_lo);
}

uint64_t native_fault(uint64_t pc) {
    if (!g_native_hi || !t_cpu || pc < SDK_BASE || pc >= SDK_BASE + g_modules[1].size) return 0;
    static int said;
    uint64_t off;
    const char *s = loader_symbol_at(pc, &off);
    if (__atomic_fetch_add(&said, 1, __ATOMIC_RELAXED) < 40)
        LOG("[native] a call by address into the console library: %llx %s\n", (unsigned long long)pc, s ? s : "?");
    return (uint64_t)(uintptr_t)native_out;
}

int native_divide(uint64_t pc, uint64_t reg[16]) {
    if (!native_has(pc)) return 0;
    const uint8_t *q = (const uint8_t *)(uintptr_t)pc;
    uint8_t rex = (*q & 0xF0) == 0x40 ? *q++ : 0;  // (a 16-bit one, 66 F7, the compiler doesn't make: it widens them)
    if (*q++ != 0xF7 || (*q & 0x30) != 0x30) return 0;
    uint8_t mod = *q >> 6, rm = *q & 7;
    bool wide = rex & 8, is_signed = *q++ & 8;
    uint64_t by, at = 0;  // the divisor
    if (mod == 3) {
        by = reg[rm | (rex & 1) << 3];
    } else {
        int32_t d = 0;
        bool rip = false;
        if (rm == 4) {
            uint8_t sib = *q++;
            int index = (sib >> 3 & 7) | (rex & 2) << 2;
            if (index != 4) at = reg[index] << (sib >> 6);
            if ((sib & 7) == 5 && mod == 0) memcpy(&d, q, 4), q += 4;
            else at += reg[(sib & 7) | (rex & 1) << 3];
        } else if (rm == 5 && mod == 0) {
            memcpy(&d, q, 4), q += 4, rip = true;
        } else at = reg[rm | (rex & 1) << 3];
        if (mod == 1) d = (int8_t)*q++;
        if (mod == 2) memcpy(&d, q, 4), q += 4;
        at += (uint64_t)(int64_t)d + (rip ? (uint64_t)(uintptr_t)q : 0);
        by = wide ? LD64(at) : LD32(at);
    }
    if (!wide) by = (uint32_t)by;
    uint64_t n = wide ? reg[0] : (uint32_t)reg[0];
    if (by && !(is_signed && by == (wide ? ~0ull : 0xFFFFFFFFull))) return 0;  // (something else is wrong)
    static int said;
    uint64_t off;
    const char *s = loader_symbol_at(pc, &off);
    if (__atomic_fetch_add(&said, 1, __ATOMIC_RELAXED) < 20)
        LOG("[native] a division %s in %s+%llx: goes on as the console does\n", by ? "too big" : "by 0", s ? s : "?", (unsigned long long)off);
    reg[0] = by ? n : 0;
    reg[2] = by ? 0 : n;
    return (int)(q - (const uint8_t *)(uintptr_t)pc);
}

static void where(const char *what, uint64_t pc) {
    uint64_t off = 0;
    const char *s = pc >= GUEST_LO && pc < GUEST_HI ? loader_symbol_at(pc, &off) : NULL;
    if (s) fprintf(stderr, "  %s %llx %s+%llx\n", what, (unsigned long long)pc, s, (unsigned long long)off);
    else {
        s = plat_symbol(pc, &off);
        fprintf(stderr, "  %s %llx %s+%llx\n", what, (unsigned long long)pc, s ? s : "?", (unsigned long long)off);
    }
}

void native_report(uint64_t pc, uint64_t sp, uint64_t bp, const uint64_t r[14]) {
    fprintf(stderr, "native game: crash, registers\n");
    static const char *const n[] = {"rax", "rbx", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"};
    for (int i = 0; i < 14; i++) fprintf(stderr, "  %-3s %016llx%s", n[i], (unsigned long long)r[i], i % 4 == 3 || i == 13 ? "\n" : "");
    where("at", pc);
    if (!native_has(pc)) where("on the stack:", LD64(sp));
    for (int i = 0; i < 40 && bp > sp && bp - sp < (256u << 20) && !(bp & 7); i++) {
        where("from", LD64(bp + 8));
        sp = bp, bp = LD64(bp);
    }
}

#else  // no native program for this processor yet

void native_in(Cpu *c) { (void)c; }
void native_loaded(uint64_t text, uint64_t size) { (void)text, (void)size; }
void native_ready(void) {}
uint64_t native_import(const char *name, GuestFn fn, uint64_t guest) { return guest ? guest : hle_register(name, fn); }
GuestFn native_original(uint64_t addr) { (void)addr; return NULL; }
void native_hook(uint64_t addr, GuestFn fn) { (void)addr, (void)fn; }
uint64_t native_fault(uint64_t pc) { (void)pc; return 0; }
int native_divide(uint64_t pc, uint64_t reg[16]) { (void)pc, (void)reg; return 0; }
void native_report(uint64_t pc, uint64_t sp, uint64_t bp, const uint64_t r[14]) { (void)pc, (void)sp, (void)bp, (void)r; }

#endif
