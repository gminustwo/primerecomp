#pragma once

#include "Kyoto/Threads/CConcurrentSlotReservation.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;

// Contexts for jobs that draw. Only what others use; the names of the fields and of the enum's values are guesses.
class CGraphicsDeviceContextCache {
public:
  enum EReserveOption : int { kRO_First, kRO_Last };

  struct SHandle {
    int mSlot;
    rstl::ncrc_ptr< CGraphicsDeviceContext > mContext; // null when all are in use
  };
  CHECK_SIZEOF(SHandle, 0x18);

  CGraphicsDeviceContextCache(uint count);
  ~CGraphicsDeviceContextCache();

  SHandle ReserveContext(EReserveOption option);
  void FreeContext(SHandle& handle);
  // Everything that was drawn with them, in the order of the contexts.
  void ExecuteDeferredCommandBuffers(CGraphicsDeviceContext& context);

private:
  struct SEntry {
    inline SEntry() : mBuilt(false), mRecording(false) {}

    rstl::ncrc_ptr< CGraphicsDeviceContext > mContext;
    bool mBuilt;
    bool mRecording;
  };

  rstl::vector< SEntry > mContexts;
  CConcurrentSlotReservation mSlots;
  rstl::vector< uint > mTokens;
};
CHECK_SIZEOF(CGraphicsDeviceContextCache, 0x28);
