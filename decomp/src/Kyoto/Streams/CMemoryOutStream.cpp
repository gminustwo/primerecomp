#include "Kyoto/Streams/CMemoryOutStream.hpp"

#include "Kyoto/Alloc/CMemory.hpp"

CMemoryOutStream::CMemoryOutStream(void* ptr, size_t len, EOwnerShip ownership)
: COutputStream(static_cast< uchar* >(ptr), len), mPtr(ptr), mOwned(ownership == kOS_Owned) {}

CMemoryOutStream::~CMemoryOutStream() {
  Flush();
  if (mOwned) {
    CMemory::Free(mPtr);
  }
}

void CMemoryOutStream::Write(const void*, size_t) {}
