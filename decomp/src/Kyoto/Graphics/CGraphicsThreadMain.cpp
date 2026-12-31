#include "Kyoto/Graphics/CGraphicsThreadMain.hpp"

#include "Kyoto/Graphics/CGraphicsCommandQueue.hpp"
#include "Kyoto/Graphics/CGraphicsLoadQueue.hpp"
#include "Kyoto/NProfiler.hpp"
#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "Kyoto/Threads/CThreadLocalStorageValues.hpp"

CGraphicsThreadMain::CGraphicsThreadMain(rstl::single_ptr< IGraphicsCmdHandler >&& handler,
                                         const rstl::ncrc_ptr< CSynchronizationEvent >& event,
                                         const rstl::ncrc_ptr< CGraphicsCommandQueue >& commands,
                                         const rstl::ncrc_ptr< CGraphicsLoadQueue >& loads)
: mHandler(rstl::move(handler))
, mEvent(event)
, mCommands(commands)
, mLoads(loads)
, mStatus(rstl::make_ncrc_ptr< IGraphicsCmdHandler::ERunStatus >(IGraphicsCmdHandler::kRS_NotStarted)) {}

CGraphicsThreadMain::~CGraphicsThreadMain() {}

int CGraphicsThreadMain::Main(void* arg) {
  static_cast< CGraphicsThreadMain* >(arg)->Execute();
  return 0;
}

void CGraphicsThreadMain::Execute() {
  CThreadLocalStorageValues::InitializeThreadValues();
  NProfiler::begin_thread("Graphics Thread");
  mHandler->ExecuteHandler(*mCommands, *mLoads, *mEvent, *mStatus);
  NProfiler::end_thread();
  CThreadLocalStorageValues::ShutdownThreadValues();
}

bool CGraphicsThreadMain::IsRunning() const { return *mStatus == IGraphicsCmdHandler::kRS_Running; }
