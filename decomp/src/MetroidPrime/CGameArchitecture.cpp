#include "MetroidPrime/CGameArchitecture.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Basics/NCPUProfiler.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CColorAccessibilityManager.hpp"
#include "Kyoto/Graphics/CGraphicsClient.hpp"
#include "Kyoto/Graphics/CGraphicsSys.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/Graphics/CRenderSceneCmdHandler.hpp"
#include "Kyoto/Graphics/CSimpleRenderJob.hpp"
#include "Kyoto/Graphics/NSimpleRenderJob.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CGameMemoryManager.hpp"
#include "MetroidPrime/NRenderer_MPT.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "MetroidPrime/SGPUFrameTimingData.hpp"
#include "rstl/optional_object.hpp"

static rstl::optional_object< NRenderer_MPT::CSystemRef > sRenderer;
static rstl::optional_object< CParticleResourceRef > sParticles;

static const CColor4f skBackground(0.f, 0.f, 0.f, 1.f);

static inline CAABox2i get_screen() {
  return CAABox2i(0, 0, COsContext::GetScreenWidth(), COsContext::GetScreenHeight());
}

template < typename Job >
static inline rstl::ncrc_ptr< IRenderJobBuilder > make_builder() {
  return rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< Job > >();
}

static inline bool initialize_graphics() {
  rstl::single_ptr< IGraphicsCmdHandler > handler(NEW CRenderSceneCmdHandler());
  if (!CGraphicsSys::Initialize(rstl::move(handler))) {
    CGraphicsSys::Shutdown();
    return false;
  }
  CGraphicsThreadProxy::FlushRenderQueue();
  return true;
}

CGameArchitecture::CGameArchitecture(COsContext& context)
: mContext(context)
, mOptions(get_screen())
, mGlobals(new CGameGlobalObjects(context))
, x94_(false)
, mTiming(rstl::make_ncrc_ptr< CFrameTimingRenderJob::STimingData >()) {
  mSupport.reset(new CGameArchitectureSupport(mContext, mGlobals));
  mDrawStates.push_back(CGameDrawState(CGameDrawState::kDT_Unknown0, get_screen()));
}

CGameArchitecture::~CGameArchitecture() {}

void CGameArchitecture::Run() {
  mContext.Update();
  sRenderer.emplace();
  if (!initialize_graphics()) {
    return;
  }

  sParticles.emplace();
  CMessageTableManager::Initialize();
  if (!CreateGraphicsContexts()) {
    return;
  }
  mGlobals->RegisterFactories();
  mTimingJob.reset(NEW CRenderJobProxy(make_builder< CFrameTimingRenderJob >()));
  mMetrics.reset(NEW NProductionMetrics::CContainer());
  CGameMemoryManager::AddErrorCallback(MemoryErrorCallback, this);
  mSimpleJob.reset(NEW CRenderJobProxy(make_builder< CSimpleRenderJob >()));

  bool quitting = false;
  while (!mSupport->IsReadyToQuit()) {
    if (mContext.IsReadyToQuit() && !quitting) {
      mSupport->PrepareForShutdown();
      quitting = true;
    }
    NGameFile::update();
    Update();
    Render();
    mSupport->SendFrameEnd();
    if (RProductionFlags::gProductionMetricsMode > 0) {
      mMetrics->CommitFrameTimes();
    }
    if (mSupport->NeedsReset()) {
      mSupport.reset();
      mSupport.reset(new CGameArchitectureSupport(mContext, mGlobals));
    }
    MemoryThink();
    mContext.Update();
    NCPUProfiler::record_heatbeat(NCPUProfiler::kHB_MainLoop);
  }

  CColorAccessibilityManager::RequestColorBlindMode(true);
  NDecompressionManager::enable_async_decompression(false);
  mGlobals->SetMiscDependencyGroup(rstl::ncrc_ptr< CDependencyGroupManager >());
  mGlobals->SetUIDependencyGroup(rstl::ncrc_ptr< CDependencyGroupManager >());
  mTimingJob.reset();
  CGameMemoryManager::RemoveErrorCallback(MemoryErrorCallback, this);
  mMetrics.reset();
  mSimpleJob.reset();
  mSupport.reset();
  mGlobals->PrepareForShutdown();
  while (!gpResourceStore->IsEmpty()) {
    CGraphicsThreadProxy::FlushRenderQueue();
    CAudioManager::UpdateForShutdown();
  }
  mGlobals->ShutdownResourceSystem();
  mGraphics = rstl::ncrc_ptr< CGraphicsContextProxy >();
  CAudioManager::Shutdown();
  CMessageTableManager::Shutdown();
  sParticles.clear();
  CGraphicsThreadProxy::FlushRenderQueue();
  CGraphicsSys::Shutdown();
  sRenderer.clear();
}

bool CGameArchitecture::CreateGraphicsContexts() {
  const rstl::ncrc_ptr< IGraphicsContext > context(IGraphicsContext::BuildContext(mContext, 0));
  mGraphics = rstl::make_ncrc_ptr< CGraphicsContextProxy >(context);
  mGraphics->SetStatusFlags(CGraphicsContextProxy::kSF_Enabled | CGraphicsContextProxy::kSF_Updating);
  if (mGraphics) {
    CGraphicsThreadProxy::FlushRenderQueue();
    if (CGraphicsThreadProxy::IsRunning()) {
      mGraphics->Bind();
      return true;
    }
  }
  return false;
}

void CGameArchitecture::MemoryErrorCallback(int error, void* context) {
  if (context != nullptr) {
    NProductionMetrics::CContainer& metrics = *static_cast< CGameArchitecture* >(context)->mMetrics;
    metrics.Options().mOtherColors = error != 0;
    metrics.CommitOptions();
  }
}

void CGameArchitecture::Update() {
  mOptions.Setx40(true);
  CGameGraphics& graphics = *gpGameGraphics;
  const bool handheld = mContext.GetHardwareMode() == NHardwareContext::EMode(0);
  const int width = handheld ? COsContext::GetHandheldFullWidth() : COsContext::GetScreenWidth();
  const int height = handheld ? COsContext::GetHandheldFullHeight() : COsContext::GetScreenHeight();
  graphics.SetContextBounds(CAABox2i(0, 0, width, height));
  CColorAccessibilityManager::RequestColorBlindMode(mContext.IsReadyToQuit() || mSupport->IsReadyToQuit());
  float seconds = 0.f;
  mSupport->Update(&seconds);
  if (RProductionFlags::gProductionMetricsMode > 0) {
    mMetrics->FrameTimes().mGame = seconds;
  }
}

void CGameArchitecture::Render() {
  CGraphicsThreadProxy::SetHardwareState(mContext.GetHardwareMode(), mContext.GetHardwareClockRates());
  NParticle::set_hardware_mode(mContext.GetHardwareMode());
  CGraphicsClient::InitializeFrame();
  if (mGraphics) {
    mGraphics->SetUpdating(mOptions.Getx40());
    if (mGraphics->IsEnabled() && mGraphics->IsUpdating()) {
      mGraphics->Bind();
      CGraphicsClient::BeginTargetFrame();
      CGameDrawState state(mDrawStates[0]);
      state.SetHardwareMode(mContext.GetHardwareMode());
      state.SetContextBounds(gpGameGraphics->GetContextBounds());
      if (!mSupport->DoesDrawCoverScreen(state)) {
        NSimpleRenderJob::clear_context_backbuffer(*mSimpleJob, skBackground);
      }
      RenderContent(state);
      if (RProductionFlags::gProductionMetricsMode > 0) {
        mMetrics->Render();
      }
      CGraphicsClient::EndTargetFrame();
      CGraphicsClient::PresentTargetFrame();
    }
  }
  CGraphicsClient::FinalizeFrame();
}

void CGameArchitecture::MemoryThink() { CMemory::Think(CGameArchitectureSupport::GetSimulationTimeStep()); }

void CGameArchitecture::RenderContent(const CGameDrawState& state) {
  if (mSupport->RequiresDraw(state)) {
    mTimingJob->SendMsg(CFrameTimingRenderJob::MakeStartTimingMessage());
    mSupport->Draw(state);
    mTimingJob->SendMsg(CFrameTimingRenderJob::MakeStopTimingMessage(mTiming));
    mTiming->mLock.Lock();
    CGameGlobalObjects::SetDrawCPUFrameTime(mTiming->mCPUTime);
    CGameGlobalObjects::SetGPUFrameTimingData(mTiming->mGPU);
    mTiming->mLock.Unlock();
    if (RProductionFlags::gProductionMetricsMode > 0) {
      mMetrics->FrameTimes().mRender = CGameGlobalObjects::GetDrawCPUFrameTime();
      mMetrics->FrameTimes().mGpu = CGameGlobalObjects::GetGPUFrameTimingData().CalculateGPULastUpdatedFrameTimeInSeconds();
    }
  }
}
