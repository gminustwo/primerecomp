// The decompiled game compiled for this computer's own processor (extracted/exefs/main.x86_64: tools/decomp_units.py and
// decomp_main.py --arch x86_64), instead of for the console's and then turned into C. It lives where the game's program
// always lives in guest memory and calls by address, so the console library (still recompiled) and the port reach its
// functions by the same addresses as before; the calls between the two worlds go through the adapters in native.c.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "cpu.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint64_t g_native_lo, g_native_hi;  // the program's code (0, 0: none)
static inline bool native_has(uint64_t addr) { return addr >= g_native_lo && addr < g_native_hi; }

// Loader: the program has been read to text..text + size (before it's relocated) / relocated.
void native_loaded(uint64_t text, uint64_t size);
void native_ready(void);
// The address native code calls for an import of this name (fn: the port's own; otherwise guest: the library's).
uint64_t native_import(const char *name, GuestFn fn, uint64_t guest);

void native_in(Cpu *c);                // a GuestFn: calls the native function at c->pc with c's registers
GuestFn native_original(uint64_t addr);  // the function itself, without the port's hook
void native_hook(uint64_t addr, GuestFn fn);  // calls to it go to fn from now on
// Native code ran into the library's code at pc (a function pointer or a virtual function): where to go on instead, with
// r11 = pc. Called by the platform's fault handlers; 0: not ours.
uint64_t native_fault(uint64_t pc);
// Native code divided by 0 (or the smallest number by -1) at pc: the console's processor goes on with 0 (the smallest number).
// reg: rax rcx rdx rbx rsp rbp rsi rdi r8..r15. Sets rax and rdx as it would and returns the instruction's length; 0: it isn't one.
int native_divide(uint64_t pc, uint64_t reg[16]);
// A crash in native code, or in what it called: its call stack by name (the frame pointers), for the log. The system can't
// walk these frames. regs: rax rbx rcx rdx rsi rdi r8..r15
void native_report(uint64_t pc, uint64_t sp, uint64_t bp, const uint64_t regs[14]);

#ifdef __cplusplus
}
#endif
