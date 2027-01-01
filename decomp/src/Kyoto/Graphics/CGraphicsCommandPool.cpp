#include "Kyoto/Graphics/CGraphicsCommandPool.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/new.hpp"

CGraphicsCommandPool* CGraphicsCommandPool::sInstance;

void CGraphicsCommandPool::Initialize(uint size) {
  if (sInstance == nullptr) {
    sInstance = NEW CGraphicsCommandPool(size);
  }
}

void CGraphicsCommandPool::Shutdown() {
  if (sInstance != nullptr) {
    delete sInstance;
    sInstance = nullptr;
  }
}

CGraphicsCommandPool::CGraphicsCommandPool(uint size)
: mMemory(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) uchar[size])
, mEnd(nullptr)
, mOldest(nullptr) {
  __atomic_store_n(&mOldest, mMemory.get(), __ATOMIC_RELEASE);
  mEnd = mMemory.get() + size;
  mNext = mMemory.get();
}

void* CGraphicsCommandPool::Allocate(uint size) {
  const uint rounded = (size + 3) & ~3u;
  const uint needed = rounded + uint(sizeof(uint)); // the size is in front
  uchar* end = mNext + needed;
  if (end <= mEnd) {
    while (true) {
      const uchar* oldest = __atomic_load_n(&mOldest, __ATOMIC_ACQUIRE);
      if (mNext >= oldest || end < oldest) {
        break;
      }
      CThread::YieldCurrentThread();
    }
  } else {
    // Back to the start, once nothing is in use there.
    end = mMemory.get() + needed;
    while (true) {
      const uchar* oldest = __atomic_load_n(&mOldest, __ATOMIC_ACQUIRE);
      if (mNext < oldest ? end < oldest && mEnd < oldest : end < oldest) {
        break;
      }
      CThread::YieldCurrentThread();
    }
    mNext = mMemory.get();
  }
  uint* header = reinterpret_cast< uint* >(mNext);
  *header = rounded;
  mNext += needed;
  return header + 1;
}

void CGraphicsCommandPool::Deallocate(const uchar* ptr) {
  const uint size = *reinterpret_cast< const uint* >(ptr - sizeof(uint));
  __atomic_store_n(&mOldest, ptr + size, __ATOMIC_RELEASE);
}
