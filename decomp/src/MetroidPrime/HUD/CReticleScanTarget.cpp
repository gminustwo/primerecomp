#include "MetroidPrime/HUD/CReticleScanTarget.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/HUD/CScanDisplayMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPointOfInterestMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

// The sprites are strips that go around once: rings that turn into frames of the window's shape.
static const int kNumSegments = 88;
static const int kNumVertices = (kNumSegments + 1) * 2;
static const float kSegmentDegrees = 360.f / float(kNumSegments);
static const float kSegmentAngle = kSegmentDegrees * (3.1415927f / 180.f);
static const float kWindowAspect = 1.337f;
static const int kMaxRanges = 360;

namespace {
class CActiveScanPoint : public CValidEntityPredicate {
public:
  bool operator()(const CStateManager& mgr, TUniqueId id) const override {
    const CScriptPointOfInterestMP1* point =
        TCastToConstPtr< CScriptPointOfInterestMP1 >(GameLogicMP1(mgr).GetObjectById(id));
    return point != nullptr && point->GetActive();
  }
};

// A frame of the window's shape and the circle around it.
struct SFrame {
  inline explicit SFrame(float halfHeight)
  : mBox(CVector3f(-halfHeight * kWindowAspect, -halfHeight, 0.f),
         CVector3f(halfHeight * kWindowAspect, halfHeight, 0.f))
  , mFirstCorner(CVector3f::GetAngleDiff(CVector3f(1.f, 0.f, 0.f), mBox.GetMaxPoint()))
  , mSecondCorner(CVector3f::GetAngleDiff(CVector3f(1.f, 0.f, 0.f), mBox.GetMinPoint())) {}

  inline float GetRadius() const {
    return ((mBox.GetMaxPoint() - mBox.GetMinPoint()) * 0.5f).Magnitude() * gpTweakGui->x284_;
  }

  // Where the way from the middle through this point meets the frame.
  inline CVector2f GetEdge(const CVector3f& point) const {
    const float halfWidth = (mBox.GetMaxPoint().GetX() - mBox.GetMinPoint().GetX()) * 0.5f;
    const float halfHeight = (mBox.GetMaxPoint().GetY() - mBox.GetMinPoint().GetY()) * 0.5f;
    const float angle =
        CRelAngle::FromRadians(CVector3f::GetAngleDiff(CVector3f::skLeftVector, point)).AsDegrees();
    const float first = CRelAngle::FromRadians(mFirstCorner).AsDegrees();
    const float second = CRelAngle::FromRadians(mSecondCorner).AsDegrees();
    const float x = __builtin_fabsf(point.GetX());
    const float y = __builtin_fabsf(point.GetY());
    float edgeX = halfWidth;
    if (y > 0.f && angle > first && angle < second) {
      edgeX = x * (halfHeight / y);
    }
    float edgeY = halfHeight;
    if (x > 0.f && !(angle > first && angle < second)) {
      edgeY = y * (halfWidth / x);
    }
    edgeX = CMath::FastMin(halfWidth, edgeX);
    edgeX = CMath::FastFSel(point.GetX(), edgeX, -edgeX);
    edgeY = CMath::FastMin(halfHeight, edgeY);
    edgeY = CMath::FastFSel(point.GetY(), edgeY, -edgeY);
    return CVector2f(edgeX, edgeY);
  }

  CAABox mBox;
  float mFirstCorner;
  float mSecondCorner;
};
} // namespace

static void BuildRing(float inner, float outer, const CColor4f& innerColor, const CColor4f& outerColor,
                      rstl::vector< CVector3f >& positions, rstl::vector< CColor4f >& colors,
                      rstl::vector< CVector4f >& tangents, rstl::vector< CVector2f >& texCoords, bool textured) {
  const SFrame outerFrame(outer);
  const SFrame innerFrame(inner);
  const float outerRadius = outerFrame.GetRadius();
  const float innerRadius = innerFrame.GetRadius();
  positions.reserve(kNumVertices);
  colors.reserve(kNumVertices);
  tangents.reserve(kNumVertices);
  texCoords.reserve(kNumVertices);
  positions.clear();
  colors.clear();
  tangents.clear();
  texCoords.clear();

  float u = 0.f;
  const float step = textured ? kSegmentDegrees / 360.f : 0.f;
  const CRelAngle corner = CRelAngle::FromRadians(
      CVector3f::GetAngleDiff(CVector3f(1.f, 0.f, 0.f), outerFrame.mBox.GetMaxPoint()));
  const float start = CRelAngle::FromDegrees(360.f - corner.AsDegrees()).AsRadians();
  for (int i = 0; i <= kNumSegments; ++i) {
    const float angle = start + float(i) * kSegmentAngle;
    const float cosine = CMath::FastCosR(angle);
    const float sine = CMath::FastSinR(angle);
    const CVector3f direction(cosine, sine, 0.f);

    const CVector3f inside = direction * innerRadius;
    const CVector2f insideEdge = innerFrame.GetEdge(inside);
    positions.push_back(CVector3f(inside.GetX(), inside.GetY(), 1.f));
    colors.push_back(innerColor);
    tangents.push_back(CVector4f(u, 1.f, u, 1.f));
    texCoords.push_back(insideEdge);

    const CVector3f outside = direction * outerRadius;
    const CVector2f outsideEdge = outerFrame.GetEdge(outside);
    positions.push_back(CVector3f(outside.GetX(), outside.GetY(), 1.f));
    colors.push_back(outerColor);
    tangents.push_back(CVector4f(u, 0.f, u, 0.f));
    texCoords.push_back(outsideEdge);
    u += step;
  }
}

// What the middle ring turns into: a line along each side of the window, with the corners left out.
static inline void BuildFrameLines(rstl::vector< CVector2f >& texCoords) {
  static const float kHalfHeight = 0.2167f;
  static const float kLineWidth = 0.04f;
  static const int kHalf = kNumSegments / 2;
  static const int kCorner = 3; // so many segments are missing there
  const CAABox box(CVector3f(-kHalfHeight * kWindowAspect, -kHalfHeight, 0.f),
                   CVector3f(kHalfHeight * kWindowAspect, kHalfHeight, 0.f));
  const float angle =
      CRelAngle::FromRadians(CVector3f::GetAngleDiff(CVector3f(1.f, 0.f, 0.f), box.GetMaxPoint())).AsDegrees();
  const float maxX = box.GetMaxPoint().GetX();
  const float maxY = box.GetMaxPoint().GetY();
  const uint numY = uint(int((angle * 4.f + 0.5f) / kSegmentDegrees) + 1) >> 1;
  const uint numX = kHalf - numY;
  rstl::vector< CVector2f > outside;
  rstl::vector< CVector2f > inside;
  inside.resize_uninitialized(kNumSegments);
  outside.resize_uninitialized(kNumSegments);

  const float stepY = (maxY - box.GetMinPoint().GetY()) / float(numY + kCorner * 2);
  float y = stepY * float(kCorner);
  for (uint i = 0; i < numY; ++i) {
    inside[kHalf + i] = CVector2f(-maxX, maxY - y);
    outside[kHalf + i] = CVector2f(-maxX - kLineWidth, maxY - y);
    inside[i] = CVector2f(maxX, y - maxY);
    outside[i] = CVector2f(maxX + kLineWidth, y - maxY);
    y += stepY;
  }
  outside[kHalf].SetY(box.GetMaxPoint().GetY() + stepY);
  outside[numY + kHalf - 1].SetY(box.GetMinPoint().GetY() - stepY);
  outside[0].SetY(box.GetMinPoint().GetY() - stepY);
  outside[kNumSegments - 1].SetY(box.GetMaxPoint().GetY() + stepY); // written again below

  const float stepX = (maxX - box.GetMinPoint().GetX()) / float(numX + kCorner * 2);
  float x = stepX * float(kCorner);
  for (uint i = 0; i < numX; ++i) {
    inside[numY + kHalf + i] = CVector2f(x - maxX, -maxY);
    outside[numY + kHalf + i] = CVector2f(x - maxX, -maxY - kLineWidth);
    inside[numY + i] = CVector2f(maxX - x, maxY);
    outside[numY + i] = CVector2f(maxX - x, maxY + kLineWidth);
    x += stepX;
  }
  outside[numY + kHalf].SetX(box.GetMinPoint().GetX() - stepX);
  outside[kNumSegments - 1].SetX(box.GetMaxPoint().GetX() + stepX);
  outside[numY].SetX(box.GetMaxPoint().GetX() + stepX);
  outside[kHalf - 1].SetX(box.GetMinPoint().GetX() - stepX);

  for (int i = 0; i < kNumSegments; ++i) {
    const uint from = uchar(i) % uint(kNumSegments);
    texCoords[i * 2] = inside[from];
    texCoords[i * 2 + 1] = outside[from];
  }
  texCoords[kNumSegments * 2] = texCoords[0];
  texCoords[kNumSegments * 2 + 1] = texCoords[1];
}

// Filled, from the middle outwards.
static inline void BuildDisc(float halfHeight, rstl::vector< CVector3f >& positions, rstl::vector< CColor4f >& colors,
                             rstl::vector< CVector4f >& tangents, rstl::vector< CVector2f >& texCoords) {
  positions.reserve(kNumVertices);
  colors.reserve(kNumVertices);
  texCoords.reserve(kNumVertices);
  positions.clear();
  colors.clear();
  tangents.clear();
  texCoords.clear();
  const SFrame frame(halfHeight);
  const float radius = frame.GetRadius();
  for (uint i = 0; i <= uint(kNumSegments); ++i) {
    const float angle = float(i) * kSegmentAngle;
    const float cosine = CMath::FastCosR(angle);
    const float sine = CMath::FastSinR(angle);
    const CVector3f point = CVector3f(cosine, sine, 0.f) * radius;
    const CVector2f edge = frame.GetEdge(point);
    positions.push_back(CVector3f(point.GetX(), point.GetY(), 0.f));
    colors.push_back(CColor4f(1.f, 1.f, 1.f, 1.f));
    texCoords.push_back(edge);
    positions.push_back(CVector3f(0.f, 0.f, 0.f));
    colors.push_back(CColor4f(1.f, 1.f, 1.f, 1.f));
    texCoords.push_back(CVector2f(0.f, 0.f));
  }
}

static inline CGuiMorphSpriteSceneNodeProxy*
BuildSprite(const char* name, const rstl::ncrc_ptr< CSceneProxy >& scene, IObjectStore& store,
            const rstl::string& texture, rstl::vector< CVector3f >&& positions, rstl::vector< CColor4f >&& colors,
            rstl::vector< CVector4f >&& tangents, rstl::vector< CVector2f >&& texCoords, bool zoom) {
  const CGuiMorphSpriteSceneNodeCreateData createData(
      CRenderSceneNodeCreateData(name), store, kPrim_TriangleStrip, texture, rstl::move(positions),
      rstl::move(colors), rstl::move(tangents), rstl::move(texCoords), zoom);
  CGuiMorphSpriteSceneNodeProxy* sprite = CGuiMorphSpriteSceneNodeProxy::Build(scene, createData, true);
  sprite->Set92(10);
  sprite->SetActive(true);
  return sprite;
}

// Where something is on the screen, from 0 to 1.
static inline CVector2f GetScreenPosition(const CStateManager& mgr, const CVector3f& position) {
  const CTransform4f& camera = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr).GetTransform();
  const CTransform4f view = CGraphicsMath::GetRetroToGfxSpaceTransform() * camera.GetQuickInverse();
  const CMatrix4f projection = CGraphicsMath::BuildProjectionMatrix(mgr.DisplayManager()->GetProjectionState());
  const CVector3f local = view * position;
  const CVector4f clip = projection * CVector4f(local.GetX(), local.GetY(), local.GetZ(), 1.f);
  const float scale = FastReciprocalF(clip.GetW());
  return CVector2f(clip.GetX() * scale * 0.5f + 0.5f, clip.GetY() * scale * 0.5f + 0.5f);
}

// Turned a little towards the middle of the screen.
static inline CTransform4f GetTurn(const CVector2f& screenPosition) {
  return CTransform4f::RotateY(CRelAngle::FromRadians((screenPosition.GetX() - 0.5f) * -2.5f));
}

CReticleScanTarget::CReticleScanTarget()
: CReticle(TFlags(0), TReticleStates(1 << kRS_Scan))
, mRing(gpResourceStore->GetObj("CMDL_ScanReticleRing"))
, mBracket(gpResourceStore->GetObj("CMDL_ScanReticleBracket"))
, mMorph(0.f)
, mMoveLeft(0.f)
, mScanTime(0.f)
, mTargetPosition(CVector3f::skZeroVector)
, mLastPosition(CVector3f::skZeroVector)
, mCursorPosition(CVector3f::skZeroVector)
, mTarget(kInvalidUniqueId)
, mLastTarget(kInvalidUniqueId)
, mBracketOffsets(4, CVector3f::skZeroVector)
, mBracketScales(4, CVector3f::skZeroVector)
, mAngle(0.f) {
  mRing.mScale = gpTweakTargeting->mReticule.x1e4_;
  const float scale = gpTweakTargeting->mReticule.x1e4_;
  mBracket.mScale = scale;
  mBracketScales[0] = CVector3f(scale, scale, scale);
  mBracketScales[1] = CVector3f(scale, -scale, scale);
  mBracketScales[2] = CVector3f(-scale, scale, scale);
  mBracketScales[3] = CVector3f(-scale, -scale, scale);
  mLightShaftRanges.resize(kMaxRanges);
  mDarkShaftRanges.resize(kMaxRanges);
}

CReticleScanTarget::~CReticleScanTarget() {}

void CReticleScanTarget::Touch(IObjectStore& store, const CObjectId& area,
                               const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (!mRing.IsValid()) {
    mRing.InitializeProxy(store, area, scene, rstl::string_l("ReticleScanRing").data());
  }
  if (!mBracket.IsValid()) {
    mBracket.InitializeProxy(store, area, scene, rstl::string_l("ReticleScanBracket").data());
  }
  if (mInnerRing.get() == nullptr) {
    rstl::vector< CVector3f > positions;
    rstl::vector< CColor4f > colors;
    rstl::vector< CVector4f > tangents;
    rstl::vector< CVector2f > texCoords;
    BuildRing(0.23f, 0.235f, gpTweakGuiColors->x828_, gpTweakGuiColors->x828_, positions, colors, tangents,
              texCoords, true);
    mInnerRing.reset(BuildSprite("CReticleScanTarget_InnerRing", scene, store,
                                 rstl::string_l("TXTR_ScanInnerRing"), rstl::move(positions), rstl::move(colors),
                                 rstl::move(tangents), rstl::move(texCoords), false));
  }
  if (mMiddleRing.get() == nullptr) {
    rstl::vector< CVector3f > positions;
    rstl::vector< CColor4f > colors;
    rstl::vector< CVector4f > tangents;
    rstl::vector< CVector2f > texCoords;
    BuildRing(0.235f, 0.255f, gpTweakGuiColors->x838_, gpTweakGuiColors->x838_, positions, colors, tangents,
              texCoords, true);
    BuildFrameLines(texCoords);
    mMiddleRing.reset(BuildSprite("CReticleScanTarget_MiddleRing", scene, store,
                                  rstl::string_l("TXTR_ScanOuterRing"), rstl::move(positions), rstl::move(colors),
                                  rstl::move(tangents), rstl::move(texCoords), false));
  }
  if (mSpikeBase.get() == nullptr) {
    rstl::vector< CVector3f > positions;
    rstl::vector< CColor4f > colors;
    rstl::vector< CVector4f > tangents;
    rstl::vector< CVector2f > texCoords;
    BuildRing(0.255f, 0.26f, gpTweakGuiColors->x848_, gpTweakGuiColors->x848_, positions, colors, tangents,
              texCoords, false);
    mSpikePositions.reserve(kNumSegments);
    mSpikePositions.clear();
    for (uint i = 0; i < uint(kNumSegments); ++i) {
      const CVector3f& position = positions[i * 2 + 1];
      const CVector2f& onWindow = texCoords[i * 2 + 1];
      mSpikePositions.push_back(CVector4f(position.GetX(), onWindow.GetX(), position.GetY(), onWindow.GetY()));
    }
    mSpikeBase.reset(BuildSprite("CReticleScanTarget_SpikeBase", scene, store,
                                 rstl::string_l("TXTR_ScanInnerRing"), rstl::move(positions), rstl::move(colors),
                                 rstl::move(tangents), rstl::move(texCoords), false));
  }
  if (mLightShaft.get() == nullptr) {
    rstl::vector< CVector3f > positions;
    rstl::vector< CColor4f > colors;
    rstl::vector< CVector4f > tangents;
    rstl::vector< CVector2f > texCoords;
    BuildRing(0.235f, 4.235f, gpTweakGuiColors->x868_, gpTweakGuiColors->x858_, positions, colors, tangents,
              texCoords, true);
    mLightShaft.reset(BuildSprite("CReticleScanTarget_LightShaft", scene, store, rstl::string(),
                                  rstl::move(positions), rstl::move(colors), rstl::move(tangents),
                                  rstl::move(texCoords), false));
  }
  if (mDarkShaft.get() == nullptr) {
    rstl::vector< CVector3f > positions;
    rstl::vector< CColor4f > colors;
    rstl::vector< CVector4f > tangents;
    rstl::vector< CVector2f > texCoords;
    BuildRing(0.235f, 4.235f, gpTweakGuiColors->x868_, gpTweakGuiColors->x868_, positions, colors, tangents,
              texCoords, true);
    mDarkShaft.reset(BuildSprite("CReticleScanTarget_DarkShaft", scene, store, rstl::string(),
                                 rstl::move(positions), rstl::move(colors), rstl::move(tangents),
                                 rstl::move(texCoords), false));
    mDarkShaftData.mDepth = SDepthModeState(kDM_Test);
  }
  if (mZoom.get() == nullptr) {
    rstl::vector< CVector3f > positions;
    rstl::vector< CColor4f > colors;
    rstl::vector< CVector4f > tangents;
    rstl::vector< CVector2f > texCoords;
    BuildDisc(0.2325f, positions, colors, tangents, texCoords);
    mZoom.reset(BuildSprite("CReticleScanTarget_Zoom", scene, store, rstl::string(), rstl::move(positions),
                            rstl::move(colors), rstl::move(tangents), rstl::move(texCoords), true));
    mZoomData.mBlend = SBlendModeState(kBM_Opaque);
  }
}

inline void CReticleScanTarget::Reset(const CPlayerMP1& player) {
  mAngle = 0.f;
  mMorph = 0.f;
  mTarget = kInvalidUniqueId;
  const CVector3f& cursor = player.GetAimingCursor().GetCursorInWorld();
  mCursorPosition = cursor;
  mTargetPosition = cursor;
  mLastPosition = mTargetPosition;
  mBracket.mPosition = mLastPosition;
}

void CReticleScanTarget::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetCameraManager()->IsInCinematicCamera() || !ValidReticleState(data.mState) || !mRing.IsValid() ||
      !mBracket.IsValid()) {
    SetShouldRender(false);
    Reset(*logic.GetPlayer());
    return;
  }
  const bool offScreen = data.IsOffScreen();
  SetShouldRender(!offScreen);
  const CPlayerMP1& player = *logic.GetPlayer();
  if (offScreen) {
    Reset(player);
    return;
  }

  const TUniqueId scanned = player.GetScanningObjectId();
  mLastTarget = mTarget;
  TUniqueId target = scanned != kInvalidUniqueId ? scanned : data.mNextOrbitTarget;
  if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(target))) {
    if (actor->GetScannableObjectInfo() == nullptr || !actor->GetActive()) {
      target = actor->CheckConnectedObject_if(mgr, kSS_Play, kSM_Activate, CActiveScanPoint());
    }
  } else {
    target = kInvalidUniqueId;
  }
  mTarget = target;
  if (target != mLastTarget) {
    mMoveLeft = 1.f;
    mLastPosition = mBracket.mPosition;
  }

  if (scanned != kInvalidUniqueId) {
    mScanTime = CMath::NeonMin(mScanTime + dt, 1.f);
    mMorph = CMath::NeonMin(mMorph + dt / gpTweakTargeting->mReticule.x1e0_, 1.f);
  } else {
    mScanTime = CMath::NeonMax(mScanTime - dt, 0.f);
    mMorph = CMath::NeonMax(mMorph - dt / gpTweakTargeting->mReticule.x1e0_, 0.f);
  }

  CVector3f position = player.GetAimingCursor().GetCursorInWorld();
  if (data.mScanState == CScanDisplayMP1::kSS_Done) {
    position = CVector3f::Lerp(position, mCursorPosition, mMorph);
  }
  mCursorPosition = position;
  if (mTarget != kInvalidUniqueId) {
    const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mTarget));
    if (actor != nullptr && actor->GetScannableObjectInfo() != nullptr) {
      position = actor->GetScanObjectIndicatorPosition(mgr);
    }
  }
  mTargetPosition = position;
  if (mMoveLeft > 0.f) {
    mMoveLeft = CMath::FastMax(0.f, mMoveLeft - dt / gpTweakTargeting->mReticule.x1e0_);
  }
  mBracket.mPosition = CVector3f::Lerp(position, mLastPosition, mMoveLeft);

  const float cursorAlpha = target != kInvalidUniqueId ? 1.f : player.GetAimingCursor().GetCursorAlpha();
  const float alpha = cursorAlpha * ((1.f - player.GetX1638()) * data.mAlpha);
  mRing.mAlpha = alpha;
  mBracket.mAlpha = alpha;
  if (player.GetScanningObjectId() == kInvalidUniqueId && data.ShowOffScreen()) {
    const CColor4f& color = get_offscreen_color();
    mRing.mColor = with_alpha(color, data.GetOffScreenAlpha() * color.GetAlpha());
    mBracket.mColor = mRing.mColor;
    mRing.mAlpha = data.GetOffScreenAlpha() * mRing.mAlpha;
    mBracket.mAlpha = data.GetOffScreenAlpha() * mBracket.mAlpha;
  } else {
    const CColor4f scanColor = gpTweakTargeting->mReticule.x208_;
    const CColor4f freeColor = gpTweakTargeting->mReticule.x1e8_;
    const CColor4f ringColor = CColor4f::Lerp(freeColor, scanColor, mMorph);
    mRing.mColor = with_alpha(ringColor, alpha * ringColor.GetAlpha());
    const CColor4f bracketScanColor = gpTweakTargeting->mReticule.x1f8_;
    const CColor4f bracketColor = CColor4f::Lerp(scanColor, bracketScanColor, mMorph);
    mBracket.mColor = with_alpha(bracketColor, alpha * bracketColor.GetAlpha());
  }

  mRing.mPosition = mCursorPosition;
  mRing.mFlags = CModelFlagsMPT::Additive(mRing.mColor).DepthCompareUpdate(false, false).CullModeOff();
  AnimateBracketClamps(mgr, dt);
  mBracket.mFlags = CModelFlagsMPT::Additive(with_alpha(mBracket.mColor, 1.f - mMorph))
                        .DepthCompareUpdate(false, false)
                        .CullModeOff();
  mAngle += mAngle > 360.f ? dt - 360.f : dt;
  if (mMorph <= 0.f) {
    const float shift = dt * 0.1f;
    mInnerRingData.mUvParams.SetZ(mInnerRingData.mUvParams.GetZ() - shift);
    mMiddleRingData.mUvParams.SetZ(shift + mMiddleRingData.mUvParams.GetZ());
  }
  UpdateMorphValues(mMorph, data.mAlpha);
  mLightShaftRanges.clear();
  mDarkShaftRanges.clear();
  mDarkShaftRanges.push_back(SVertexRange(0, kNumVertices));
}

void CReticleScanTarget::AnimateBracketClamps(const CStateManager& mgr, float dt) {
  const float x = mMorph * 0.175f + 0.f;
  const float y = mMorph * 0.125f + 0.f;
  mBracketOffsets[0] = CVector3f(x, -y, 0.f);
  mBracketOffsets[1] = CVector3f(x, y, 0.f);
  mBracketOffsets[2] = CVector3f(-x, -y, 0.f);
  mBracketOffsets[3] = CVector3f(-x, y, 0.f);
}

void CReticleScanTarget::UpdateMorphValues(float morph, float alpha) {
  mInnerRingData.mLerp = morph;
  mMiddleRingData.mLerp = morph;
  mLightShaftData.mLerp = morph;
  mDarkShaftData.mLerp = morph;
  mZoomData.mLerp = morph;
  mDarkShaftData.mColor.SetAlpha(alpha);
  mZoomData.mColor.SetAlpha(alpha);
  const float zoom = 1.f / (morph * 0.66f + 1.f);
  mZoomData.mUvParams = CVector4f(zoom, zoom, 0.f, 0.f);
  const CColor4f color = CColor4f::Lerp(CColor4f(0.5f, 0.8f, 1.f, 0.3f), gpTweakGuiColors->mScanFrameActiveColor, morph);
  const float ringAlpha = (1.f - morph) * alpha;
  mInnerRingData.mColor.SetAlpha(ringAlpha);
  mLightShaftData.mColor.SetAlpha(ringAlpha);
  mMiddleRingData.mColor = with_alpha(color, ringAlpha * color.GetAlpha());
}

void CReticleScanTarget::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                              const SUpdateData& data) const {
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  const CVector3f ringPosition = get_reticle_position(mgr, mRing.mPosition);
  const CVector2f onScreen = GetScreenPosition(mgr, ringPosition);
  const CTransform4f ringTurn = GetTurn(onScreen);
  const CTransform4f ringXf(rotation, ringPosition);
  mRing.RenderPreHUD(state, ringXf * ringTurn * CTransform4f::Scale(mRing.mScale));

  const CVector3f bracketPosition = get_reticle_position(mgr, mBracket.mPosition);
  const CTransform4f bracketTurn = GetTurn(GetScreenPosition(mgr, bracketPosition));
  const CTransform4f bracketXf(rotation, bracketPosition);
  for (int i = 0; i < 4; ++i) {
    const CTransform4f scale = CTransform4f::Scale(mBracketScales[i]);
    mBracket.RenderPreHUD(state,
                          bracketXf * CTransform4f::Translate(mBracketOffsets[i]) * bracketTurn * scale);
  }

  NGuiMorphSpriteRender::SRenderData zoomData = mZoomData;
  zoomData.mUvParams.SetZ(onScreen.GetX());
  zoomData.mUvParams.SetW(onScreen.GetY());
  if (mMorph > 0.f) {
    mZoom->QueuePreVisor_Render(state, ringXf, zoomData);
  }
  rstl::vector< SDrawInstancedIndirectData > lightShaftRanges;
  lightShaftRanges.reserve(ulong(mLightShaftRanges.size()));
  rstl::vector< SDrawInstancedIndirectData > darkShaftRanges;
  darkShaftRanges.reserve(ulong(mDarkShaftRanges.size()));
  for (const SVertexRange& range : mDarkShaftRanges) {
    const SDrawInstancedIndirectData draw = { range.mCount, 1, range.mFirst, 0 };
    darkShaftRanges.push_back(draw);
  }
  mDarkShaft->QueuePreVisor_RenderRanges(state, ringXf, mDarkShaftData, rstl::move(darkShaftRanges));
  mInnerRing->QueuePreVisor_Render(state, ringXf, mInnerRingData);
  mMiddleRing->QueuePreVisor_Render(state, ringXf, mMiddleRingData);
}
