#pragma once

#include "rstl/single_ptr.hpp"
#include "types.h"

// A ring of memory for the commands: the game's thread takes them, the graphics thread gives them back, in the same order.
// The names of the fields are guesses.
class CGraphicsCommandPool {
public:
  static void Initialize(uint size);
  static void Shutdown();

  explicit CGraphicsCommandPool(uint size);

  // Waits until there is room.
  void* Allocate(uint size);
  void Deallocate(const uchar* ptr);

  static inline CGraphicsCommandPool* GetInstance() { return sInstance; }
  inline bool Contains(const void* ptr) const { return ptr >= mMemory.get() && ptr < mEnd; }

private:
  static CGraphicsCommandPool* sInstance;

  rstl::single_ptr< uchar > mMemory;
  uchar* mEnd;
  uchar* mNext;
  const uchar* mOldest; // what is still in use begins here
};
CHECK_SIZEOF(CGraphicsCommandPool, 0x20);
