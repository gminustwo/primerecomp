#include "Kyoto/Basics/RAssert.hpp"

#include "Kyoto/Basics/COsContext.hpp"

extern "C" int vsnprintf(char* buf, size_t len, const char* format, __builtin_va_list args);

uchar gkIDPInitialized;
uchar gkIsDebuggerPresent;
static const int (*spPrintHook)(const char*);

// What a call of a pure virtual function ends in. The game has its own, which does nothing.
extern "C" void __cxa_pure_virtual() {}

bool rs_debugger_is_active() {
  if (!gkIDPInitialized) {
    gkIDPInitialized = true;
    gkIsDebuggerPresent = COsContext::IsDebuggerPresent();
  }
  return gkIsDebuggerPresent != 0;
}

const int (*rs_set_debugger_print_hook(const int (*hook)(const char*)))(const char*) {
  const int (*old)(const char*) = spPrintHook;
  spPrintHook = hook;
  return old;
}

void rs_debug_heap_report_setup(void*) {}

void rs_debug_heap_report(void*, const char*) {}

int rs_default_popup_function(const char*) { return 1; }

bool rs_is_valid_read_ptr(const void*, ulong) { return true; }

bool rs_is_valid_write_ptr(void*, ulong) { return true; }

bool rs_is_valid_code_ptr(const void*, ulong) { return true; }

bool rs_allocate_or_verify_console() { return false; }

void rs_remove_console(int) {}

static inline void rs_fatal_vprintf(const char* format, __builtin_va_list args) {
  char buf[0x400]; // nothing shows it
  vsnprintf(buf, sizeof(buf), format, args);
}

void rs_fatal_printf(const char* format, ...) {
  __builtin_va_list args;
  __builtin_va_start(args, format);
  rs_fatal_vprintf(format, args);
  __builtin_va_end(args);
}

void rs_show_build_info() {}

void rs_register_error_handlers() {}

void rs_reallyfatal_printf(const char*, ...) {}

void rs_set_console_visible(bool) {}

void rs_enable_console(bool) {}

void rs_breakpoint_anchor() {}

void rs_fatal_error() { __builtin_trap(); }
