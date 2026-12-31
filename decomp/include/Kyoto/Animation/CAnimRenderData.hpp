#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "rstl/new.hpp"
#include "types.h"

class CAnimRenderBlockPool;
class CTransform4f;

// The memory that a character's bones are kept in for drawing.
struct CAnimRenderMem {
  CAnimRenderMem(void* memory);

  void* mMemory;
};

// It has a counter and lives in a pool.
struct CAnimRenderMemCounter : public CAnimRenderMem {
  inline CAnimRenderMemCounter(CAnimRenderBlockPool* pool) : CAnimRenderMem(this + 1), mPool(pool), mRefCount(0) {}

  CAnimRenderBlockPool* mPool;
  int mRefCount;
};

class CAnimRenderMemRef {
public:
  CAnimRenderMemRef();
  CAnimRenderMemRef(CAnimRenderMemCounter* counter);
  CAnimRenderMemRef(const CAnimRenderMemRef& other);
  ~CAnimRenderMemRef();
  CAnimRenderMemRef& operator=(const CAnimRenderMemRef& other);

  inline CAnimRenderMemCounter* Get() const { return mCounter; }

private:
  inline void Release();

  CAnimRenderMemCounter* mCounter;
};

// A character's bones for drawing.
class CAnimRenderData {
public:
  inline int GetBoneCount() const { return mBoneCount; }
  inline const CTransform4f* GetBones() const { return mBones; }
  inline CTransform4f* Bones() { return mBones; }
  inline uint* Dwords() { return mDwords; }
  inline uint* States() { return mStates; }
  inline const uint* GetStates() const { return mStates; }
  inline const float* GetFloats() const { return reinterpret_cast< const float* >(mDwords); }
  // Null if it has none.
  inline const CAABox* GetBounds() const {
    return mBounds != nullptr ? reinterpret_cast< const CAABox* >(mBoundsMemory) : nullptr;
  }
  inline const CAnimRenderMemRef& GetMemory() const { return mMemory; }
  inline long GetCounter() const { return mCounter; }
  inline void SetCounter(long counter) { mCounter = counter; }
  inline void SetBounds(const CAABox& bounds) { mBounds = ::new (static_cast< void* >(mBoundsMemory)) CAABox(bounds); }

  CAnimRenderData(CAnimRenderMem* memory, int boneCount, int stateWordCount, int dwordCount);

private:
  friend class CAnimRenderDataCounter;
  friend class CAnimRenderDataRef;


  CAnimRenderMemRef mMemory;
  short mBoneCount;
  short mDwordCount;
  short mStateWordCount;
  const CAABox* mBounds; // null, or the next
  alignas(CAABox) char mBoundsMemory[sizeof(CAABox)];
  CTransform4f* mBones;
  uint* mDwords;
  uint* mStates;
  long mCounter; // the pose's when it was worked out
  CAnimRenderBlockPool* mPool;
  int mRefCount;
};
CHECK_SIZEOF(CAnimRenderData, 0x60);

// It has a counter and lives in a pool. In the game the last two fields are probably its own.
class CAnimRenderDataCounter : public CAnimRenderData {
public:
  static CAnimRenderDataCounter* New(CAnimRenderBlockPool* pool, CAnimRenderMem* memory, int boneCount,
                                     int stateWordCount, int dwordCount);

private:
  inline CAnimRenderDataCounter(CAnimRenderBlockPool* pool, CAnimRenderMem* memory, int boneCount, int stateWordCount,
                                int dwordCount)
  : CAnimRenderData(memory, boneCount, stateWordCount, dwordCount) {
    mPool = pool;
    mRefCount = 0;
  }
};

class CAnimRenderDataRef {
public:
  CAnimRenderDataRef();
  CAnimRenderDataRef(CAnimRenderData* data);
  CAnimRenderDataRef(const CAnimRenderDataRef& other);
  ~CAnimRenderDataRef();
  CAnimRenderDataRef& operator=(const CAnimRenderDataRef& other);

  inline const CAnimRenderData* Get() const { return mData; }
  inline void Set(CAnimRenderData* data) { Internal_SetFromPtr(data); }
  inline CAnimRenderData* operator->() const { return mData; }

private:
  inline void Release();
  void Internal_SetFromPtr(CAnimRenderData* data);

  CAnimRenderData* mData;
};
CHECK_SIZEOF(CAnimRenderDataRef, 0x8);
