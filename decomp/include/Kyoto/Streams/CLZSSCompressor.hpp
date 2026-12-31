#pragma once

#include "types.h"

// LZSS over units of one, two or four bytes. Before every eight entries stands a byte of flags, the highest bit first:
// clear for a unit copied as it is, set for a repeat. A repeat is two bytes, a length of four bits and a distance of
// twelve, or with "3Byte" a length of eight bits and a distance of sixteen. Distances are in units.
class CLZSSCompressor {
public:
  static bool CompressBuffer8(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen);
  static bool CompressBuffer16(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen);
  static bool CompressBuffer32(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen);
  static bool CompressBuffer8_3Byte(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen);
  static bool CompressBuffer16_3Byte(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen);
  static bool CompressBuffer32_3Byte(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen);
};
