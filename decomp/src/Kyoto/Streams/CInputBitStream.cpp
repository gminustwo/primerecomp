#include "Kyoto/Streams/CInputBitStream.hpp"

#include "Kyoto/Streams/StreamSupport.hpp"

CInputBitStream::CInputBitStream(CInputStream& in) : mStream(in), mBitWord(0), mBitOffset(0) {}

CInputBitStream::~CInputBitStream() {}

inline uint CInputBitStream::TakeBits(uint bitCount) {
  if (mBitOffset >= bitCount) {
    const uint result = (mBitWord >> ((32 - bitCount) & 31)) & low_bits(bitCount);
    mBitOffset -= bitCount;
    mBitWord <<= bitCount & 31;
    return result;
  }

  const uint missing = bitCount - mBitOffset;
  uint result = 0;
  if (mBitOffset != 0) {
    result = ((mBitWord >> ((32 - mBitOffset) & 31)) & low_bits(mBitOffset)) << (missing & 31);
  }

  const uint bytes = min_containing_bytes(missing);
  mBitOffset = 0;
  mStream.Get(&mBitWord, bytes, CInputStream::kRA_Advance);
  mBitWord = __builtin_bswap32(mBitWord);
  result |= (mBitWord >> ((32 - missing) & 31)) & low_bits(missing);
  mBitOffset = bytes * 8 - missing;
  mBitWord <<= missing & 31;
  return result;
}

uint CInputBitStream::ReadBits(uint bitCount) { return TakeBits(bitCount); }

void CInputBitStream::FlushBits() { mBitOffset = 0; }

CInputStream& CInputBitStream::Stream() {
  FlushBits();
  return mStream;
}

ulong CInputBitStream::Read64Bits() {
  const uint low = TakeBits(32);
  const uint high = TakeBits(32);
  return low | ulong(high) << 32;
}

float CInputBitStream::ReadReal32() { return __builtin_bit_cast(float, TakeBits(32)); }

uint CInputBitStream::GetReadBits() const {
  return uint(mStream.GetReadPosition()) * 8 - mBitOffset;
}
