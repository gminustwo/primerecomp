#include "Kyoto/Graphics/CGraphicsSys.hpp"

#include "Kyoto/Graphics/CGraphicsClient.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CThreadLocalStorageValues.hpp"

bool CGraphicsSys::Initialize(rstl::single_ptr< IGraphicsCmdHandler >&& handler) {
  CThreadLocalStorageValues::InitializeThreadValues();
  NJobSystem::add_ref();
  return CGraphicsThreadProxy::Startup(rstl::move(handler)) && CGraphicsClient::Initialize();
}

bool CGraphicsSys::Shutdown() {
  const bool client = CGraphicsClient::Shutdown();
  const bool thread = CGraphicsThreadProxy::Shutdown();
  NJobSystem::dec_ref();
  CThreadLocalStorageValues::ShutdownThreadValues();
  return client && thread;
}

bool CGraphicsSys::IsMainThread() { return CGraphicsThreadProxy::IsThisMainThread(); }

bool CGraphicsSys::IsGraphicsThread() { return CGraphicsThreadProxy::IsThisRenderThread(); }
