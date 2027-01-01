#include "Kyoto/NCompileTimeCRC32.hpp"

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

inline uint Digit(char c) {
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

inline uint Add(uint sum, const char* digits) {
  return skTable.mSums[((Digit(digits[0]) << 4 | Digit(digits[1])) ^ sum) & 0xff] ^ (sum >> 8);
}

} // namespace

// Of an id written as 01234567-89ab-cdef-0123-456789abcdef: the bytes come as they are in memory, where the first three
// numbers are little endian. Unlike CCRC32's, the sum isn't turned around at the end.
uint NCOMPILE_TIME_CRC32::crc32guid(const char* guid) {
  uint sum = 0xffffffff;
  sum = Add(sum, guid + 6);
  sum = Add(sum, guid + 4);
  sum = Add(sum, guid + 2);
  sum = Add(sum, guid);
  sum = Add(sum, guid + 11);
  sum = Add(sum, guid + 9);
  sum = Add(sum, guid + 16);
  sum = Add(sum, guid + 14);
  sum = Add(sum, guid + 19);
  sum = Add(sum, guid + 21);
  sum = Add(sum, guid + 24);
  sum = Add(sum, guid + 26);
  sum = Add(sum, guid + 28);
  sum = Add(sum, guid + 30);
  sum = Add(sum, guid + 32);
  sum = Add(sum, guid + 34);
  return sum;
}
