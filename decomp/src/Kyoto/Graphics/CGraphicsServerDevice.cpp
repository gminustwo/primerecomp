#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsConstantBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDescriptorTable_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CShaderCore_NVN.hpp"
#include "Kyoto/Graphics/CShaderInputMap_NVN.hpp"
#include "Kyoto/Graphics/NRenderContext_VI.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/NTextureSelection.hpp"
#include "Kyoto/Graphics/NTextureStreaming.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "nvn/nvn.hpp"
#include "rstl/optional_object.hpp"
#include "Reprimed.hpp"

static bool sInitialized;
static bool sHalfRate; // 30 frames a second
static int sPresentationInterval = sHalfRate ? 2 : 1;
static rstl::optional_object< CGraphicsPoolAllocatorRef > sPoolAllocator;
static CGraphicsDevice_NVN* sDeviceInUse;
static CGraphicsContext_NVN* sCurrentContext;
static NHardwareContext::SClockRates sClockRates;
static CAABox2i sCurrentContextBounds(0, 0, 0, 0);
static rstl::ncrc_ptr< CGraphicsDevice_NVN > sDevice;
static rstl::ncrc_ptr< CGraphicsDeviceContext_NVN > sContext;
static rstl::ncrc_ptr< NVNManaged::CQueue > sQueue;
static rstl::rc_ptr< CGraphicsDescriptorTable_NVN > sDescriptorTable;
static rstl::ncrc_ptr< IGraphicsPoolAlloc > sShaderScratchMemory;
static NRenderContext_VI::SContextInfo sContextInfo;
static NHardwareContext::EMode sHardwareMode = NHardwareContext::kM_Console;

static inline CGraphicsContext_NVN& ToNVN(IGraphicsContext& context) {
  return static_cast< CGraphicsContext_NVN& >(context);
}

static inline float GetFrameTime() { return sHalfRate ? 1.f / 30.f : PORT_TIME_STEP; }

bool CGraphicsServerDevice::Initialize(IGraphicsContext& context) {
  if (sInitialized) {
    return true;
  }
  if (!NRenderContext_VI::context_attach(sContextInfo)) {
    rs_nvn_error("failed to make current render context!\n");
    rs_nvn_error("Failed to set current graphics context.\n");
    return false;
  }
  sDevice = rstl::allocate_ncrc_ptr< CGraphicsDevice_NVN >(TGraphicsAllocator());
  if (!sDevice->Init()) {
    return false;
  }
  sDeviceInUse = sDevice.get();
  sPoolAllocator.emplace(sDevice);
  sDevice->SetWindowOriginMode(NVNwindowOriginMode(0));

  sQueue = rstl::allocate_ncrc_ptr< NVNManaged::CQueue >(TGraphicsAllocator());
  if (!sQueue->Init(*sDevice)) {
    rs_nvn_error("Failed to initialize default queue\n");
    return false;
  }
  sDescriptorTable =
      rstl::allocate_ncrc_ptr< CGraphicsDescriptorTable_NVN >(TGraphicsAllocator());
  if (!sDescriptorTable->Init(*sDevice, 0x1000, 0xf00)) {
    rs_nvn_error("Failed to initialize texture/sampler descriptor table!\n");
    return false;
  }
  sContext = rstl::allocate_ncrc_ptr< CGraphicsDeviceContext_NVN >(TGraphicsAllocator());
  if (!sContext->Initialize(CGraphicsDeviceContext::kT_Immediate, sDevice, sQueue,
                            sDescriptorTable)) {
    return false;
  }
  sContext->CommandBuffer()->StartRecording();
  sDescriptorTable->Bind(sContext->Commands());
  CFrameDelayedKiller_NVN::Initialize(*sDevice, sQueue->Queue());
  if (!NTextureStreaming::initialize_system()) {
    return false;
  }
  NVN_EnsureScratchMemRequirementsMet(0x100000);
  sInitialized = true;
  return true;
}

void CGraphicsServerDevice::NVN_EnsureScratchMemRequirementsMet(uint size) {
  const uint had = sShaderScratchMemory.get() != nullptr ? sShaderScratchMemory->GetSize() : 0;
  if (had >= size) {
    return;
  }
  const int align = sDevice->GetInfo(NVNdeviceInfo(0x19));
  sShaderScratchMemory = CGraphicsPoolAllocator::Alloc(
      size, align, SGraphicsAllocCtx(kGMC_2, rstl::string_l("NVN Scratch Memory")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_no_cpu_access(size)));
  pfnc_nvnCommandBufferSetShaderScratchMemory(
      &sContext->Commands(), &sShaderScratchMemory->GetMemoryPool(),
      sShaderScratchMemory->GetOffset(), sShaderScratchMemory->GetSize());
}

bool CGraphicsServerDevice::Shutdown() {
  if (sInitialized) {
    sContext.reset();
    if (sDevice.get() != nullptr) {
      sDevice->Shutdown();
    }
    sDescriptorTable.reset();
    sShaderScratchMemory.reset();
    NTextureStreaming::shutdown_system();
    CFrameDelayedKiller_NVN::Shutdown(sQueue->Queue());
    sPoolAllocator.clear();
    sQueue.reset();
    sDevice.reset();
    NRenderContext_VI::context_destroy(sContextInfo);
    sInitialized = false;
  }
  return true;
}

bool CGraphicsServerDevice::InitializeFrame() { return true; }

void CGraphicsServerDevice::FinalizeFrame() {}

void CGraphicsServerDevice::BeginTargetFrame() {
  sDevice->BeginTargetFrame();
  sContext->CGraphicsDeviceContext_NVN::BeginTargetFrame();
  if (sCurrentContext == nullptr) {
    return;
  }
  if (!sCurrentContext->AcquireWindow(sQueue->Queue())) {
    rs_nvn_warning("Failed to AcquireWindow\n");
  }
  CFrameDelayedKiller_NVN::InitializeFrame();
  NTextureStreaming::tick_streaming_entries(*sDevice, GetFrameTime());
  sContext->RebindMainFrameBuffer();
}

void CGraphicsServerDevice::EndTargetFrame() {
  sDevice->ClearFrameDeferredExecutionAllocs();
  sContext->EndTargetFrame();
}

void CGraphicsServerDevice::PresentTargetFrame() {
  if (!sInitialized) {
    return;
  }
  CGraphicsQueueCommandBuffer_NVN& commands = *sContext->CommandBuffer();
  commands.StopRecording();
  commands.SubmitRecordingToQueue(commands.GetRecording());
  CFrameDelayedKiller_NVN::FinalizeFrame(sQueue->Queue());
  commands.StartRecording();
  if (sCurrentContext != nullptr && !sCurrentContext->PresentWindow(sQueue->Queue())) {
    rs_nvn_warning("Failed to Present Window\n");
  }
  sContext->PresentTargetFrame();
}

bool CGraphicsServerDevice::HandleReleaseToBackground() { return false; }

void CGraphicsServerDevice::HandlePostProcessLoadQueueEvents() {
  if (sDevice.get() != nullptr && sContext.get() != nullptr) {
    sDevice->HandlePostProcessLoadQueueRequests(*sContext);
  }
}

EGraphicsAPI CGraphicsServerDevice::GetGraphicsAPI() { return kGA_NVN; }

int CGraphicsServerDevice::GetGPUEndian() { return 1; }

CGraphicsDevice& CGraphicsServerDevice::DefaultDevice() { return *sDevice; }

CGraphicsDeviceContext& CGraphicsServerDevice::DefaultContext() { return *sContext; }

uint CGraphicsServerDevice::GetRenderTargetsLostId() { return 0; }

void CGraphicsServerDevice::SetHardwareMode(NHardwareContext::EMode mode,
                                            const NHardwareContext::SClockRates& clockRates) {
  if (sHardwareMode != mode) {
    sHardwareMode = mode;
    sCurrentContext->Resize(*sDevice, sCurrentContext->GetResolutionForMode(mode).mFull);
    NRenderTargets::set_hardware_mode(*sCurrentContext, *sDevice, mode);
  }
  sClockRates = clockRates;
}

NHardwareContext::EMode CGraphicsServerDevice::GetHardwareMode() { return sHardwareMode; }

const NHardwareContext::SClockRates& CGraphicsServerDevice::GetHardwareClockRates() {
  return sClockRates;
}

void CGraphicsServerDevice::SetEnableVerticalSync(bool enable) {
  sPresentationInterval = enable ? (sHalfRate ? 2 : 1) : 0;
}

float CGraphicsServerDevice::GetRenderFrameIntervalTime() {
  return sPresentationInterval == 1 ? PORT_TIME_STEP : 1.f / 30.f;
}

rstl::ncrc_ptr< CGraphicsDeviceContext > CGraphicsServerDevice::BuildDeferredContext() {
  rstl::single_ptr< CGraphicsDeviceContext_NVN > made(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
          CGraphicsDeviceContext_NVN);
  if (!made->Initialize(CGraphicsDeviceContext::kT_Deferred, sDevice, sQueue, sDescriptorTable)) {
    rs_nvn_error("Failed to initialize deferred graphics context.\n");
    return rstl::ncrc_ptr< CGraphicsDeviceContext >();
  }
  const rstl::ncrc_ptr< CGraphicsDeviceContext_NVN > context(made.release());
  sDevice->CacheDeferredContext(context);
  context->CGraphicsDeviceContext_NVN::BeginTargetFrame();
  return context;
}

bool CGraphicsServerDevice::BuildTextureResource(CGraphicsTextureToken& texture,
                                                 const SBuildTextureParams& params) {
  return static_cast< CGraphicsTextureToken_NVN& >(texture).BuildFromParams(
      *sDevice, sContext->Commands(), params, rstl::ncrc_ptr< IGraphicsPoolAlloc >());
}

bool CGraphicsServerDevice::BuildTextureBufferResource(CGraphicsTextureBufferToken& buffer,
                                                       const SBuildTextureBufferParams& params) {
  return static_cast< CGraphicsTextureBufferToken_NVN& >(buffer).BuildFromParams();
}

bool CGraphicsServerDevice::BuildBufferResource(CGraphicsBufferToken& buffer,
                                                SBuildBufferParams& params) {
  return static_cast< CGraphicsBufferToken_NVN& >(buffer).BuildFromParams(*sDevice, params);
}

bool CGraphicsServerDevice::BuildVertexBufferResource(CGraphicsVertexBufferToken& buffer,
                                                      SBuildVertexBufferParams& params) {
  return static_cast< CGraphicsVertexBufferToken_NVN& >(buffer).BuildFromParams(
      *sDevice, sDevice->InputMap(), params);
}

bool CGraphicsServerDevice::BuildIndexBufferResource(CGraphicsIndexBufferToken& buffer,
                                                     const SBuildIndexBufferParams& params) {
  return static_cast< CGraphicsIndexBufferToken_NVN& >(buffer).BuildFromParams(*sDevice, params);
}

bool CGraphicsServerDevice::BuildFrameBufferResource(CGraphicsFrameBufferToken& buffer,
                                                     const SBuildFrameBufferParams& params) {
  return static_cast< CGraphicsFrameBufferToken_NVN& >(buffer).BuildFromParams(*sDevice, params);
}

rstl::rc_ptr< CGraphicsTextureSampler >
CGraphicsServerDevice::BuildTextureSampler(const SBuildTextureSamplerParams& params) {
  return sDevice->GetCachedTextureSampler(
      SBuildTextureSamplerParams_NVN(params, TTextureSamplerFlagsNVN(0)));
}

rstl::rc_ptr< CGraphicsTextureSampler >
CGraphicsServerDevice::BuildTextureSamplerOverride(const SBuildTextureSamplerParams& overrides,
                                                   const CGraphicsTextureToken& texture) {
  const CGraphicsTextureSampler_NVN& sampler =
      static_cast< const CGraphicsTextureSampler_NVN& >(*texture.GetDefaultSampler());
  SBuildTextureSamplerParams params = sampler.GetParams();
  SBuildTextureSamplerParams::MergeInOverrideParams(params, overrides);
  return sDevice->GetCachedTextureSampler(
      SBuildTextureSamplerParams_NVN(params, sampler.GetFlags()));
}

bool CGraphicsServerDevice::BuildShaderStorageBufferResource(
    CGraphicsStorageBufferToken& buffer, const SBuildStorageBufferParams& params) {
  return static_cast< CGraphicsStorageBufferToken_NVN& >(buffer).BuildFromParams(*sDevice, params);
}

rstl::ncrc_ptr< CGraphicsTextureToken >
CGraphicsServerDevice::BuildTextureViewFromMipLevel(const CGraphicsTextureToken& texture,
                                                    uchar mipLevel) {
  return static_cast< const CGraphicsTextureToken_NVN& >(texture).BuildTextureView(
      *sDevice, texture.GetType(), STextureViewDepthRange(0, texture.GetDepthRange().mCount),
      STextureViewMipLevelRange(mipLevel, 1));
}

rstl::ncrc_ptr< CGraphicsTextureToken >
CGraphicsServerDevice::BuildTextureViewFromArraySlice(const CGraphicsTextureToken& texture,
                                                      uint slice) {
  return static_cast< const CGraphicsTextureToken_NVN& >(texture).BuildTextureView(
      *sDevice, texture.GetType(), STextureViewDepthRange(slice, 1),
      STextureViewMipLevelRange(0, texture.GetMipLevelRange().mCount));
}

rstl::ncrc_ptr< CGraphicsTextureToken >
CGraphicsServerDevice::BuildTextureViewFromCubeFace(const CGraphicsTextureToken& texture,
                                                    ETextureSelection face) {
  return BuildTextureViewFromCubeFace(texture, face, 0);
}

rstl::ncrc_ptr< CGraphicsTextureToken >
CGraphicsServerDevice::BuildTextureViewFromCubeFace(const CGraphicsTextureToken& texture,
                                                    ETextureSelection face, uchar mipLevel) {
  if (!NTextureType::is_cube_texture_type(texture.GetType()) ||
      !NTextureSelection::is_cube_face_selection(face)) {
    return rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
  return static_cast< const CGraphicsTextureToken_NVN& >(texture).BuildTextureView(
      *sDevice, ETextureType(5),
      STextureViewDepthRange(NTextureSelection::get_cube_face_index(face), 1),
      STextureViewMipLevelRange(mipLevel, 1));
}

rstl::ncrc_ptr< CGraphicsTextureToken >
CGraphicsServerDevice::BuildTextureView(const CGraphicsTextureToken& texture, ETextureType type,
                                        const STextureViewDepthRange& depth,
                                        const STextureViewMipLevelRange& mipLevels) {
  return static_cast< const CGraphicsTextureToken_NVN& >(texture).BuildTextureView(
      *sDevice, type, depth, mipLevels);
}

ulong CGraphicsServerDevice::GetBindlessTextureHandle(const CGraphicsTextureToken& texture,
                                                      const CGraphicsTextureSampler& sampler) {
  return pfnc_nvnDeviceGetTextureHandle(
      &sDevice->Device(), static_cast< const CGraphicsTextureToken_NVN& >(texture).GetDescriptorId(),
      static_cast< const CGraphicsTextureSampler_NVN& >(sampler).GetId());
}

TVertexInputMappingID
CGraphicsServerDevice::GetVertexInputMappingID(const SVertexDataComponent* components,
                                               uint count) {
  return sDevice.get() != nullptr ? sDevice->InputMap().MapIdForComponents(components, count)
                                  : kVIM_None;
}

void CGraphicsServerDevice::DestroyShaderCore(CShader& shader, CShaderCore& core) {
  static_cast< CShaderCore_NVN& >(core).DestroyShader(shader);
}

rstl::single_ptr< CShaderCore > CGraphicsServerDevice::CreateShaderCore() {
  return rstl::single_ptr< CShaderCore >(new ("NA", nullptr) CShaderCore_NVN);
}

bool CGraphicsServerDevice::CreateConstantBuffer(
    rstl::ncrc_ptr< CGraphicsConstantBufferToken >& buffer, uint size) {
  const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN > shared =
      rstl::make_ncrc_ptr< CGraphicsConstantBuffer_NVN >(size);
  buffer = rstl::make_ncrc_ptr< CGraphicsConstantBufferToken_NVN >(shared);
  return true;
}

uint CGraphicsServerDevice::GetContextCount() { return 1; }

bool CGraphicsServerDevice::CreateContext(IGraphicsContext& context) {
  CGraphicsContext_NVN& contextNVN = ToNVN(context);
  if (contextNVN.IsSetup()) {
    return true;
  }
  if (!NRenderContext_VI::create_context(sContextInfo)) {
    rs_nvn_error("failed in NRenderContext::create_context\n");
    return false;
  }
  if (!sInitialized && !Initialize(context)) {
    return false;
  }
  if (!contextNVN.SetupWindow(*sDevice, contextNVN.GetConsoleResolution().mFull,
                              sContextInfo.mWindow)) {
    return false;
  }
  NRenderTargets::add_ref(contextNVN);
  sHalfRate = (context.GetCreateFlags() & kGCF_HalfRate) != 0;
  sPresentationInterval = sHalfRate ? 2 : 1;
  if (!UseContext(context)) {
    return false;
  }
  return NRenderContext_VI::context_detach(sContextInfo);
}

bool CGraphicsServerDevice::UseContext(IGraphicsContext& context) {
  if (!NRenderContext_VI::context_attach(sContextInfo)) {
    rs_nvn_error("failed to make current render context!\n");
    return false;
  }
  CGraphicsContext_NVN& contextNVN = ToNVN(context);
  sCurrentContext = &contextNVN;
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN > frameBuffer = contextNVN.GetFrameBuffer();
  const CVector2i size = frameBuffer->GetViewportDimensions();
  sCurrentContextBounds = CAABox2i(0, 0, size.GetX(), size.GetY());
  sContext->SetMainFrameBuffer(frameBuffer);
  sContext->SetViewport(0, 0, size.GetX(), size.GetY());
  if (frameBuffer.get() != nullptr) {
    sContext->BindFrameBuffer(*frameBuffer);
  }
  contextNVN.Window().SetPresentationInterval(sPresentationInterval);
  return true;
}

void CGraphicsServerDevice::DeleteContext(IGraphicsContext& context) {
  NRenderTargets::dec_ref(ToNVN(context));
  ToNVN(context).Release();
}

bool CGraphicsServerDevice::ResizeContext(IGraphicsContext& context, const CAABox2i& bounds) {
  NVN_FlushQueueCommandBufferAndStall();
  ToNVN(context).Resize(*sDevice, CVector2i(bounds.GetWidth(), bounds.GetHeight()));
  return UseContext(context);
}

void CGraphicsServerDevice::NVN_FlushQueueCommandBufferAndStall() {
  CGraphicsQueueCommandBuffer_NVN* commands = sContext->CommandBuffer().get();
  if (commands != nullptr) {
    commands->StopRecording();
    commands->SubmitRecordingToQueue(commands->GetRecording());
    pfnc_nvnQueueFinish(&commands->Queue());
    commands->StartRecording();
  }
}

void CGraphicsServerDevice::SetContextStatus(IGraphicsContext& context, uint status) {}

CAABox2i CGraphicsServerDevice::GetCurrentContextBounds() { return sCurrentContextBounds; }

rstl::ncrc_ptr< CGraphicsFrameBufferToken > CGraphicsServerDevice::GetCurrentContextFrameBuffer() {
  return sContext->GetMainFrameBuffer();
}

CGraphicsDevice_NVN* CGraphicsServerDevice::NVN_Device() { return sDevice.get(); }

NVNManaged::CQueue* CGraphicsServerDevice::NVN_NVNQueue() { return sQueue.get(); }

void CGraphicsServerDevice::NVN_FlushQueueCommandBuffer() {
  CGraphicsQueueCommandBuffer_NVN* commands = sContext->CommandBuffer().get();
  if (commands != nullptr) {
    commands->StopRecording();
    commands->SubmitRecordingToQueue(commands->GetRecording());
    commands->StartRecording();
  }
}

void CGraphicsServerDevice::TickMainThreadMaintenance() {
  NVN_FlushUnusedGpuAllocations();
  NTextureStreaming::tick_streaming_entries(*sDevice, GetFrameTime());
}

void CGraphicsServerDevice::NVN_FlushUnusedGpuAllocations() {
  if (sQueue.get() != nullptr) {
    NVN_FlushQueueCommandBufferAndStall();
    CFrameDelayedKiller_NVN::StallAndFlushAllAllocations(sQueue->Queue());
  }
}

CGraphicsDescriptorTable_NVN* CGraphicsServerDevice::NVN_DescriptorTable() {
  return sDescriptorTable.get();
}

bool CGraphicsServerDevice::CheckCapability(EGraphicsCapability capability) {
  return capability < kGC_2;
}

int CGraphicsServerDevice::GetViewportBoundsRangeMin() { return -0xffff; }

int CGraphicsServerDevice::GetViewportBoundsRangeMax() { return 0xffff; }
