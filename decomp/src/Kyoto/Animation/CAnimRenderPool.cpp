#include "Kyoto/Animation/CAnimRenderPool.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/new.hpp"

CAnimRenderBlockPool::CAnimRenderBlockPool(size_t blockSize) : mBlockSize(blockSize), mLock(32), mRefCount(1) {}

CAnimRenderBlockPool::~CAnimRenderBlockPool() {
  for (int i = 0; i < mFree.size(); ++i) {
    if (void* block = mFree[i]) {
      mFree[i] = nullptr;
      CMemory::Free(block);
    }
  }
}

CAnimRenderBlockPool* CAnimRenderBlockPool::New(size_t blockSize) { return NEW CAnimRenderBlockPool(blockSize); }

void CAnimRenderBlockPool::Release() {
  Lock();
  const int refCount = --mRefCount;
  mLock.Unlock();
  if (refCount == 0) {
    Delete();
  }
}

void CAnimRenderBlockPool::Lock() { mLock.Lock(); }

void CAnimRenderBlockPool::Unlock() { mLock.Unlock(); }

void CAnimRenderBlockPool::Delete() { delete this; }

void* CAnimRenderBlockPool::Alloc() {
  Lock();
  ++mRefCount;
  void* block = nullptr;
  if (!mFree.empty()) {
    block = mFree.back();
    mFree.pop_back();
  }
  mLock.Unlock();
  if (block == nullptr) {
    block = CMemory::Alloc(mBlockSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8");
  }
  return block;
}

void CAnimRenderBlockPool::Free(void* block) {
  Lock();
  if (uint(mFree.capacity()) < uint(mFree.size() + 1)) {
    mFree.reserve(long(mFree.capacity()) + 8);
  }
  mFree.push_back(block);
  const int refCount = --mRefCount;
  mLock.Unlock();
  if (refCount == 0) {
    Delete();
  }
}

CAnimRenderMem::CAnimRenderMem(void* memory) : mMemory(memory) {}

CAnimRenderMemRef::CAnimRenderMemRef() : mCounter(nullptr) {}

CAnimRenderMemRef::CAnimRenderMemRef(CAnimRenderMemCounter* counter) : mCounter(counter) {
  if (counter != nullptr) {
    __atomic_fetch_add(&counter->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
}

CAnimRenderMemRef::CAnimRenderMemRef(const CAnimRenderMemRef& other) : mCounter(other.mCounter) {
  if (mCounter != nullptr) {
    __atomic_fetch_add(&mCounter->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
}

inline void CAnimRenderMemRef::Release() {
  CAnimRenderMemCounter* const counter = mCounter;
  if (counter != nullptr && __atomic_sub_fetch(&counter->mRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
    counter->mPool->Free(counter);
  }
}

CAnimRenderMemRef::~CAnimRenderMemRef() { Release(); }

CAnimRenderMemRef& CAnimRenderMemRef::operator=(const CAnimRenderMemRef& other) {
  if (mCounter != other.mCounter) {
    Release();
    mCounter = other.mCounter;
    if (mCounter != nullptr) {
      __atomic_fetch_add(&mCounter->mRefCount, 1, __ATOMIC_ACQ_REL);
    }
  }
  return *this;
}

CAnimRenderData::CAnimRenderData(CAnimRenderMem* memory, int boneCount, int stateWordCount, int dwordCount)
: mMemory(static_cast< CAnimRenderMemCounter* >(memory))
, mBoneCount(boneCount)
, mDwordCount(dwordCount)
, mStateWordCount(stateWordCount)
, mBounds(nullptr)
, mBones(static_cast< CTransform4f* >(memory->mMemory))
, mDwords(reinterpret_cast< uint* >(mBones + boneCount))
, mStates(mDwords + dwordCount)
, mCounter(-2) {}

CAnimRenderDataCounter* CAnimRenderDataCounter::New(CAnimRenderBlockPool* pool, CAnimRenderMem* memory, int boneCount,
                                                    int stateWordCount, int dwordCount) {
  return ::new (pool->Alloc()) CAnimRenderDataCounter(pool, memory, boneCount, stateWordCount, dwordCount);
}

CAnimRenderDataRef::CAnimRenderDataRef() : mData(nullptr) {}

CAnimRenderDataRef::CAnimRenderDataRef(CAnimRenderData* data) : mData(data) {
  if (data != nullptr) {
    __atomic_fetch_add(&data->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
}

CAnimRenderDataRef::CAnimRenderDataRef(const CAnimRenderDataRef& other) : mData(other.mData) {
  if (mData != nullptr) {
    __atomic_fetch_add(&mData->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
}

inline void CAnimRenderDataRef::Release() {
  CAnimRenderData* const data = mData;
  if (data != nullptr && __atomic_sub_fetch(&data->mRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
    data->mMemory.~CAnimRenderMemRef();
    data->mPool->Free(data);
  }
}

CAnimRenderDataRef::~CAnimRenderDataRef() { Release(); }

void CAnimRenderDataRef::Internal_SetFromPtr(CAnimRenderData* data) {
  if (mData != data) {
    Release();
    mData = data;
    if (data != nullptr) {
      __atomic_fetch_add(&data->mRefCount, 1, __ATOMIC_ACQ_REL);
    }
  }
}

CAnimRenderDataRef& CAnimRenderDataRef::operator=(const CAnimRenderDataRef& other) {
  Internal_SetFromPtr(other.mData);
  return *this;
}

CAnimRenderPool::CAnimRenderPool() : mData(CAnimRenderBlockPool::New(sizeof(CAnimRenderData))) {}

CAnimRenderPool::~CAnimRenderPool() {
  for (int i = 0; i < mMemory.size(); ++i) {
    mMemory[i]->Release();
  }
  mData->Release();
}

CAnimRenderMem* CAnimRenderPool::AllocMem(size_t size) {
  const size_t blockSize = size + sizeof(CAnimRenderMemCounter);
  CAnimRenderBlockPool* pool = nullptr;
  for (int i = 0; i < mMemory.size(); ++i) {
    if (mMemory[i]->GetBlockSize() == blockSize) {
      pool = mMemory[i];
      break;
    }
  }
  if (pool == nullptr) {
    pool = CAnimRenderBlockPool::New(blockSize);
    mMemory.reserve(long(mMemory.size()) + 1);
    mMemory.push_back(pool);
  }
  return new (pool->Alloc()) CAnimRenderMemCounter(pool);
}

CAnimRenderData* CAnimRenderPool::AllocData(CAnimRenderMem* memory, int boneCount, int stateWordCount,
                                            int dwordCount) {
  return CAnimRenderDataCounter::New(mData, memory, boneCount, stateWordCount, dwordCount);
}
