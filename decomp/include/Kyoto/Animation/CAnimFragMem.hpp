#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Memory for what an animation graph sets up, freed all at once. The names of the fields are guesses.
class CFragMemPool {
public:
  explicit CFragMemPool(int size);
  ~CFragMemPool();

  static CFragMemPool* NewPool(int size, int needed);
  void* AllocOverflow(int total, int size); // from the next ones

  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  // The game inlines these; the names are guesses.
  inline void* Alloc(int size) {
    if (mSize < mUsed + size) {
      return AllocOverflow(0, size);
    }
    void* at = GetData() + mUsed;
    mUsed += size;
    return at;
  }
  inline void Clear() { mUsed = 0; }

private:
  friend class CAnimFragMem;

  inline char* GetData() { return reinterpret_cast< char* >(this + 1); }

  int mUsed;
  int mSize;
  rstl::single_ptr< CFragMemPool > mNext;
};
CHECK_SIZEOF(CFragMemPool, 0x10);

// Two of them: what was set up last time stays until the next time is done.
class CAnimFragMem {
public:
  CAnimFragMem();
  ~CAnimFragMem();

  CFragMemPool* Init(int size); // nothing may be there yet
  void Swap();
  void Clear();

  inline void* Alloc(int size) { return mCurrent->Alloc(size); }

private:
  CFragMemPool* mCurrent;
  CFragMemPool* mPrevious;
  void* x10_; // nobody sets it
};
CHECK_SIZEOF(CAnimFragMem, 0x18);
