#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContextCache.hpp"
#include "types.h"

// A context of the cache, while a job draws with it. Only seen inlined: its name is a guess.
class CScopedCachedContext {
public:
  inline CScopedCachedContext(CGraphicsDeviceContextCache& contexts, CGraphicsDeviceContextCache::EReserveOption option)
  : mContexts(contexts), mHandle(contexts.ReserveContext(option)) {}
  inline ~CScopedCachedContext() { mContexts.FreeContext(mHandle); }

  inline CGraphicsDeviceContext* Get() const { return mHandle.mContext.get(); }

private:
  CGraphicsDeviceContextCache& mContexts;
  CGraphicsDeviceContextCache::SHandle mHandle;
};
