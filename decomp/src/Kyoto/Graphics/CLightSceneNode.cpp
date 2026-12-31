#include "Kyoto/Graphics/CLightSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"

extern "C" float sinf(float x);
extern "C" float cosf(float x);

CLightSceneNode::CLightSceneNode(const TNodeId& id, const CLightSceneNodeCreateData& createData,
                                 const rstl::ncrc_ptr< CLightSceneNodeData >& data)
: mData(data)
, mId(id)
, mListId(0)
, mListIndex(ushort(-1))
, mFlags(createData.mFlags)
, mActive(false)
, mMoved(false)
, x32_2_(false)
, mLuma2Attenuation(false)
, mLight(CLight::CreateInvalidLight())
, mTransform(CTransform4f::skIdentity)
, mGroupId(0) {
  if (createData.mStore != 0 && createData.mGobo.valid() && createData.mGobo->mTexture != gkInvalidAssetId) {
    rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(createData.mStore).lock();
    if (store.get() != nullptr) {
      const TToken< CGraphicsTextureToken > texture(
          store->GetObj(NTextureFormat::build_texture_tag(createData.mGobo->mTexture, createData.mTextureScope)));
      mGobo = rstl::single_ptr< SGoboData >(
          NEW SGoboData(texture, createData.mGobo->mAnim, createData.mGobo->mRadialAnim));
    }
  }
  if (createData.mPointShadow.valid()) {
    mPointShadow = rstl::single_ptr< SPointShadowMapData >(NEW SPointShadowMapData(*createData.mPointShadow));
  }
  if (createData.mSpotShadow.valid()) {
    mSpotShadow = rstl::single_ptr< SSpotShadowMapData >(NEW SSpotShadowMapData(*createData.mSpotShadow));
  }
  if (createData.mDirectionalShadow.valid()) {
    mDirectionalShadow =
        rstl::single_ptr< SDirectionalShadowMapData >(NEW SDirectionalShadowMapData(*createData.mDirectionalShadow));
  }
}

CLightSceneNode::~CLightSceneNode() {}

void CLightSceneNode::PullTransferData(CScene& scene) {
  CLightSceneNodeData& data = *mData;
  mMoved = false;
  if (!data.mChanged) {
    return;
  }
  data.mChanged = false;
  if (data.mActive != mActive) {
    if (data.mActive) {
      scene.AddLightNodeToList(*this, data.mListId);
    } else {
      scene.RemoveLightNodeFromAllLists(*this);
    }
  } else if (mActive && mListId != data.mListId) {
    scene.AddLightNodeToList(*this, data.mListId);
  }
  mActive = data.mActive;
  x32_2_ = data.xd8_;
  mListId = data.mListId;
  mLight = data.mLight;
  if (!(mTransform == data.mTransform)) {
    mMoved = true;
    mTransform = data.mTransform;
  }
  mGroupId = data.mGroupId;
  if (IsStatic()) {
    scene.MarkStaticLightChange();
  }
}

void CLightSceneNode::Simulate(CScene& scene, float dt) {
  if (mGobo.get() == nullptr) {
    return;
  }
  if (mGobo->mTexture.TryToCache() && !mGobo->mLoaded) {
    mGobo->mLoaded = true;
  }
  if (mGobo->mAnim.valid() || mGobo->mRadialAnim.valid()) {
    mGobo->mTime += dt;
  }
}

const CGraphicsTextureToken* CLightSceneNode::GetGoboTexture() const {
  return mGobo.get() != nullptr ? mGobo->mTexture.TryCache() : nullptr;
}

CTransform4f CLightSceneNode::GetGoboTransform() const {
  if (mGobo.get() == nullptr || !mGobo->mAnim.valid()) {
    return CTransform4f::skIdentity;
  }
  // Around the middle of the picture.
  const SLightGoboAnimData& anim = *mGobo->mAnim;
  const float time = mGobo->mTime;
  const float angle = (anim.mAngle + anim.mAngleSpeed * time) * (1.0f / 360.0f) * 6.2831855f;
  const float sine = sinf(angle);
  const float cosine = cosf(angle);
  const float x = anim.mOffsetX + time * anim.mSpeedX + -0.5f;
  const float y = anim.mOffsetY + time * anim.mSpeedY + -0.5f;
  return CTransform4f(cosine * anim.mScaleX, -sine * anim.mScaleY, 0.0f, x * cosine - y * sine + 0.5f,
                      sine * anim.mScaleX, cosine * anim.mScaleY, 0.0f, x * sine + y * cosine + 0.5f, 0.0f, 0.0f, 1.0f,
                      0.0f);
}

rstl::optional_object< SShadowGoboRadialTransformData > CLightSceneNode::GetGoboRadialTransform() const {
  if (mGobo.get() == nullptr || !mGobo->mRadialAnim.valid()) {
    return rstl::optional_object< SShadowGoboRadialTransformData >();
  }
  const SLightGoboRadialAnimData& anim = *mGobo->mRadialAnim;
  SShadowGoboRadialTransformData data;
  data.mRow0 = CVector4f(anim.x0_, anim.mOffset + anim.mSpeed * mGobo->mTime, 1.0f - anim.xc_, data.mRow0.GetW());
  data.mRow1 = CVector4f(anim.mColor.GetRed(), anim.mColor.GetGreen(), anim.mColor.GetBlue(), anim.mColor.GetAlpha());
  const float end = 1.0f - anim.x24_;
  data.mRow2 = CVector4f(end - anim.x20_, end, data.mRow2.GetZ(), data.mRow2.GetW());
  data.mRow3 =
      CVector4f(anim.mColor2.GetRed(), anim.mColor2.GetGreen(), anim.mColor2.GetBlue(), anim.mColor2.GetAlpha());
  return rstl::optional_object< SShadowGoboRadialTransformData >(data);
}

const SSpotShadowMapData* CLightSceneNode::GetSpotShadowMapData() const { return mSpotShadow.get(); }

const SPointShadowMapData* CLightSceneNode::GetPointShadowMapData() const { return mPointShadow.get(); }

const SDirectionalShadowMapData* CLightSceneNode::GetDirectionalShadowMapData() const {
  return mDirectionalShadow.get();
}

bool CLightSceneNode::CheckNodePassesQuery(const CSceneRenderQuery& query, const CAABox& box) const {
  return query.BoxCheck(box, mGroupId);
}

bool CLightSceneNode::CheckNodePassesQuery(const CSceneRenderQuery& query, const CSphere& sphere) const {
  return query.SphereCheck(sphere, mGroupId);
}

CLightSceneNode::SGoboData::SGoboData(const TCachedToken< CGraphicsTextureToken >& texture,
                                      const rstl::optional_object< SLightGoboAnimData >& anim,
                                      const rstl::optional_object< SLightGoboRadialAnimData >& radialAnim)
: mTexture(texture), mAnim(anim), mRadialAnim(radialAnim), mTime(0.0f), mLoaded(false) {
  mTexture.Lock();
}

CLightSceneNodeBuilder::CLightSceneNodeBuilder(const CLightSceneNodeCreateData& createData,
                                               const rstl::ncrc_ptr< CLightSceneNodeData >& data)
: mCreateData(createData), mData(data) {}

CLightSceneNode* CLightSceneNodeBuilder::Build(const CLightSceneNode::TNodeId& id) const {
  return NEW CLightSceneNode(id, mCreateData, mData);
}

CLightSceneNodeBuilder::~CLightSceneNodeBuilder() {}

ISceneNode::EType CLightSceneNodeBuilder::GetBuilderType() const { return ISceneNode::kT_Light; }
