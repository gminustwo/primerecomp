#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"

#include "Kyoto/Graphics/CGraphicsCommandPool.hpp"
#include "Kyoto/Graphics/CGraphicsCommandQueue.hpp"
#include "Kyoto/Graphics/CGraphicsFrameToken.hpp"
#include "Kyoto/Graphics/CGraphicsLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsLoadQueue.hpp"
#include "Kyoto/Graphics/CGraphicsThreadMain.hpp"
#include "Kyoto/Graphics/IGraphicsContext.hpp"
#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "Kyoto/Threads/CThreadId.hpp"
#include "rstl/new.hpp"

typedef rstl::single_ptr< CGraphicsCommand > TCommand;

// The names are guesses.
struct SGraphicsThreadState {
  rstl::ncrc_ptr< CGraphicsCommandQueue > mCommands;
  rstl::ncrc_ptr< CGraphicsLoadQueue > mLoads;
  rstl::ncrc_ptr< CGraphicsThreadMain > mMain;
  rstl::ncrc_ptr< CSynchronizationEvent > mEvent;
  CThread mThread;
  CThreadId mMainThread;
};
CHECK_SIZEOF(SGraphicsThreadState, 0xa0);
static SGraphicsThreadState* spThreadState;

static inline void add_command(TCommand&& command) {
  spThreadState->mCommands->PushCommand(rstl::move(command));
  spThreadState->mEvent->Signal();
}

bool CGraphicsThreadProxy::Startup(rstl::single_ptr< IGraphicsCmdHandler >&& handler) {
  if (handler.get() == nullptr) {
    return false;
  }
  if (spThreadState != nullptr) {
    return true;
  }
  spThreadState = NEW SGraphicsThreadState();
  spThreadState->mMainThread = CThread::GetCurrentThreadId();
  const rstl::ncrc_ptr< CGraphicsCommandQueue > commands = rstl::make_ncrc_ptr< CGraphicsCommandQueue >();
  const rstl::ncrc_ptr< CGraphicsLoadQueue > loads = rstl::make_ncrc_ptr< CGraphicsLoadQueue >();
  const rstl::ncrc_ptr< CSynchronizationEvent > event = rstl::make_ncrc_ptr< CSynchronizationEvent >(
      CSynchronizationEvent::kS_Signaled, CSynchronizationEvent::kM_Automatic);
  spThreadState->mMain = rstl::make_ncrc_ptr< CGraphicsThreadMain >(rstl::move(handler), event, commands, loads);
  spThreadState->mEvent = event;
  spThreadState->mCommands = commands;
  spThreadState->mLoads = loads;
  if (!spThreadState->mThread.Run(rstl::string_l("Graphics Thread"), CGraphicsThreadMain::Main,
                                  &*spThreadState->mMain, CThread::kRH_Core1)) {
    delete spThreadState;
    spThreadState = nullptr;
    return false;
  }
  CGraphicsCommandPool::Initialize(100 * 1024);
  return true;
}

bool CGraphicsThreadProxy::Shutdown() {
  if (spThreadState != nullptr) {
    add_command(TCommand(NEW CGraphicsCommand(kGC_Shutdown)));
    spThreadState->mThread.Join();
    CGraphicsCommandPool::Shutdown();
    delete spThreadState;
    spThreadState = nullptr;
  }
  return true;
}

void CGraphicsThreadProxy::AddGraphicsCommand(rstl::single_ptr< CGraphicsCommand >&& command) {
  add_command(rstl::move(command));
}

bool CGraphicsThreadProxy::IsRenderThreadReady() { return spThreadState != nullptr; }

bool CGraphicsThreadProxy::IsThisRenderThread() {
  return spThreadState->mThread.IsThread(CThread::GetCurrentThreadId());
}

bool CGraphicsThreadProxy::IsThisMainThread() {
  return spThreadState == nullptr || spThreadState->mMainThread == CThread::GetCurrentThreadId();
}

bool CGraphicsThreadProxy::IsRunning() { return spThreadState != nullptr && spThreadState->mMain->IsRunning(); }

void CGraphicsThreadProxy::CreateContext(const rstl::ncrc_ptr< IGraphicsContext >& context) {
  add_command(TCommand(NEW CGraphicsContextCommand(kGC_CreateContext, context)));
}

void CGraphicsThreadProxy::DeleteContext(const rstl::ncrc_ptr< IGraphicsContext >& context) {
  add_command(TCommand(NEW CGraphicsContextCommand(kGC_DeleteContext, context)));
}

void CGraphicsThreadProxy::UseContext(const rstl::ncrc_ptr< IGraphicsContext >& context) {
  add_command(TCommand(NEW CGraphicsContextCommand(kGC_UseContext, context)));
}

void CGraphicsThreadProxy::ResizeContext(const rstl::ncrc_ptr< IGraphicsContext >& context, const CAABox2i& bounds) {
  add_command(TCommand(NEW CGraphicsContextResizeCommand(context, bounds)));
}

void CGraphicsThreadProxy::SetContextStatus(const rstl::ncrc_ptr< IGraphicsContext >& context, uint status) {
  add_command(TCommand(NEW CGraphicsSetContextStatusCommand(context, status)));
}

void CGraphicsThreadProxy::SetHardwareState(NHardwareContext::EMode mode,
                                            const NHardwareContext::SClockRates& clockRates) {
  add_command(TCommand(NEW CGraphicsSetHardwareModeCommand(mode, clockRates)));
}

void CGraphicsThreadProxy::FlushRenderQueue() {
  const rstl::ncrc_ptr< CGraphicsFrameToken > token = rstl::make_ncrc_ptr< CGraphicsFrameToken >();
  token->SetRunning();
  add_command(TCommand(NEW CGraphicsFlushQueueCommand(token)));
  token->WaitUntilFinished();
}

void CGraphicsThreadProxy::TickMainThreadMaintenance() {
  FlushRenderQueue();
  add_command(TCommand(NEW CGraphicsCommand(kGC_TickMainThreadMaintenance)));
}

void CGraphicsThreadProxy::ProcessSyncToken(const rstl::ncrc_ptr< CGraphicsSyncToken >& token) {
  add_command(TCommand(NEW CGraphicsProcessSyncToken(token)));
}

void CGraphicsThreadProxy::AddReleaseToBackgroundCommand() {
  add_command(TCommand(NEW CGraphicsCommand(kGC_ReleaseToBackground)));
}

bool CGraphicsLoadProxy::IsLoadQueueFull() { return spThreadState->mLoads->IsFull(); }

void CGraphicsLoadProxy::AddCommandToLoadQueue(rstl::single_ptr< IGraphicsLoadQueueCommand >&& command) {
  spThreadState->mLoads->PushCommand(rstl::move(command));
  spThreadState->mEvent->Signal();
}

CGraphicsContextCommand::~CGraphicsContextCommand() {}

CGraphicsFlushQueueCommand::~CGraphicsFlushQueueCommand() {}
