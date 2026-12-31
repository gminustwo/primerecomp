#include "Kyoto/Basics/CBasics.hpp"

extern "C" int vsnprintf(char* buf, size_t len, const char* format, __builtin_va_list args);

static const uint skBufferLen = 0x200;
static uchar sNextBuffer;
static char sBuffers[2][skBufferLen + 1];

static char* GetNextBuffer() {
  char* buf = sBuffers[sNextBuffer];
  sNextBuffer = (sNextBuffer + 1) % 2;
  return buf;
}

uint CBasics::GetStringizeBufferSize() { return skBufferLen; }

char* CBasics::StringizeV(const char* format, __builtin_va_list args) {
  char* buf = GetNextBuffer();
  vsnprintf(buf, skBufferLen, format, args);
  return buf;
}

int CBasics::StringizeVToBuffer(char* buf, uint len, const char* format, __builtin_va_list args) {
  return vsnprintf(buf, len, format, args);
}

char* CBasics::Stringize(const char* format, ...) {
  __builtin_va_list args;
  __builtin_va_start(args, format);
  char* buf = StringizeV(format, args);
  __builtin_va_end(args);
  return buf;
}

int CBasics::StringizeToBuffer(char* buf, uint len, const char* format, ...) {
  __builtin_va_list args;
  __builtin_va_start(args, format);
  const int count = StringizeVToBuffer(buf, len, format, args);
  __builtin_va_end(args);
  return count;
}

void CBasics::FastMemFill(void* dest, size_t len, const void* pattern, size_t patternLen) {
  const size_t begin = reinterpret_cast< size_t >(dest);
  const size_t end = begin + len;
  size_t out = begin;
  if (len >= patternLen) {
    // What is written is copied again, twice as much each time.
    FastMemCopy(dest, pattern, patternLen);
    out += patternLen;
    while (out + patternLen < end) {
      FastMemCopy(reinterpret_cast< void* >(out), dest, patternLen);
      out += patternLen;
      patternLen *= 2;
    }
    pattern = dest;
  }
  if (out < end) {
    FastMemCopy(reinterpret_cast< void* >(out), pattern, end - out);
  }
}

bool CBasics::GetTrueValue() { return true; }
