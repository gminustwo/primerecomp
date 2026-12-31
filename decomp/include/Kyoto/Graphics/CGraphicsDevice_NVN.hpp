#pragma once

#include "Kyoto/Graphics/CGraphicsDevice.hpp"
#include "Kyoto/Graphics/CGraphicsFenceManager_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler_NVN.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Threads/CConcurrentSlotReservation.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext_NVN;
class CShaderInputMap_NVN;

// What a thread recorded for another one to execute.
class CGraphicsDeferredExecutionToken_NVN {
public:
  CGraphicsDeferredExecutionToken_NVN();
  ~CGraphicsDeferredExecutionToken_NVN();
  CGraphicsDeferredExecutionToken_NVN& operator=(CGraphicsDeferredExecutionToken_NVN&&) = default;

  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > mCommands;
  CGraphicsQueueCommandBuffer_NVN::SRecording mRecording;
};
CHECK_SIZEOF(CGraphicsDeferredExecutionToken_NVN, 0x220);

// A token that a context records for, and its number. The name is a guess.
struct SDeferredExecution {
  uint mHandle;
  CGraphicsDeferredExecutionToken_NVN* mToken;
};

class CGraphicsDevice_NVN final : public CGraphicsDevice {
public:
  static const uint kMaxDeferredTokens = 32;

  CGraphicsDevice_NVN();
  ~CGraphicsDevice_NVN() override;
  bool Init();
  void Shutdown();

  int GetInfo(NVNdeviceInfo info) const;
  ulong GetTimestampInNanoseconds(const NVNcounterData& counter) const;
  void SetWindowOriginMode(NVNwindowOriginMode mode);
  void BeginTargetFrame();

  rstl::rc_ptr< CGraphicsTextureSampler_NVN >
  GetCachedTextureSampler(const SBuildTextureSamplerParams_NVN& params);

  // False when NVN can't.
  bool InitializeBuffer(NVNbuffer& buffer, NVNbufferBuilder& builder);
  bool InitializeCommandBuffer(NVNcommandBuffer& commands);
  bool InitializeMemoryPool(NVNmemoryPool& pool, NVNmemoryPoolBuilder& builder);
  bool InitializeProgram(NVNprogram& program);
  bool InitializeQueue(NVNqueue& queue, NVNqueueBuilder& builder);
  bool InitializeSync(NVNsync& sync);
  bool InitializeTexture(NVNtexture& texture, NVNtextureBuilder& builder);
  bool InitializeTextureSampler(NVNsampler& sampler, NVNsamplerBuilder& builder);
  bool InitializeWindow(NVNwindow& window, NVNwindowBuilder& builder);

  void QueryTextureStatsFromBuilder(NVNtextureBuilder& builder, ulong& size, ulong& align,
                                    uint& flags);
  void QuerySparseTileLayoutFromBuilder(NVNtextureBuilder& builder,
                                        NVNtextureSparseTileLayout& layout);

  void CacheDeferredContext(const rstl::ncrc_ptr< CGraphicsDeviceContext_NVN >& context);
  // ~0 and null when there is none.
  SDeferredExecution AllocFrameDeferredExecutionHandle();
  void FreeFrameDeferredExecutionHandle(uint handle);
  CGraphicsDeferredExecutionToken_NVN* FindDeferredExecutionToken(uint handle);
  void ClearFrameDeferredExecutionAllocs();

  void AllocFenceIds(TFenceId* ids, uint count);
  void FreeFenceIds(const TFenceId* ids, uint count);
  void SubmitFences(NVNqueue& queue, const TFenceId* ids, uint count);
  uint GetMinIncompleteFenceIdx(const TFenceId* ids, uint count) const;

  // Any thread can ask; it is done by a context that is recording for the queue.
  void RequestShaderCodeAndUniformBufferCacheInvalidation(CGraphicsDeviceContext_NVN* context);
  void HandlePostProcessLoadQueueRequests(CGraphicsDeviceContext_NVN& context);
  void HandlePreDeferredCommandBufferSubmissionRequests(CGraphicsDeviceContext_NVN& context);

  inline NVNdevice& Device() { return mDevice.Device(); }
  inline const NVNdevice& GetDevice() const { return mDevice.GetDevice(); }
  inline CShaderInputMap_NVN& InputMap() { return *mInputMap; }
  inline const rstl::ncrc_ptr< CGraphicsQueueCommandBufferMemoryCache >& GetMemoryCache() const {
    return mMemoryCache;
  }

private:
  void HandleShaderCodeAndUniformBufferBarrierRequest(CGraphicsDeviceContext_NVN& context);

  NVNManaged::CDevice mDevice;
  rstl::single_ptr< CShaderInputMap_NVN > mInputMap;
  rstl::single_ptr< CGraphicsFenceManager_NVN > mFences;
  rstl::vector< rstl::ncrc_ptr< CGraphicsDeviceContext_NVN > > mDeferredContexts;
  CGraphicsTextureSamplerCache_NVN mSamplers;
  rstl::array< CGraphicsDeferredExecutionToken_NVN, kMaxDeferredTokens > mDeferredTokens;
  CConcurrentSlotReservation mDeferredSlots;
  rstl::ncrc_ptr< CGraphicsQueueCommandBufferMemoryCache > mMemoryCache;
  bool mWantsCacheInvalidation;
  mutable CMutex mMutex;
  CMutex mSamplerMutex;
  mutable CMutex mFenceMutex;
};
CHECK_SIZEOF(CGraphicsDevice_NVN, 0x74c0);
