#include "Kyoto/Graphics/CWorldModelSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/CWorldModelSceneNode.hpp"
#include "rstl/auto_ptr.hpp"

CWorldModelSceneNodeProxy::FBuilder CWorldModelSceneNodeProxy::sWorldModelSceneNodeProxyBuilder = &CWorldModelSceneNodeProxy::Build;

CWorldModelSceneNodeProxy* CWorldModelSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                            const CModelSceneNodeCreateData& createData,
                                                            const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CWorldModelSceneNode, CModelSceneNodeCreateData, CModelSceneNodeData >
      TBuilder;
  rstl::ncrc_ptr< CModelSceneNodeData > data(new CModelSceneNodeData);
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CWorldModelSceneNodeProxy(scene, builder, data, xf, active);
}

CWorldModelSceneNodeProxy::~CWorldModelSceneNodeProxy() {}

CWorldModelSceneNodeProxy::CWorldModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                     const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                     const rstl::ncrc_ptr< CModelSceneNodeData >& data,
                                                     const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active) {}

void CWorldModelSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  static_cast< CModelSceneNodeData* >(GetSharedData())->mState = mState;
}
