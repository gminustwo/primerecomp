#include "Kyoto/Graphics/CCameraSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"

template class rstl::rc_ptr_private::rc_ptr_custom_delete_control_block<
    CCameraSceneNodeProxy, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >,
    void (*)(CSceneNodeProxy*), &NSceneNodeProxy::move_scene_node_proxy_to_graveyard >;

const CCameraSceneNodeData::TFlags CCameraSceneNodeData::skCullAndDrawFlags(1 << kF_Cull |
                                                                            1 << kF_Draw);

CCameraSceneNodeCreateData::CCameraSceneNodeCreateData(const char*) {}

CCameraSceneNodeData::CCameraSceneNodeData()
: mActive(false), mCameraToWorld(CTransform4f::skIdentity) {}

CCameraSceneNodeProxy::~CCameraSceneNodeProxy() {}

CCameraSceneNodeProxy* CCameraSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                    const char* name, const CTransform4f& xf,
                                                    const SProjectionState& state,
                                                    CCameraSceneNodeData::TFlags flags,
                                                    bool active) {
  rstl::ncrc_ptr< CCameraSceneNodeData > data = rstl::make_ncrc_ptr< CCameraSceneNodeData >();
  rstl::auto_ptr< ISceneNodeBuilder > builder(
      new CCameraSceneNodeBuilder(CCameraSceneNodeCreateData(name), data));
  return new CCameraSceneNodeProxy(scene, builder, data, xf, state, flags, active);
}

CCameraSceneNodeProxy::CCameraSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                             const rstl::ncrc_ptr< CCameraSceneNodeData >& data,
                                             const CTransform4f& xf, const SProjectionState& state,
                                             CCameraSceneNodeData::TFlags flags, bool active)
: CSceneNodeProxy(scene, builder, active)
, mData(data)
, mCameraToWorld(xf)
, mProjectionState(state)
, mFlags(flags) {}

void CCameraSceneNodeProxy::PushTransferData() {
  if (!IsActive()) {
    mData->mActive = false;
    return;
  }
  mData->mActive = IsSceneActive();
  if (IsSceneActive()) {
    mData->mCameraToWorld = mCameraToWorld;
    mData->mProjectionState = mProjectionState;
    mData->mFlags = mFlags;
  }
}
