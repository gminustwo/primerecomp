#define MPR_GUID_TEXT
#include "Kyoto/CGuid.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/string.hpp"

const CGuid CGuid::skInvalidGuidBase(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

// Bits per character: 8 is a digit, 0x40 a letter from A to F (or, by mistake, @).
struct CCharExtras {
  static const uchar skAppCharFlags[256];
};

// Anything that isn't a hexadecimal digit is 0.
static inline uint HexDigit(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  }
  if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }
  return 0;
}

// For text known to be good.
static inline uint HexDigitUnchecked(uchar c) {
  if (c <= '0') {
    return 0;
  }
  if (c <= '9') {
    return c - '0';
  }
  if (c <= 'Z') {
    return c - 'A' + 10;
  }
  return c - 'a' + 10;
}

static inline uchar HexByte(const char* text) {
  return HexDigitUnchecked(text[0]) << 4 | HexDigitUnchecked(text[1]);
}

static inline ushort HexWord(const char* text) { return HexByte(text) << 8 | HexByte(text + 2); }

CGuid::CGuid(CInputStream& in)
: mData1(in.ReadUint32()), mData2(in.ReadUint16()), mData3(in.ReadUint16()) {
  in.Get(mData4, sizeof(mData4), CInputStream::kRA_Advance);
}

CGuid::CGuid(const char (&text)[37])
: mData1(HexDWord(text))
, mData2(HexWord(text + 9))
, mData3(HexWord(text + 14))
, mData4{HexByte(text + 19), HexByte(text + 21), HexByte(text + 24), HexByte(text + 26),
         HexByte(text + 28), HexByte(text + 30), HexByte(text + 32), HexByte(text + 34)} {}

CGuid CGuid::FromString(const rstl::basic_string< char, rstl::char_traits< char >, rstl::rmemory_allocator >& str) {
  CGuid guid;
  guid.mData1 = 0;
  guid.mData2 = 0;
  guid.mData3 = 0;
  for (int i = 0; i < 8; ++i) {
    guid.mData4[i] = 0;
  }
  guid.SetFromString(str);
  return guid;
}

bool CGuid::IsGuidString(const rstl::basic_string< char, rstl::char_traits< char >, rstl::rmemory_allocator >& str) {
  if (str.size() != 36 && str.size() != 38) {
    return false;
  }
  const char* text = str.data();
  if (str.size() != 36) {
    ++text; // the braces
  }
  if (text[8] != '-' || text[13] != '-' || text[18] != '-' || text[23] != '-') {
    return false;
  }
  for (int i = 0; i < 36; ++i) {
    if (i == 8 || i == 13 || i == 18 || i == 23) {
      continue;
    }
    if ((CCharExtras::skAppCharFlags[uchar(text[i])] & 0x48) == 0) {
      return false;
    }
  }
  return true;
}

void CGuid::SetFromString(const rstl::basic_string< char, rstl::char_traits< char >, rstl::rmemory_allocator >& str) {
  if (str.size() != 36 && str.size() != 38) {
    mData1 = 0;
    mData2 = 0;
    mData3 = 0;
    for (int i = 0; i < 8; ++i) {
      mData4[i] = 0;
    }
    return;
  }
  const char* text = str.data();
  if (text[0] == '{') {
    ++text;
  }
  mData1 = 0;
  for (int i = 0; i < 8; ++i) {
    mData1 = mData1 << 4 | HexDigit(text[i]);
  }
  mData2 = 0;
  for (int i = 0; i < 4; ++i) {
    mData2 = mData2 << 4 | HexDigit(text[9 + i]);
  }
  mData3 = 0;
  for (int i = 0; i < 4; ++i) {
    mData3 = mData3 << 4 | HexDigit(text[14 + i]);
  }
  for (int i = 0; i < 2; ++i) {
    mData4[i] = HexDigit(text[19 + i * 2]) << 4 | HexDigit(text[20 + i * 2]);
  }
  for (int i = 0; i < 6; ++i) {
    mData4[2 + i] = HexDigit(text[24 + i * 2]) << 4 | HexDigit(text[25 + i * 2]);
  }
}

void CGuid::PutTo(COutputStream& out) const {
  out.WriteUint32(mData1);
  out.WriteUint16(mData2);
  out.WriteUint16(mData3);
  out.Put(mData4, sizeof(mData4));
}

size_t CGuid::GetPutToSize() const { return sizeof(CGuid); }

uint CGuid::GetHashValue() const { return mData1; }

rstl::basic_string< char, rstl::char_traits< char >, rstl::rmemory_allocator > CGuid::AsString() const {
  static const char skDigits[] = "0123456789abcdef";
  char text[] = "00000000-0000-0000-0000-000000000000";
  for (int i = 0; i < 8; ++i) {
    text[i] = skDigits[mData1 >> (28 - i * 4) & 0xf];
  }
  for (int i = 0; i < 4; ++i) {
    text[9 + i] = skDigits[mData2 >> (12 - i * 4) & 0xf];
    text[14 + i] = skDigits[mData3 >> (12 - i * 4) & 0xf];
  }
  for (int i = 0; i < 8; ++i) {
    char* out = text + (i < 2 ? 19 : 20) + i * 2;
    out[0] = skDigits[mData4[i] >> 4];
    out[1] = skDigits[mData4[i] & 0xf];
  }
  return rstl::string(text);
}

uint CGuid::HexDWord(const char* text) {
  return HexByte(text) << 24 | HexByte(text + 2) << 16 | HexByte(text + 4) << 8 | HexByte(text + 6);
}
