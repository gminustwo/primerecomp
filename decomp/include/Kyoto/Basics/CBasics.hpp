#pragma once

#include "types.h"

class CBasics {
public:
  static bool Init();
  static void Shutdown();

  static void FastMemCopy(void* dest, const void* src, size_t len);
  static void FastMemCopyAndFlush(void* dest, const void* src, size_t len);
  static void FastMemCopyAndStore(void* dest, const void* src, size_t len);
  static void FastMemSet(void* dest, int value, size_t len);
  static void FastMemFill(void* dest, size_t len, const void* pattern, size_t patternLen);
  static void FastZeroMemory(void* dest, size_t len);
  static void FastMemZero32ByteBlocks(void* dest, int len);

  // The first two write to one of two buffers in turn.
  static char* Stringize(const char* format, ...);
  static char* StringizeV(const char* format, __builtin_va_list args);
  static int StringizeVToBuffer(char* buf, uint len, const char* format, __builtin_va_list args);
  static int StringizeToBuffer(char* buf, uint len, const char* format, ...);
  static uint GetStringizeBufferSize();

  static bool GetTrueValue();
};
