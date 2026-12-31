#include "Kyoto/Graphics/CCausticContextSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

// What a place along an axis is multiplied with and what is added, for both ends of the box. The name is a guess.
static inline CVector4f GetFade(float min, float max, float fadeStart, float fadeEnd) {
  const float start = FastReciprocalF(fadeStart);
  const float end = FastReciprocalF(fadeEnd);
  return CVector4f(start, -(max - fadeStart) * start, -end, (fadeEnd + min) * end);
}

CCausticContextSceneNode::CCausticContextSceneNode(CScene&, TNodeId id,
                                                   const CCausticContextSceneNodeCreateData& createData,
                                                   const rstl::ncrc_ptr< CContextSceneNodeData >& data)
: CContextSceneNode(id, createData, rstl::ncrc_ptr< CContextSceneNodeData >(data)), mScroll(createData.mScroll), mExternalDataEnabled(false) {
  const TCachedToken< CGraphicsTextureToken > texture(
      createData.mStore->GetObj(CObjectTag('TXTR', createData.mTextureId, createData.mAreaId, nullptr)));
  mTexture.reset(NEW CMaterialTextureTokenData(kMDI_CAUS, texture));

  const CAABox& box = createData.mBox;
  const CVector3f& start = createData.mFadeStart;
  const CVector3f& end = createData.mFadeEnd;
  mExternalData.mAxisX = createData.mAxisX;
  mExternalData.mAxisY = createData.mAxisY;
  mExternalData.mOffset = CVector2f(0.f, 0.f);
  mExternalData.mBounds = box;
  mExternalData.mColor = createData.mColor;
  mExternalData.mFadeX = GetFade(box.GetMinPoint().GetX(), box.GetMaxPoint().GetX(), start.GetX(), end.GetX());
  mExternalData.mFadeY = GetFade(box.GetMinPoint().GetY(), box.GetMaxPoint().GetY(), start.GetY(), end.GetY());
  mExternalData.mFadeZ = GetFade(box.GetMinPoint().GetZ(), box.GetMaxPoint().GetZ(), start.GetZ(), end.GetZ());
  mExternalData.mTexture = mTexture.get();
}

CCausticContextSceneNode::~CCausticContextSceneNode() { EnableExternalData(false); }

void CCausticContextSceneNode::EnableExternalData(bool enable) {
  if (enable) {
    if (!mExternalDataEnabled) {
      CCausticModelDataSourceInstance::AddExternalData(&mExternalData);
      mExternalDataEnabled = true;
    }
  } else if (mExternalDataEnabled) {
    CCausticModelDataSourceInstance::RemoveExternalData(&mExternalData);
    mExternalDataEnabled = false;
  }
}

void CCausticContextSceneNode::Simulate(CScene& scene, float dt) {
  CContextSceneNode::Simulate(scene, dt);
  const CVector2f moved = mScroll * dt;
  mExternalData.mOffset =
      CVector2f(mExternalData.mOffset.GetX() + moved.GetX(), mExternalData.mOffset.GetY() + moved.GetY());
}

void CCausticContextSceneNode::PullTransferData(CScene& scene) {
  const bool wasActive = mActive;
  CContextSceneNode::PullTransferData(scene);
  if (wasActive != mActive) {
    EnableExternalData(mActive);
  }
}
