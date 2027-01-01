#pragma once

#include "types.h"

// What is left of the debugging functions in this build: nearly nothing.
extern uchar gkIDPInitialized; // whether the next one is set
extern uchar gkIsDebuggerPresent;

bool rs_debugger_is_active();
const int (*rs_set_debugger_print_hook(const int (*hook)(const char*)))(const char*);
void rs_debug_heap_report_setup(void* heap);
void rs_debug_heap_report(void* heap, const char* name);
int rs_default_popup_function(const char* text);
bool rs_is_valid_read_ptr(const void* ptr, ulong len);
bool rs_is_valid_write_ptr(void* ptr, ulong len);
bool rs_is_valid_code_ptr(const void* ptr, ulong len);
bool rs_allocate_or_verify_console();
void rs_remove_console(int);
void rs_fatal_error(); // stops with an invalid instruction
void rs_fatal_printf(const char* format, ...);
void rs_show_build_info();
void rs_register_error_handlers();
void rs_reallyfatal_printf(const char* format, ...);
void rs_set_console_visible(bool visible);
void rs_enable_console(bool enable);
void rs_breakpoint_anchor();
