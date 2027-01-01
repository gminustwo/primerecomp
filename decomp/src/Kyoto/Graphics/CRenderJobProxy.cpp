#include "Kyoto/Graphics/CRenderJobProxy.hpp"

#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/Graphics/CRenderJobCommand.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"

IRenderJobHandle::~IRenderJobHandle() {}

CRenderJobProxy::CRenderJobProxy(const rstl::ncrc_ptr< IRenderJobBuilder >& builder)
: mHandle(rstl::make_ncrc_ptr< CRenderJobHandle >()) {
  CGraphicsThreadProxy::AddGraphicsCommand(
      rstl::single_ptr< CGraphicsCommand >(CRenderJobCommand::BuildCreateJobCommand(mHandle, builder)));
}

CRenderJobProxy::~CRenderJobProxy() {
  CGraphicsThreadProxy::AddGraphicsCommand(
      rstl::single_ptr< CGraphicsCommand >(CRenderJobCommand::BuildDestroyJobCommand(mHandle)));
}

void CRenderJobProxy::Execute(const rstl::ncrc_ptr< CSceneProxy >& scene) const {
  const rstl::ncrc_ptr< ISceneHandle > handle = scene ? scene->GetHandle() : rstl::ncrc_ptr< ISceneHandle >();
  CGraphicsThreadProxy::AddGraphicsCommand(
      rstl::single_ptr< CGraphicsCommand >(CRenderJobCommand::BuildExecuteJobCommand(mHandle, handle)));
}

void CRenderJobProxy::SendMsg(const CRenderJobMsg& msg) const {
  CGraphicsThreadProxy::AddGraphicsCommand(
      rstl::single_ptr< CGraphicsCommand >(CRenderJobCommand::BuildMessageJobCommand(mHandle, msg)));
}

IRenderJob::~IRenderJob() {}

IRenderJobBuilder::~IRenderJobBuilder() {}
