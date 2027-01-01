#include "MetroidPrime/Cameras/CSpindleCameraMP1.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NBlendUtils.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraHintMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"

// The camera hint whose limits get narrower near these points of its room.
static constexpr CGuid skNarrowHint(0xab28164b, 0xbbf9, 0x484c, 0x93, 0x6d, 0x54, 0x7d, 0xe1, 0xa0, 0xb8, 0x1c);
static constexpr CVector3f skNarrowPoints[] = {
    CVector3f(-352.6f, 46.9f, -699.5f),
    CVector3f(-336.6f, 49.2f, -656.7f),
    CVector3f(-326.5f, 49.4f, -767.5f),
    CVector3f(-286.f, 47.7f, -772.1f),
};
static constexpr float skNarrowDistance = 35.f;

static inline float Limit(float value, float limit) { return CMath::Clamp(-limit, value, limit); }

static inline CVector3f Flat(const CVector3f& v) { return CVector3f(v.GetX(), 0.f, v.GetZ()); }

// Which side of a b is on, seen from above.
static inline float CrossY(const CVector3f& a, const CVector3f& b) {
  return a.GetZ() * b.GetX() - a.GetX() * b.GetZ();
}

// a / b between -1 and 1, its sign when b is 0.
static inline float LimitedRatio(float a, float b) {
  if (close_enough(b, 0.f)) {
    return a >= 0.f ? 1.f : -1.f;
  }
  return Limit(a / b, 1.f);
}

CSpindleCameraInterpolantMP1::CSpindleCameraInterpolantMP1(EInterpolateType type, EInterpolateFlags flags,
                                                           float lowOut, float highOut, float lowIn, float highIn)
: mFlags(flags), mType(type), mLowOut(lowOut), mHighOut(highOut), mLowIn(lowIn), mHighIn(highIn) {}

void CSpindleCameraInterpolantMP1::ConvertToRadians() {
  mLowOut *= CMath::skPi / 180.f;
  mHighOut *= CMath::skPi / 180.f;
}

float CSpindleCameraInterpolantMP1::InterpolateValue(float value) const {
  if (mType == kIT_Constant) {
    return mLowOut;
  }
  const float inRange = mHighIn - mLowIn;
  if (close_enough(mHighIn, mLowIn)) {
    return mLowOut;
  }
  float in = value;
  if ((mFlags & kIF_ReflectHigh) != 0 && value > mHighIn) {
    in = mHighIn - (value - mHighIn);
  }
  if ((mFlags & kIF_ReflectLow) != 0 && value < mLowIn) {
    in = mLowIn + (mLowIn - value);
  }
  const float out = mLowOut + (mHighOut - mLowOut) * (in - mLowIn) / inRange;
  return mLowOut < mHighOut ? CMath::Clamp(mLowOut, out, mHighOut) : CMath::Clamp(mHighOut, out, mLowOut);
}

void* CSpindleCameraMP1::TypesMatch(int type) const {
  return type == kTI_CSpindleCameraMP1 ? const_cast< CSpindleCameraMP1* >(this) : CGameCameraMP1::TypesMatch(type);
}

CSpindleCameraMP1::CSpindleCameraMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, uint flags, float hintToCamDistMin, float hintToCamDistMax,
    float hintToCamVOffMin, float hintToCamVOffMax, float nearz, float farz,
    CSpindleCameraInterpolantMP1 targetHintToCamDeltaAngleVel, CSpindleCameraInterpolantMP1 deltaAngleScaleWithCamDist,
    CSpindleCameraInterpolantMP1 hintToCamDist, CSpindleCameraInterpolantMP1 distOffsetFromBallDist,
    CSpindleCameraInterpolantMP1 hintBallToCamAzimuth, CSpindleCameraInterpolantMP1 unused,
    CSpindleCameraInterpolantMP1 maxHintBallToCamAzimuth, CSpindleCameraInterpolantMP1 camLookRelAzimuth,
    CSpindleCameraInterpolantMP1 lookPosYOffset, CSpindleCameraInterpolantMP1 camPosYOffset,
    CSpindleCameraInterpolantMP1 clampedAzimuthFromHintDir, CSpindleCameraInterpolantMP1 dampingAzimuthSpeed,
    CSpindleCameraInterpolantMP1 targetHintToCamDeltaAngleVelRange, CSpindleCameraInterpolantMP1 deleteHintBallDist,
    CSpindleCameraInterpolantMP1 recoverClampedAzimuthFromHintDir)
: CGameCameraMP1(info, xf, CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(), nearz, farz,
                 CCameraManagerMP1::GetDefaultAspectRatio(), kInvalidUniqueId, false, 0, false)
, mFlags(flags)
, mHintToCamDistMin(hintToCamDistMin)
, mHintToCamDistMax(hintToCamDistMax)
, mHintToCamVOffMin(hintToCamVOffMin)
, mHintToCamVOffMax(hintToCamVOffMax)
, mTargetHintToCamDeltaAngleVel(targetHintToCamDeltaAngleVel)
, mDeltaAngleScaleWithCamDist(deltaAngleScaleWithCamDist)
, mHintToCamDist(hintToCamDist)
, mDistOffsetFromBallDist(distOffsetFromBallDist)
, mHintBallToCamAzimuth(hintBallToCamAzimuth)
, mUnused(unused)
, mMaxHintBallToCamAzimuth(maxHintBallToCamAzimuth)
, mCamLookRelAzimuth(camLookRelAzimuth)
, mLookPosYOffset(lookPosYOffset)
, mCamPosYOffset(camPosYOffset)
, mClampedAzimuthFromHintDir(clampedAzimuthFromHintDir)
, mDampingAzimuthSpeed(dampingAzimuthSpeed)
, mTargetHintToCamDeltaAngleVelRange(targetHintToCamDeltaAngleVelRange)
, mDeleteHintBallDist(deleteHintBallDist)
, mRecoverClampedAzimuthFromHintDir(recoverClampedAzimuthFromHintDir)
, mMaxAzimuthInterpTimer(0.f)
, mOutsideClampedAzimuth(false)
, mLookDir(xf.GetColumn(2))
, mNarrowNearPoints(false) {}

CSpindleCameraMP1::~CSpindleCameraMP1() {}

void CSpindleCameraMP1::Reset(const CTransform4f& xf, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CScriptCameraHintMP1* hint = logic.GetCameraManager()->GetCameraHint(mgr);
  if (!GetActive() || hint == nullptr) {
    return;
  }
  mInResetThink = true;
  logic.GetCameraManager()->GetBallCamera()->UpdateLookAtPosition(0.01f, mgr);
  Think(0.01f, mgr);
  mInResetThink = false;
}

float CSpindleCameraMP1::GetInterpolant(const CSpindleCameraInterpolantMP1& seg) const {
  return mInVars[seg.GetType()];
}

void CSpindleCameraMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CBallCameraMP1* ballCamera = logic.GetCameraManager()->GetBallCamera();
  const CScriptCameraHintMP1* hint = logic.GetCameraManager()->GetCameraHint(mgr);
  if (hint == nullptr) {
    return;
  }
  if (!mNarrowNearPoints && (mFlags & 0x20) != 0 && (mFlags & 0x8) != 0 &&
      hint->GetOwnerGOC()->EntityGOC()->GetInstanceData().mEditorId == skNarrowHint) {
    mNarrowNearPoints = true;
  }

  CVector3f hintPos = hint->GetTranslation();
  CVector3f lookPos = ballCamera->GetLookPosAhead();
  CVector3f hintToCamDir = Flat(GetTranslation() - hintPos);
  const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
  const float hintToBallVOff = ballPos.GetY() - hintPos.GetY();
  CVector3f hintToBallDir = Flat(ballPos - hintPos);

  CVector3f hintDir = Flat(hint->GetTransform().GetColumn(2));
  if (hintDir.IsNormalizable()) {
    hintDir.Normalize();
  } else {
    hintDir = CVector3f(-0.f, 0.f, 1.f);
  }
  float hintToBallDist = 0.f;
  if (hintToBallDir.IsNormalizable()) {
    hintToBallDist = hintToBallDir.Magnitude();
    hintToBallDir.Normalize();
  } else {
    hintToBallDir = hintDir;
  }

  mInVars.clear();
  mInVars.push_back(0.f);
  mInVars.push_back(hintToBallDist);
  mInVars.push_back(__builtin_fabsf(hintToBallVOff));
  const float hintBallAngle = __builtin_fabsf(acosf(Limit(CVector3f::Dot(hintToBallDir, hintDir), 1.f)));
  mInVars.push_back(hintBallAngle);
  const float hintBallCross = CrossY(hintToBallDir, hintDir);
  if (hintBallCross >= 0.f) {
    mInVars.push_back(hintBallAngle);
    mInVars.push_back(2.f * CMath::skPi - hintBallAngle);
  } else {
    mInVars.push_back(2.f * CMath::skPi - hintBallAngle);
    mInVars.push_back(hintBallAngle);
  }
  CVector3f hintDelta = hint->GetTranslation() - hint->GetOriginalTransform().GetTranslation();
  const float hintDeltaVOff = __builtin_fabsf(hintDelta.GetY());
  hintDelta.SetY(0.f);
  float hintDeltaDist = 0.f;
  if (hintDelta.IsNormalizable()) {
    hintDeltaDist = hintDelta.Magnitude();
  }
  mInVars.push_back(hintDeltaDist);
  mInVars.push_back(hintDeltaVOff);

  if ((mFlags & 0x2000) != 0 && hintToBallDist > Interpolate(mDeleteHintBallDist)) {
    if (hint->GetDelegatedCameraId() == GetUniqueId()) {
      logic.GetCameraManager()->ReallyRemoveCameraHint(hint->GetUniqueId(), mgr);
    }
    return;
  }

  if ((mFlags & 0x800) == 0) {
    hintToBallDir = hintDir;
  }
  if ((mFlags & 0x20) != 0) {
    if (!mOutsideClampedAzimuth) {
      if (hintBallAngle > GetAngularConstraint(mgr)) {
        mLookDir = hintToBallDir;
        mOutsideClampedAzimuth = true;
      }
    } else if ((hintBallAngle < Interpolate(mRecoverClampedAzimuthFromHintDir) &&
                hintBallCross * CrossY(hintToCamDir, hintDir) < 0.f) ||
               hintBallAngle <= GetAngularConstraint(mgr)) {
      mOutsideClampedAzimuth = false;
    } else {
      hintToBallDir = mLookDir;
    }
  }

  float newHintToCamDist = Interpolate(mHintToCamDist);
  if ((mFlags & 0x40) != 0) {
    newHintToCamDist = hintToBallDist + Interpolate(mDistOffsetFromBallDist);
  }
  newHintToCamDist = CMath::Clamp(mHintToCamDistMin, newHintToCamDist, mHintToCamDistMax);

  CVector3f newCamPos = GetTranslation();
  float hintToCamDist = hintToCamDir.Magnitude();
  if (hintToCamDir.IsNormalizable()) {
    hintToCamDir.Normalize();
  } else {
    hintToCamDir = hintDir;
    hintToCamDist = Interpolate(mHintToCamDist);
  }

  float targetAzimuth = Interpolate(mHintBallToCamAzimuth);
  if ((mFlags & 0x4000) == 0 && CrossY(hintToCamDir, hintToBallDir) >= 0.f) {
    targetAzimuth = -targetAzimuth;
  }
  CQuaternion turn = CQuaternion::YawRotation(CRelAngle::FromRadians(targetAzimuth));
  const CVector3f targetHintToCam = turn.Transform(hintToBallDir);

  CVector3f newHintToCamDir = hintToCamDir;
  const float angleLeft = acosf(Limit(CVector3f::Dot(hintToCamDir, targetHintToCam), 1.f));
  const float angleRange = __builtin_fabsf(angleLeft);
  const float speedFactor = LimitedRatio(angleRange, Interpolate(mDampingAzimuthSpeed));
  float angleSpeed = Interpolate(mTargetHintToCamDeltaAngleVel);
  if ((mFlags & 0x100) == 0) {
    angleSpeed = Limit(Interpolate(mDeltaAngleScaleWithCamDist) / hintToCamDist, angleSpeed);
  }
  const float ballCamCross = CrossY(hintToBallDir, hintToCamDir);
  if ((ballCamCross >= 0.f && CrossY(targetHintToCam, hintToCamDir) < 0.f) ||
      (ballCamCross < 0.f && CrossY(targetHintToCam, hintToCamDir) >= 0.f)) {
    angleSpeed = Limit(angleSpeed, Interpolate(mTargetHintToCamDeltaAngleVelRange));
  }

  float angleStep = speedFactor * dt * angleSpeed;
  const CVector3f camToBall = Flat(ballPos - GetTranslation());
  const float camToBallDist = camToBall.IsNormalizable() ? camToBall.Magnitude() : 0.f;
  angleStep *= (1.f - CMath::Clamp(0.f, (camToBallDist - 2.f) * 0.5f, 1.f)) * 10.f + 1.f;
  angleStep = Limit(angleStep, angleRange);
  if (__builtin_fabsf(Limit(CVector3f::Dot(hintToCamDir, targetHintToCam), 1.f)) < 0.99999f) {
    turn = CQuaternion::LookAt(hintToCamDir, targetHintToCam, CRelAngle::FromRadians(angleStep));
    newHintToCamDir = turn.Transform(hintToCamDir);
  }

  const float camAzimuth = acosf(Limit(CVector3f::Dot(hintToBallDir, newHintToCamDir), 1.f));
  if (((mFlags & 0x10) != 0 && __builtin_fabsf(camAzimuth) < Interpolate(mHintBallToCamAzimuth)) ||
      (mFlags & 0x8) != 0 || mInResetThink) {
    newHintToCamDir = targetHintToCam;
  }

  const float maxAzimuth = Interpolate(mMaxHintBallToCamAzimuth);
  if (__builtin_fabsf(camAzimuth) > maxAzimuth) {
    mMaxAzimuthInterpTimer += dt;
    if (mMaxAzimuthInterpTimer < 3.f) {
      const float t = Limit(mMaxAzimuthInterpTimer / 3.f, 1.f);
      float delta = __builtin_fabsf(maxAzimuth - camAzimuth);
      if (CrossY(hintToBallDir, newHintToCamDir) > 0.f) {
        delta = -delta;
      }
      turn = CQuaternion::YawRotation(CRelAngle::FromRadians(delta * t));
      newHintToCamDir = turn.Transform(newHintToCamDir);
    } else {
      turn = CQuaternion::YawRotation(CRelAngle::FromRadians(targetAzimuth > 0.f ? maxAzimuth : -maxAzimuth));
      newHintToCamDir = turn.Transform(hintToBallDir);
    }
  } else {
    mMaxAzimuthInterpTimer = 0.f;
  }

  if ((mFlags & 0x20) != 0) {
    CVector3f direction = Flat(hint->GetTransform().GetColumn(2));
    if (direction.IsNormalizable()) {
      direction.Normalize();
      const float angle = __builtin_fabsf(acosf(Limit(CVector3f::Dot(direction, newHintToCamDir), 1.f)));
      float azimuth = Limit(angle, GetAngularConstraint(mgr));
      if (CrossY(direction, newHintToCamDir) < 0.f) {
        azimuth = -azimuth;
      }
      turn = CQuaternion::YawRotation(CRelAngle::FromRadians(azimuth));
      newHintToCamDir = turn.Transform(direction);
    }
  }

  newHintToCamDir *= newHintToCamDist;
  newCamPos = hintPos + newHintToCamDir;
  if ((mFlags & 0x80) != 0) {
    newCamPos.SetY(ballPos.GetY() + Interpolate(mCamPosYOffset));
  } else {
    newCamPos.SetY(hintPos.GetY() + Interpolate(mCamPosYOffset));
  }
  newCamPos.SetY(hintPos.GetY() +
                 CMath::Clamp(mHintToCamVOffMin, newCamPos.GetY() - hintPos.GetY(), mHintToCamVOffMax));
  if ((mFlags & 0x200) != 0) {
    lookPos.SetY(ballPos.GetY() + Interpolate(mLookPosYOffset));
  } else {
    lookPos.SetY(hintPos.GetY() + Interpolate(mLookPosYOffset));
  }

  CVector3f lookDelta = lookPos - newCamPos;
  CVector3f lookDirFlat = Flat(lookDelta);
  if (lookDirFlat.IsNormalizable()) {
    const float lookDistFlat = lookDirFlat.Magnitude();
    lookDirFlat.Normalize();
    float azimuth = -Interpolate(mCamLookRelAzimuth);
    CVector3f hintToCamFlat = Flat(newCamPos - hintPos);
    if (hintToCamFlat.IsNormalizable()) {
      hintToCamFlat.Normalize();
    } else {
      hintToCamFlat = CVector3f(-0.f, 0.f, 1.f);
    }
    if (CrossY(hintToCamFlat, hintToBallDir) >= 0.f) {
      azimuth = -azimuth;
    }
    if ((mFlags & 0x1000) != 0) {
      const float dot = Limit(CVector3f::Dot(hintToBallDir, hintToCamFlat), 1.f);
      azimuth *= Limit(acosf(__builtin_fabsf(dot)) / 0.17453292f, 1.f);
    }
    const CVector3f turned = CQuaternion::YawRotation(CRelAngle::FromRadians(azimuth)).Transform(lookDirFlat);
    const float cosine = cosf(azimuth);
    lookPos.SetX(newCamPos.GetX() + lookDistFlat * (cosine * turned.GetX()));
    lookPos.SetZ(newCamPos.GetZ() + lookDistFlat * (cosine * turned.GetZ()));
    lookDelta = lookPos - newCamPos;
  }

  hintPos.SetY(lookPos.GetY());
  if ((mFlags & 0x1) != 0) {
    lookPos = hintPos;
    lookDelta = lookPos - newCamPos;
  }
  if ((mFlags & 0x2) != 0) {
    lookDelta = lookPos - hintPos;
  }
  if (lookDelta.IsNormalizable()) {
    SetTransform(CTransform4f::LookAt(newCamPos, newCamPos + lookDelta.AsNormalized(), CVector3f::skUpVector,
                                      1.9073486e-06f));
  }
}

float CSpindleCameraMP1::GetAngularConstraint(const CStateManager& mgr) const {
  float result = Interpolate(mClampedAzimuthFromHintDir);
  if (mNarrowNearPoints) {
    if (const CScriptCameraHintMP1* hint = GameLogicMP1(mgr).GetCameraManager()->GetCameraHint(mgr)) {
      float scale = 1.f;
      for (const CVector3f& point : skNarrowPoints) {
        const CVector3f delta = hint->GetTranslation() - point;
        if (delta.MagSquared() < skNarrowDistance * skNarrowDistance) {
          const float t = NBlendUtils::LinearInterpolant(0.f, delta.Magnitude(), skNarrowDistance);
          scale = CMath::FastMax(1.f / 72.f, CMath::FastMin(t, scale));
        }
      }
      result *= scale;
    }
  }
  return result;
}

void CSpindleCameraMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {}

void CSpindleCameraMP1::Render(const CStateManager& mgr) const {}

void CSpindleCameraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CGameCameraMP1::AcceptScriptMsg(msg, sender, mgr);
}
