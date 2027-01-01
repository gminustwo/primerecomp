#include "Kyoto/Streams/COutputBitStream.hpp"

#include "Kyoto/Streams/StreamSupport.hpp"

COutputBitStream::COutputBitStream(COutputStream& out)
: mStream(out), mShiftRegister(0), mShiftRegisterOffset(32) {}

COutputBitStream::~COutputBitStream() { FlushWord(); }

inline void COutputBitStream::FlushWord() {
  if (mShiftRegisterOffset < 32) {
    mShiftRegister = __builtin_bswap32(mShiftRegister);
    mStream.Put(&mShiftRegister, min_containing_bytes(32 - mShiftRegisterOffset));
    mShiftRegister = 0;
    mShiftRegisterOffset = 32;
  }
}

inline void COutputBitStream::AddBits(uint value, uint bitCount) {
  const uint offset = mShiftRegisterOffset;
  if (offset >= bitCount) {
    mShiftRegister |= (value & low_bits(bitCount)) << ((offset - bitCount) & 31);
    mShiftRegisterOffset = offset - bitCount;
  } else {
    const uint rest = bitCount - offset;
    mShiftRegister |= (value >> (rest & 31)) & low_bits(offset);
    mShiftRegisterOffset = 0;
    FlushWord();
    mShiftRegister = (value & low_bits(rest)) << ((32 - rest) & 31);
    mShiftRegisterOffset -= rest;
  }
}

void COutputBitStream::FlushBits() { FlushWord(); }

ulong COutputBitStream::GetWrittenBits() const {
  return mStream.GetWrittenBytes() * 8 - mShiftRegisterOffset + 32;
}

void COutputBitStream::WriteBits(uint value, uint bitCount) { AddBits(value, bitCount); }

void COutputBitStream::Flush() {
  FlushWord();
  mStream.Flush();
}

COutputStream& COutputBitStream::Stream() {
  FlushWord();
  return mStream;
}

// The lower half goes first.
void COutputBitStream::Write64Bits(ulong value) {
  AddBits(uint(value), 32);
  AddBits(uint(value >> 32), 32);
}

void COutputBitStream::WriteReal32(float value) { AddBits(__builtin_bit_cast(uint, value), 32); }
