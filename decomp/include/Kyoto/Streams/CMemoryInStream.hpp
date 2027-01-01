#pragma once

#include "Kyoto/Streams/CInputStream.hpp"

class CMemoryInStream : public CInputStream {
public:
  enum EOwnerShip { kOS_Owned, kOS_NotOwned };

  CMemoryInStream(void* ptr, size_t len, EOwnerShip ownership);
  CMemoryInStream(const void* ptr, size_t len);
  CMemoryInStream(const CMemoryInStream& other);
  size_t Read(void* dest, size_t len) override;
  size_t Peek(void* dest, size_t len) override;
  bool SkipBytes(size_t len) override;
};
CHECK_SIZEOF(CMemoryInStream, 0x40);
