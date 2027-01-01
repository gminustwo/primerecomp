#pragma once

#include "Kyoto/Streams/COutputStream.hpp"
#include "types.h"

// Writes bit by bit. In the GameCube game this is part of COutputStream.
class COutputBitStream {
public:
  COutputBitStream(COutputStream& out);
  ~COutputBitStream();

  void WriteBits(uint value, uint bitCount);
  void Write64Bits(ulong value);
  void WriteReal32(float value);
  void FlushBits();
  void Flush();
  COutputStream& Stream();
  ulong GetWrittenBits() const;

private:
  inline void FlushWord();
  inline void AddBits(uint value, uint bitCount);

  COutputStream& mStream;
  uint mShiftRegister;
  uint mShiftRegisterOffset; // bits still free in mShiftRegister
};
CHECK_SIZEOF(COutputBitStream, 0x10);
