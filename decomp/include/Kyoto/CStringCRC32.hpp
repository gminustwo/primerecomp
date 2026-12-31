#pragma once

#include "types.h"

class CInputStream;

// A text's checksum, for comparing texts without keeping them.
class CStringCRC32 {
public:
  inline CStringCRC32() : mValue(0) {}
  explicit CStringCRC32(uint value);
  CStringCRC32(uint value, const char* text); // the text is only for debugging and isn't kept
  CStringCRC32(CInputStream& in);

  void FromStream(CInputStream& in);
  static const CStringCRC32& Empty();
  static CStringCRC32 CreateFromString(const char* text);
  static CStringCRC32 CreateFromString_l(const char* text);
  inline uint GetValue() const { return mValue; } // the name is a guess
  inline bool operator==(const CStringCRC32& other) const { return mValue == other.mValue; }

private:
  uint mValue;
};
CHECK_SIZEOF(CStringCRC32, 4);
