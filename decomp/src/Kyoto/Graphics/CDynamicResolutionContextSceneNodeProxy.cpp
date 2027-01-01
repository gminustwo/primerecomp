#include "Kyoto/Graphics/CDynamicResolutionContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"

typedef CTemplatedContextNodeBuilder< CDynamicResolutionContextSceneNode, CDynamicResolutionContextSceneNodeCreateData,
                                      CDynamicResolutionContextSceneNodeData >
    CDynamicResolutionContextSceneNodeBuilder;

NDynamicResolution::SExplicitModeDesc::SExplicitModeDesc() : mTransition(0), mScale(1.0f) {}

NDynamicResolution::SMonitorModeDesc::SMonitorModeDesc()
: x0_(0.0f)
, mScale(1.0f)
, x8_(NRenderDebugDefaults::skDynamicResolutionMinimumScale)
, xc_(NRenderDebugDefaults::skDynamicResolutionScalingDownRate)
, x10_(NRenderDebugDefaults::skDynamicResolutionScalingUpRate) {}

NDynamicResolution::SDesc::SDesc() : mMode(kM_Off), x20_(true) {}

CDynamicResolutionContextSceneNodeCreateData::CDynamicResolutionContextSceneNodeCreateData(const char* name)
: CContextSceneNodeCreateData(name) {}

CDynamicResolutionContextSceneNodeData::CDynamicResolutionContextSceneNodeData() {}

CDynamicResolutionContextSceneNodeProxy*
CDynamicResolutionContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                               const CDynamicResolutionContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CDynamicResolutionContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CDynamicResolutionContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CDynamicResolutionContextSceneNodeBuilder(createData, data));
  return new CDynamicResolutionContextSceneNodeProxy(scene, builder, data, active, priority);
}

CDynamicResolutionContextSceneNodeProxy::~CDynamicResolutionContextSceneNodeProxy() {}

CDynamicResolutionContextSceneNodeProxy::CDynamicResolutionContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CDynamicResolutionContextSceneNodeData >& data, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CDynamicResolutionContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CDynamicResolutionContextSceneNodeData* >(mData.get())->mDesc = mDesc;
  }
}

CDynamicResolutionContextSceneNode::CDynamicResolutionContextSceneNode(
    CScene&, TNodeId id, const CDynamicResolutionContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CDynamicResolutionContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {}

CDynamicResolutionContextSceneNode::~CDynamicResolutionContextSceneNode() {}

void CDynamicResolutionContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    mDesc = static_cast< const CDynamicResolutionContextSceneNodeData* >(mData.get())->mDesc;
  }
}
