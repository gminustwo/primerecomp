#include "Kyoto/Streams/CMemoryInStream.hpp"

CMemoryInStream::CMemoryInStream(void* ptr, size_t len, EOwnerShip ownership)
: CInputStream(ptr, len, ownership == kOS_Owned) {
  mInMemory = true;
}

CMemoryInStream::CMemoryInStream(const void* ptr, size_t len) : CInputStream(ptr, len) {
  mInMemory = true;
}

// The copy starts where the other one is: its positions begin at 0.
CMemoryInStream::CMemoryInStream(const CMemoryInStream& other)
: CInputStream(static_cast< const void* >(other.mPtr + other.mReadPosition),
               other.mLen - other.mReadPosition) {
  mInMemory = true;
}

size_t CMemoryInStream::Read(void*, size_t) { return 0; }

size_t CMemoryInStream::Peek(void*, size_t) { return 0; }

bool CMemoryInStream::SkipBytes(size_t len) { return mReadPosition + len <= mLen; }
