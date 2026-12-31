#include "MetroidPrime/Cameras/Behaviors/CFrameTargetBoundsPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/CDetectTargetInCombatCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CTargetWhiskersCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CCameraPointOfInterestGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameTargetBoundsPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"
#include "libm.h"

CFrameTargetBoundsPositionBehavior::CFrameTargetBoundsPositionBehavior(
    const SLdrFrameTargetBoundsPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FrameTargetBoundsPosition)
, mData(data)
, mBounds(CAABox::skZeroBox)
, mLead(CVector3f::skZeroVector)
, mLeadConvergence(data.mLeadTarget ? LdrToConvergence(data.mLeadConvergence) : nullptr)
, mDistanceConvergence(LdrToConvergence(data.mDistanceConvergence))
, mCombat(nullptr)
, mWhiskers(nullptr) {}

CFrameTargetBoundsPositionBehavior::~CFrameTargetBoundsPositionBehavior() {}

void CFrameTargetBoundsPositionBehavior::Initialize(CStateManager& mgr,
                                                    const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  mCombat = static_cast< const CDetectTargetInCombatCameraBehavior* >(
      camera.GetCameraBehaviorByType(NCameraData::kCBT_DetectTargetInCombat));
  mWhiskers = static_cast< const CTargetWhiskersCameraBehavior* >(
      camera.GetCameraBehaviorByType(NCameraData::kCBT_TargetWhiskers));
}

static inline NCameraTarget::EIncludePlatformMotion GetPlatformMotion(const CGameCamera& camera) {
  return NCameraTarget::EIncludePlatformMotion(camera.GetFlags().mIncludePlatformMotion);
}

void CFrameTargetBoundsPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                               SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (mLeadConvergence.get() != nullptr) {
    mLeadConvergence->ResetToValue(0.f);
    mLeadConvergence->SetTarget(0.f);
    mDistanceConvergence->ResetToValue(0.f);
    if (target != nullptr) {
      mLead = GetDesiredOffset(mgr, state.mTransform, *target, GetPlatformMotion(camera));
    }
  }
  if (target != nullptr) {
    const rstl::optional_object< CAABox > bounds = target->GetBounds(mgr);
    mBounds = bounds.valid() ? *bounds : CAABox::skZeroBox;
  }
  DeterminePosition(mgr, camera, -1.f, state);
}

// Where the target will be soon, from where it is: toward what matters in a fight, or where it goes.
CVector3f CFrameTargetBoundsPositionBehavior::GetDesiredOffset(
    const CStateManager& mgr, const CTransform4f& xf, const ICameraTargetGOC& target,
    NCameraTarget::EIncludePlatformMotion platform) const {
  const NCameraTarget::CTargetMotion& motion = target.GetTargetMotion();
  CVector3f direction = CVector3f::skForwardVector;
  float distance;
  const CCameraPointOfInterestGOC* interest =
      mgr.GetDisplayManager()->GetCameraManager()->GetPointOfInterest(mgr);
  if (interest != nullptr || (mCombat != nullptr && mCombat->HasCenter())) {
    CVector3f toInterest =
        (interest != nullptr ? interest->EntityGOC()->Placement().mTranslation
                             : mCombat->GetCenter()) -
        target.GetTransform(mgr).GetColumn(3);
    if (!mData.mLeadVertically) {
      toInterest.SetY(0.f);
    }
    if (toInterest.IsNormalizable()) {
      direction = toInterest;
      distance = CMath::FastMin(direction.NormalizeWithMagnitude(), mData.mMaxCombatLead);
    } else {
      distance = 0.f;
    }
  } else {
    const bool vertical = mData.mLeadVertically;
    const float speed =
        mData.mLeadSpeedSpline.EvaluateAt(
            vertical ? motion.GetSpeed(platform) : motion.GetLateralSpeed(platform), nullptr);
    const float turn = mData.mLeadVertically ? motion.GetWeightedAngularVelocity(platform)
                                             : motion.GetWeightedLateralAngularVelocity(platform);
    distance = speed * mData.mLeadTurnSpline.EvaluateAt(turn, nullptr);
    direction = target.GetDesiredLookAheadDirection(
        mgr, platform, NCameraTarget::EIncludeVerticalMovement(vertical));
  }
  if (mData.mLeadAngleSpline.GetKnotCount() != 0) {
    const CVector3f lead =
        CVector3f(direction.GetX(), 0.f, direction.GetZ()).AsNormalizedOrZero();
    const CVector3f forward = CVector3f(xf.Get(0, 2), 0.f, xf.Get(2, 2)).AsNormalizedOrZero();
    if (!(lead == CVector3f(0.f, 0.f, 0.f)) && !(forward == CVector3f(0.f, 0.f, 0.f))) {
      const float angle =
          float(acos(double(CMath::Clamp(-1.f, CVector3f::Dot(lead, forward), 1.f))));
      distance *= mData.mLeadAngleSpline.EvaluateAt(CRelAngle::FromRadians(angle).AsDegrees(),
                                                    nullptr);
    }
  }
  return direction * distance;
}

// The box, with a footprint as wide as its side, as the camera sees it. The name is a guess.
static void accumulate_camera_space_bounds(const CAABox& box, const CTransform4f& upright,
                                           const CTransform4f& xf, CAABox& bounds) {
  const float half = (box.GetMaxPoint().GetX() - box.GetMinPoint().GetX()) * 0.5f;
  const CVector3f top = box.GetCenterTop();
  bounds.AccumulateBounds(xf.TransposeRotate(top + upright.GetColumn(2) * half - xf.GetColumn(3)));
  bounds.AccumulateBounds(xf.TransposeRotate(top - upright.GetColumn(2) * half - xf.GetColumn(3)));
  bounds.AccumulateBounds(xf.TransposeRotate(top + upright.GetColumn(0) * half - xf.GetColumn(3)));
  bounds.AccumulateBounds(xf.TransposeRotate(top - upright.GetColumn(0) * half - xf.GetColumn(3)));
  const CVector3f bottom = box.GetCenterBottom();
  bounds.AccumulateBounds(
      xf.TransposeRotate(bottom + upright.GetColumn(2) * half - xf.GetColumn(3)));
  bounds.AccumulateBounds(
      xf.TransposeRotate(bottom - upright.GetColumn(2) * half - xf.GetColumn(3)));
  bounds.AccumulateBounds(
      xf.TransposeRotate(bottom + upright.GetColumn(0) * half - xf.GetColumn(3)));
  bounds.AccumulateBounds(
      xf.TransposeRotate(bottom - upright.GetColumn(0) * half - xf.GetColumn(3)));
}

CAABox CFrameTargetBoundsPositionBehavior::GetCameraSpaceTargetBounds(
    const CStateManager& mgr, const SCameraState& state) const {
  CAABox bounds = CAABox::skInvertedBox;
  if (CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject) != nullptr) {
    CTransform4f upright = state.mTransform;
    upright.MakeUpright();
    accumulate_camera_space_bounds(mBounds, upright, state.mTransform, bounds);
    if (mData.mLeadTarget) {
      accumulate_camera_space_bounds(mBounds.GetTranslatedAABox(mLead), upright, state.mTransform,
                                     bounds);
    }
  }
  return bounds;
}

// So far from the target that it fits into its part of the screen. A dt of -1 goes there at once.
void CFrameTargetBoundsPositionBehavior::DeterminePosition(CStateManager& mgr,
                                                           const CGameCamera& camera, float dt,
                                                           SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  CRelAngle pitch = CRelAngle::FromRadians(0.f);
  if (state.mFreelookAngles.valid()) {
    pitch = state.mFreelookAngles->GetPitch();
    state.mFreelookAngles->SetPitch(
        CRelAngle::FromDegrees(mData.mPitchSpline.EvaluateAt(pitch.AsDegrees(), nullptr)));
    state.mTransform.SetRotation(CEulerAngles::ToMatrix3f(*state.mFreelookAngles));
  }
  const CVector3f far = NCameraBehaviorHelpers::GetForward(state) * 50.f;
  state.mTransform.SetTranslation(target->GetTransform(mgr).GetColumn(3) - far);

  const CAABox bounds = GetCameraSpaceTargetBounds(mgr, state);
  const CVector3f center = bounds.GetCenterPoint();
  float bottom = mData.mFrameBottom;
  float top = mData.mFrameTop;
  float left = mData.mFrameLeft;
  float right = mData.mFrameRight;
  if (mData.mUseCombatFrame && state.mTargetInCombat) {
    bottom = mData.mCombatFrameBottom;
    top = mData.mCombatFrameTop;
    left = mData.mCombatFrameLeft;
    right = mData.mCombatFrameRight;
  }
  const float heightPart = CMath::FastMax(top - bottom, 0.01f);
  const float widthPart = CMath::FastMax(right - left, 0.01f);
  const float height = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
  const float width = bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX();
  const CVector3f localFocus =
      CVector3f(center.GetX(), center.GetY(), bounds.GetMinPoint().GetZ()) +
      CVector3f::skUpVector * (height * ((0.5f - bottom) / heightPart - 0.5f)) +
      CVector3f::skRightVector * (((0.5f - left) / widthPart - 0.5f) * width);
  const CVector3f focus = state.mTransform * localFocus;
  const float halfDepth = (bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ()) * 0.5f;

  const float verticalTan = tanf(state.mVerticalFov.AsRadians() * 0.5f);
  const float horizontalTan = tanf(NCameraData::convert_verticalFOV_to_horizontalFOV(
                                       state.mVerticalFov, mgr.GetDisplayManager()->GetAspectRatio())
                                       .AsRadians() *
                                   0.5f);
  const float needed =
      CMath::FastMax(mData.mMinDistance, CMath::FastMax(width / (2.f * widthPart * horizontalTan),
                                                        height / (2.f * heightPart * verticalTan)));
  const float secondary = GetCameraDistanceForSecondaryTargets(
      mgr, focus, state.mTransform, state.mVerticalFov, state.mWatchedObject);
  const float distance =
      halfDepth + CMath::FastMin(CMath::FastMax(needed, secondary),
                                 mData.mSecondaryTargetFraming.mMaxExtraDistance + needed);
  if (dt == -1.f) {
    mDistanceConvergence->ResetToValue(distance);
  } else {
    mDistanceConvergence->SetTarget(distance);
    mDistanceConvergence->Update(dt);
  }

  if (mWhiskers != nullptr) {
    const float current = mDistanceConvergence->GetValue() - halfDepth;
    const rstl::optional_object< CVector3f > adjusted =
        mWhiskers->GetAdjustedPositionForPositionAndTarget(
            mgr, focus - NCameraBehaviorHelpers::GetForward(state) * current,
            state.mWatchedObject);
    if (adjusted.valid()) {
      const CVector3f local =
          state.mTransform.TransposeRotate(*adjusted - state.mTransform.GetColumn(3));
      const float free = halfDepth + (localFocus.GetZ() - local.GetZ());
      if (free < mDistanceConvergence->GetValue()) {
        if (free < mDistanceConvergence->GetTarget()) {
          mDistanceConvergence->ResetToValue(free);
        } else {
          mDistanceConvergence->SetValue(free);
        }
      }
    }
  }

  CVector3f position = focus - NCameraBehaviorHelpers::GetForward(state) *
                                   (mDistanceConvergence->GetValue() - halfDepth);
  // Goes on faster while the target's own motion takes the camera the right way.
  const float remaining = mDistanceConvergence->GetTarget() - mDistanceConvergence->GetValue();
  const float moved = CVector3f::Dot(position - camera.GetState().mTransform.GetColumn(3),
                                     NCameraBehaviorHelpers::GetForward(state));
  if (remaining * moved > 1.1920929e-7f) {
    const float rate = remaining > 0.f ? mData.mMoveOutRate : mData.mMoveInRate;
    const float amount =
        CMath::FastMin(__builtin_fabsf(remaining), __builtin_fabsf(moved * rate));
    const float change = CMath::FastFSel(remaining, amount, -amount);
    mDistanceConvergence->SetValue(mDistanceConvergence->GetValue() + change);
    position = position - NCameraBehaviorHelpers::GetForward(state) * change;
  }
  state.mTransform.SetTranslation(position);
  state.mDesiredLookAtPosition = focus;
  if (state.mFreelookAngles.valid()) {
    state.mFreelookAngles->SetPitch(pitch);
    state.mTransform.SetRotation(CEulerAngles::ToMatrix3f(*state.mFreelookAngles));
  }
}

void CFrameTargetBoundsPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                   const CGameCamera& camera,
                                                   SCameraState& state) {
  Reset(mgr, camera, state);
}

// All but a hundredth of the way in that time.
static inline float Blend(float from, float to, float time, float dt) {
  return from + (to - from) * (time > 1.1920929e-7f ? 1.f - powf(1.f - 0.99f, dt / time) : 1.f);
}

static inline CVector3f Blend(const CVector3f& from, const CVector3f& to, const CVector3f& time,
                              float dt) {
  CVector3f result = from;
  result.SetX(Blend(result.GetX(), to.GetX(), time.GetX(), dt));
  result.SetY(Blend(result.GetY(), to.GetY(), time.GetY(), dt));
  result.SetZ(Blend(result.GetZ(), to.GetZ(), time.GetZ(), dt));
  return result;
}

void CFrameTargetBoundsPositionBehavior::Update(CStateManager& mgr, float dt,
                                                const CGameCamera& camera, SCameraState& state) {
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    if (mLeadConvergence.get() != nullptr) {
      const NCameraTarget::EIncludePlatformMotion platform = GetPlatformMotion(camera);
      const CVector3f lead = GetDesiredOffset(mgr, state.mTransform, *target, platform);
      CVector3f toLead = lead - mLead;
      mLeadConvergence->SetValue(toLead.IsNormalizable() ? toLead.NormalizeWithMagnitude() : 0.f);
      const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
      float rate;
      if (mgr.GetDisplayManager()->GetCameraManager()->GetPointOfInterest(mgr) != nullptr) {
        rate = mData.mCombatLeadRate;
      } else {
        rate = mData.mLeadRateSpeedSpline.EvaluateAt(motion.GetLateralSpeed(platform), nullptr);
        rate *= mData.mLeadRateTurnSpline.EvaluateAt(
            motion.GetWeightedLateralAngularVelocity(platform), nullptr);
      }
      mLead = lead - toLead * mLeadConvergence->Update(rate * dt);
    }
    const rstl::optional_object< CAABox > bounds = target->GetBounds(mgr);
    if (bounds.valid()) {
      if (mData.mBoundsBlendTime == CVector3f(0.f, 0.f, 0.f)) {
        mBounds = *bounds;
      } else {
        const CVector3f min =
            Blend(mBounds.GetMinPoint(), bounds->GetMinPoint(), mData.mBoundsBlendTime, dt);
        const CVector3f max =
            Blend(mBounds.GetMaxPoint(), bounds->GetMaxPoint(), mData.mBoundsBlendTime, dt);
        mBounds = CAABox(min, max);
      }
    }
  }
  DeterminePosition(mgr, camera, dt, state);
}

// So far that the others near the target are on the screen as well.
float CFrameTargetBoundsPositionBehavior::GetCameraDistanceForSecondaryTargets(
    const CStateManager& mgr, const CVector3f& focus, const CTransform4f& xf,
    const CAbsAngle& verticalFov, TUniqueId watched) const {
  if (!mData.mFrameSecondaryTargets) {
    return 0.f;
  }
  const float maxDistance = mData.mSecondaryTargetFraming.mMaxTargetDistance;
  const float verticalTan = tanf(verticalFov.AsRadians() * 0.5f);
  const float horizontalTan = tanf(NCameraData::convert_verticalFOV_to_horizontalFOV(
                                       verticalFov, mgr.GetDisplayManager()->GetAspectRatio())
                                       .AsRadians() *
                                   0.5f);
  float distance = 0.f;
  for (const TUniqueId& id : mgr.GetDisplayManager()->GetCameraManager()->GetCameraTargetList()) {
    const ICameraTargetGOC* target =
        ICameraTargetGOC::CastInterface(mgr.GetObjectManager().GetComponentById(id));
    if (target == nullptr || !target->IsReallyActive() ||
        target->GetTargetPriority(mgr) == ICameraTargetGOC::kTP_None ||
        target->GetUniqueId() == watched) {
      continue;
    }
    const CVector3f offset = target->EntityGOC()->Placement().mTranslation - focus;
    if (offset.MagSquared() <= maxDistance * maxDistance) {
      const CVector3f local = xf.TransposeRotate(offset);
      float side = __builtin_fabsf(local.GetX());
      float top = local.GetY();
      const rstl::optional_object< CAABox > bounds = target->GetBounds(mgr);
      if (bounds.valid()) {
        side += (bounds->GetMaxPoint().GetX() - bounds->GetMinPoint().GetX()) * 0.5f;
        top += bounds->GetMaxPoint().GetY() - bounds->GetMinPoint().GetY();
      }
      const float needed =
          CMath::FastMax(FastReciprocalF(horizontalTan) *
                             (side + mData.mSecondaryTargetFraming.mPadding),
                         FastReciprocalF(verticalTan) *
                             CMath::FastMax(__builtin_fabsf(local.GetY()), __builtin_fabsf(top))) -
          local.GetZ();
      distance = needed > distance ? needed : distance;
    }
  }
  return distance;
}
