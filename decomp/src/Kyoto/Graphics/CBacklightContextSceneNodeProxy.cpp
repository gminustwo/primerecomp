#include "Kyoto/Graphics/CBacklightContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CBacklightContextSceneNode, CBacklightContextSceneNodeCreateData,
                                      CBacklightContextSceneNodeData >
    CBacklightContextSceneNodeBuilder;

CBacklightContextSceneNodeCreateData::CBacklightContextSceneNodeCreateData(const char* name, float backCoeff,
                                                                           float topCoeff)
: CContextSceneNodeCreateData(name)
, mBackCoeff(backCoeff)
, mTopCoeff(topCoeff) {}

CBacklightContextSceneNodeData::CBacklightContextSceneNodeData(float backCoeff, float topCoeff)
: mBackCoeff(backCoeff)
, mTopCoeff(topCoeff) {}

CBacklightContextSceneNodeProxy*
CBacklightContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                       const CBacklightContextSceneNodeCreateData& createData, ushort priority) {
  const rstl::ncrc_ptr< CBacklightContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CBacklightContextSceneNodeData >(createData.mBackCoeff, createData.mTopCoeff);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CBacklightContextSceneNodeBuilder(createData, data));
  return new CBacklightContextSceneNodeProxy(scene, builder, data, createData, active, priority);
}

CBacklightContextSceneNodeProxy::~CBacklightContextSceneNodeProxy() {}

void CBacklightContextSceneNodeProxy::SetBackCoeff(float coeff) { mBackCoeff = coeff; }

float CBacklightContextSceneNodeProxy::GetBackCoeff() const { return mBackCoeff; }

void CBacklightContextSceneNodeProxy::SetTopCoeff(float coeff) { mTopCoeff = coeff; }

float CBacklightContextSceneNodeProxy::GetTopCoeff() const { return mTopCoeff; }

CBacklightContextSceneNodeProxy::CBacklightContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CBacklightContextSceneNodeData >& data,
    const CBacklightContextSceneNodeCreateData& createData, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority)
, mBackCoeff(createData.mBackCoeff)
, mTopCoeff(createData.mTopCoeff) {}

void CBacklightContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  CBacklightContextSceneNodeData& data = static_cast< CBacklightContextSceneNodeData& >(*mData);
  data.mBackCoeff = mBackCoeff;
  data.mTopCoeff = mTopCoeff;
}

CBacklightContextSceneNode::CBacklightContextSceneNode(CScene&, TNodeId id,
                                                       const CBacklightContextSceneNodeCreateData& createData,
                                                       const rstl::ncrc_ptr< CBacklightContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data)
, mBackCoeff(createData.mBackCoeff)
, mTopCoeff(createData.mTopCoeff) {}

CBacklightContextSceneNode::~CBacklightContextSceneNode() {}

void CBacklightContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  const CBacklightContextSceneNodeData& data = static_cast< const CBacklightContextSceneNodeData& >(*mData);
  mBackCoeff = data.mBackCoeff;
  mTopCoeff = data.mTopCoeff;
}

float CBacklightContextSceneNode::GetBackCoeff() const { return mBackCoeff; }

float CBacklightContextSceneNode::GetTopCoeff() const { return mTopCoeff; }

CBacklightContextSceneNodeData::~CBacklightContextSceneNodeData() {}
