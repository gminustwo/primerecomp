#include "GuiSys/CAuiImagePane.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "libm.h"

CHECK_SIZEOF(NSceneNodeProxy::graveyard_control_block< CAuiImagePaneSceneNodeProxy >, 0x18);

static constexpr CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

CGuiWidget* CAuiImagePane::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CAuiImagePane(in, frame);
}

void CAuiImagePane::PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                          const rstl::vector< CVector3f >& corners) {
  out.WriteInt32(meshIndexes.size());
  for (uint index : meshIndexes) {
    out.WriteUint32(index);
  }
  out.WriteInt32(corners.size());
  for (const CVector3f& corner : corners) {
    corner.PutTo(out);
  }
}

CAuiImagePane::CAuiImagePane(CInputStream& in, CGuiFrame* frame)
: CGuiWidget(in, frame)
, mMeshIndexes(in)
, mCorners(in)
, mTexture(CObjectId::Invalid())
, mTileCounts(CVector2i::skZeroVector)
, mTileSize(CVector2i::skZeroVector)
, mInterval(0.0f)
, mFrameTimer(0.0f)
, mFadeDuration(0.0f)
, mDeResFactor(0.0f)
, mFlashFactor(0.0f) {}

CAuiImagePane::~CAuiImagePane() {}

void CAuiImagePane::SetAnimationParms(const CVector2f& tileSize, float interval,
                                      float fadeDuration) {
  mTileSize = CVector2i(int(tileSize.GetX()), int(tileSize.GetY()));
  mInterval = interval;
  mFrameTimer = 0.0f;
  mFadeDuration = fadeDuration;
}

void CAuiImagePane::Update(float dt) {
  if (mSceneNodeProxy.get() != nullptr) {
    CVector2i size(CVector2i::skZeroVector);
    if (mSceneNodeProxy->GetImageSizeIfChanged(size)) {
      mImageSize = size;
    }
    if (mImageSize.valid() && mTileSize != CVector2i::skZeroVector) {
      mTileCounts.SetX((*mImageSize).GetX() / mTileSize.GetX());
      mTileCounts.SetY((*mImageSize).GetY() / mTileSize.GetY());
      mFrameTimer = fmodf(mFrameTimer + mInterval * dt,
                          float(mTileCounts.GetY() * mTileCounts.GetX()));
    }
  }
  CGuiWidget::Update(dt);
}

void CAuiImagePane::Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                         const CGuiWidgetDrawParms& parms) const {
  if (!GetIsVisible()) {
    return;
  }
  mSceneNodeProxy->SetTransform(GetWorldTransform());
  const CColor4f color = GetDrawColor(parms);
  const SDepthModeState depth(GetDrawFlags() > kGMDF_Opaque ? kDM_Test : kDM_TestAndWrite);

  float alpha0 = 1.0f;
  float alpha1 = 0.0f;
  int frame0 = 0;
  int frame1 = 0;
  if (mImageSize.valid() && mTileSize != CVector2i::skZeroVector && mInterval > 0.0f &&
      mInterval < 1.0f) {
    frame0 = int(mFrameTimer);
    frame1 = (frame0 + 1) % (mTileCounts.GetY() * mTileCounts.GetX());
    alpha1 = 1.0f;
    if (mFadeDuration != 0.0f) {
      alpha1 = CMath::NeonMin((mFrameTimer - float(frame0)) / mFadeDuration, 1.0f);
    }
    alpha0 = 1.0f - alpha1;
  }

  if (mFlashFactor > 0.0f) {
    const SBlendModeState blend(kBM_Add);
    const CColor4f flash(GetModifiedColor().GetRed(), GetModifiedColor().GetGreen(),
                         GetModifiedColor().GetBlue(), mFlashFactor);
    DoDrawImagePane(frame, state, flash, frame0, alpha0, depth, blend, false);
    if (alpha1 > 0.0f) {
      DoDrawImagePane(frame, state, flash, frame1, alpha1, depth, blend, false);
    }
  }

  SBlendModeState blend(kBM_Opaque);
  switch (GetDrawFlags()) {
  case kGMDF_Alpha:
    blend = SBlendModeState(kBM_Alpha);
    break;
  case kGMDF_Additive:
    blend = SBlendModeState(kBM_Additive);
    break;
  case kGMDF_AlphaAdditiveOverdraw:
    blend = SBlendModeState(kBM_Alpha);
    DoDrawImagePane(frame, state, color, frame0, alpha0, depth, blend, false);
    if (alpha1 > 0.0f) {
      DoDrawImagePane(frame, state, color, frame1, alpha1, depth, blend, false);
    }
    blend = SBlendModeState(kBM_Add);
    break;
  default:
    break;
  }
  DoDrawImagePane(frame, state, color, frame0, alpha0, depth, blend, false);
  if (alpha1 > 0.0f) {
    DoDrawImagePane(frame, state, color, frame1, alpha1, depth, blend, false);
  }
}

void CAuiImagePane::DoDrawImagePane(const CGuiFrame& frame, CGuiRenderCommandState& state,
                                    CColor4f color, uint image, float alpha,
                                    const SDepthModeState& depth, const SBlendModeState& blend,
                                    bool noBlur) const {
  color = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha() * alpha);
  if (noBlur) {
    for (uint index : mMeshIndexes) {
      frame.GetSceneNodeProxy()->QueueRenderMeshNormal_Unsorted(
          state, index, GetWorldTransform(), GetIsBackfaceCullingOn(), color, depth, blend);
    }
  } else {
    mSceneNodeProxy->QueueRender(state, image, color, mDeResFactor * alpha, depth, blend);
  }
}

void CAuiImagePane::Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
                          const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const rstl::ncrc_ptr< rstl::vector< CObjectId > >& ids) {
  if (mTexture == CObjectId::Invalid() || mSceneNodeProxy.get() != nullptr) {
    return;
  }
  if (!mTextureToken.valid()) {
    mTextureToken = TCachedToken< CGraphicsTextureToken >(
        store.GetObj(CObjectTag('TXTR', mTexture, id, nullptr)));
    mTextureToken->Lock();
  }
  if (!mTextureToken->IsAvailable()) {
    return;
  }
  mTextureToken->GetCached();

  rstl::optional_object< CVector2i > tileSize;
  if (mTileSize != CVector2i::skZeroVector) {
    tileSize = mTileSize;
  }
  const CSimpleGeomSceneNodeCreateData data(
      CRenderSceneNodeCreateData("CAuiImagePane"), store, mTexture, id,
      SRenderDepthBiasOverrideData(), skWhite, NSimpleGeom::TOptions(), tileSize,
      mCorners);
  mSceneNodeProxy = NSceneNodeProxy::make_scene_node_proxy_ptr(
      CAuiImagePaneSceneNodeProxy::Build(
          scene, CAuiImagePaneSceneNodeCreateData(data, mInterval), CTransform4f::skIdentity, true));
  mSceneNodeProxy->Set92(10);
}

void CAuiImagePane::ReleaseSceneNodeProxies() { mSceneNodeProxy.reset(); }

bool CAuiImagePane::GetIsVisible() const {
  return mSceneNodeProxy.get() != nullptr && mImageSize.valid() && CGuiWidget::GetIsVisible();
}

void CAuiImagePane::SetTextureID0(const CObjectId& texture) {
  if (mTexture == texture) {
    return;
  }
  mTexture = texture;
  mTextureToken.clear();
  mImageSize.clear();
  ReleaseSceneNodeProxies();
}

CGuiWidget::EWidgetType CAuiImagePane::GetWidgetType() const { return kWT_ImagePane; }
