#include "Kyoto/Graphics/CBloomContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CBloomContextSceneNode, CContextSceneNodeCreateData, CBloomContextSceneNodeData >
    CBloomContextSceneNodeBuilder;

CBloomContextSceneNodeData::CBloomContextSceneNodeData() {}

CBloomContextSceneNodeProxy* CBloomContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                const char* name, bool active, ushort priority) {
  const rstl::ncrc_ptr< CBloomContextSceneNodeData > data = rstl::make_ncrc_ptr< CBloomContextSceneNodeData >();
  const CContextSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CBloomContextSceneNodeBuilder(createData, data));
  return new CBloomContextSceneNodeProxy(scene, builder, data, active, priority);
}

CBloomContextSceneNodeProxy::~CBloomContextSceneNodeProxy() {}

CBloomContextSceneNodeProxy::CBloomContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                         const rstl::ncrc_ptr< CBloomContextSceneNodeData >& data,
                                                         bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CBloomContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CBloomContextSceneNodeData* >(mData.get())->mBloom = mBloom;
  }
}

CBloomContextSceneNode::CBloomContextSceneNode(CScene&, TNodeId id, const CContextSceneNodeCreateData& createData,
                                               const rstl::ncrc_ptr< CBloomContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {}

CBloomContextSceneNode::~CBloomContextSceneNode() {}

void CBloomContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    mBloom = static_cast< const CBloomContextSceneNodeData* >(mData.get())->mBloom;
  }
}
