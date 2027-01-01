#include "Kyoto/Graphics/CGraphicsDeviceContextCache.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"

CGraphicsDeviceContextCache::CGraphicsDeviceContextCache(uint count) : mContexts(count), mSlots(count) {
  mTokens.reserve(count);
}

CGraphicsDeviceContextCache::~CGraphicsDeviceContextCache() {}

CGraphicsDeviceContextCache::SHandle CGraphicsDeviceContextCache::ReserveContext(EReserveOption option) {
  uint slot;
  rstl::ncrc_ptr< CGraphicsDeviceContext > context;
  const bool found = option == kRO_First ? mSlots.ReserveSlot(slot) : mSlots.ReserveLastSlot(slot);
  if (!found) {
    return SHandle{0, rstl::ncrc_ptr< CGraphicsDeviceContext >()};
  }
  SEntry& entry = mContexts[slot];
  if (!entry.mBuilt) {
    entry.mBuilt = true;
    entry.mContext = CGraphicsServerDevice::BuildDeferredContext();
  }
  context = entry.mContext;
  if (context && !entry.mRecording) {
    entry.mRecording = true;
    context->BeginDeferredRendering();
  }
  return SHandle{int(slot), rstl::move(context)};
}

void CGraphicsDeviceContextCache::FreeContext(SHandle& handle) {
  if (handle.mSlot != -1) {
    mSlots.FreeSlot(handle.mSlot);
    handle.mContext.reset();
  }
}

void CGraphicsDeviceContextCache::ExecuteDeferredCommandBuffers(CGraphicsDeviceContext& context) {
  for (SEntry& entry : mContexts) {
    if (entry.mRecording) {
      entry.mRecording = false;
      if (entry.mContext) {
        mTokens.push_back(entry.mContext->EndDeferredRendering());
      }
    }
  }
  if (mTokens.empty()) {
    return;
  }
  CGraphicsFrameBufferToken* const frameBuffer = context.GetBoundFrameBuffer();
  for (uint token : mTokens) {
    context.ExecuteDeferredToken(token);
  }
  mTokens.clear();
  context.ResetToSaneState(CResetToSaneStateFlags(1 << kRSS_State));
  if (frameBuffer != nullptr) {
    context.BindFrameBuffer(*frameBuffer);
  }
}
