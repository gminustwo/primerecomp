#pragma once

#include "types.h"

class CCharExtras {
public:
  enum ECharFlags {
    kCF_Space = 1 << 0,
    kCF_LineBreak = 1 << 1,
    kCF_Letter = 1 << 2, // '@' too, like the ones after it
    kCF_Digit = 1 << 3,
    kCF_LowerCase = 1 << 4,
    kCF_UpperCase = 1 << 5,
    kCF_HexLetter = 1 << 6,
    kCF_PathSeparator = 1 << 7,
  };

  static inline bool Is(char c, int flags) { return (skAppCharFlags[uchar(c)] & flags) != 0; }

  static const uchar skAppCharFlags[256];
};
