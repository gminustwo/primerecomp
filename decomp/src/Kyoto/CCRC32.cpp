#include "Kyoto/CCRC32.hpp"

#include "Kyoto/CGuid.hpp"

extern "C" int isspace(int c);

namespace {

struct STable {
  uint mSums[256];

  constexpr STable() : mSums() {
    for (uint i = 0; i < 256; ++i) {
      uint sum = i;
      for (int bit = 0; bit < 8; ++bit) {
        sum = (sum & 1) != 0 ? (sum >> 1) ^ 0xedb88320 : sum >> 1;
      }
      mSums[i] = sum;
    }
  }
};
constexpr STable skTable;

inline uint Add(uint sum, uchar byte) { return skTable.mSums[(sum ^ byte) & 0xff] ^ (sum >> 8); }

inline char UpperCase(char c) { return c >= 'a' && c <= 'z' ? char(c - ' ') : c; }

} // namespace

uint CCRC32::Calculate(const void* data, uint size, uint sum) {
  const uchar* bytes = static_cast< const uchar* >(data);
  for (uint i = 0; i < size; ++i) {
    sum = Add(sum, bytes[i]);
  }
  return sum;
}

uint CCRC32::CalculateOnString(const char* text, uint sum) {
  for (; *text != '\0'; ++text) {
    sum = Add(sum, uchar(*text));
  }
  return sum;
}

uint CCRC32::CalculateOnStringIgnoreCase(const char* text, uint sum) {
  for (; *text != '\0'; ++text) {
    sum = Add(sum, uchar(UpperCase(*text)));
  }
  return sum;
}

uint CCRC32::CalculateOnString(const wchar_t* text, uint sum) {
  uint length = 0;
  while (text[length] != L'\0') {
    ++length;
  }
  return Calculate(text, length * sizeof(wchar_t), sum);
}

uint CCRC32::CalculateOnStringIgnoreWhitespace(const char* text, uint sum) {
  for (; *text != '\0'; ++text) {
    if (isspace(uchar(*text)) == 0) {
      sum = Add(sum, uchar(*text));
    }
  }
  return sum;
}

uint CCRC32::CalculateOnStringIgnoreWhitespaceIgnoreCase(const char* text, uint sum) {
  for (; *text != '\0'; ++text) {
    if (isspace(uchar(*text)) == 0) {
      sum = Add(sum, uchar(UpperCase(*text)));
    }
  }
  return sum;
}

uint CCRC32::CalculateOnGuid(const CGuid& guid) {
  const CGuid copy = guid;
  return Calculate(&copy, sizeof(copy), 0xffffffff);
}
