#pragma once

#include "Kyoto/Graphics/CGraphicsLoadContext.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Work for the graphics thread that has time, from one other thread. The names of the fields are guesses.
class CGraphicsLoadQueue {
public:
  CGraphicsLoadQueue();
  ~CGraphicsLoadQueue();

  // The caller has asked IsLoadQueueFull. The first stays where it is until it is popped.
  void PushCommand(rstl::single_ptr< IGraphicsLoadQueueCommand >&& command);
  IGraphicsLoadQueueCommand* TopCommand();
  // Null when there is none.
  rstl::single_ptr< IGraphicsLoadQueueCommand > PopCommand();

  inline bool IsEmpty() const {
    return __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE) == __atomic_load_n(&mEnd, __ATOMIC_ACQUIRE);
  }
  inline bool IsFull() const {
    return ((__atomic_load_n(&mEnd, __ATOMIC_ACQUIRE) + 1) & kMask) == __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE);
  }

private:
  enum { kCount = 1024, kMask = kCount - 1 };

  inline void Drop();

  IGraphicsLoadQueueCommand* mCommands[kCount]; // its own
  uint mEnd;
  uint mFirst;
};
CHECK_SIZEOF(CGraphicsLoadQueue, 0x2008);
