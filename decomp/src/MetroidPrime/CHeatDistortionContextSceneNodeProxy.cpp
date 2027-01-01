#include "MetroidPrime/CHeatDistortionContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CHeatDistortionContextSceneNode, CHeatDistortionContextSceneNodeCreateData,
                                      CHeatDistortionContextSceneNodeData >
    CHeatDistortionContextSceneNodeBuilder;

CHeatDistortionContextSceneNodeCreateData::CHeatDistortionContextSceneNodeCreateData(
    const CContextSceneNodeCreateData& other)
: CContextSceneNodeCreateData(other) {}

CHeatDistortionContextSceneNodeData::CHeatDistortionContextSceneNodeData() {}

CHeatDistortionContextSceneNodeProxy*
CHeatDistortionContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                            const CHeatDistortionContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CHeatDistortionContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CHeatDistortionContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CHeatDistortionContextSceneNodeBuilder(createData, data));
  return new CHeatDistortionContextSceneNodeProxy(scene, builder, data, active, priority);
}

CHeatDistortionContextSceneNodeProxy::~CHeatDistortionContextSceneNodeProxy() {}

CHeatDistortionContextSceneNodeProxy::CHeatDistortionContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CHeatDistortionContextSceneNodeData >& data, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CHeatDistortionContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CHeatDistortionContextSceneNodeData* >(mData.get())->mDistortion = mDistortion;
  }
}

CHeatDistortionContextSceneNode::CHeatDistortionContextSceneNode(
    CScene&, TNodeId id, const CHeatDistortionContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CHeatDistortionContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {}

CHeatDistortionContextSceneNode::~CHeatDistortionContextSceneNode() {}

void CHeatDistortionContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    mDistortion = static_cast< const CHeatDistortionContextSceneNodeData* >(mData.get())->mDistortion;
  }
}
