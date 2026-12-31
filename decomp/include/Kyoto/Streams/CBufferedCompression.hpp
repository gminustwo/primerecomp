#pragma once

#include "Kyoto/Streams/CLZSSDecompressor.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Compressed data with four bytes before it: how it is compressed, and three zeros. The names of the kinds are guesses.
class CBufferedCompression {
public:
  enum EType {
    kT_Stored,
    kT_LZSS8,
    kT_LZSS16,
    kT_LZSS32,
    kT_LZSS8_3Byte,
    kT_LZSS16_3Byte,
    kT_LZSS32_3Byte,
  };

  class SDecompressionState {
  public:
    SDecompressionState(const uchar* src, uint srcLen, uchar* dest, uint destLen);

    inline bool IsDone() const { return mOut.mRemaining == 0; }

  private:
    const uchar* mSource;
    uint mSourceLen;
    ulong mSourcePosition;
    EType mType;
    CLZSSDecompressor::SDecompressionState mOut;

    friend class CBufferedCompression;
  };

  static uint GetCompressedBufferSize(uint len);
  static void CompressBuffer(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen);
  // Without a time the first one goes on to the end.
  static void DecompressBuffer(SDecompressionState& state, rstl::optional_object< float > seconds);
  static void DecompressBuffer(SDecompressionState& state, uint count);
  static void DecompressBuffer(const uchar* src, uint srcLen, uchar* dest, uint destLen);
};
CHECK_SIZEOF(CBufferedCompression::SDecompressionState, 0x40);
