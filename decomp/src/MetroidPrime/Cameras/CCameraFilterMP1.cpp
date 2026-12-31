#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"

namespace NCameraFilterMP1 {

static const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);
static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

static const char* const skFilterTypeNames[] = {
    "PassThru   ", "Multiply   ", "Invert     ", "Add        ", "Subtract   ",
    "Blend      ", "WideScreen ", "SceneAdd   ", "NoColor    "};

static const char* const skFilterShapeNames[CCameraFilterPass::kFS_Max] = {
    "FullScreen                      ", "FullScreenHalvesLeftRight       ",
    "FullScreenHalvesTopBottom       ", "FullScreenQuarters              ",
    "CinemaBars                      ", "ScanLinesEven                   ",
    "ScanLinesOdd                    ", "RandomStatic                    ",
    "HUDOnlyStatic                   ", "CinemaBarsForCredits            "};

static const char* const skBlurTypeNames[] = {"NoBlur  ", "LoBlur  ", "HiBlur  ", "XRay    ", nullptr};

CObjectTag CCameraFilterPass::sBarTextureTag;
CObjectTag CCameraFilterPass::sCloudTextureTag;

// Set at startup, so what it is comes out of a function.
static inline const CColor4f& White() { return skWhite; }
const CColor4f& skIdentityColorMultiply = White();

const char* CCameraFilterPass::GetFilterTypeName(EFilterType type) {
  return skFilterTypeNames[type];
}

const char* CCameraFilterPass::GetFilterShapeName(EFilterShape shape) {
  return skFilterShapeNames[shape];
}

const char* CCameraBlurPass::GetBlurTypeName(EBlurType type) { return skBlurTypeNames[type]; }

static inline CStateManagerGameLogicMP1* GetLogic(const CStateManager& mgr) {
  return static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic());
}

CCameraFilterPass::CCameraFilterPass(EStreamedGeoType geometry)
: mGeometry(geometry)
, mCurType(kFT_Passthru)
, mNextType(kFT_Passthru)
, mShape(kFS_Fullscreen)
, mDuration(0.f)
, mRemainingTime(0.f)
, mPrevColor(skWhite)
, mCurColor(skWhite)
, mNextColor(skWhite) {
  if (sBarTextureTag == CObjectTag::Invalid() || sCloudTextureTag == CObjectTag::Invalid()) {
    SLdrRenderLooseDataMP1 data;
    if (NRenderLooseDataMP1::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
      sBarTextureTag = NTextureFormat::build_texture_tag(data.mStaticVisorLooseData.mBarTexture,
                                                         CObjectId::Invalid());
      sCloudTextureTag = NTextureFormat::build_texture_tag(
          data.mStaticVisorLooseData.mCloudTexture, CObjectId::Invalid());
    }
  }
}

void CCameraFilterPass::SetFilter(
    EFilterType type, EFilterShape shape, float time, const CColor4f& color,
    const rstl::optional_object< CToken >& texture,
    const rstl::optional_object< SRadialGradientColorData >& gradient) {
  if (time == 0.f) {
    mRemainingTime = 0.f;
    mDuration = 0.f;
    mShape = shape;
    mNextType = type;
    mCurType = type;
    mNextColor = color;
    mCurColor = color;
    mPrevColor = color;
    mTexture = texture;
    mGradient = gradient;
    if (mCurType == kFT_Passthru) {
      mTexture = rstl::optional_object< CToken >();
    }
    return;
  }

  mNextColor = color;
  mPrevColor = mCurColor;
  mGradient = gradient;
  mShape = shape;
  mTexture = texture;
  mRemainingTime = time;
  mDuration = time;
  mCurType = mNextType;
  mNextType = type;
  if (type != kFT_Passthru) {
    if (mCurType == kFT_Passthru) {
      // From what that type would leave as it is.
      switch (type) {
      case kFT_Multiply:
        mCurColor = skIdentityColorMultiply;
        break;
      case kFT_Add:
      case kFT_Blend:
        mCurColor = mNextColor;
        mCurColor.SetAlpha(0.f);
        mPrevColor = mCurColor;
        break;
      case kFT_SceneAdd:
        mCurColor = skBlack;
        mPrevColor = skBlack;
        break;
      default:
        break;
      }
    }
    mCurType = type;
  } else {
    switch (mCurType) {
    case kFT_Multiply:
      mNextColor = skIdentityColorMultiply;
      break;
    case kFT_Add:
    case kFT_Blend:
      mNextColor.SetAlpha(0.f);
      break;
    case kFT_SceneAdd:
      mNextColor = skBlack;
      break;
    default:
      break;
    }
  }
}

void CCameraFilterPass::DisableFilter(float time) {
  SetFilter(kFT_Passthru, mShape, time, skWhite, mTexture,
            rstl::optional_object< SRadialGradientColorData >());
}

void CCameraFilterPass::Update(float dt) {
  if (mRemainingTime > 0.f) {
    mRemainingTime = CMath::NeonMax(mRemainingTime - dt, 0.f);
    mCurColor = CColor4f::Lerp(mNextColor, mPrevColor, mRemainingTime / mDuration);
    if (mRemainingTime == 0.f) {
      mCurType = mNextType;
      if (mCurType == kFT_Passthru) {
        mTexture = rstl::optional_object< CToken >();
      }
    }
  }
}

float CCameraFilterPass::GetT(bool invert) const {
  const float t = mDuration == 0.f ? 1.f : 1.f - mRemainingTime / mDuration;
  return invert ? 1.f - t : t;
}

void CCameraFilterPass::Draw(const CStateManager& mgr, int stage) const {
  if (mCurType != kFT_Passthru) {
    const CStateManagerGameLogicMP1* const logic = GetLogic(mgr);
    CStreamedGeometrySceneNodeMPTProxy* const geometry =
        mGeometry == kSGT_Gui ? logic->GetGuiStreamedGeometry() : logic->GetStreamedGeometry();
    DrawFilter(mgr, stage, *geometry, mCurType, mShape, mCurColor, mGradient, mTexture,
               GetT(mNextType == kFT_Passthru));
  }
}

void CCameraFilterPass::DrawFilter(
    const CStateManager& mgr, int stage, CStreamedGeometrySceneNodeMPTProxy& geometry,
    EFilterType type, EFilterShape shape, const CColor4f& color,
    const rstl::optional_object< SRadialGradientColorData >& gradient,
    const rstl::optional_object< CToken >& texture, float scale) {
  if (type == kFT_Passthru) {
    return;
  }
  rstl::optional_object< SBlendModeState > blend;
  switch (type) {
  case kFT_Multiply:
    blend.emplace(kBM_Multiply);
    break;
  case kFT_Invert:
    blend.emplace(kBE_Add, kBF_OneMinusDestinationColor, kBF_Zero, kBE_Add,
                  kBF_OneMinusDestinationAlpha, kBF_Zero, color);
    break;
  case kFT_Add:
    blend.emplace(kBM_Additive);
    break;
  case kFT_Subtract:
    blend.emplace(kBE_Equation4, kBF_One, kBF_One, kBE_Equation4, kBF_One, kBF_One, color);
    break;
  case kFT_Blend:
    blend.emplace(kBM_Alpha);
    break;
  case kFT_SceneAdd:
    blend.emplace(kBM_Add);
    break;
  case kFT_NoColor:
    blend.emplace(kBE_Add, kBF_Zero, kBF_One, kBE_Add, kBF_Zero, kBF_One, color);
    break;
  default:
    break;
  }
  if (blend.valid()) {
    DrawFilterShape(mgr, stage, geometry, shape, *blend, color, gradient, texture, scale);
  }
}

void CCameraFilterPass::DrawFilter(const CStateManager& mgr, int stage,
                                   CStreamedGeometrySceneNodeMPTProxy& geometry, EFilterType type,
                                   EFilterShape shape, const CColor4f& color,
                                   const rstl::optional_object< CToken >& texture, float scale) {
  DrawFilter(mgr, stage, geometry, type, shape, color,
             rstl::optional_object< SRadialGradientColorData >(), texture, scale);
}

void CCameraFilterPass::DrawFilterShape(
    const CStateManager& mgr, int stage, CStreamedGeometrySceneNodeMPTProxy& geometry,
    EFilterShape shape, const SBlendModeState& blend, const CColor4f& color,
    const rstl::optional_object< SRadialGradientColorData >& gradient,
    const rstl::optional_object< CToken >& texture, float scale) {
  CGameRenderCommandState& state = *GetLogic(mgr)->RenderCommandState();
  switch (shape) {
  case kFS_FullscreenQuarters:
    if (texture.valid()) {
      DrawFullScreenTexturedQuadQuarters(state, stage, geometry, color, blend, texture, 1.f);
    } else {
      DrawFullScreenColoredQuad(state, stage, geometry, color, blend);
    }
    break;
  case kFS_CinemaBars:
  case kFS_CinemaBarsForCredits:
    break;
  case kFS_ScanLinesEven:
    DrawScanLines(state, stage, geometry, color, blend, true);
    break;
  case kFS_ScanLinesOdd:
    DrawScanLines(state, stage, geometry, color, blend, false);
    break;
  case kFS_RandomStatic:
    DrawFullScreenStatic(mgr, stage, geometry, color);
    break;
  case kFS_HUDOnlyStatic:
    DrawHUDOnlyStatic(mgr, stage, geometry, color, scale);
    break;
  case kFS_ScaledQuarters:
    if (texture.valid()) {
      DrawFullScreenTexturedQuadQuarters(state, stage, geometry, color, blend, texture, scale);
    } else {
      DrawFullScreenColoredQuad(state, stage, geometry, color, blend);
    }
    break;
  case kFS_PlayerDeathEffect:
    DrawPlayerDeathEffect(mgr, stage, geometry, color);
    break;
  case kFS_ScaledFullscreen:
    if (texture.valid()) {
      DrawFullScreenTexturedQuad(state, stage, geometry, color, blend, texture, scale);
    } else {
      DrawFullScreenColoredQuad(state, stage, geometry, color, blend);
    }
    break;
  case kFS_TintedRadialGradient:
    DrawFullScreenTintedRadialGradient(state, stage, geometry, gradient);
    break;
  default:
    if (texture.valid()) {
      DrawFullScreenTexturedQuad(state, stage, geometry, color, blend, texture, 1.f);
    } else {
      DrawFullScreenColoredQuad(state, stage, geometry, color, blend);
    }
    break;
  }
}

static inline void EndDraw(CGameRenderCommandState& state, int stage,
                           CStreamedGeometrySceneNodeMPTProxy& geometry) {
  geometry.EndDrawRequest(state, stage, CStreamedGeometrySceneNodeMPTProxy::kUFBTO_No,
                          CStreamedGeometrySceneNodeMPTProxy::kUDTM_No);
}

void CCameraFilterPass::DrawScanLines(CGameRenderCommandState& state, int stage,
                                      CStreamedGeometrySceneNodeMPTProxy& geometry,
                                      const CColor4f& color, const SBlendModeState& blend,
                                      bool even) {
  const float height = static_cast< float >(gpGameGraphics->GetContextHeight());
  int lineHeight;
  int lineGap;
  if (CGraphicsServerDevice::GetHardwareMode() != kGHM_Handheld) {
    lineHeight = gpTweakGui->GetScanLineHeight();
    lineGap = gpTweakGui->GetScanLineGap();
  } else {
    lineHeight = gpTweakGui->GetHandheldScanLineHeight();
    lineGap = gpTweakGui->GetHandheldScanLineGap();
  }
  const float line = static_cast< float >(lineHeight > 1 ? lineHeight : 1);
  const float gap = static_cast< float >(lineGap > 1 ? lineGap : 1);
  const int count = static_cast< int >(height / line + 0.5f);
  const CVector2f uv(0.f, 0.f);
  geometry.BeginDrawRequest(kPrim_Triangles, count * 6, kCM_None, blend,
                            SDepthModeState(kDM_Always), CTransform4f::skIdentity,
                            rstl::optional_object< CToken >());
  geometry.SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);

  const float size = 2.f * (line / height);
  const float step = 2.f * (gap / height) + size;
  float bottom = even ? -1.f : step - 1.f;
  for (int i = 0; i < count; ++i) {
    const float top = size + bottom;
    geometry.AddVertex(CVector3f(-1.f, top, 0.f), uv, color);
    geometry.AddVertex(CVector3f(-1.f, bottom, 0.f), uv, color);
    geometry.AddVertex(CVector3f(1.f, top, 0.f), uv, color);
    geometry.AddVertex(CVector3f(-1.f, bottom, 0.f), uv, color);
    geometry.AddVertex(CVector3f(1.f, bottom, 0.f), uv, color);
    geometry.AddVertex(CVector3f(1.f, top, 0.f), uv, color);
    bottom = step + bottom;
  }
  EndDraw(state, stage, geometry);
  gpGameGraphics->SetX10(false);
}

void CCameraFilterPass::DrawFullScreenTexturedQuad(
    CGameRenderCommandState& state, int stage, CStreamedGeometrySceneNodeMPTProxy& geometry,
    const CColor4f& color, const SBlendModeState& blend,
    const rstl::optional_object< CToken >& texture, float scale) {
  geometry.BeginDrawRequest(kPrim_TriangleStrip, 4, kCM_None, blend, SDepthModeState(kDM_Always),
                            CTransform4f::skIdentity, texture);
  geometry.SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);
  geometry.SetTextureModColor(color);
  geometry.AddVertex(CVector3f(-scale, scale, 0.f), CVector2f(0.f, 1.f), color);
  geometry.AddVertex(CVector3f(-scale, -scale, 0.f), CVector2f(0.f, 0.f), color);
  geometry.AddVertex(CVector3f(scale, scale, 0.f), CVector2f(1.f, 1.f), color);
  geometry.AddVertex(CVector3f(scale, -scale, 0.f), CVector2f(1.f, 0.f), color);
  EndDraw(state, stage, geometry);
}

void CCameraFilterPass::DrawFullScreenColoredQuad(CGameRenderCommandState& state, int stage,
                                                  CStreamedGeometrySceneNodeMPTProxy& geometry,
                                                  const CColor4f& color,
                                                  const SBlendModeState& blend) {
  geometry.BeginDrawRequest(kPrim_TriangleStrip, 4, kCM_None, blend, SDepthModeState(kDM_Always),
                            CTransform4f::skIdentity, rstl::optional_object< CToken >());
  geometry.SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);
  geometry.AddVertex(CVector3f(-1.f, 1.f, 0.f), CVector2f(0.f, 1.f), color);
  geometry.AddVertex(CVector3f(-1.f, -1.f, 0.f), CVector2f(0.f, 0.f), color);
  geometry.AddVertex(CVector3f(1.f, 1.f, 0.f), CVector2f(1.f, 1.f), color);
  geometry.AddVertex(CVector3f(1.f, -1.f, 0.f), CVector2f(1.f, 0.f), color);
  EndDraw(state, stage, geometry);
}

// One quarter of the picture, mirrored into the other three.
void CCameraFilterPass::DrawFullScreenTexturedQuadQuarters(
    CGameRenderCommandState& state, int stage, CStreamedGeometrySceneNodeMPTProxy& geometry,
    const CColor4f& color, const SBlendModeState& blend,
    const rstl::optional_object< CToken >& texture, float scale) {
  geometry.BeginDrawRequest(kPrim_TriangleStrip, 22, kCM_None, blend, SDepthModeState(kDM_Always),
                            CTransform4f::skIdentity, texture);
  geometry.SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);
  geometry.SetTextureModColor(color);
  geometry.SetTextureWrapMode(kTW_Wrap);

  geometry.AddVertex(CVector3f(-1.f, 1.f, 0.f), CVector2f(scale, scale), color);
  geometry.AddVertex(CVector3f(-1.f, 0.f, 0.f), CVector2f(scale, 0.f), color);
  geometry.AddVertex(CVector3f(0.f, 1.f, 0.f), CVector2f(0.f, scale), color);
  geometry.AddVertex(CVector3f(0.f, 0.f, 0.f), CVector2f(0.f, 0.f), color);
  geometry.AddVertex(CVector3f(0.f, 0.f, 0.f), CVector2f(0.f, 0.f), color);
  geometry.AddVertex(CVector3f(0.f, 1.f, 0.f), CVector2f(0.f, scale), color);

  geometry.AddVertex(CVector3f(0.f, 1.f, 0.f), CVector2f(0.f, scale), color);
  geometry.AddVertex(CVector3f(0.f, 0.f, 0.f), CVector2f(0.f, 0.f), color);
  geometry.AddVertex(CVector3f(1.f, 1.f, 0.f), CVector2f(scale, scale), color);
  geometry.AddVertex(CVector3f(1.f, 0.f, 0.f), CVector2f(scale, 0.f), color);
  geometry.AddVertex(CVector3f(1.f, 0.f, 0.f), CVector2f(scale, 0.f), color);
  geometry.AddVertex(CVector3f(-1.f, 0.f, 0.f), CVector2f(scale, 0.f), color);

  geometry.AddVertex(CVector3f(-1.f, 0.f, 0.f), CVector2f(scale, 0.f), color);
  geometry.AddVertex(CVector3f(-1.f, -1.f, 0.f), CVector2f(scale, scale), color);
  geometry.AddVertex(CVector3f(0.f, 0.f, 0.f), CVector2f(0.f, 0.f), color);
  geometry.AddVertex(CVector3f(0.f, -1.f, 0.f), CVector2f(0.f, scale), color);
  geometry.AddVertex(CVector3f(0.f, -1.f, 0.f), CVector2f(0.f, scale), color);
  geometry.AddVertex(CVector3f(0.f, 0.f, 0.f), CVector2f(0.f, 0.f), color);

  geometry.AddVertex(CVector3f(0.f, 0.f, 0.f), CVector2f(0.f, 0.f), color);
  geometry.AddVertex(CVector3f(0.f, -1.f, 0.f), CVector2f(0.f, scale), color);
  geometry.AddVertex(CVector3f(1.f, 0.f, 0.f), CVector2f(scale, 0.f), color);
  geometry.AddVertex(CVector3f(1.f, -1.f, 0.f), CVector2f(scale, scale), color);
  EndDraw(state, stage, geometry);
}

void CCameraFilterPass::DrawFullScreenStatic(const CStateManager& mgr, int stage,
                                             CStreamedGeometrySceneNodeMPTProxy& geometry,
                                             const CColor4f& color) {
  const CStateManagerGameLogicMP1* const logic = GetLogic(mgr);
  const bool inGame = logic->GetDesiredPauseScreen() == CStateManagerGameLogicMP1::kPS_InGame;
  CGameRenderCommandState& state = *logic->RenderCommandState();
  if (inGame) {
    geometry.RequestFullScreenInterference(state, stage, color.GetAlpha(), sBarTextureTag,
                                           sCloudTextureTag);
  } else {
    geometry.RequestPauseScreenInterference(state, stage, color.GetAlpha(), sBarTextureTag,
                                            sCloudTextureTag);
  }
  gpGameGraphics->SetX10(false);
}

void CCameraFilterPass::DrawHUDOnlyStatic(const CStateManager& mgr, int stage,
                                          CStreamedGeometrySceneNodeMPTProxy& geometry,
                                          const CColor4f& color, float strength) {
  const CStateManagerGameLogicMP1* const logic = GetLogic(mgr);
  if (logic->GetDesiredPauseScreen() != CStateManagerGameLogicMP1::kPS_InGame) {
    geometry.RequestPauseScreenInterference(*logic->RenderCommandState(), stage, color.GetAlpha(),
                                            sBarTextureTag, sCloudTextureTag);
  } else {
    CGuiRenderCommandState* const state = logic->GuiRenderCommandState();
    state->SetStaticStrength(strength);
    state->SetStaticRandom(geometry.GetNormalizedRandom());
  }
  gpGameGraphics->SetX10(false);
}

void CCameraFilterPass::DrawWideScreen(CGameRenderCommandState&, int,
                                       CStreamedGeometrySceneNodeMPTProxy&, const CColor4f&,
                                       const SBlendModeState&,
                                       const rstl::optional_object< CToken >&, float) {}

void CCameraFilterPass::DrawPlayerDeathEffect(const CStateManager& mgr, int stage,
                                              CStreamedGeometrySceneNodeMPTProxy& geometry,
                                              const CColor4f& color) {
  geometry.RequestPlayerDeathEffect(*GetLogic(mgr)->RenderCommandState(), stage,
                                    color.GetAlpha());
}

static inline CVector2f GradientUV(const CVector3f& pos) {
  return CVector2f((pos.GetX() + 1.f) * 0.5f, (pos.GetY() + 1.f) * 0.5f);
}

void CCameraFilterPass::DrawFullScreenTintedRadialGradient(
    CGameRenderCommandState& state, int stage, CStreamedGeometrySceneNodeMPTProxy& geometry,
    const rstl::optional_object< SRadialGradientColorData >& gradient) {
  if (!gradient.valid()) {
    return;
  }
  geometry.BeginDrawRequest(kPrim_Triangles, 48, kCM_None,
                            SBlendModeState(kBE_Add, kBF_One, kBF_Factor15, kBE_Add, kBF_Zero,
                                            kBF_One, skBlack),
                            SDepthModeState(kDM_Always), CTransform4f::skIdentity,
                            rstl::optional_object< CToken >());
  geometry.SetTextureModColor(gradient->mTint);
  geometry.SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);

  // An ellipse of sixteen parts around the screen.
  float angle = 0.f;
  for (int i = 0; i < 16; ++i) {
    const CVector3f center = CVector3f::skZeroVector;
    const CVector3f from(CMath::FastSinR(angle) * 6.25f, CMath::FastCosR(angle) * 3.6f, 0.f);
    angle += 0.3926991f;
    const CVector3f to(CMath::FastSinR(angle) * 6.25f, CMath::FastCosR(angle) * 3.6f, 0.f);
    geometry.AddVertex(center, GradientUV(center), gradient->mInnerColor);
    geometry.AddVertex(from, GradientUV(from), gradient->mOuterColor);
    geometry.AddVertex(to, GradientUV(to), gradient->mOuterColor);
  }
  geometry.EndDrawRequest(state, stage, CStreamedGeometrySceneNodeMPTProxy::kUFBTO_No,
                          CStreamedGeometrySceneNodeMPTProxy::kUDTM_Yes);
}

const float CCameraBlurPass::skXRayViewportScaleX = 0.9f;
const float CCameraBlurPass::skXRayViewportScaleY = 0.9f;

CCameraBlurPass::CCameraBlurPass()
: mCurType(kBT_NoBlur)
, mEndType(kBT_NoBlur)
, mPrevAmount(0.f)
, mCurAmount(0.f)
, mEndAmount(0.f)
, mTotalTime(0.f)
, mRemainingTime(0.f) {}

void CCameraBlurPass::SetBlur(EBlurType type, float amount, float duration) {
  // The amounts are for the GameCube's screen.
  const float scaled = static_cast< float >(gpGameGraphics->GetContextWidth()) / 640.f * amount;
  if (duration == 0.f) {
    mTotalTime = 0.f;
    mRemainingTime = 0.f;
    mCurAmount = scaled;
    mEndAmount = scaled;
    mPrevAmount = scaled;
    mEndType = type;
    mCurType = type;
    return;
  }
  mTotalTime = duration;
  mRemainingTime = duration;
  mEndAmount = scaled;
  mPrevAmount = mCurAmount;
  if (mEndType != type) {
    if (mCurType == kBT_NoBlur) {
      mCurType = type;
    }
    mEndType = type;
  }
}

void CCameraBlurPass::DisableBlur(float duration) { SetBlur(kBT_NoBlur, 0.f, duration); }

void CCameraBlurPass::Update(float dt) {
  if (mRemainingTime > 0.f) {
    mRemainingTime = CMath::NeonMax(mRemainingTime - dt, 0.f);
    const float t = mRemainingTime / mTotalTime;
    mCurAmount = mEndAmount * (1.f - t) + t * mPrevAmount;
    if (mRemainingTime == 0.f) {
      mCurType = mEndType;
    }
  }
}

void CCameraBlurPass::Draw(const CStateManager& mgr) const {
  if (mCurType != kBT_NoBlur && static_cast< int >(mCurAmount) != 0) {
    const CStateManagerGameLogicMP1* const logic = GetLogic(mgr);
    CStreamedGeometrySceneNodeMPTProxy* const geometry = logic->GetStreamedGeometry();
    geometry->RequestFullScreenBlur(*logic->RenderCommandState(), 3, mCurAmount);
  }
}

} // namespace NCameraFilterMP1
