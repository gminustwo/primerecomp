#pragma once

#include "types.h"

// The Fowler-Noll-Vo hash, FNV-1a: https://en.wikipedia.org/wiki/Fowler-Noll-Vo_hash_function
class CFnvHash {
public:
  static const uint skStart32 = 0x811c9dc5;
  static const ulong skStart64 = 0xcbf29ce484222325;

  static uint GetStringHash32(const char* text, uint hash);
  static uint GetStringHash32(const char* text, int length, uint hash);
  static ulong GetStringHash64(const char* text, ulong hash);
  static ulong GetStringHash64(const char* text, int length, ulong hash);
};
