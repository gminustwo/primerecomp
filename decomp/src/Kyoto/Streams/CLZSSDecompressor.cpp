#include "Kyoto/Streams/CLZSSDecompressor.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

namespace {

template < typename T, uint kMinLength, bool kThreeBytes >
inline void Decompress(CInputStream& in, CLZSSDecompressor::SDecompressionState& state, uint count) {
  const uchar* end = state.mDest + count;
  while (state.mDest < end && state.mDest < state.mDestEnd) {
    if (state.mFlagCount == 0) {
      state.mFlags = in.ReadUint8();
      state.mFlagCount = 8;
    }
    if ((state.mFlags & 0x80) == 0) {
      in.Get(state.mDest, sizeof(T), CInputStream::kRA_Advance);
      state.mDest += sizeof(T);
    } else {
      ulong length;
      ulong distance;
      if (kThreeBytes) {
        length = in.ReadUint8() + kMinLength;
        const uint high = in.ReadUint8();
        distance = high << 8 | in.ReadUint8();
      } else {
        const uint first = in.ReadUint8();
        length = (first >> 4) + kMinLength;
        distance = (first & 0xf) << 8 | in.ReadUint8();
      }
      T* dest = reinterpret_cast< T* >(state.mDest);
      for (ulong i = 0; i < length; ++i) {
        dest[i] = (dest - distance)[i];
      }
      state.mDest += length * sizeof(T);
    }
    --state.mFlagCount;
    state.mFlags <<= 1;
  }
  state.mRemaining = uint(state.mDestEnd - state.mDest);
}

} // namespace

void CLZSSDecompressor::DecompressBuffer8(CInputStream& in, SDecompressionState& state, uint count) {
  Decompress< uchar, 3, false >(in, state, count);
}

void CLZSSDecompressor::DecompressBuffer16(CInputStream& in, SDecompressionState& state, uint count) {
  Decompress< ushort, 2, false >(in, state, count);
}

void CLZSSDecompressor::DecompressBuffer32(CInputStream& in, SDecompressionState& state, uint count) {
  Decompress< uint, 1, false >(in, state, count);
}

void CLZSSDecompressor::DecompressBuffer8_3Byte(CInputStream& in, SDecompressionState& state, uint count) {
  Decompress< uchar, 3, true >(in, state, count);
}

void CLZSSDecompressor::DecompressBuffer16_3Byte(CInputStream& in, SDecompressionState& state, uint count) {
  Decompress< ushort, 2, true >(in, state, count);
}

void CLZSSDecompressor::DecompressBuffer32_3Byte(CInputStream& in, SDecompressionState& state, uint count) {
  Decompress< uint, 1, true >(in, state, count);
}
