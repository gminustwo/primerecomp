#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "types.h"

// Reads bit by bit. In the GameCube game this is part of CInputStream.
class CInputBitStream {
public:
  CInputBitStream(CInputStream& in);
  ~CInputBitStream();

  uint ReadBits(uint bitCount);
  ulong Read64Bits();
  float ReadReal32();
  void FlushBits();
  CInputStream& Stream();
  uint GetReadBits() const;

private:
  inline uint TakeBits(uint bitCount);

  CInputStream& mStream;
  uint mBitWord;
  uint mBitOffset; // bits left in mBitWord, at its top
};
CHECK_SIZEOF(CInputBitStream, 0x10);
