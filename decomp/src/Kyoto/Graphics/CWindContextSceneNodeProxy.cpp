#include "Kyoto/Graphics/CWindContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/CWindModelDataSourceInstance.hpp"

typedef CTemplatedContextNodeBuilder< CWindContextSceneNode, CContextSceneNodeCreateData, CWindContextSceneNodeData >
    CWindContextSceneNodeBuilder;

CWindContextSceneNodeData::CWindContextSceneNodeData() {}

CWindContextSceneNodeProxy::~CWindContextSceneNodeProxy() {}

CWindContextSceneNodeProxy* CWindContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                              const char* name, bool active, ushort priority) {
  const rstl::ncrc_ptr< CWindContextSceneNodeData > data = rstl::make_ncrc_ptr< CWindContextSceneNodeData >();
  const CContextSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CWindContextSceneNodeBuilder(createData, data));
  return new CWindContextSceneNodeProxy(scene, builder, data, active, priority);
}

CWindContextSceneNodeProxy::CWindContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                       const rstl::ncrc_ptr< CWindContextSceneNodeData >& data,
                                                       bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CWindContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  static_cast< CWindContextSceneNodeData& >(*mData).mWind = mWind;
}

CWindContextSceneNode::CWindContextSceneNode(CScene&, TNodeId id, const CContextSceneNodeCreateData& createData,
                                             const rstl::ncrc_ptr< CWindContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data)
, mGlobalTime(0.0f) {
  if (CWindModelDataSourceInstance::spExternalData == nullptr) {
    CWindModelDataSourceInstance::spExternalData = &mWind;
  }
  if (CWindModelDataSourceInstance::spGlobalTime == nullptr) {
    CWindModelDataSourceInstance::spGlobalTime = &mGlobalTime;
  }
}

CWindContextSceneNode::~CWindContextSceneNode() {
  if (CWindModelDataSourceInstance::spExternalData == &mWind) {
    CWindModelDataSourceInstance::spExternalData = nullptr;
  }
  if (CWindModelDataSourceInstance::spGlobalTime == &mGlobalTime) {
    CWindModelDataSourceInstance::spGlobalTime = nullptr;
  }
}

void CWindContextSceneNode::Simulate(CScene& scene, float dt) {
  CContextSceneNode::Simulate(scene, dt);
  if (CWindModelDataSourceInstance::spGlobalTime == &mGlobalTime) {
    *CWindModelDataSourceInstance::spGlobalTime = scene.GetModularSimulationTime();
  }
}

void CWindContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  mWind = static_cast< const CWindContextSceneNodeData& >(*mData).mWind;
}
