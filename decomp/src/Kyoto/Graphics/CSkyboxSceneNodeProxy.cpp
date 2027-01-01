#include "Kyoto/Graphics/CSkyboxSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CSkyboxSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"

CSkyboxSceneNodeCreateData::CSkyboxSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store,
                                                       const CObjectId& model, const CObjectId& requester)
: CRenderSceneNodeCreateData(data), mStore(store), mModel(model), mRequester(requester) {}

CSkyboxSceneNodeData::CSkyboxSceneNodeData() : mColorModulate(1.f, 1.f, 1.f, 1.f) {}

CSkyboxSceneNodeProxy* CSkyboxSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                    const CSkyboxSceneNodeCreateData& createData,
                                                    const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CSkyboxSceneNode, CSkyboxSceneNodeCreateData, CSkyboxSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CSkyboxSceneNodeData > data(new CSkyboxSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CSkyboxSceneNodeProxy(scene, builder, data, xf, active);
}

CSkyboxSceneNodeProxy::~CSkyboxSceneNodeProxy() {}

void CSkyboxSceneNodeProxy::SetColorModulate(const CColor4f& color) { mColorModulate = color; }

CSkyboxSceneNodeProxy::CSkyboxSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                             const rstl::ncrc_ptr< CSkyboxSceneNodeData >& data,
                                             const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active), mColorModulate(1.f, 1.f, 1.f, 1.f) {}

void CSkyboxSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CSkyboxSceneNodeData* >(GetSharedData())->mColorModulate = mColorModulate;
  }
}
