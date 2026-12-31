#include "Kyoto/Graphics/CWaterSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/CWaterSceneNode.hpp"

CWaterSceneNodeCreateData::CWaterSceneNodeCreateData(
    const CRenderSceneNodeCreateData& base, IObjectStore& store, const CObjectId& model, const CObjectId& requester,
    const SWaterialMaterialCreateData& material, const NBakedLighting::SAtlasLookup& atlas,
    const rstl::reserved_vector< CAABox2i, 8 >& simulationRects, TFeatureFlags features)
: mBase(base)
, mStore(&store)
, mModel(model)
, mRequester(requester)
, mMaterial(material)
, mAtlas(atlas)
, mSimulationRects(simulationRects)
, mFeatures(features) {}

CWaterSceneNodeData::CWaterSceneNodeData(const CWaterSceneNodeCreateData& createData)
: mTime(0.f)
, x44_(false)
, mUseAsSortPlane(false)
, mColor(createData.mMaterial.mColor)
, mFogColor(createData.mMaterial.mFogColor) {}

SFlowMapUpdateData::SFlowMapUpdateData(const CObjectId& texture, float force, float strength, float stepsPerSecond,
                                       float duration, const CObjectId& requester, int storeId)
: mTexture(texture)
, mForce(force)
, mStrength(strength)
, mStepsPerSecond(stepsPerSecond)
, mDuration(duration)
, mRequester(requester)
, mStoreId(storeId) {}

CWaterSceneNodeProxy* CWaterSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                  const CWaterSceneNodeCreateData& createData, const CTransform4f& xf,
                                                  bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CWaterSceneNode, CWaterSceneNodeCreateData, CWaterSceneNodeData > TBuilder;
  const rstl::ncrc_ptr< CWaterSceneNodeData > data(rstl::make_ncrc_ptr< CWaterSceneNodeData >(createData));
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CWaterSceneNodeProxy(scene, builder, createData, data, xf, active);
}

CWaterSceneNodeProxy::~CWaterSceneNodeProxy() {}

CWaterSceneNodeProxy::CWaterSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                           const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                           const CWaterSceneNodeCreateData& createData,
                                           const rstl::ncrc_ptr< CWaterSceneNodeData >& data, const CTransform4f& xf,
                                           bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mTime(0.f)
, x9c_(false)
, mUseAsSortPlane(false)
, mColor(createData.mMaterial.mColor)
, mOpacityMultiplier(1.f)
, mFogColor(createData.mMaterial.mFogColor) {}

void CWaterSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (!IsActive()) {
    return;
  }
  CWaterSceneNodeData& data = static_cast< CWaterSceneNodeData& >(*GetSharedData());
  data.mTime = mTime;
  data.x44_ = x9c_;
  data.mUseAsSortPlane = mUseAsSortPlane;
  data.mColliders = mColliders;
  data.mColor = CColor4f(mColor.GetRed(), mColor.GetGreen(), mColor.GetBlue(), mColor.GetAlpha() * mOpacityMultiplier);
  data.mFogColor = mFogColor;
  ClearColliders();
}

void CWaterSceneNodeProxy::ClearColliders() {
  mColliders.mCount = 0;
  for (SWaterColliders::SCollider& collider : mColliders.mColliders) {
    collider.mPosition = CVector4f(0.f, 0.f, 0.f, 0.f);
    collider.mImpulse = CVector4f(0.f, 0.f, 0.f, 0.f);
  }
}

void CWaterSceneNodeProxy::AddCollider(const CVector3f& position, float radius) {
  const CVector4f collider(position.GetX(), position.GetY(), position.GetZ(), radius);
  if (mColliders.mCount == 0) {
    mColliders.mColliders[0].mPosition = collider;
    mColliders.mCount = 1;
  } else if (mColliders.mCount == 1) {
    mColliders.mColliders[1].mPosition = collider;
    mColliders.mCount = 2;
  } else if (mColliders.mColliders[0].mPosition.GetW() < radius) {
    mColliders.mColliders[0].mPosition = collider;
  } else if (mColliders.mColliders[1].mPosition.GetW() < radius) {
    mColliders.mColliders[1].mPosition = collider;
  }
}

void CWaterSceneNodeProxy::SetFlowMapData(const SFlowMapUpdateData& data) {
  SendMsg(CWaterSceneNode::BuildUpdateFlowTextureMsg(data));
}

void CWaterSceneNodeProxy::SetTransitionState(const SWaterTransitionState& state) {
  if (state.mColor.valid()) {
    mColor = *state.mColor;
  }
  if (state.mFogColor.valid()) {
    mFogColor = *state.mFogColor;
  }
}

SWaterTransitionState CWaterSceneNodeProxy::GetTransitionState() const {
  SWaterTransitionState state;
  state.mColor = mColor;
  state.mFogColor = mFogColor;
  return state;
}

void CWaterSceneNodeProxy::SetOpacityMultiplier(float multiplier) { mOpacityMultiplier = multiplier; }

void CWaterSceneNodeProxy::ResetOpacityMultiplier() { mOpacityMultiplier = 1.f; }
