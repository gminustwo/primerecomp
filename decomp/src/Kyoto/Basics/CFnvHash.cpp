#include "Kyoto/Basics/CFnvHash.hpp"

static const uint kPrime32 = 0x01000193;
static const ulong kPrime64 = 0x100000001b3;

uint CFnvHash::GetStringHash32(const char* text, uint hash) {
  for (; *text != 0; ++text) {
    hash = (hash ^ uchar(*text)) * kPrime32;
  }
  return hash;
}

uint CFnvHash::GetStringHash32(const char* text, int length, uint hash) {
  for (int i = 0; i < length; ++i) {
    hash = (hash ^ uchar(text[i])) * kPrime32;
  }
  return hash;
}

ulong CFnvHash::GetStringHash64(const char* text, ulong hash) {
  for (; *text != 0; ++text) {
    hash = (hash ^ uchar(*text)) * kPrime64;
  }
  return hash;
}

ulong CFnvHash::GetStringHash64(const char* text, int length, ulong hash) {
  for (int i = 0; i < length; ++i) {
    hash = (hash ^ uchar(text[i])) * kPrime64;
  }
  return hash;
}
