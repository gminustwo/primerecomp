#pragma once

#include "types.h"

class CGuid;

// The usual checksum (polynomial 0xedb88320), without the final inversion. A sum can go on from another one.
class CCRC32 {
public:
  static uint Calculate(const void* data, uint size, uint sum);
  static uint CalculateOnString(const char* text, uint sum);
  static uint CalculateOnString(const wchar_t* text, uint sum);
  static uint CalculateOnStringIgnoreCase(const char* text, uint sum);
  static uint CalculateOnStringIgnoreWhitespace(const char* text, uint sum);
  static uint CalculateOnStringIgnoreWhitespaceIgnoreCase(const char* text, uint sum);
  static uint CalculateOnGuid(const CGuid& guid);
};
