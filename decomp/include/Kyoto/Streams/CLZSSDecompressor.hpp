#pragma once

#include "types.h"

class CInputStream;

// Reads what CLZSSCompressor wrote, some of it at a time: each call stops once "count" more bytes are there.
class CLZSSDecompressor {
public:
  struct SDecompressionState {
    uchar* mDest;
    uchar* mDestEnd;
    uchar mFlags;
    int mFlagCount;
    uint mRemaining;

    inline SDecompressionState(uchar* dest, uint destLen)
    : mDest(dest), mDestEnd(dest + destLen), mFlags(0), mFlagCount(0), mRemaining(destLen) {}
  };

  static void DecompressBuffer8(CInputStream& in, SDecompressionState& state, uint count);
  static void DecompressBuffer16(CInputStream& in, SDecompressionState& state, uint count);
  static void DecompressBuffer32(CInputStream& in, SDecompressionState& state, uint count);
  static void DecompressBuffer8_3Byte(CInputStream& in, SDecompressionState& state, uint count);
  static void DecompressBuffer16_3Byte(CInputStream& in, SDecompressionState& state, uint count);
  static void DecompressBuffer32_3Byte(CInputStream& in, SDecompressionState& state, uint count);
};
CHECK_SIZEOF(CLZSSDecompressor::SDecompressionState, 0x20);
