#include "Kyoto/Animation/CAnimFragMem.hpp"

#include "rstl/new.hpp"

CAnimFragMem::CAnimFragMem() : mCurrent(nullptr) {
  mCurrent = CFragMemPool::NewPool(0, 0x100);
  mPrevious = CFragMemPool::NewPool(0, 0x100);
}

CFragMemPool* CAnimFragMem::Init(int size) {
  mCurrent = CFragMemPool::NewPool(0, size);
  mPrevious = CFragMemPool::NewPool(0, size);
  return mCurrent;
}

CFragMemPool* CFragMemPool::NewPool(int size, int needed) {
  if (size <= 0x100) {
    size = 0x100;
  }
  if (size > 0xffff) {
    size = 0x10000;
  }
  if (size <= needed + int(sizeof(CFragMemPool))) {
    size = needed + int(sizeof(CFragMemPool));
  }
  const int total = (size + 0x3f) & ~0x3f;
  return ::new (CMemoryPooled::AllocPooled(total, true, (IAllocator::ECategory)10, nullptr)) CFragMemPool(total);
}

CAnimFragMem::~CAnimFragMem() {
  if (CFragMemPool* pool = mCurrent) {
    mCurrent = nullptr;
    delete pool;
  }
  if (CFragMemPool* pool = mPrevious) {
    mPrevious = nullptr;
    delete pool;
  }
}

void CAnimFragMem::Swap() {
  CFragMemPool* const old = mCurrent;
  mCurrent = mPrevious;
  mPrevious = old;
  Clear();
}

// The largest one is the last one: it alone is kept.
void CAnimFragMem::Clear() {
  mCurrent->Clear();
  for (CFragMemPool* next = mCurrent->mNext.get(); next != nullptr; next = next->mNext.get()) {
    next->Clear();
    mCurrent->mNext.release();
    delete mCurrent;
    mCurrent = next;
  }
}

CFragMemPool::CFragMemPool(int size) : mUsed(0), mSize(size - int(sizeof(CFragMemPool))) {}

CFragMemPool::~CFragMemPool() {}

void* CFragMemPool::AllocOverflow(int total, int size) {
  CFragMemPool* pool = this;
  do {
    total += size + pool->mSize;
    if (pool->mNext.get() == nullptr) {
      pool->mNext.reset(NewPool(total, size));
    }
    pool = pool->mNext.get();
  } while (pool->mSize < pool->mUsed + size);
  void* const at = pool->GetData() + pool->mUsed;
  pool->mUsed += size;
  return at;
}
