#include "Kyoto/Graphics/CRenderResourcesContextSceneNode.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CRenderResourcesContextSceneNode, CRenderResourcesContextSceneNodeCreateData,
                                      CRenderResourcesContextSceneNodeData >
    CRenderResourcesContextSceneNodeBuilder;

CRenderResourcesContextSceneNode::CRenderResourcesContextSceneNode(
    CScene& scene, TNodeId id, const CRenderResourcesContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CRenderResourcesContextSceneNodeData >& data)
: CContextSceneNode(id, createData.GetBase(), data) {}

CRenderResourcesContextSceneNode::~CRenderResourcesContextSceneNode() {}

void CRenderResourcesContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  mResources = static_cast< const CRenderResourcesContextSceneNodeData* >(mData.get())->mResources;
}

const SRenderResourcesNodeData& CRenderResourcesContextSceneNode::GetRenderResourcesNodeData() const {
  return mResources;
}

SRenderResourcesNodeData& CRenderResourcesContextSceneNode::RenderResourcesNodeData() { return mResources; }

CRenderResourcesContextSceneNodeCreateData::CRenderResourcesContextSceneNodeCreateData(
    const CContextSceneNodeCreateData& base)
: mBase(base) {}

CRenderResourcesContextSceneNodeData::CRenderResourcesContextSceneNodeData() {}

CRenderResourcesContextSceneNodeProxy::~CRenderResourcesContextSceneNodeProxy() {}

CRenderResourcesContextSceneNodeProxy*
CRenderResourcesContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                             const CRenderResourcesContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CRenderResourcesContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CRenderResourcesContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CRenderResourcesContextSceneNodeBuilder(createData, data));
  return new CRenderResourcesContextSceneNodeProxy(scene, builder, data, active, priority);
}

CRenderResourcesContextSceneNodeProxy::CRenderResourcesContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CRenderResourcesContextSceneNodeData >& data, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CRenderResourcesContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  static_cast< CRenderResourcesContextSceneNodeData* >(mData.get())->mResources = mResources;
}

const SRenderResourcesNodeData& CRenderResourcesContextSceneNodeProxy::GetRenderResourcesNodeData() const {
  return mResources;
}

SRenderResourcesNodeData& CRenderResourcesContextSceneNodeProxy::RenderResourcesNodeData() { return mResources; }
