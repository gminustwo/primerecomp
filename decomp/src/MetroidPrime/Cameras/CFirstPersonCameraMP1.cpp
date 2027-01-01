#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NSharedPlayerControls.hpp"
#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraPitchVolumeMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"

extern "C" double asin(double);

static const float skTerrainPitchSpeed = 2.0943952f; // radians per second
static const float skMinTerrainAngle = 0.08726646f;

static inline float Limit(float value, float limit) { return CMath::Clamp(-limit, value, limit); }

static inline CRelAngle FullTurn() { return CRelAngle::FromRadians(2.f * CMath::skPi); }

static inline void NormalizeIfPossible(CVector3f& v) {
  if (v.IsNormalizable()) {
    v.Normalize();
  }
}

static inline CVector3f FlatDirection(const CVector3f& v) {
  CVector3f result(v.GetX(), 0.f, v.GetZ());
  NormalizeIfPossible(result);
  return result;
}

// How much of the step the angle needs, 1 at the most.
static inline float StepFraction(float cosine, float step) {
  return CMath::Clamp(0.f, close_enough(step, 0.f) ? 1.f : acosf(cosine) / step, 1.f);
}

static inline float DampenedStepFraction(float cosine, float step) {
  return CMath::Clamp(
      0.f, close_enough(step, 0.f) ? 1.f : acosf(cosine) / step * gpTweakPlayer->GetFreeLookDampenFactor(), 1.f);
}

void* CFirstPersonCameraMP1::TypesMatch(int type) const {
  return type == kTI_CFirstPersonCameraMP1 ? const_cast< CFirstPersonCameraMP1* >(this)
                                           : CGameCameraMP1::TypesMatch(type);
}

CFirstPersonCameraMP1::CFirstPersonCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, TUniqueId watched,
                                             float orbitCameraSpeed, float fov, float nearz, float farz, float aspect)
: CGameCameraMP1(info, xf, fov, nearz, farz, aspect, watched, false, 0, false)
, mOrbitCameraSpeed(orbitCameraSpeed)
, mLockCamera(false)
, mGunFollowXf(xf)
, mPitch(0.f)
, mPitchId(kInvalidUniqueId)
, mDeferBallTransitionProcessing(false)
, mCinematicOffset(CVector3f::skZeroVector)
, mCinematicOffsetTimer(0.f)
, mTerrainPitchFilter(NEW CIIRFilter(CIIRFilter::kFT_IIR, IFilter::EFilterResponse(4), 0, 0.1f))
, x2e8_(false) {}

CFirstPersonCameraMP1::~CFirstPersonCameraMP1() {}

void CFirstPersonCameraMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {}

void CFirstPersonCameraMP1::UpdateElevation(CStateManager& mgr, float dt) {
  const NSharedPlayerControls::EAutoPitch autoPitch = NSharedPlayerControls::GetDoMovementAutoPitch(mgr);
  if (NSharedPlayerControls::ShouldLevelToTerrain(mgr) || autoPitch == NSharedPlayerControls::kAP_Second) {
    UpdateTerrainElevation(mgr, dt);
    return;
  }
  mPitch = 0.f;
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = TCastToConstPtr< CPlayerMP1 >(logic.GetObjectById(GetWatchedObject()));
  if (player == nullptr || mPitchId == kInvalidUniqueId || NSharedPlayerControls::DisableTriggerPitchHints(mgr)) {
    return;
  }
  const CScriptCameraPitchVolumeMP1* volume =
      TCastToConstPtr< CScriptCameraPitchVolumeMP1 >(logic.GetObjectById(mPitchId));
  if (volume == nullptr) {
    return;
  }
  const float upPitch = volume->GetUpPitch().AsRadians();
  const float downPitch = volume->GetDownPitch().AsRadians();
  CVector3f pitchDir = volume->GetTransform().GetColumn(2);
  pitchDir.SetY(0.f);
  if (!pitchDir.IsNormalizable()) {
    pitchDir = CVector3f::skForwardVector;
  }
  CVector3f playerDir = player->GetTransform().GetColumn(2);
  playerDir.SetY(0.f);
  playerDir.Normalize();
  const float pitchDot = Limit(CVector3f::Dot(pitchDir, playerDir), 1.f);
  mPitch = (pitchDot < 0.f ? downPitch : upPitch) * -pitchDot;

  float scale = 0.f;
  CVector3f delta = player->GetTranslation() - volume->GetTranslation();
  delta.SetY(0.f);
  if (delta.IsNormalizable()) {
    const float projection = delta.Magnitude() * __builtin_fabsf(Limit(CVector3f::Dot(delta, pitchDir), 1.f));
    const float maxInterp = volume->GetMaxInterpolationDistance();
    if (projection <= maxInterp) {
      scale = 1.f;
    } else {
      scale = 1.f - Limit((projection - maxInterp) / (volume->GetScale().GetZ() - maxInterp), 1.f);
    }
  }
  mPitch = scale * mPitch;
}

void CFirstPersonCameraMP1::UpdateTerrainElevation(CStateManager& mgr, float dt) {
  const CPlayerMP1* player = TCastToConstPtr< CPlayerMP1 >(GameLogicMP1(mgr).GetObjectById(GetWatchedObject()));
  if (player == nullptr) {
    SetTransform(CTransform4f::skIdentity);
    return;
  }
  x2e8_ |= player->GetFreeLookGyroState().x8_;
  if (x2e8_) {
    mTerrainPitchFilter->ResetTo(0.f);
  }
  const float current = mPitch;
  const float target = x2e8_ ? current : CalculateTerrainPitchAngle(mgr);
  float pitch;
  if (target > current) {
    pitch = CMath::FastMin(dt * skTerrainPitchSpeed + current, target);
  } else {
    pitch = CMath::FastMax(current - dt * skTerrainPitchSpeed, target);
  }
  mPitch = mTerrainPitchFilter->Update(pitch);
  x2e8_ = false;
}

float CFirstPersonCameraMP1::CalculateTerrainPitchAngle(CStateManager& mgr) const {
  const CPlayerMP1& player = *TCastToPtr< CPlayerMP1 >(GameLogicMP1(mgr).ObjectById(GetWatchedObject()));
  const CTransform4f& xf = player.GetTransform();
  const CVector3f left = xf.GetColumn(0);
  const CVector3f forward = xf.GetColumn(2);
  const CVector3f normal = player.GetSurfaceNormal();
  const CVector3f across = CVector3f::Cross(normal, CVector3f::skUpVector);
  if (float(asin(across.Magnitude())) >= skMinTerrainAngle) {
    const CVector3f slope = CVector3f::Cross(across.AsNormalized(), normal);
    if (float(asin(slope.Magnitude())) >= skMinTerrainAngle) {
      const float along = CVector3f::Dot(forward, slope);
      const float amount = CMath::Clamp(0.f, 1.f - __builtin_fabsf(CVector3f::Dot(left, slope)), 1.f);
      return (along >= 0.f ? 0.5f : -0.125f) * (CVector3f::GetAngleDiff(forward, slope) * amount);
    }
  }
  return 0.f;
}

void CFirstPersonCameraMP1::UpdateTransform(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(logic.ObjectById(GetWatchedObject()));
  if (player == nullptr) {
    SetTransform(CTransform4f::skIdentity);
    return;
  }

  const CTransform4f playerXf = player->GetTransform();
  const float cosPitch = Limit(cosf(mPitch), 1.f);
  const float sinPitch = Limit(sinf(mPitch), 1.f);
  CVector3f lookDir = playerXf.Rotate(CVector3f(-0.f, sinPitch, cosPitch));
  const bool movementPitch = NSharedPlayerControls::GetDoMovementAutoPitch(mgr);
  const NSharedPlayerControls::EAutoPitch jumpPitch = NSharedPlayerControls::GetDoJumpAutoPitch(mgr);
  if (movementPitch || jumpPitch ? player->IsInFreeLook() : !player->IsFreeLookDisabled()) {
    const float maxAngle = gpTweakPlayer->GetVerticalFreeLookAngleVel() - __builtin_fabsf(mPitch);
    const float angle = Limit(player->GetFreeLookPitchAngle().AsRadians(), maxAngle);
    const float yaw = player->GetFreeLookYawAngle().AsRadians();
    CVector3f freeLookDir(sinf(yaw) * cosf(angle), cosf(yaw) * cosf(angle), sinf(angle));
    freeLookDir = CVector3f(0.f, freeLookDir.GetZ(), freeLookDir.GetY());
    if (!close_enough(freeLookDir, CVector3f::skZeroVector, 0.0001f)) {
      freeLookDir.Normalize();
    }
    lookDir = CQuaternion::LookAt(CVector3f::skForwardVector, lookDir, FullTurn()).Transform(freeLookDir);
  } else if (player->IsFreeLookDisabled()) {
    player->GetTransform();
    lookDir = mGunFollowXf.GetColumn(2);
    const CVector3f playerDir = playerXf.GetColumn(2);
    CVector3f flatDir(lookDir.GetX(), 0.f, lookDir.GetZ());
    flatDir.Normalize();
    if (__builtin_fabsf(Limit(CVector3f::Dot(flatDir, playerDir), 1.f)) < skParallelCosine) {
      const CQuaternion turn = CQuaternion::LookAt(flatDir, playerDir, FullTurn());
      lookDir = turn.BuildTransform4f() * lookDir;
    }
    if (lookDir.IsNormalizable()) {
      lookDir.Normalize();
    } else {
      lookDir = mGunFollowXf.GetColumn(2);
    }
  }

  CVector3f eyePos = player->GetEyePosition();
  if (mCinematicOffsetTimer > 0.f) {
    eyePos += CMath::Clamp(0.f, mCinematicOffsetTimer / 2.f, 1.f) * mCinematicOffset;
    CPlayerCameraBobMP1* bob = player->GetCameraBob();
    bob->ResetBobStartTime();
    bob->SetCameraBobTransform(CTransform4f::skIdentity);
  }

  switch (player->GetOrbitState()) {
  case CPlayerMP1::kOS_OrbitObject:
  case CPlayerMP1::kOS_ForcedOrbitObject: {
    const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(player->GetOrbitTargetId()));
    if (actor != nullptr && actor->GetMaterialList().HasMaterial(kMT_Orbit)) {
      CVector3f orbitDir = player->GetOrbitPoint() - eyePos;
      NormalizeIfPossible(orbitDir);
      lookDir = orbitDir;
    } else {
      lookDir = player->GetOrbitPoint() - eyePos;
    }
    break;
  }
  case CPlayerMP1::kOS_OrbitPoint:
  case CPlayerMP1::kOS_OrbitCarcass:
    if (!player->IsLookButtonHeld()) {
      lookDir = player->GetOrbitPoint() - eyePos;
    }
    break;
  case CPlayerMP1::kOS_NoOrbit:
    if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed && !player->IsInFreeLook() && jumpPitch &&
        mPitchId == kInvalidUniqueId && !player->IsFreeLookDisabled()) {
      // The second kind goes on from where the view was at the jump, if that was up.
      const auto pitchDown = [&](float t, float most) {
        const float down = t * most;
        const float start = player->GetCameraPitchAtJump();
        if (jumpPitch == NSharedPlayerControls::kAP_Second && start < 0.f) {
          return CMath::Clamp(-start, down - start, most);
        }
        return down;
      };
      if (player->GetJumpCameraTimer() > 0.f) {
        const float t = CMath::Clamp(0.f,
                                     (player->GetJumpCameraTimer() - gpTweakPlayer->GetJumpCameraPitchDownStart()) /
                                         gpTweakPlayer->GetJumpCameraPitchDownFull(),
                                     1.f);
        const float angle = pitchDown(t, gpTweakPlayer->GetJumpCameraPitchDownAngle()) + mPitch;
        const float forward = cosf(angle);
        lookDir = playerXf.Rotate(CVector3f(-0.f, -sinf(angle), forward));
      } else if (player->GetFallCameraTimer() > 0.f) {
        const float t = CMath::Clamp(0.f,
                                     (player->GetFallCameraTimer() - gpTweakPlayer->GetFallCameraPitchDownStart()) /
                                         gpTweakPlayer->GetFallCameraPitchDownFull(),
                                     1.f);
        const float angle = pitchDown(t, gpTweakPlayer->GetFallCameraPitchDownAngle());
        const float forward = cosf(angle);
        lookDir = playerXf.Rotate(CVector3f(-0.f, -sinf(angle), forward));
      }
    }
    break;
  default:
    break;
  }
  NormalizeIfPossible(lookDir);

  CQuaternion gunRotation = CQuaternion::sNoRotation;
  CTransform4f gunXf = mGunFollowXf;
  // Turns the gun around the vertical axis to where the view goes, and says where it looks then.
  const auto turnGun = [&](const CQuaternion& yaw) {
    gunXf = yaw.BuildTransform4f() * mGunFollowXf.GetRotation();
    CVector3f direction = gunXf.GetColumn(2);
    NormalizeIfPossible(direction);
    return direction;
  };
  if (!player->IsInFreeLook()) {
    switch (player->GetOrbitState()) {
    case CPlayerMP1::kOS_OrbitObject:
    case CPlayerMP1::kOS_ForcedOrbitObject: {
      CVector3f gunDir = mGunFollowXf.GetColumn(2);
      NormalizeIfPossible(gunDir);
      const float step = gpTweakPlayer->GetOrbitCameraSpeed() * dt;
      const float cosine = Limit(CVector3f::Dot(gunDir, lookDir), 1.f);
      const float t = StepFraction(cosine, step);
      if (cosine > 0.9999f || mLockCamera || player->IsOrbitLockEstablished()) {
        gunRotation = CQuaternion::LookAt(gunDir, lookDir, FullTurn());
      } else {
        gunRotation = CQuaternion::LookAt(gunDir, lookDir, CRelAngle::FromRadians(step * t));
      }
      break;
    }
    case CPlayerMP1::kOS_OrbitPoint:
    case CPlayerMP1::kOS_OrbitCarcass: {
      const CVector3f flatGun = FlatDirection(mGunFollowXf.GetColumn(2));
      const CVector3f flatLook = FlatDirection(lookDir);
      const CVector3f gunDir = turnGun(CQuaternion::LookAt(flatGun, flatLook, FullTurn()));
      const float step = gpTweakPlayer->GetOrbitCameraSpeed() * dt * 0.25f;
      const float t = StepFraction(Limit(CVector3f::Dot(gunDir, lookDir), 1.f), step);
      gunRotation = CQuaternion::LookAt(gunDir, lookDir, CRelAngle::FromRadians(step * t));
      break;
    }
    case CPlayerMP1::kOS_Grapple: {
      const CVector3f flatGun = FlatDirection(mGunFollowXf.GetColumn(2));
      const CVector3f flatLook = FlatDirection(lookDir);
      const CVector3f gunDir = turnGun(CQuaternion::LookAt(flatGun, flatLook, FullTurn()));
      const float step = gpTweakPlayer->GetGrappleCameraSpeed() * dt;
      const float t = StepFraction(Limit(CVector3f::Dot(gunDir, lookDir), 1.f), step);
      gunRotation = CQuaternion::LookAt(gunDir, lookDir, CRelAngle::FromRadians(step * t));
      break;
    }
    default: {
      const CVector3f flatGun = FlatDirection(mGunFollowXf.GetColumn(2));
      const CVector3f flatLook = FlatDirection(lookDir);
      const CVector3f gunDir = turnGun(CQuaternion::LookAt(flatGun, flatLook, FullTurn()));
      const float jumpTimer = player->GetJumpCameraTimer();
      const float moveSpeed = player->GetFlatMoveSpeed();
      const float jumpStart = gpTweakPlayer->GetJumpCameraPitchDownStart();
      const bool x1640 = player->GetX1640();
      const bool doJumpPitch = NSharedPlayerControls::GetDoJumpAutoPitch(mgr);
      const bool doMovementPitch = NSharedPlayerControls::GetDoMovementAutoPitch(mgr);
      float speedScale = 1.f;
      if (!NSharedPlayerControls::GetGyroFreelookControl(mgr)) {
        if (!((x1640 || jumpTimer > jumpStart) && doJumpPitch) && doMovementPitch) {
          speedScale = moveSpeed < 4.f ? 0.f : 0.4f;
        }
      }
      const float step = speedScale * gpTweakPlayer->GetFirstPersonCameraSpeed() * dt;
      const float cosine = Limit(CVector3f::Dot(gunDir, lookDir), 1.f);
      const float t = StepFraction(cosine, step);
      gunRotation = CQuaternion::LookAt(gunDir, lookDir, CRelAngle::FromRadians(step * t));
      if (x1640 && close_enough(cosine, 1.f)) {
        player->SetX1640(false);
      }
      break;
    }
    }
  } else {
    const CVector3f flatGun = FlatDirection(mGunFollowXf.GetColumn(2));
    const CVector3f flatLook = FlatDirection(lookDir);
    float step = NSharedPlayerControls::GetFreeLookSpeed(mgr, gpTweakPlayer->GetFreeLookSpeed());
    CQuaternion yaw = CQuaternion::sNoRotation;
    if (player->GetOrbitState() == CPlayerMP1::kOS_NoOrbit ||
        (player->IsOrbitLockEstablished() && !(player->GetX1638() < 1.f))) {
      step *= dt;
      yaw = CQuaternion::LookAt(flatGun, flatLook, FullTurn());
    } else {
      step = gpTweakPlayer->GetFreeLookSpeed() * dt;
      const float t = DampenedStepFraction(Limit(CVector3f::Dot(flatGun, flatLook), 1.f), step);
      yaw = CQuaternion::LookAt(flatGun, flatLook, CRelAngle::FromRadians(step * t));
    }
    const CVector3f gunDir = turnGun(yaw);
    const float t = DampenedStepFraction(Limit(CVector3f::Dot(gunDir, lookDir), 1.f), step);
    gunRotation = CQuaternion::LookAt(gunDir, lookDir, CRelAngle::FromRadians(step * t));
  }

  CPlayerCameraBobMP1* bob = player->GetCameraBob();
  CTransform4f bobXf = bob->GetCameraBobTransformation();
  if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed ||
      player->GetOrbitState() == CPlayerMP1::kOS_Grapple || player->GetGrappleState() != CPlayerMP1::kGS_None ||
      logic.GetGameState() == CStateManagerGameLogicMP1::kGS_SoftPaused ||
      logic.GetCameraManager()->IsInCinematicCamera() || mCinematicOffsetTimer > 0.f) {
    bobXf = CTransform4f::skIdentity;
    bob->SetCameraBobTransform(CTransform4f::skIdentity);
  }
  mGunFollowXf = gunRotation.BuildTransform4f() * gunXf;
  SetTransform(mGunFollowXf * bobXf.GetRotation());
  mGunFollowXf.SetTranslation(eyePos);
  SetTranslation(eyePos + player->GetTransform().Rotate(bobXf.GetTranslation()));
  mGunFollowXf.Orthonormalize();
}

void CFirstPersonCameraMP1::PreThink(float dt, CStateManager& mgr) {}

void CFirstPersonCameraMP1::Render(const CStateManager& mgr) const {}

void CFirstPersonCameraMP1::Reset(const CTransform4f& xf, CStateManager& mgr) {
  SetTransform(xf);
  SetTranslation(GameLogicMP1(mgr).GetPlayer()->GetEyePosition());
  mGunFollowXf = GetTransform();
  x2e8_ = true;
}

void CFirstPersonCameraMP1::SetupCinematicOffset(const CVector3f& pos, CStateManager& mgr) {
  if (GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
    mCinematicOffset = pos - GameLogicMP1(mgr).GetPlayer()->GetEyePosition();
    mCinematicOffsetTimer = 2.f;
  } else {
    CancelCinematicOffset();
  }
}

void CFirstPersonCameraMP1::CancelCinematicOffset() {
  mCinematicOffset = CVector3f::skZeroVector;
  mCinematicOffsetTimer = 0.f;
}

void CFirstPersonCameraMP1::Think(float dt, CStateManager& mgr) {
  CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(GameLogicMP1(mgr).ObjectById(GetWatchedObject()));
  if (player == nullptr) {
    return;
  }
  if (!mDeferBallTransitionProcessing) {
    switch (player->GetMorphballTransitionState()) {
    case CPlayerMP1::kMS_Unmorphed:
      break;
    case CPlayerMP1::kMS_Morphed:
      if (player->GetCameraState() == CPlayerMP1::kCS_Spawned) {
        SetTransform(player->CreateTransformFromMovementDirection());
        SetTranslation(player->GetEyePosition());
      }
      return;
    case CPlayerMP1::kMS_Unmorphing:
      if (!close_enough(player->GetMorphFactor(), 1.f)) {
        return;
      }
      break;
    default:
      return;
    }
  } else {
    mDeferBallTransitionProcessing = false;
  }
  const CTransform4f oldXf = GetTransform();
  UpdateElevation(mgr, dt);
  UpdateTransform(mgr, dt);
  SetTransform(ValidateCameraTransform(GetTransform(), oldXf));
  if (mCinematicOffsetTimer > 0.f) {
    mCinematicOffsetTimer -= dt;
  }
}

const CTransform4f& CFirstPersonCameraMP1::GetGunFollowTransform() const { return mGunFollowXf; }
