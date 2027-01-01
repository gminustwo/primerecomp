#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsQueueCommandBufferMemoryCache.hpp"
#include "Kyoto/Graphics/CShaderInputMap_NVN.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "nvn/nvn.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGraphicsDeferredExecutionToken_NVN::CGraphicsDeferredExecutionToken_NVN() {}

CGraphicsDeferredExecutionToken_NVN::~CGraphicsDeferredExecutionToken_NVN() {}

CGraphicsDevice_NVN::CGraphicsDevice_NVN()
: mInputMap(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                CShaderInputMap_NVN)
, mDeferredTokens()
, mDeferredSlots(kMaxDeferredTokens)
, mWantsCacheInvalidation(false)
, mMutex(CMutex::kR_Yes)
, mSamplerMutex(CMutex::kR_Yes)
, mFenceMutex(CMutex::kR_Yes) {}

CGraphicsDevice_NVN::~CGraphicsDevice_NVN() {}

bool CGraphicsDevice_NVN::Init() {
  bool done = false;
  mMutex.Lock();
  if (CGraphicsDevice::Init() && mDevice.Init()) {
    mFences.reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                      CGraphicsFenceManager_NVN(Device(), 0x80));
    mMemoryCache = rstl::allocate_ncrc_ptr< CGraphicsQueueCommandBufferMemoryCache >(
        TGraphicsAllocator(), 0x100000, 0x100000);
    done = true;
  }
  mMutex.Unlock();
  return done;
}

void CGraphicsDevice_NVN::Shutdown() {
  mMutex.Lock();
  mDeferredContexts.clear();
  mInputMap.reset();
  mFences.reset();
  mDeferredContexts.clear();
  mSamplers.ClearCache();
  CGraphicsDevice::Shutdown();
  mMutex.Unlock();
}

int CGraphicsDevice_NVN::GetInfo(NVNdeviceInfo info) const {
  mMutex.Lock();
  const int value = NVNUtil::get_device_integer(GetDevice(), info);
  mMutex.Unlock();
  return value;
}

void CGraphicsDevice_NVN::BeginTargetFrame() {
  for (const rstl::ncrc_ptr< CGraphicsDeviceContext_NVN >& context : mDeferredContexts) {
    if (context.get() != nullptr) {
      context->CGraphicsDeviceContext_NVN::BeginTargetFrame();
    }
  }
}

ulong CGraphicsDevice_NVN::GetTimestampInNanoseconds(const NVNcounterData& counter) const {
  return pfnc_nvnDeviceGetTimestampInNanoseconds(&GetDevice(), &counter);
}

rstl::rc_ptr< CGraphicsTextureSampler_NVN >
CGraphicsDevice_NVN::GetCachedTextureSampler(const SBuildTextureSamplerParams_NVN& params) {
  mSamplerMutex.Lock();
  rstl::rc_ptr< CGraphicsTextureSampler_NVN > sampler = mSamplers.GetSampler(*this, params);
  mSamplerMutex.Unlock();
  return sampler;
}

bool CGraphicsDevice_NVN::InitializeBuffer(NVNbuffer& buffer, NVNbufferBuilder& builder) {
  pfnc_nvnBufferBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  const bool done = pfnc_nvnBufferInitialize(&buffer, &builder) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeCommandBuffer(NVNcommandBuffer& commands) {
  mMutex.Lock();
  const bool done = pfnc_nvnCommandBufferInitialize(&commands, &Device()) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeMemoryPool(NVNmemoryPool& pool, NVNmemoryPoolBuilder& builder) {
  pfnc_nvnMemoryPoolBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  const bool done = pfnc_nvnMemoryPoolInitialize(&pool, &builder) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeProgram(NVNprogram& program) {
  mMutex.Lock();
  const bool done = pfnc_nvnProgramInitialize(&program, &Device()) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeQueue(NVNqueue& queue, NVNqueueBuilder& builder) {
  pfnc_nvnQueueBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  const bool done = pfnc_nvnQueueInitialize(&queue, &builder) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeSync(NVNsync& sync) {
  mMutex.Lock();
  const bool done = pfnc_nvnSyncInitialize(&sync, &Device()) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeTexture(NVNtexture& texture, NVNtextureBuilder& builder) {
  pfnc_nvnTextureBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  const bool done = pfnc_nvnTextureInitialize(&texture, &builder) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeTextureSampler(NVNsampler& sampler,
                                                   NVNsamplerBuilder& builder) {
  pfnc_nvnSamplerBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  const bool done = pfnc_nvnSamplerInitialize(&sampler, &builder) == 1;
  mMutex.Unlock();
  return done;
}

bool CGraphicsDevice_NVN::InitializeWindow(NVNwindow& window, NVNwindowBuilder& builder) {
  pfnc_nvnWindowBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  const bool done = pfnc_nvnWindowInitialize(&window, &builder) == 1;
  mMutex.Unlock();
  return done;
}

void CGraphicsDevice_NVN::CacheDeferredContext(
    const rstl::ncrc_ptr< CGraphicsDeviceContext_NVN >& context) {
  mMutex.Lock();
  if (context.get() != nullptr) {
    rstl::reserve_by_doubling(mDeferredContexts, mDeferredContexts.size() + 1ul, 1);
    mDeferredContexts.push_back(context);
  }
  mMutex.Unlock();
}

SDeferredExecution CGraphicsDevice_NVN::AllocFrameDeferredExecutionHandle() {
  uint slot;
  SDeferredExecution execution;
  if (mDeferredSlots.ReserveSlot(slot)) {
    execution.mHandle = slot;
    execution.mToken = &mDeferredTokens[slot];
  } else {
    execution.mHandle = -1;
    execution.mToken = nullptr;
  }
  return execution;
}

void CGraphicsDevice_NVN::FreeFrameDeferredExecutionHandle(uint handle) {
  if (handle < kMaxDeferredTokens) {
    mDeferredTokens[handle] = CGraphicsDeferredExecutionToken_NVN();
    mDeferredSlots.FreeSlot(handle);
  }
}

CGraphicsDeferredExecutionToken_NVN*
CGraphicsDevice_NVN::FindDeferredExecutionToken(uint handle) {
  return handle < kMaxDeferredTokens ? &mDeferredTokens[handle] : nullptr;
}

void CGraphicsDevice_NVN::ClearFrameDeferredExecutionAllocs() { mDeferredSlots.FreeAllSlots(); }

void CGraphicsDevice_NVN::QueryTextureStatsFromBuilder(NVNtextureBuilder& builder, ulong& size,
                                                       ulong& align, uint& flags) {
  pfnc_nvnTextureBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  size = pfnc_nvnTextureBuilderGetStorageSize(&builder);
  align = pfnc_nvnTextureBuilderGetStorageAlignment(&builder);
  flags = pfnc_nvnTextureBuilderGetFlags(&builder);
  mMutex.Unlock();
}

void CGraphicsDevice_NVN::QuerySparseTileLayoutFromBuilder(NVNtextureBuilder& builder,
                                                           NVNtextureSparseTileLayout& layout) {
  pfnc_nvnTextureBuilderSetDevice(&builder, &Device());
  mMutex.Lock();
  pfnc_nvnTextureBuilderGetSparseTileLayout(&builder, &layout);
  mMutex.Unlock();
}

void CGraphicsDevice_NVN::SetWindowOriginMode(NVNwindowOriginMode mode) {
  mMutex.Lock();
  pfnc_nvnDeviceSetWindowOriginMode(&Device(), mode);
  mMutex.Unlock();
}

void CGraphicsDevice_NVN::AllocFenceIds(TFenceId* ids, uint count) {
  mFenceMutex.Lock();
  const uint had = mFences->AllocFenceIds(ids, count);
  if (had < count) {
    const uint more = count - had;
    mMutex.Lock();
    mFences->ExpandFenceStorage(Device(), more);
    mMutex.Unlock();
    mFences->AllocFenceIds(ids + had, more);
  }
  mFenceMutex.Unlock();
}

void CGraphicsDevice_NVN::FreeFenceIds(const TFenceId* ids, uint count) {
  mFenceMutex.Lock();
  mFences->FreeFenceIds(ids, count);
  mFenceMutex.Unlock();
}

void CGraphicsDevice_NVN::SubmitFences(NVNqueue& queue, const TFenceId* ids, uint count) {
  mFenceMutex.Lock();
  mFences->SubmitFences(queue, ids, count);
  mFenceMutex.Unlock();
}

uint CGraphicsDevice_NVN::GetMinIncompleteFenceIdx(const TFenceId* ids, uint count) const {
  mFenceMutex.Lock();
  uint i = 0;
  while (i < count && mFences->IsComplete(ids[i])) {
    ++i;
  }
  mFenceMutex.Unlock();
  return i;
}

void CGraphicsDevice_NVN::RequestShaderCodeAndUniformBufferCacheInvalidation(
    CGraphicsDeviceContext_NVN* context) {
  __atomic_store_n(&mWantsCacheInvalidation, true, __ATOMIC_RELEASE);
  if (context != nullptr && context->GetType() == CGraphicsDeviceContext::kT_Immediate &&
      context->IsCommandBufferRecording()) {
    HandleShaderCodeAndUniformBufferBarrierRequest(*context);
  }
}

void CGraphicsDevice_NVN::HandleShaderCodeAndUniformBufferBarrierRequest(
    CGraphicsDeviceContext_NVN& context) {
  if (__atomic_load_n(&mWantsCacheInvalidation, __ATOMIC_ACQUIRE)) {
    __atomic_store_n(&mWantsCacheInvalidation, false, __ATOMIC_RELEASE);
    context.InvalidateShaderCodeAndUniformBufferCache();
  }
}

void CGraphicsDevice_NVN::HandlePostProcessLoadQueueRequests(CGraphicsDeviceContext_NVN& context) {
  if (context.IsCommandBufferRecording()) {
    HandleShaderCodeAndUniformBufferBarrierRequest(context);
  }
}

void CGraphicsDevice_NVN::HandlePreDeferredCommandBufferSubmissionRequests(
    CGraphicsDeviceContext_NVN& context) {
  if (context.IsCommandBufferRecording()) {
    HandleShaderCodeAndUniformBufferBarrierRequest(context);
  }
}
