#include "Kyoto/Graphics/NGraphicsServerCmdProc.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/CGraphicsCommandQueue.hpp"
#include "Kyoto/Graphics/CGraphicsFrameToken.hpp"
#include "Kyoto/Graphics/CGraphicsLoadQueue.hpp"
#include "Kyoto/Graphics/CGraphicsServerCmdProc.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsSyncToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/IGraphicsContext.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/reserve_more.hpp"

// How long to load after the commands of a tick. The name is a guess.
static const rstl::optional_object< float > skLoadSeconds(0.001f);

namespace NGraphicsServerCmdProc {

typedef rstl::intrusive_list< rstl::intrusive_member_hook_accessor<
    SStatusChangedCallback, rstl::intrusive_list_hook< SStatusChangedCallback, 0, true >,
    &SStatusChangedCallback::mListHook > >
    TCallbackList;

TCallbackList sCallbackList;

void add_status_changed_callback(SStatusChangedCallback* callback) {
  if (callback != nullptr) {
    sCallbackList.push_back(*callback);
  }
}

void remove_status_changed_callback(SStatusChangedCallback* callback) {
  if (callback != nullptr) {
    sCallbackList.remove(*callback);
  }
}

bool execute_callback(EDeviceStatus status) {
  bool agreed = true;
  for (const SStatusChangedCallback* callback = sCallbackList.first(); callback != nullptr;
       callback = TCallbackList::next(*callback)) {
    if (callback->mCallback != nullptr) {
      agreed &= callback->mCallback(status);
    }
  }
  return agreed;
}

} // namespace NGraphicsServerCmdProc

CGraphicsServerCmdProc::CGraphicsServerCmdProc() : mLoads(nullptr), mStatus(nullptr), mReleasedToBackground(false) {}

CGraphicsServerCmdProc::~CGraphicsServerCmdProc() {}

bool CGraphicsServerCmdProc::ExecuteHandler(CGraphicsCommandQueue& commands, CGraphicsLoadQueue& loads,
                                            CSynchronizationEvent& event, ERunStatus& status) {
  CThread::BlockReleaseToBackground();
  mLoads = &loads;
  mStatus = &status;
  *mStatus = kRS_Running;
  while (true) {
    const ETickResult result = ProcessTick(commands);
    if (result == kTR_Stop) {
      break;
    }
    if (result == kTR_Idle) {
      event.Wait();
    }
  }
  mLoads = nullptr;
  CThread::UnblockReleaseToBackground();
  return true;
}

CGraphicsServerCmdProc::ETickResult CGraphicsServerCmdProc::ProcessTick(CGraphicsCommandQueue& commands) {
  ETickResult result = kTR_Idle;
  const long start = CStopwatch::Now();
  while (CStopwatch::ToSeconds(CStopwatch::Now() - start) < 0.01f) {
    const rstl::single_ptr< CGraphicsCommand > command = commands.PopCommand();
    if (command.get() != nullptr) {
      ProcessCommand(*command);
      result = kTR_Busy;
    }
    if (mFlush.get() != nullptr) {
      mFlush->SetFinished();
      mFlush = rstl::ncrc_ptr< CGraphicsFrameToken >();
      result = kTR_Busy;
    }
    if (*mStatus != kRS_Running) {
      ShutdownInternal();
      return kTR_Stop;
    }
    if (command.get() == nullptr) {
      break;
    }
  }
  if (!mLoads->IsEmpty()) {
    ProcessLoadQueue(*mLoads, skLoadSeconds);
    result = kTR_Busy;
  }
  ProcessDistributedCleanup();
  return result;
}

bool CGraphicsServerCmdProc::InitializeInternal() { return true; }

bool CGraphicsServerCmdProc::ShutdownInternal() {
  const bool own = ShutdownBeforeDevice();
  const bool device = CGraphicsServerDevice::Shutdown();
  return own && device;
}

void CGraphicsServerCmdProc::ProcessLoadQueue(CGraphicsLoadQueue& loads, rstl::optional_object< float > seconds) {
  const CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  if (mReleasedToBackground) {
    ClearLoadQueue(loads);
    return;
  }
  if (loads.IsEmpty()) {
    return;
  }
  const long start = CStopwatch::Now();
  rstl::optional_object< float > left = seconds;
  while (!loads.IsEmpty() && (!left.valid() || *left > 0.0f)) {
    IGraphicsLoadQueueCommand* const command = loads.TopCommand();
    if (command != nullptr) {
      if (!command->Execute(left)) {
        break;
      }
      loads.PopCommand();
    }
    if (left.valid()) {
      const float rest = *seconds - CStopwatch::ToSeconds(CStopwatch::Now() - start);
      left = rest <= 0.0f ? 0.0f : rest;
    }
  }
  CGraphicsServerDevice::HandlePostProcessLoadQueueEvents();
}

void CGraphicsServerCmdProc::ClearLoadQueue(CGraphicsLoadQueue& loads) {
  const rstl::optional_object< float > seconds;
  while (!loads.IsEmpty()) {
    IGraphicsLoadQueueCommand* const command = loads.TopCommand();
    if (command != nullptr && command->IsReleaseCommand() && !command->Execute(seconds)) {
      break;
    }
    loads.PopCommand();
  }
}

void CGraphicsServerCmdProc::ProcessMaterialArchiveQueue() {
  while (!mArchives.empty()) {
    const CGraphicsProcessMaterialArchiveCommand::SInfo& info = mArchives.front();
    if (info.mData.get() != nullptr && info.mSize != 0) {
      CMaterialExec::UpdateMaterialCache(info.mData.get(), info.mSize);
    } else {
      CMaterialExec::UpdateMaterialCache(info.mPath);
    }
    mArchives.pop_front();
  }
}

bool CGraphicsServerCmdProc::ProcessCommand(const CGraphicsCommand& command) {
  switch (command.GetCommand()) {
  case kGC_InitializeFrame:
    CGraphicsServerDevice::InitializeFrame();
    break;
  case kGC_FinalizeFrame:
    CGraphicsServerDevice::FinalizeFrame();
    break;
  case kGC_BeginFrame:
    mFrame = static_cast< const CGraphicsBeginFrameCommand& >(command).mToken;
    CGraphicsServerDevice::BeginTargetFrame();
    NGraphicsServerCmdProc::execute_callback(NGraphicsServerCmdProc::kDS_Unknown1);
    break;
  case kGC_EndFrame:
    NGraphicsServerCmdProc::execute_callback(NGraphicsServerCmdProc::kDS_EndFrame);
    CGraphicsServerDevice::EndTargetFrame();
    break;
  case kGC_PresentFrame:
    CGraphicsServerDevice::PresentTargetFrame();
    ProcessMaterialArchiveQueue();
    mFrame->SetFinished();
    mFrame = rstl::ncrc_ptr< CGraphicsFrameToken >();
    NJobSystem::default_priority_manager().OnFrameEnd();
    break;
  case kGC_Shutdown:
    *mStatus = kRS_Shutdown;
    break;
  case kGC_FlushQueue:
    mFlush = static_cast< const CGraphicsFlushQueueCommand& >(command).mToken;
    break;
  case kGC_ProcessSyncToken:
    static_cast< const CGraphicsProcessSyncToken& >(command).mToken->SetStatus(CGraphicsSyncToken::kS_Handled);
    break;
  case kGC_ProcessMaterialArchive:
    rstl::reserve_more(mArchives, 1);
    mArchives.push_back(static_cast< const CGraphicsProcessMaterialArchiveCommand& >(command).mInfo);
    break;
  case kGC_FlushUnusedMaterialPermutations:
    CMaterialExec::FlushUnusedMaterialPermutations();
    break;
  case kGC_CreateContext: {
    IGraphicsContext& context = *static_cast< const CGraphicsContextCommand& >(command).mContext;
    bool good = CGraphicsServerDevice::CreateContext(context);
    if (good && CGraphicsServerDevice::GetContextCount() == 1) {
      CGraphicsUtilCache::Initialize();
      good = CMaterialExec::Initialize() &&
             ((context.GetCreateFlags() & kGCF_1) == 0 ||
              CMaterialExec::UpdateMaterialCache(rstl::string_l("MaterialArchive.arc"))) &&
             NGraphicsServerCmdProc::execute_callback(NGraphicsServerCmdProc::kDS_Unknown0);
    }
    if (!good) {
      *mStatus = kRS_Failed;
    }
    break;
  }
  case kGC_DeleteContext:
    ProcessLoadQueue(*mLoads, rstl::optional_object< float >());
    CGraphicsServerDevice::DeleteContext(*static_cast< const CGraphicsContextCommand& >(command).mContext);
    break;
  case kGC_UseContext:
    CGraphicsServerDevice::UseContext(*static_cast< const CGraphicsContextCommand& >(command).mContext);
    break;
  case kGC_ResizeContext: {
    const CGraphicsContextResizeCommand& resize = static_cast< const CGraphicsContextResizeCommand& >(command);
    CGraphicsServerDevice::ResizeContext(*resize.mContext, resize.mBounds);
    break;
  }
  case kGC_SetContextStatus: {
    const CGraphicsSetContextStatusCommand& status = static_cast< const CGraphicsSetContextStatusCommand& >(command);
    CGraphicsServerDevice::SetContextStatus(*status.mContext, status.mStatus);
    break;
  }
  case kGC_SetHardwareMode: {
    const CGraphicsSetHardwareModeCommand& mode = static_cast< const CGraphicsSetHardwareModeCommand& >(command);
    CGraphicsServerDevice::SetHardwareMode(mode.mMode, mode.mClockRates);
    break;
  }
  case kGC_Nothing:
    break;
  case kGC_Custom:
    static_cast< const CGraphicsCustomCommand& >(command).Execute();
    break;
  case kGC_TickMainThreadMaintenance:
    CGraphicsServerDevice::TickMainThreadMaintenance();
    break;
  case kGC_ReleaseToBackground:
    mReleasedToBackground = CGraphicsServerDevice::HandleReleaseToBackground();
    break;
  default:
    return false;
  }
  return true;
}

bool CGraphicsServerCmdProc::ShutdownBeforeDevice() {
  mFrame = rstl::ncrc_ptr< CGraphicsFrameToken >();
  mFlush = rstl::ncrc_ptr< CGraphicsFrameToken >();
  ClearLoadQueue(*mLoads);
  while (ProcessDistributedCleanup()) {
  }
  const bool agreed = NGraphicsServerCmdProc::execute_callback(NGraphicsServerCmdProc::kDS_Shutdown);
  CMaterialExec::Shutdown();
  CGraphicsUtilCache::Shutdown();
  return agreed;
}

bool CGraphicsServerCmdProc::ProcessDistributedCleanup() { return false; }
