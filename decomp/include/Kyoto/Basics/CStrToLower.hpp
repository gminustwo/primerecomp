#pragma once

#include "Kyoto/Basics/CCharExtras.hpp"
#include "types.h"

// Turns a text into lower case, or leaves it alone when it has no capitals.
class CStrToLower {
public:
  inline explicit CStrToLower(const char* text) : mText(text), mCapitals(0) {
    const char* end = text;
    for (; *end != 0; ++end) {
      mCapitals |= CCharExtras::skAppCharFlags[uchar(*end)] & CCharExtras::kCF_UpperCase;
    }
    mLength = end - text;
  }

  // Returns the text itself when there is nothing to convert.
  const char* Convert(char* buffer);

  inline bool HasCapitals() const { return mCapitals != 0; }
  inline uint GetLength() const { return mLength; }

private:
  const char* mText;
  uint mLength;
  uint mCapitals;
};
CHECK_SIZEOF(CStrToLower, 0x10);
