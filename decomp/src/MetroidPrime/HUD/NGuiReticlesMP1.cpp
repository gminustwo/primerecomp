#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "Reprimed.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptGrapplePointMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CAimingCursorMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"

namespace NGuiReticlesMP1 {
static const CColor4f skOffScreenColor(0.7f, 0.7f, 0.062f, 1.0f);
static const uint kMaxOffScreenFrames = 300;
static const float kOffScreenPeriod = 1.5f;

EReticleState get_desired_reticle_state(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
    return kRS_MorphBall;
  }
  switch (logic.GetPlayerState()->GetCurrentVisor()) {
  case CPlayerStateMP1::kPV_XRay:
    return kRS_XRay;
  case CPlayerStateMP1::kPV_Scan:
    return kRS_Scan;
  case CPlayerStateMP1::kPV_Thermal:
    return kRS_Thermal;
  default:
    return kRS_Combat;
  }
}

TProxyPtr build_reticle_model_proxy(const CObjectId& model, const CObjectId& area,
                                    const CTransform4f& xf,
                                    const rstl::ncrc_ptr< CSceneProxy >& scene,
                                    IObjectStore& store, const char* name, bool active) {
  CObjectId::Invalid();
  const CGuiModelCreateData data(CRenderSceneNodeCreateData(name), &store, model, area);
  return TProxyPtr(CGuiModelSceneNodeProxy::Build(scene, data, xf, active));
}

const CColor4f& get_offscreen_color() { return skOffScreenColor; }

// Between two widths on the screen, whatever the distance.
float calculate_clamped_scale(CVector3f pos, float scale, float clampMin, float clampMax,
                              const CStateManager& mgr) {
  const CGameCameraMP1& camera = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr);
  const CTransform4f& xf = camera.GetTransform();
  const CVector3f local = xf.TransposeRotate(pos - xf.GetColumn(3));
  const CMatrix4f& matrix = camera.GetPerspectiveMatrix();
  if (__builtin_fabsf(matrix.MultiplyGetW(local)) < 1e-5f) {
    return 1.0f;
  }
  const CVector3f center = matrix.MultiplyOneOverW(local);
  const CVector3f side = matrix.MultiplyOneOverW(local + CVector3f(scale, 0.0f, -0.0f));
  const float width = __builtin_fabsf(side.GetX() - center.GetX()) *
                      float(CTweakPlayerMP1::GetViewportOrbitWidth());
  if (__builtin_fabsf(width) < 1e-5f) {
    return 1.0f;
  }
  const float clamped = CMath::FastMin(CMath::FastMax(clampMin, width), clampMax);
  return CMath::FastMax(0.01f, clamped / width * scale);
}

// Where the way from the camera to a place goes through the plane of the aiming cursor.
CVector3f get_reticle_position(const CStateManager& mgr, const CVector3f& pos) {
  const CTransform4f xf = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraTransform(mgr);
  const CVector3f forward = xf.GetColumn(2).AsNormalized();
  const CVector3f origin = xf.GetColumn(3);
  const CVector3f direction = (pos - origin).AsNormalized();
  const float dot = CVector3f::Dot(forward, direction);
  float distance = CAimingCursorMP1::GetCursorPlaneDistance();
  if (!(__builtin_fabsf(dot) < 1e-5f)) {
    distance = distance / dot;
  }
  return origin + direction * distance;
}

bool is_grapple_target(TUniqueId id, const CStateManager& mgr) {
  if (id == kInvalidUniqueId) {
    return false;
  }
  const CScriptGrapplePointMP1* point =
      TCastToConstPtr< CScriptGrapplePointMP1 >(GameLogicMP1(mgr).GetObjectById(id));
  return point != nullptr && point->GetActive();
}

SUpdateData::SUpdateData()
: mAlpha(1.0f)
, mOffScreenTime(0.0f)
, mOffScreenFrames(0)
, mOffScreenAlpha(1.0f)
, mLockTime(0.0f)
, mState(kRS_None)
, mOrbitTarget(kInvalidUniqueId)
, mNextOrbitTarget(kInvalidUniqueId)
, mIndicatorAngle(0.0f)
, mIsGrappleTarget(false)
, mIsNextGrappleTarget(false)
, mShowOffScreen(false)
, mLockEnded(false)
, mLocking(false)
, mScanState(0) {}

bool SUpdateData::Update(float dt, const CStateManager& mgr) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const TUniqueId target = player.GetOrbitTargetId();
  const TUniqueId next = player.GetOrbitNextTargetId();
  mLockStarted = target != kInvalidUniqueId && mOrbitTarget == kInvalidUniqueId;
  mLockEnded = target == kInvalidUniqueId && mOrbitTarget != kInvalidUniqueId;
  if (mLockStarted) {
    mLocking = true;
  } else if (mLockEnded) {
    mLocking = false;
  }
  mOrbitTarget = target;
  mNextOrbitTarget = next;

  if (mLockStarted || mLockEnded) {
    if (mIsGrappleTarget) {
      mLockTime = 0.0f;
    } else {
      const CTweakTargetingMP1::SReticuleTweaks& tweaks = gpTweakTargeting->mReticule;
      mLockTime = CMath::FastMin(CMath::FastMax(0.0f, mLockTime), tweaks.x1a8_ + tweaks.x1ac_);
    }
  } else {
    mLockTime += mLocking ? dt : -dt;
  }
  mIsGrappleTarget = is_grapple_target(mOrbitTarget, mgr);
  mIsNextGrappleTarget = is_grapple_target(mNextOrbitTarget, mgr);

  if (player.GetAimingCursor().ShowOffScreen(mgr)) {
    mShowOffScreen = true;
    mOffScreenTime += dt;
    mOffScreenFrames += PORT_SIXTIETHS;
    if (mOffScreenTime > kOffScreenPeriod) {
      mOffScreenTime -= kOffScreenPeriod;
    }
  } else {
    mShowOffScreen = false;
    mOffScreenTime = 0.0f;
    mOffScreenFrames = 0;
  }

  mAlpha = 1.0f - GameLogicMP1(mgr).GetPlayerDeadAlpha(CStateManagerGameLogicMP1::kPDA_FirstPerson);
  mOffScreenAlpha = 1.0f;
  if (mShowOffScreen) {
    // It fades in and, after a second, out again.
    const float in = CMath::FastMin(CMath::FastMax(0.0f, mOffScreenTime * 4.0f), 1.0f);
    const float out =
        1.0f - CMath::FastMin(CMath::FastMax(0.0f, (mOffScreenTime - 1.0f) * 4.0f), 1.0f);
    mOffScreenAlpha = mOffScreenTime > 1.0f ? out : in;
  }
  mOffScreenAlpha *= gpTweakTargeting->mReticule.x1dc_;

  const EReticleState state = get_desired_reticle_state(mgr);
  if (mState != state) {
    mState = state;
    return true;
  }
  return false;
}

bool SUpdateData::IsOffScreen() const { return mOffScreenFrames > kMaxOffScreenFrames; }

bool SUpdateData::ShowOffScreen() const { return !IsOffScreen() && mShowOffScreen; }

float SUpdateData::GetOffScreenAlpha() const { return mOffScreenAlpha; }

SModelData::SModelData(const CToken& model)
: mPosition(CVector3f::skZeroVector)
, mAngle(CRelAngle::FromRadians(0.0f))
, mScale(1.0f)
, mColor(1.0f, 1.0f, 1.0f, 1.0f)
, mAlpha(0.0f)
, mFlags(CModelFlagsMPT::Normal())
, mModel(model) {}

SModelData::~SModelData() {}

void SModelData::InitializeProxy(IObjectStore& store, const CObjectId& area,
                                 const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name) {
  mProxy = build_reticle_model_proxy(mModel.GetObjectTag().GetId(), area, CTransform4f::skIdentity,
                                     scene, store, name, true);
  mProxy->Set92(10);
  mProxy->SetActive(true);
}

void SModelData::RenderPreHUD(CGuiRenderCommandState& state, const CTransform4f& xf) const {
  mProxy->QueueRenderPreVisorGUI(state, xf, mFlags);
}

void SModelData::RenderPreHUDWithFlags(CGuiRenderCommandState& state, const CTransform4f& xf,
                                       const CModelFlagsMPT& flags) const {
  mProxy->QueueRenderPreVisorGUI(state, xf, flags);
}

bool SModelData::IsValid() const { return mProxy.get() != nullptr; }

CReticle::CReticle(TFlags flags, TReticleStates states)
: mFlags(flags), mStates(states), mShouldRender(false) {}

CReticle::~CReticle() {}

void CReticle::Touch(IObjectStore& store, const CObjectId& area,
                     const rstl::ncrc_ptr< CSceneProxy >& scene) {}

void CReticle::Update(float dt, const CStateManager& mgr, SUpdateData& data) {}

void CReticle::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                    const SUpdateData& data) const {}

void CReticle::SetShouldRender(bool shouldRender) { mShouldRender = shouldRender; }

bool CReticle::ShouldRender(TFlags flags, EReticleState state) const {
  return mShouldRender && (flags.GetBits() & ~mFlags.GetBits()) == 0 && ValidReticleState(state);
}

bool CReticle::ValidReticleState(EReticleState state) const { return mStates.Has(state); }
} // namespace NGuiReticlesMP1
