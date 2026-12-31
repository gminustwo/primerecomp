#include "Kyoto/Graphics/CXRayContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"

using namespace NRenderDebugDefaults;

typedef CTemplatedContextNodeBuilder< CXRayContextSceneNode, CXRayContextSceneNodeCreateData, CXRayContextSceneNodeData >
    CXRayContextSceneNodeBuilder;

SXRayData::SXRayData()
: mDepthHigh(skXRayDepthHigh / skXRayUIConst), mDepthLow(skXRayDepthLow / skXRayUIConst)
, mBackgroundGamma(skXRayBackgroundGamma), mShadowMod(skXRayShadowMod), x10_(false) {}

CXRayContextSceneNodeCreateData::CXRayContextSceneNodeCreateData(const CContextSceneNodeCreateData& other)
: CContextSceneNodeCreateData(other) {}

CXRayContextSceneNodeData::CXRayContextSceneNodeData() {}

CXRayContextSceneNodeProxy* CXRayContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                              ushort list,
                                                              const CXRayContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CXRayContextSceneNodeData > data = rstl::make_ncrc_ptr< CXRayContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CXRayContextSceneNodeBuilder(createData, data));
  return new CXRayContextSceneNodeProxy(scene, builder, data, active, list);
}

CXRayContextSceneNodeProxy::~CXRayContextSceneNodeProxy() {}

CXRayContextSceneNodeProxy::CXRayContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                       const rstl::ncrc_ptr< CXRayContextSceneNodeData >& data,
                                                       bool active, ushort list)
: CContextSceneNodeProxy(scene, builder, data, active, list) {}

void CXRayContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CXRayContextSceneNodeData* >(mData.get())->mData = mXRayData;
  }
}

CXRayContextSceneNode::CXRayContextSceneNode(CScene&, TNodeId id, const CXRayContextSceneNodeCreateData& createData,
                                             const rstl::ncrc_ptr< CXRayContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {}

CXRayContextSceneNode::~CXRayContextSceneNode() {}

void CXRayContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    mXRayData = static_cast< const CXRayContextSceneNodeData* >(mData.get())->mData;
  }
}
