#pragma once

#include "rstl/string.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Four characters that name a type, kept in reading order whatever the file's byte order.
class CFourCC {
public:
  enum EPeekConstructor { kPC_Peek }; // name of the value is a guess

  CFourCC() = default;
  constexpr CFourCC(uint value) : mValue(value) {}
  constexpr CFourCC(char a, char b, char c, char d)
  : mValue(uint(uchar(a)) | uint(uchar(b)) << 8 | uint(uchar(c)) << 16 | uint(uchar(d)) << 24) {}
  explicit CFourCC(const rstl::string& text); // spaces after a shorter text
  CFourCC(CInputStream& in);
  CFourCC(CInputStream& in, EPeekConstructor);

  static CFourCC PeekFourCC(CInputStream& in);
  static bool TryParse(const rstl::string& text, CFourCC& out); // false when the text is too long

  void PutTo(COutputStream& out) const;
  size_t GetPutToSize() const;

  inline uint GetValue() const { return mValue; }

private:
  uint mValue;
};
CHECK_SIZEOF(CFourCC, 0x4);

inline bool operator==(const CFourCC& a, const CFourCC& b) { return a.GetValue() == b.GetValue(); }
inline bool operator!=(const CFourCC& a, const CFourCC& b) { return a.GetValue() != b.GetValue(); }
