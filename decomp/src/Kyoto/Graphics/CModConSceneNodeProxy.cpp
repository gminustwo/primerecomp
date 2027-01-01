#include "Kyoto/Graphics/CModConSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CModConSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/SModConVisualEditBatch.hpp"
#include "rstl/auto_ptr.hpp"

CModConSceneNodeProxy::FBuilder CModConSceneNodeProxy::sModConSceneNodeProxyBuilder = &CModConSceneNodeProxy::Build;

CModConSceneNodeProxy* CModConSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                    const CModConSceneNodeCreateData& createData,
                                                    const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CModConSceneNode, CModConSceneNodeCreateData, CModConSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CModConSceneNodeData > data(new CModConSceneNodeData);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CModConSceneNodeProxy(scene, builder, data, xf, active);
}

CModConSceneNodeCreateData::CModConSceneNodeCreateData(const CRenderSceneNodeCreateData& base, IObjectStore* store,
                                                       const CObjectId& modCon, const CObjectId& requester, uint x30)
: CRenderSceneNodeCreateData(base), mStore(store), mModCon(modCon), mRequester(requester), x30_(x30) {}

CModConSceneNodeData::CModConSceneNodeData() {}

CModConSceneNodeProxy::~CModConSceneNodeProxy() {}

void CModConSceneNodeProxy::EditVisuals(const SModConVisualEditBatch& batch) {
  SendMsg(CModConSceneNode::BuildEditVisualsMsg(batch));
}

CModConSceneNodeProxy::CModConSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                             const rstl::ncrc_ptr< CModConSceneNodeData >& data,
                                             const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active) {}
