#include "Kyoto/Graphics/CHeightfieldSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CHeightfieldSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"

template class rstl::rc_ptr_private::rc_ptr_custom_delete_control_block<
    CHeightfieldSceneNodeProxy, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >,
    void (*)(CSceneNodeProxy*), &NSceneNodeProxy::move_scene_node_proxy_to_graveyard >;

CHeightfieldSceneNodeCreateData::CHeightfieldSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                                 const SHeightfieldMaterialCreateData& material)
: CRenderSceneNodeCreateData(data), mMaterial(material) {}

CHeightfieldSceneNodeData::CHeightfieldSceneNodeData()
: mHeightfieldTransform(CTransform4f::skIdentity)
, mMetersPerSample(0.1f)
, mElevationMin(0.f)
, mElevationRange(4.f)
, mShouldDraw(false) {}

CHeightfieldSceneNodeData::~CHeightfieldSceneNodeData() {}

CHeightfieldSceneNodeProxy* CHeightfieldSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                              const CHeightfieldSceneNodeCreateData& createData,
                                                              bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CHeightfieldSceneNode, CHeightfieldSceneNodeCreateData,
                                                    CHeightfieldSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CHeightfieldSceneNodeData > data(new CHeightfieldSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CHeightfieldSceneNodeProxy(scene, builder, data, createData.mMaterial.mTransform, createData.mMaterial,
                                        active);
}

CHeightfieldSceneNodeProxy::~CHeightfieldSceneNodeProxy() {}

void CHeightfieldSceneNodeProxy::SetMetersPerSample(float meters) { mMetersPerSample = meters; }

void CHeightfieldSceneNodeProxy::SetElevationMin(float elevation) { mElevationMin = elevation; }

void CHeightfieldSceneNodeProxy::SetElevationRange(float range) { mElevationRange = range; }

void CHeightfieldSceneNodeProxy::SetCameraFrustum(const CFrustumPlanes& frustum) { mCameraFrustum = frustum; }

void CHeightfieldSceneNodeProxy::SetTransform(const CTransform4f& xf) { mHeightfieldTransform = xf; }

CTransform4f CHeightfieldSceneNodeProxy::GetTransform() const { return CRenderSceneNodeProxy::GetTransform(); }

const CObjectId& CHeightfieldSceneNodeProxy::GetResourceId() const { return mResourceId; }

const CObjectId& CHeightfieldSceneNodeProxy::GetRequesterId() const { return mRequesterId; }

void CHeightfieldSceneNodeProxy::SetShouldDraw(bool draw) { mShouldDraw = draw; }

CHeightfieldSceneNodeProxy::CHeightfieldSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                       const rstl::ncrc_ptr< CHeightfieldSceneNodeData >& data,
                                                       const CTransform4f& xf,
                                                       const SHeightfieldMaterialCreateData& material, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mHeightfieldTransform(xf)
, mMetersPerSample(material.mMetersPerSample)
, mElevationMin(material.mElevationMin)
, mElevationRange(material.mElevationRange)
, mResourceId(material.mResourceId)
, mRequesterId(material.mRequesterId)
, mShouldDraw(false) {
  SetTransform(xf);
}

void CHeightfieldSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (!IsActive()) {
    return;
  }
  CHeightfieldSceneNodeData& data = static_cast< CHeightfieldSceneNodeData& >(*GetSharedData());
  data.mCameraFrustum = mCameraFrustum;
  data.mHeightfieldTransform = mHeightfieldTransform;
  data.mMetersPerSample = mMetersPerSample;
  data.mElevationMin = mElevationMin;
  data.mElevationRange = mElevationRange;
  data.mShouldDraw = mShouldDraw;
}
