#include "Kyoto/Graphics/CSimpleShadowSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CSimpleShadowSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

template class rstl::rc_ptr_private::rc_ptr_custom_delete_control_block<
    CSimpleShadowSceneNodeProxy, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >,
    void (*)(CSceneNodeProxy*), &NSceneNodeProxy::move_scene_node_proxy_to_graveyard >;

CSimpleShadowSceneNodeCreateData::CSimpleShadowSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                                   IObjectStore& store, const CObjectId& texture,
                                                                   const CObjectId& requester, float depthBias)
: CRenderSceneNodeCreateData(data)
, mStore(&store)
, mTexture(texture)
, mRequester(requester)
, mDepthBias(depthBias) {}

CSimpleShadowSceneNodeData::CSimpleShadowSceneNodeData()
: mOpacity(0.f), mVertexClipBounds(-1.f, -1.f, 1.f, 1.f), mTexcoordClipBounds(0.f, 0.f, 1.f, 1.f) {}

CSimpleShadowSceneNodeProxy* CSimpleShadowSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                const CSimpleShadowSceneNodeCreateData& createData,
                                                                const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CSimpleShadowSceneNode, CSimpleShadowSceneNodeCreateData,
                                                    CSimpleShadowSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CSimpleShadowSceneNodeData > data(new CSimpleShadowSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CSimpleShadowSceneNodeProxy(scene, builder, data, xf, active);
}

CSimpleShadowSceneNodeProxy::~CSimpleShadowSceneNodeProxy() {}

void CSimpleShadowSceneNodeProxy::SetOpacity(float opacity) { mOpacity = opacity; }

void CSimpleShadowSceneNodeProxy::SetVertexClipBounds(const CVector4f& bounds) {
  mVertexClipBounds = bounds;
  mTexcoordClipBounds = CVector4f(bounds.GetX() * 0.5f + 0.5f, 0.5f - bounds.GetW() * 0.5f,
                                  bounds.GetZ() * 0.5f + 0.5f, 0.5f - bounds.GetY() * 0.5f);
}

CSimpleShadowSceneNodeProxy::CSimpleShadowSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                         const rstl::ncrc_ptr< CSimpleShadowSceneNodeData >& data,
                                                         const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mOpacity(0.f)
, mVertexClipBounds(-1.f, -1.f, 1.f, 1.f)
, mTexcoordClipBounds(0.f, 0.f, 1.f, 1.f) {}

void CSimpleShadowSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  CSimpleShadowSceneNodeData& data = static_cast< CSimpleShadowSceneNodeData& >(*GetSharedData());
  data.mOpacity = mOpacity;
  data.mVertexClipBounds = mVertexClipBounds;
  data.mTexcoordClipBounds = mTexcoordClipBounds;
}
