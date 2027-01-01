#include "Kyoto/Graphics/CSSAOContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CSSAOContextSceneNode, CContextSceneNodeCreateData, CSSAOContextSceneNodeData >
    CSSAOContextSceneNodeBuilder;

SSSAOData::SSSAOData() : x0_(2.5f), x4_(35.0f), x8_(0.005f), xc_(0.125f), x10_(0.1f) {}

CSSAOContextSceneNodeData::CSSAOContextSceneNodeData() {}

CSSAOContextSceneNodeProxy::~CSSAOContextSceneNodeProxy() {}

CSSAOContextSceneNodeProxy* CSSAOContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                              const char* name, bool active, ushort priority) {
  const rstl::ncrc_ptr< CSSAOContextSceneNodeData > data(NEW CSSAOContextSceneNodeData());
  const CContextSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CSSAOContextSceneNodeBuilder(createData, data));
  return new CSSAOContextSceneNodeProxy(scene, builder, data, active, priority);
}

CSSAOContextSceneNodeProxy::CSSAOContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                       const rstl::ncrc_ptr< CSSAOContextSceneNodeData >& data,
                                                       bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CSSAOContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CSSAOContextSceneNodeData& >(*mData).mSSAO = mSSAO;
  }
}

void CSSAOContextSceneNodeProxy::SetSSAOData(const SSSAOData& data) { mSSAO = data; }

CSSAOContextSceneNode::CSSAOContextSceneNode(CScene&, TNodeId id, const CContextSceneNodeCreateData& createData,
                                             const rstl::ncrc_ptr< CSSAOContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {}

CSSAOContextSceneNode::~CSSAOContextSceneNode() {}

void CSSAOContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    mSSAO = static_cast< const CSSAOContextSceneNodeData& >(*mData).mSSAO;
  }
}
