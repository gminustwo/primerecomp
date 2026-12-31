#pragma once

#include "types.h"

inline uint min_containing_bytes(uint bitCount) {
  return (bitCount >> 3) + ((bitCount & 7) != 0 ? 1 : 0);
}

// Name is a guess: the lowest bits set, all of them for 32.
inline uint low_bits(uint bitCount) { return bitCount != 32 ? (1u << bitCount) - 1 : 0xffffffff; }
