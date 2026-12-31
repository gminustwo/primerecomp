#pragma once

#include "Kyoto/Streams/COutputStream.hpp"

class CMemoryOutStream : public COutputStream {
public:
  enum EOwnerShip { kOS_Owned, kOS_NotOwned };

  CMemoryOutStream(void* ptr, size_t len, EOwnerShip ownership);
  ~CMemoryOutStream() override;
  void Write(const void* ptr, size_t len) override;

private:
  void* mPtr;
  bool mOwned;
};
CHECK_SIZEOF(CMemoryOutStream, 0xa8);
