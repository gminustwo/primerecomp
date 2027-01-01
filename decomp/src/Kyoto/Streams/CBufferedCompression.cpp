#include "Kyoto/Streams/CBufferedCompression.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Streams/CLZSSCompressor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/new.hpp"

namespace {
const uint kHeaderSize = 4;
}

CBufferedCompression::SDecompressionState::SDecompressionState(const uchar* src, uint srcLen, uchar* dest, uint destLen)
: mSource(src + kHeaderSize)
, mSourceLen(srcLen - kHeaderSize)
, mSourcePosition(0)
, mType(EType(src[0]))
, mOut(dest, destLen) {}

uint CBufferedCompression::GetCompressedBufferSize(uint len) { return len + kHeaderSize; }

void CBufferedCompression::CompressBuffer(const uchar* src, uint srcLen, uint destLen, uchar* dest,
                                          uint& compressedLen) {
  const uint room = destLen - kHeaderSize;
  EType type = kT_Stored;
  const uchar* best = src;
  uint bestLen = room < srcLen ? room : srcLen;
  bool found = false;
  rstl::auto_ptr< uchar > from8;
  rstl::auto_ptr< uchar > from16;
  rstl::auto_ptr< uchar > from32;

  if (srcLen % 4 == 0) {
    uint len = 0;
    rstl::auto_ptr< uchar > buffer(NEW uchar[room]);
    if (CLZSSCompressor::CompressBuffer32(src, srcLen, room, buffer.get(), len) && len < bestLen) {
      bestLen = len;
      best = buffer.get();
      from32 = buffer;
      type = kT_LZSS32;
      found = true;
    }
  }
  // The larger units are enough for what is larger than this.
  const bool small = srcLen / 32 < 0xfd;
  if (srcLen % 2 == 0 && (small || !found)) {
    uint len = 0;
    rstl::auto_ptr< uchar > buffer(NEW uchar[room]);
    if (CLZSSCompressor::CompressBuffer16(src, srcLen, room, buffer.get(), len) && len < bestLen) {
      bestLen = len;
      best = buffer.get();
      from16 = buffer;
      type = kT_LZSS16;
      found = true;
    }
  }
  if (small || !found) {
    uint len = 0;
    rstl::auto_ptr< uchar > buffer(NEW uchar[room]);
    if (CLZSSCompressor::CompressBuffer8(src, srcLen, room, buffer.get(), len) && len < bestLen) {
      bestLen = len;
      best = buffer.get();
      from8 = buffer;
      type = kT_LZSS8;
    }
  }

  compressedLen = bestLen + kHeaderSize;
  dest[0] = uchar(type);
  dest[1] = 0;
  dest[2] = 0;
  dest[3] = 0;
  CBasics::FastMemCopy(dest + kHeaderSize, best, bestLen);
}

void CBufferedCompression::DecompressBuffer(SDecompressionState& state, rstl::optional_object< float > seconds) {
  const long start = CStopwatch::Now();
  while (!state.IsDone()) {
    if (seconds.valid() && !(CStopwatch::ToSeconds(CStopwatch::Now() - start) < *seconds)) {
      break;
    }
    DecompressBuffer(state, 0x1000);
  }
}

void CBufferedCompression::DecompressBuffer(SDecompressionState& state, uint count) {
  if (state.mType == kT_Stored) {
    CBasics::FastMemCopy(state.mOut.mDest, state.mSource, state.mSourceLen);
    state.mOut.mRemaining = 0;
    return;
  }
  CMemoryInStream in(state.mSource + state.mSourcePosition, state.mSourceLen - state.mSourcePosition);
  switch (state.mType) {
  case kT_LZSS8:
    CLZSSDecompressor::DecompressBuffer8(in, state.mOut, count);
    break;
  case kT_LZSS16:
    CLZSSDecompressor::DecompressBuffer16(in, state.mOut, count);
    break;
  case kT_LZSS32:
    CLZSSDecompressor::DecompressBuffer32(in, state.mOut, count);
    break;
  case kT_LZSS8_3Byte:
    CLZSSDecompressor::DecompressBuffer8_3Byte(in, state.mOut, count);
    break;
  case kT_LZSS16_3Byte:
    CLZSSDecompressor::DecompressBuffer16_3Byte(in, state.mOut, count);
    break;
  case kT_LZSS32_3Byte:
    CLZSSDecompressor::DecompressBuffer32_3Byte(in, state.mOut, count);
    break;
  default:
    break;
  }
  state.mSourcePosition += in.GetReadPosition();
}

void CBufferedCompression::DecompressBuffer(const uchar* src, uint srcLen, uchar* dest, uint destLen) {
  SDecompressionState state(src, srcLen, dest, destLen);
  while (!state.IsDone()) {
    DecompressBuffer(state, 0xa000);
    CThread::YieldCurrentThread();
  }
}
