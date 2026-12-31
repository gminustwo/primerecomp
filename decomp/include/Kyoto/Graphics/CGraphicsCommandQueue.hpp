#pragma once

#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Commands from one thread to the graphics thread. The names of the fields are guesses.
class CGraphicsCommandQueue {
public:
  CGraphicsCommandQueue();
  ~CGraphicsCommandQueue();

  // Waits when there are too many.
  void PushCommand(rstl::single_ptr< CGraphicsCommand >&& command);
  // Null when there is none.
  rstl::single_ptr< CGraphicsCommand > PopCommand();

  inline bool IsEmpty() const {
    return __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE) == __atomic_load_n(&mEnd, __ATOMIC_ACQUIRE);
  }
  inline bool IsFull() const {
    return ((__atomic_load_n(&mEnd, __ATOMIC_ACQUIRE) + 1) & kMask) == __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE);
  }

private:
  enum { kCount = 2048, kMask = kCount - 1 };

  inline void Drop();

  CGraphicsCommand* mCommands[kCount]; // its own
  uint mEnd;
  uint mFirst;
};
CHECK_SIZEOF(CGraphicsCommandQueue, 0x4008);
