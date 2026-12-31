#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

// rstl/string.hpp includes this file on its way, so the functions that take text are only declared
// for units that define MPR_GUID_TEXT first. Naming basic_string< char > here for everyone would
// change how the compiler spells it, and the checker would no longer find it.
#ifdef MPR_GUID_TEXT
namespace rstl {
template < typename C >
struct char_traits;
class rmemory_allocator;
template < typename C, typename Traits, typename Alloc >
class basic_string;
} // namespace rstl
#endif

// 128 bits that name something once and for all, usually written like
// 01234567-89ab-cdef-0123-456789abcdef.
class CGuid {
public:
  CGuid() = default;
  CGuid(CInputStream& in);
  CGuid(const char (&text)[37]);
  // One the compiler knows. The game has such ids in its instructions; how it wrote them is a guess.
  constexpr CGuid(uint data1, ushort data2, ushort data3, uchar b0, uchar b1, uchar b2, uchar b3, uchar b4, uchar b5,
                  uchar b6, uchar b7)
  : mData1(data1), mData2(data2), mData3(data3), mData4{b0, b1, b2, b3, b4, b5, b6, b7} {}

  static const CGuid skInvalidGuidBase; // all zeros

#ifdef MPR_GUID_TEXT
  typedef rstl::basic_string< char, rstl::char_traits< char >, rstl::rmemory_allocator > string;

  static CGuid FromString(const string& str);
  static bool IsGuidString(const string& str);
  void SetFromString(const string& str);
  string AsString() const;
#endif
  static uint HexDWord(const char* text);

  void PutTo(COutputStream& out) const;
  size_t GetPutToSize() const;
  uint GetHashValue() const;

  // The game compares it as two numbers.
  inline bool operator==(const CGuid& other) const {
    return Half(0) == other.Half(0) && Half(1) == other.Half(1);
  }
  inline bool operator!=(const CGuid& other) const { return !(*this == other); }
  inline bool operator<(const CGuid& other) const {
    if (mData1 != other.mData1) {
      return mData1 < other.mData1;
    }
    if (mData2 != other.mData2) {
      return mData2 < other.mData2;
    }
    if (mData3 != other.mData3) {
      return mData3 < other.mData3;
    }
    for (int i = 0; i < 8; ++i) {
      if (mData4[i] < other.mData4[i]) {
        return true;
      }
      if (mData4[i] > other.mData4[i]) {
        return false;
      }
    }
    return false;
  }

private:
  inline ulong Half(int i) const {
    ulong half;
    __builtin_memcpy(&half, reinterpret_cast< const char* >(this) + i * 8, 8);
    return half;
  }

  uint mData1; // names are guesses
  ushort mData2;
  ushort mData3;
  uchar mData4[8];
};
CHECK_SIZEOF(CGuid, 0x10);
