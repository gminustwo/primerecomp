#include "MetroidPrime/Player/CPlayerMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CTerrainSurfaceIterator.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlayerHintMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakBallMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"
#include "rstl/pair.hpp"
#include "Reprimed.hpp"

// By surface restraint.
static const float skStrafeDistances[8] = {11.8f, 11.8f, 11.8f, 5.f, 6.f, 5.f, 5.f, 6.f};
static const float skDashStrafeDistances[8] = {11.8f, 30.f, 22.6f, 10.f, 10.f, 10.f, 10.f, 10.f};

static const CDataEnumValue skPlayerBumpRumble(
    NCOMPILE_TIME_CRC32::crc32guid("3a94e960-1c03-45c2-823e-7710395f5e69"));

static const float skEpsilon = 1.1920929e-7f;

// The player's tweaks are kept by surface restraint, too.
// Never more than one, in any direction.
void fix_for_octagonal_analog_stick(float& x, float& y) {
  const CVector2f stick(x, y);
  if (stick.IsNormalizable()) {
    const float magnitude = stick.Magnitude();
    if (magnitude > 1.f) {
      x /= magnitude;
      y /= magnitude;
    }
  }
}

static inline float ForRestraint(const float (&table)[8], CPlayerMP1::ESurfaceRestraints restraint) {
  return table[uint(restraint) < 8 ? restraint : 0];
}

static inline float GetAnalogInput(const CStateManager& mgr, const CFinalInput& input,
                                   NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command),
                                              input, CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalHeldInput(const CStateManager& mgr, const CFinalInput& input,
                                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalPressedInput(const CStateManager& mgr, const CFinalInput& input,
                                          NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

CVector3f CPlayerMP1::GetDampedClampedVelocityWR(const CStateManager& mgr, float dt) const {
  const CVector3f& velocity = GetVelocityWR(mgr);
  CVector3f localVelocity = GetTransform().TransposeRotate(velocity);
  const float maxSpeed = ForRestraint(gpTweakPlayer->mTranslationMaxSpeed, GetSurfaceRestraint());
  if (mOrbitState != kOS_NoOrbit || CheckPostGrapple()) {
    localVelocity.SetZ(CMath::Clamp(-maxSpeed, localVelocity.GetZ(), maxSpeed));
  } else {
    float friction;
    if (GetSurfaceRestraint() == kSR_Air) {
      friction = CVector2f(localVelocity.GetX(), localVelocity.GetZ()).Magnitude() / GetMass(mgr) * 3.5f;
#ifdef REPRIMED
      friction = reprimed_per_tick(friction);
#endif
    } else {
      friction = ForRestraint(gpTweakPlayer->mTranslationFriction, GetSurfaceRestraint()) * dt * 60.f;
    }
    CVector2f flatVelocity(localVelocity.GetX(), localVelocity.GetZ());
    if (flatVelocity.IsNormalizable()) {
      const float speed = flatVelocity.Magnitude();
      flatVelocity *= CMath::Clamp(0.f, speed - friction, maxSpeed) / speed;
      localVelocity.SetX(flatVelocity.GetX());
      localVelocity.SetZ(flatVelocity.GetY());
    }
  }
  if (mMovementState == NPlayer::kMS_OnGround) {
    localVelocity.SetY(0.f);
  }
  return GetTransform().Rotate(localVelocity);
}

float CPlayerMP1::GetAverageSpeed() const {
  if (mMoveSpeedAvg.GetAverage().valid()) {
    return *mMoveSpeedAvg.GetAverage();
  }
  return mMoveSpeed;
}

float CPlayerMP1::GetAcceleration() const {
  if (mCurAcceleration >= mAccelerationTable.size()) {
    return mAccelerationTable[mAccelerationTable.size() - 1];
  }
  return mAccelerationTable[mCurAcceleration];
}

float CPlayerMP1::GetGravity() const {
  if (!gpGameState->GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit) &&
      CheckSubmerged()) {
    return gpTweakPlayer->GetFluidGravAccel();
  }
  if (mSidewaysDashing) {
    return -100.f;
  }
  return gpTweakPlayer->GetNormalGravAccel();
}

bool CPlayerMP1::CheckSubmerged() const {
  if (!IsInFluid()) {
    return false;
  }
  return mDistanceUnderWater >= (mMorphBallState == kMS_Morphed
                                     ? 2.f * gpTweakPlayer->GetPlayerBallHalfExtent()
                                     : GetEyeHeight() * 0.5f);
}

float CPlayerMP1::GetWeight(const CStateManager& mgr) const { return GetMass(mgr) * -GetGravity(); }

void CPlayerMP1::UpdateBombJumpStuff(CStateManager& mgr) {
  if (mBombJumpCount == 0) {
    if (!mBallJump) {
      return;
    }
  } else if (mBombJumpCount > 1) {
    SetBallJump(false);
  }
  if ((mBombJumpCheckDelayFrames -= PORT_SIXTIETHS) > 0) {
    return;
  }
  CVector3f flatVelocity = GetVelocityWR(mgr);
  flatVelocity.SetY(0.f);
  if (mMovementState == NPlayer::kMS_OnGround ||
      (flatVelocity.IsNormalizable() && flatVelocity.Magnitude() > 6.f)) {
    mBombJumpCount = 0;
    SetBallJump(false);
  }
}

void CPlayerMP1::UpdateStepUpSmoothing(CStateManager& mgr, float dt) {
  float newOffset = GetTranslation().GetY() + GetDesiredEyeHeight();
  float eyeOffset = 0.f;
  if (mMovementState == NPlayer::kMS_OnGround && !GetMorphBallTransitionState()) {
    const float eye = newOffset;
    if (!mStepCameraZBiasDirty) {
      const float delta = newOffset - mStepCameraOffset;
      const float speed = GetVelocityWR(mgr).GetY();
      float step = dt * 5.f;
      if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
        const CPhysicsObject* rider =
            mgr.PhysicsWorld()->GetPhysicsObjectById(object->GetState().GetRiderController());
        if (rider != nullptr) {
          step += __builtin_fabsf(rider->GetState().GetVelocity().GetY()) * dt;
        }
      }
      const float verticalStep = speed * dt;
      if (delta > 0.f) {
        if (delta > verticalStep && delta > step) {
          if (delta > GetStepUpHeight()) {
            step += delta - GetStepUpHeight();
          }
          newOffset = mStepCameraOffset + step;
        }
      } else if (delta < verticalStep && delta < -step) {
        if (delta < -GetStepDownHeight()) {
          step += -delta - GetStepDownHeight();
        }
        newOffset = mStepCameraOffset - step;
      }
    }
    eyeOffset = newOffset - eye;
  }
  SetEyeOffset(eyeOffset);
  mStepCameraOffset = newOffset;
  mStepCameraZBiasDirty = false;
}

float CPlayerMP1::GetDesiredEyeHeight() const {
  return mFpBounds.GetMaxPoint().GetY() - gpTweakPlayer->GetEyeOffset();
}

void CPlayerMP1::SetEyeOffset(float offset) { mEyeOffset = offset; }

bool CPlayerMP1::SidewaysDashAllowed(float strafeInput, float forwardInput,
                                     const CFinalInput& input, CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan ||
      logic.GetPlayerState()->GetTransitioningVisor() == CPlayerStateMP1::kPV_Scan) {
    return false;
  }
  if (mSlidingOnWall || mHitWall || mOrbitState != kOS_OrbitObject) {
    return false;
  }
  if (gpTweakPlayer->GetDashOnButtonRelease()) {
    if (gpTweakPlayer->GetDashEnabled() && mStartingJumpTimeout > 0.f &&
        !GetDigitalHeldInput(mgr, input, NControlCommands::kC_JumpOrBoost) &&
        mDashButtonHoldTime < gpTweakPlayer->GetDashButtonHoldCancelTime() &&
        __builtin_fabsf(strafeInput) >= __builtin_fabsf(forwardInput) &&
        __builtin_fabsf(strafeInput) > gpTweakPlayer->GetDashStrafeInputThreshold()) {
      return true;
    }
  } else if (gpTweakPlayer->GetDashEnabled() &&
             GetDigitalPressedInput(mgr, input, NControlCommands::kC_JumpOrBoost) &&
             mStartingJumpTimeout > 0.f && __builtin_fabsf(strafeInput) > 0.01f &&
             __builtin_fabsf(strafeInput) >= __builtin_fabsf(forwardInput)) {
    const CVector3f stickEdge = CalculateLeftStickEdgePosition(strafeInput, forwardInput);
    const float magnitude = CMath::SqrtF(strafeInput * strafeInput + forwardInput * forwardInput);
    if (magnitude / stickEdge.Magnitude() >= gpTweakPlayer->GetDashStrafeInputThreshold()) {
      return true;
    }
  }
  return false;
}

void CPlayerMP1::CancelDash() {
  if (mSidewaysDashing) {
    mDoneSidewaysDashing = true;
  }
  mSidewaysDashing = false;
  mStrafeInputAtDash = 0.f;
  mDashTimer = 0.f;
}

CVector2f CPlayerMP1::Compute2DMovementForce(CStateManager& mgr, float forwardInput,
                                             float strafeInput, float dt) const {
  const CVector2f input(strafeInput, forwardInput);
  const float magnitude = input.Magnitude();
  if (!(magnitude > skEpsilon)) {
    return CVector2f(0.f, 0.f);
  }
  const CVector3f& velocity = GetVelocityWR(mgr);
  const CVector3f localVelocity = GetTransform().TransposeRotate(velocity);
  const CVector2f direction = CVector2f(-input.GetX(), input.GetY()).AsNormalized();
  const float speed =
      CVector2f::Dot(CVector2f(localVelocity.GetX(), localVelocity.GetZ()), direction);
  const float maxSpeed = ForRestraint(gpTweakPlayer->mTranslationMaxSpeed, GetSurfaceRestraint());
  const float friction = ForRestraint(gpTweakPlayer->mTranslationFriction, GetSurfaceRestraint());
  const float maxAcceleration =
      ForRestraint(gpTweakPlayer->mMaxTranslationalAcceleration, GetSurfaceRestraint());
  const float frictionSpeed =
      friction * dt * 60.f * maxSpeed * GetMass(mgr) /
      (ForRestraint(gpTweakPlayer->mMaxTranslationalAcceleration, GetSurfaceRestraint()) * dt);
  float force = 0.f;
  if (!(__builtin_fabsf(0.f - magnitude) < 1e-5f)) {
    const float desiredSpeed =
        (magnitude > 0.f ? frictionSpeed : -frictionSpeed) + magnitude * (maxSpeed - frictionSpeed);
    force = maxAcceleration * CMath::Clamp(-1.f, (desiredSpeed - speed) / maxSpeed, 1.f);
  }
  force /= magnitude;
  return force * input;
}

float CPlayerMP1::ComputeMovementForce(CStateManager& mgr, int axis, float input, float velocity,
                                       float dt) const {
  float maxSpeed = ForRestraint(gpTweakPlayer->mTranslationMaxSpeed, GetSurfaceRestraint());
  const float friction = ForRestraint(gpTweakPlayer->mTranslationFriction, GetSurfaceRestraint());
  float maxAcceleration =
      ForRestraint(gpTweakPlayer->mMaxTranslationalAcceleration, GetSurfaceRestraint());
  if (axis == 0) {
    if (mSidewaysDashing) {
      const float factor = skDashStrafeDistances[GetSurfaceRestraint()] / skStrafeDistances[GetSurfaceRestraint()];
      maxSpeed *= factor;
      maxAcceleration *= 2.f * factor;
    }
    if (mOrbitState != kOS_NoOrbit && mAccelerationChangeTimer <= 0.f) {
      maxAcceleration *= 3.f;
    }
  }
  const float frictionSpeed =
      friction * dt * 60.f * maxSpeed * GetMass(mgr) /
      (ForRestraint(gpTweakPlayer->mMaxTranslationalAcceleration, GetSurfaceRestraint()) * dt);
  if (__builtin_fabsf(0.f - input) < 1e-5f) {
    return 0.f;
  }
  const float desiredSpeed =
      (input > 0.f ? frictionSpeed : -frictionSpeed) + input * (maxSpeed - frictionSpeed);
  return maxAcceleration * CMath::Clamp(-1.f, (desiredSpeed - velocity) / maxSpeed, 1.f);
}

void CPlayerMP1::ComputeDash(const CFinalInput& input, float dt, CStateManager& mgr) {
  float strafeInput = StrafeInput(mgr, input);
  float forwardInput = ForwardInput(mgr, input, TurnInput(mgr, input));
  const CVector2f stick(forwardInput, strafeInput);
  if (stick.IsNormalizable()) {
    const float magnitude = stick.Magnitude();
    if (magnitude > 1.f) {
      forwardInput /= magnitude;
      strafeInput /= magnitude;
    }
  }
  CVector3f orbitPoint = mOrbitPoint;
  orbitPoint.SetY(GetTranslation().GetY());
  const CVector3f orbitToPlayer = GetTranslation() - orbitPoint;
  if (!orbitToPlayer.IsNormalizable()) {
    return;
  }
  GetTransform(); // the game doesn't use it either
  CVector3f useOrbitToPlayer = orbitToPlayer;
  float strafeVelocity = skStrafeDistances[GetSurfaceRestraint()];
  if (GetDigitalHeldInput(mgr, input, NControlCommands::kC_JumpOrBoost)) {
    mDashButtonHoldTime += dt;
  }
  if (!mSidewaysDashing) {
    if (SidewaysDashAllowed(strafeInput, forwardInput, input, mgr)) {
      mSidewaysDashing = true;
      mStrafeInputAtDash = strafeInput;
      mDoneSidewaysDashing = true;
      mDashTimer = 0.f;
      CVector3f velocity = GetVelocityWR(mgr);
      if (velocity.GetY() > 0.f) {
        velocity.SetY(velocity.GetY() * 0.1f);
        if (!mSlidingOnWall) {
          SetVelocityWR(mgr, velocity);
          mDashSfx = NMP1AudioUtils::CSfxManager::SfxStart(
              NMP1AudioSounds::SFXsam_b_jump_03_oneshot, *GetOwnerGOC(), 0x7f, 0x40, true, 0x7f, false, 0);
          DoSfxEffects(mDashSfx);
          mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skPlayerBumpRumble, 0.24375f);
        }
      }
    }
    strafeVelocity = strafeInput * (strafeVelocity * dt);
  } else {
    mDashTimer += dt;
    if (mMovementState == NPlayer::kMS_OnGround || mDashTimer >= mDashDuration || mSlidingOnWall ||
        mHitWall || mOrbitState != kOS_OrbitObject) {
      CancelDash();
      mDashSfx.Stop();
      mDashSfx.SetNull();
      strafeVelocity = strafeInput * (strafeVelocity * dt);
    } else {
      if (mNoStrafeDashBlend) {
        strafeVelocity = mDashSpeedMultiplier * skDashStrafeDistances[GetSurfaceRestraint()] * dt;
      } else {
        const float blend = 1.f - CMath::Clamp(-1.f, mDashTimer / mStrafeDashBlendDuration, 1.f);
        const float distance = blend * (skDashStrafeDistances[GetSurfaceRestraint()] -
                                        skStrafeDistances[GetSurfaceRestraint()]) +
                               skStrafeDistances[GetSurfaceRestraint()];
        strafeVelocity = mDashSpeedMultiplier * distance * dt;
      }
      if (mStrafeInputAtDash < 0.f) {
        strafeVelocity = -strafeVelocity;
      }
    }
  }

  const float angle = strafeVelocity / orbitToPlayer.Magnitude();
  const float maxAngle = (mSidewaysDashing ? 3.1415927f : 2.0943952f) * dt;
  const CQuaternion rotation = CQuaternion::AxisAngle(
      CUnitVector3f(0.f, 1.f, 0.f), CRelAngle::FromRadians(CMath::Clamp(-maxAngle, angle, maxAngle)));
  useOrbitToPlayer = rotation.Transform(orbitToPlayer);
  if (!GetDigitalHeldInput(mgr, input, NControlCommands::kC_JumpOrBoost)) {
    mDashButtonHoldTime = 0.f;
  }

  if (!x161c_2_) {
    const float forwardVelocity = forwardInput * skStrafeDistances[GetSurfaceRestraint()] * dt;
    const CVector3f newPosition =
        orbitPoint + useOrbitToPlayer - forwardVelocity * useOrbitToPlayer.AsNormalized();
    const CVector3f oldVelocity = GetVelocityWR(mgr);
    CVector3f newVelocity = (newPosition - GetTranslation()) / dt;
    newVelocity.SetY(GetVelocityWR(mgr).GetY());
    const CVector3f velocityDelta(newVelocity.GetX() - oldVelocity.GetX(), 0.f,
                                  newVelocity.GetZ() - oldVelocity.GetZ());
    const float deltaMagnitude = velocityDelta.Magnitude();
    if (deltaMagnitude > skEpsilon) {
      const float acceleration = GetAcceleration() * dt;
      const float blend = CMath::Clamp(-1.f, deltaMagnitude / acceleration, 1.f);
      newVelocity = GetVelocityWR(mgr) + acceleration * (velocityDelta / deltaMagnitude) * blend;
      if (!mSlidingOnWall) {
        SetVelocityWR(mgr, newVelocity);
      }
    }
  } else if (!mSlidingOnWall) {
    const CVector2f force = Compute2DMovementForce(mgr, forwardInput, strafeInput, dt);
    ApplyForceOR(mgr, CVector3f(-force.GetX(), 0.f, force.GetY()), CAxisAngle::ZeroRotation());
  }
}

float CPlayerMP1::StrafeInput(const CStateManager& mgr, const CFinalInput& input) const {
  if (GetMorphBallTransitionState()) {
    return 0.f;
  }
  const float left = GetAnalogInput(mgr, input, NControlCommands::kC_StrafeLeft);
  const float right = GetAnalogInput(mgr, input, NControlCommands::kC_StrafeRight);
  float strafe = right - left;
  if (mOrbitState == kOS_NoOrbit) {
    strafe *= 1.f - 0.5f * x1638_;
  }
  return strafe;
}

// How far the stick is, if it points more forward than to the side.
static inline float ForwardMagnitude(float forward, float turnInput) {
  if (!(forward < 0.001f)) {
    forward = CMath::Clamp(-1.f, forward / 0.8f, 1.f);
    if (__builtin_fabsf(atan2f(__builtin_fabsf(turnInput), forward)) < 0.87266463f) {
      const CVector3f stick(__builtin_fabsf(turnInput), forward, 0.f);
      if (stick.IsNormalizable()) {
        forward = stick.Magnitude();
      }
    }
  }
  return forward;
}

float CPlayerMP1::ForwardInput(const CStateManager& mgr, const CFinalInput& input,
                               float turnInput) const {
  float forward = GetAnalogInput(mgr, input, NControlCommands::kC_Forward);
  float backward = GetAnalogInput(mgr, input, NControlCommands::kC_Backward);
  if (mMorphBallState != kMS_Unmorphed || CheckPostGrapple()) {
    backward = 0.f;
  }
  if (mMorphBallState == kMS_Unmorphing && mBallTransitionAnim == 5) {
    forward = 0.f;
  }
  forward = ForwardMagnitude(forward, turnInput);
  backward = ForwardMagnitude(backward, turnInput);
  if (NSharedPlayerControls::GetGameCubeFreelookControl(mgr)) {
    CVector3f flatVelocity = GetVelocityWR(mgr);
    flatVelocity.SetY(0.f);
    if (mInFreeLook || mLookButtonHeld) {
      if (mMovementState == NPlayer::kMS_OnGround ||
          __builtin_fabsf(flatVelocity.Magnitude()) < 1e-5f) {
        return 0.f;
      }
    }
  }
  return CMath::Clamp(-1.f, forward - backward * gpTweakPlayer->GetBackwardsForceMultiplier(), 1.f);
}

float CPlayerMP1::TurnInput(const CStateManager& mgr, const CFinalInput& input) const {
  if (x1610_0_) {
    return 0.f;
  }
  float turn = NSharedPlayerControls::GetTurnInput(mgr, mAimingCursor.GetShared(), input, mFreeLookGyroState);
  if (mOrbitState == kOS_OrbitObject || mOrbitState == kOS_Grapple) {
    return 0.f;
  }
  if (GetMorphBallTransitionState()) {
    return 0.f;
  }
  if (mOrbitState == kOS_NoOrbit) {
    turn *= 1.f - 0.5f * x1638_;
  }
  if (!x1610_0_) {
    const float pitch = mFreeLookPitchAngle.AsDegrees();
    if (pitch > 0.f) {
      turn *= NControlMapper::GetControlSpline(input, NControlCommands::kCS_TurnLookingUp).EvaluateAt(pitch, nullptr);
    } else {
      turn *= NControlMapper::GetControlSpline(input, NControlCommands::kCS_TurnLookingDown).EvaluateAt(-pitch, nullptr);
    }
  }
  return turn;
}

void CPlayerMP1::ComputeMovement(const CFinalInput& input, CStateManager& mgr, float dt) {
  const float jumpInput = JumpInput(dt, input, mgr);
  float turnInput = TurnInput(mgr, input);
  if (mgr.GetCommandFrame().GetDigitalHeldInput(
          NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_SlowTurnStart), input,
          CCommandFrame::kFM_Unfiltered)) {
    if (__builtin_fabsf(turnInput) < 1e-5f) {
      x1634_ = 0.f;
    } else {
      x1634_ += input.GetDeltaTime();
    }
    turnInput *= CMath::Clamp(0.f, x1634_ / 0.5f, 1.f);
  }
  float forwardInput = ForwardInput(mgr, input, turnInput);
  float strafeInput = StrafeInput(mgr, input);
  fix_for_octagonal_analog_stick(forwardInput, strafeInput);
  x161c_2_ = mAccelerationChangeTimer > 0.f;

  SetVelocityWR(mgr, GetDampedClampedVelocityWR(mgr, dt));
  const float turnSpeedMultiplier = gpTweakPlayer->GetFreeLookTurnSpeedMultiplier();
  if (mOrbitState != kOS_NoOrbit || __builtin_fabsf(turnInput) < 1e-5f) {
    const float friction = ForRestraint(gpTweakPlayer->mRotationFriction, GetSurfaceRestraint());
    SetAngularVelocityOR(mgr, CAxisAngle(CVector3f(0.f, friction * dt * 60.f * GetAngularVelocityOR(mgr).GetY(), 0.f)));
  }
  const float turnSpeed = turnSpeedMultiplier *
                          (turnInput * ForRestraint(gpTweakPlayer->mRotationMaxSpeed, GetSurfaceRestraint()));
  const float turnDelta = turnSpeed - GetAngularVelocityOR(mgr).GetY();
  const float turnFraction = CMath::FastMax(
      0.f, __builtin_fabsf(turnDelta) /
               (turnSpeedMultiplier *
                ForRestraint(gpTweakPlayer->mRotationMaxSpeed, GetSurfaceRestraint())));
  float turnForce = ForRestraint(gpTweakPlayer->mMaxRotationalAcceleration, GetSurfaceRestraint());
  if (turnDelta < 0.f) {
    turnForce = -turnForce;
  }
  const CVector2f force = Compute2DMovementForce(mgr, forwardInput, strafeInput, dt);
  if (mOrbitState == kOS_NoOrbit) {
    turnForce *= turnFraction;
    ApplyForceOR(mgr, CVector3f(-force.GetX(), 0.f, force.GetY()) + CVector3f(0.f, jumpInput, 0.f),
                 CAxisAngle::ZeroRotation());
    if (turnForce != 0.f) {
      ApplyForceOR(mgr, CVector3f::skZeroVector,
                   CAxisAngle(CVector3f(0.f, 1.f, 0.f) * turnForce));
    }
    CancelDash();
  } else {
    switch (mOrbitState) {
    case kOS_OrbitObject:
    case kOS_OrbitPoint:
    case kOS_OrbitCarcass:
    case kOS_ForcedOrbitObject:
      if (!CheckPostGrapple()) {
        ComputeDash(input, dt, mgr);
      }
      break;
    default:
      break;
    }
    ApplyForceOR(mgr, CVector3f(0.f, jumpInput, 0.f), CAxisAngle::ZeroRotation());
  }
  if (GetVelocityWR(mgr).Magnitude() > 0.1f && mMoveSpeed < 0.1f) {
    mCurAcceleration = 0;
  }
  mSlidingOnWall = false;
  mHitWall = false;
  if (mAccelerationChangeTimer > 0.f) {
    mCurAcceleration = 0;
  } else {
    ++mCurAcceleration;
  }
  mAccelerationChangeTimer = CMath::NeonMax(mAccelerationChangeTimer - dt, 0.f);
  if (!IsPlayerMotionAllowed(mgr)) {
    Stop(mgr);
  }
}

float CPlayerMP1::JumpInput(float dt, const CFinalInput& input, CStateManager& mgr) {
  if (GetMorphBallTransitionState()) {
    return GetGravity() * GetMass(mgr);
  }
  float jumpFactor = 1.f;
  if (!GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit)) {
    switch (GetSurfaceRestraint()) {
    case kSR_Water:
      jumpFactor = gpTweakPlayer->GetWaterJumpFactor();
      break;
    case kSR_Lava:
      jumpFactor = gpTweakPlayer->GetLavaJumpFactor();
      break;
    case kSR_Phazon:
      jumpFactor = gpTweakPlayer->GetPhazonJumpFactor();
      break;
    default:
      break;
    }
  }
  const float verticalJumpAccel = gpTweakPlayer->GetVerticalJumpAccel();
  const float horizontalJumpAccel = gpTweakPlayer->GetHorizontalJumpAccel();
  float doubleJumpImpulse = gpTweakPlayer->GetDoubleJumpImpulse();
  float verticalDoubleJumpAccel = gpTweakPlayer->GetVerticalDoubleJumpAccel();
  float horizontalDoubleJumpAccel = gpTweakPlayer->GetHorizontalDoubleJumpAccel();
  if (mSidewaysDashing) {
    doubleJumpImpulse = gpTweakPlayer->GetSidewaysDoubleJumpImpulse();
    verticalDoubleJumpAccel = gpTweakPlayer->GetSidewaysVerticalDoubleJumpAccel();
    horizontalDoubleJumpAccel = gpTweakPlayer->GetSidewaysHorizontalDoubleJumpAccel();
  }
  if (mDistanceUnderWater >= GetEyeHeight() * 0.8f) {
    doubleJumpImpulse *= jumpFactor;
  }
  if (mMovementState == NPlayer::kMS_ApplyJump) {
    if (gpTweakPlayer->GetMaxDoubleJumpWindow() - gpTweakPlayer->GetMinDoubleJumpWindow() >= mSjTimer &&
        mSjTimer > 0.f && !GetFrozenState() &&
        GetDigitalPressedInput(mgr, input, NControlCommands::kC_JumpOrBoost)) {
      SetMoveState(NPlayer::kMS_Jump, mgr);
      mDashTimer = 0.f;
      mStrafeInputAtDash = StrafeInput(mgr, input);
      const float speed = GetVelocityWR(mgr).GetY();
      ApplyImpulseWR(mgr, CVector3f(0.f, (doubleJumpImpulse - speed) * GetMass(mgr), 0.f),
                     CAxisAngle::ZeroRotation());
      float forward = GetAnalogInput(mgr, input, NControlCommands::kC_Forward);
      if (forward < GetAnalogInput(mgr, input, NControlCommands::kC_Backward)) {
        forward = GetAnalogInput(mgr, input, NControlCommands::kC_Backward);
      }
      return jumpFactor * (GetMass(mgr) * (verticalDoubleJumpAccel -
                                           (verticalDoubleJumpAccel - horizontalDoubleJumpAccel) * forward));
    }
    return GetGravity() * GetMass(mgr);
  }

  if (GetDigitalHeldInput(mgr, input, NControlCommands::kC_JumpOrBoost) ||
      (mMovementState == NPlayer::kMS_Jump && mStartingJumpTimeout >= mMinJumpTimeout &&
       !GetFrozenState())) {
    if (mMovementState != NPlayer::kMS_Jump) {
      if (!GetDigitalPressedInput(mgr, input, NControlCommands::kC_JumpOrBoost)) {
        return 0.f;
      }
      SetMoveState(NPlayer::kMS_Jump, mgr);
      const float speed = GetVelocityWR(mgr).GetY();
      ApplyImpulseWR(mgr, GetMass(mgr) * CVector3f(0.f, -speed, 0.f), CAxisAngle::ZeroRotation());
      return jumpFactor * (verticalJumpAccel * GetMass(mgr));
    }
    float forward = GetAnalogInput(mgr, input, NControlCommands::kC_Forward);
    if (forward < GetAnalogInput(mgr, input, NControlCommands::kC_Backward)) {
      forward = GetAnalogInput(mgr, input, NControlCommands::kC_Backward);
    }
    const float force =
        jumpFactor * (GetMass(mgr) * (verticalJumpAccel - (verticalJumpAccel - horizontalJumpAccel) * forward));
    if (mStartingJumpTimeout < dt) {
      // The last frame gets as much of the jump as is left of it.
      const float fraction = mStartingJumpTimeout / dt;
      return fraction * force + (1.f - fraction) * GetGravity() * GetMass(mgr);
    }
    return force;
  }
  if (mMovementState == NPlayer::kMS_Jump) {
    SetMoveState(NPlayer::kMS_ApplyJump, mgr);
  }
  return 0.f;
}

float CPlayerMP1::GetEyeHeight() const {
  return GetDesiredEyeHeight() + mEyeOffset + mNearPlaneOffset;
}

void CPlayerMP1::SetMoveState(NPlayer::EPlayerMovementState state, CStateManager& mgr) {
  switch (state) {
  case NPlayer::kMS_Jump:
    if (mMovementState == NPlayer::kMS_ApplyJump) {
      DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_b_jump_00_oneshot,
                                                         *GetOwnerGOC(), 0x7f, 0x40, true, 0x7f,
                                                         false, 0));
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skPlayerBumpRumble,
                                             0.2015f);
      mStartingJumpTimeout = gpTweakPlayer->GetAllowedDoubleJumpTime();
      mMinJumpTimeout = gpTweakPlayer->GetAllowedDoubleJumpTime() - gpTweakPlayer->GetMinDoubleJumpTime();
      mSjTimer = 0.f;
    } else if (mMovementState != NPlayer::kMS_Jump) {
      DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_b_jump_01_oneshot,
                                                         *GetOwnerGOC(), 0x7f, 0x40, true, 0x7f,
                                                         false, 0));
      x444_ = 0.01f;
      x448_ = 0.01f;
      x1640_ = false;
      mStartingJumpTimeout = gpTweakPlayer->GetAllowedJumpTime();
      mMinJumpTimeout = gpTweakPlayer->GetAllowedJumpTime() - gpTweakPlayer->GetMinJumpTime();
      if (GameLogicMP1(mgr).GetPlayerState()->GetItemAmount(CPlayerStateMP1::kIT_SpaceJumpBoots) != 0) {
        mSjTimer = gpTweakPlayer->GetMaxDoubleJumpWindow();
      } else {
        mSjTimer = 0.f;
      }
      if (mJumpCameraTimer <= 0.f && mFallCameraTimer <= 0.f) {
        mCameraPitchAtJump = mFreeLookPitchAngle.AsRadians();
        mJumpCameraTimer = 0.01f;
        mCancelCameraPitch = false;
      }
      RemoveMaterial(kMT_GroundCollider, mgr);
    }
    mMovementState = NPlayer::kMS_Jump;
    mSurfaceRestraint = kSR_Air;
    mTimeSinceJump = 0.f;
    break;
  case NPlayer::kMS_Falling:
    if (mMovementState == NPlayer::kMS_OnGround) {
      mStartingJumpTimeout = gpTweakPlayer->GetAllowedLedgeTime();
      mMovementState = NPlayer::kMS_Falling;
      x444_ = 0.01f;
      if (x448_ == 0.f) {
        x448_ = 0.01f;
      }
      x1640_ = false;
      mSjTimer = 0.f;
    }
    break;
  case NPlayer::kMS_FallingMorphed:
    mMovementState = NPlayer::kMS_FallingMorphed;
    mSurfaceRestraint = kSR_Normal;
    break;
  case NPlayer::kMS_OnGround:
    mFallingTime = 0.f;
    mMovementState = NPlayer::kMS_OnGround;
    mStartingJumpTimeout = 0.f;
    mSjTimer = 0.f;
    SetBallJump(false);
    mSurfaceRestraint = kSR_Normal;
    if (mMorphBallState != kMS_Morphed) {
      AddMaterial(kMT_GroundCollider, mgr);
    }
    mCameraPitchAtJump = 0.f;
    mJumpCameraTimer = 0.f;
    x43c_ = 0;
    mFallCameraTimer = 0.f;
    mCancelCameraPitch = false;
    break;
  case NPlayer::kMS_ApplyJump:
    mStartingJumpTimeout = 0.f;
    if (mMovementState != NPlayer::kMS_ApplyJump) {
      mMovementState = NPlayer::kMS_ApplyJump;
      RemoveMaterial(kMT_GroundCollider, mgr);
      if (mJumpCameraTimer <= 0.f && mFallCameraTimer <= 0.f) {
        mCameraPitchAtJump = mFreeLookPitchAngle.AsRadians();
        mFallCameraTimer = 0.01f;
        mCancelCameraPitch = false;
      }
    }
    mSurfaceRestraint = kSR_Air;
    break;
  }
}

// Looks where the player's transform leads, and moves there as far as it is level.
[[gnu::always_inline]] inline void CPlayerMP1::UseDirectionOfTransform() {
  mLookDir = GetTransform().GetColumn(2);
  mMoveDir = mLookDir;
  mMoveDir.SetY(0.f);
  if (mMoveDir.IsNormalizable()) {
    mMoveDir.Normalize();
  }
  mGunDir = mMoveDir;
}

void CPlayerMP1::CalculatePlayerMovementDirection(float dt) {
  if (IsMorphBallTransitioning()) {
    return;
  }
  const CVector3f delta = GetTranslation() - mLastPosForDirCalc;
  if (delta.IsNormalizable() && delta.Magnitude() > 0.02f) {
    mTimeMoving += dt;
    mMoveSpeed = __builtin_fabsf(delta.Magnitude() / dt);
    mLookDir = delta.AsNormalized();
    CVector3f flatDelta(delta.GetX(), 0.f, delta.GetZ());
    if (flatDelta.IsNormalizable()) {
      mFlatMoveSpeed = __builtin_fabsf(flatDelta.Magnitude() / dt);
      flatDelta.Normalize();
      switch (mMorphBallState) {
      case kMS_Morphed:
        if (mFlatMoveSpeed > 0.25f) {
          mMoveDir = flatDelta;
        }
        mGunDir = mMoveDir;
        mLastPosForDirCalc = GetTranslation();
        break;
      case kMS_Unmorphed:
      case kMS_Morphing:
      case kMS_Unmorphing:
        UseDirectionOfTransform();
        mLastPosForDirCalc = GetTranslation();
        break;
      }
    } else {
      if (mMorphBallState != kMS_Morphed) {
        UseDirectionOfTransform();
        mLastPosForDirCalc = GetTranslation();
      }
      mFlatMoveSpeed = 0.f;
    }
  } else {
    mTimeMoving = 0.f;
    switch (mMorphBallState) {
    case kMS_Morphed:
    case kMS_Morphing:
    case kMS_Unmorphing:
      mLookDir = mMoveDir;
      break;
    default:
      UseDirectionOfTransform();
      mLastPosForDirCalc = GetTranslation();
      break;
    }
    mMoveSpeed = 0.f;
    mFlatMoveSpeed = 0.f;
  }
  mMoveDir.SetY(0.f);
  if (mMoveDir.IsNormalizable()) {
    mLookDir.Normalize(); // not the direction that was just made level
  }
}

void CPlayerMP1::UpdatePlayerControlDirection(float dt, CStateManager& mgr) {
  const CVector3f oldDirection = mControlDir;
  const CVector3f oldFlatDirection = mControlDirFlat;
  CalculatePlayerControlDirection(mgr);
  if (mInterpolatingControlDir && mMorphBallState == kMS_Morphed) {
    mControlDirInterpTime += dt;
    if (mControlDirInterpTime > mControlDirInterpDur) {
      mControlDirInterpTime = mControlDirInterpDur;
      DisableControlInterpolation();
    }
    const float blend = CMath::Clamp(-1.f, mControlDirInterpTime / mControlDirInterpDur, 1.f);
    mControlDir = oldDirection * (1.f - blend) + mControlDir * blend;
    mControlDirFlat = oldFlatDirection * (1.f - blend) + mControlDir * blend;
  }
}

[[gnu::always_inline]] inline void CPlayerMP1::UseTransformForControlDirection() {
  mControlDir = GetTransform().GetColumn(2);
  mControlDirFlat = mControlDir;
  mControlDirFlat.SetY(0.f);
  if (mControlDirFlat.IsNormalizable()) {
    mControlDirFlat.Normalize();
  }
}

void CPlayerMP1::CalculatePlayerControlDirection(CStateManager& mgr) {
  if (mControlDirOverride) {
    if (mControlDirOverrideDir.IsNormalizable()) {
      mControlDir = mControlDirOverrideDir.AsNormalized();
      mControlDirFlat = mControlDirOverrideDir;
      mControlDirFlat.SetY(0.f);
      if (mControlDirFlat.IsNormalizable()) {
        mControlDirFlat.Normalize();
      } else {
        mControlDir = CVector3f(0.f, 0.f, 1.f);
        mControlDirFlat = CVector3f(0.f, 0.f, 1.f);
      }
    } else {
      mControlDir = CVector3f(0.f, 0.f, 1.f);
      mControlDirFlat = CVector3f(0.f, 0.f, 1.f);
    }
    return;
  }
  const CVector3f cameraPos =
      mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetTransform().GetColumn(3);
  const CVector3f cameraToPlayer = GetTranslation() - cameraPos;
  if (!cameraToPlayer.IsNormalizable()) {
    mControlDir = CVector3f(0.f, 0.f, 1.f);
    mControlDirFlat = CVector3f(0.f, 0.f, 1.f);
    return;
  }
  CVector3f flatDirection(cameraToPlayer.GetX(), 0.f, cameraToPlayer.GetZ());
  if (!flatDirection.IsNormalizable()) {
    return;
  }
  if (flatDirection.Magnitude() > gpTweakBall->GetBallCameraControlDistance()) {
    mControlDir = cameraToPlayer.AsNormalized();
    if (flatDirection.IsNormalizable()) {
      flatDirection.Normalize();
      switch (mMorphBallState) {
      case kMS_Morphed:
        mControlDirFlat = flatDirection;
        break;
      case kMS_Unmorphed:
      case kMS_Morphing:
      case kMS_Unmorphing:
        UseTransformForControlDirection();
        break;
      }
    } else if (mMorphBallState != kMS_Morphed) {
      UseTransformForControlDirection();
    }
  } else if (mFlatMoveSpeed < 0.25f) {
    mControlDir = cameraToPlayer;
    mControlDirFlat = flatDirection;
  } else if (mMorphBallState != kMS_Morphed) {
    UseTransformForControlDirection();
  }
}

void CPlayerMP1::UpdatePlayerImpartedDirection(const CStateManager& mgr, const CFinalInput& input) {
  if (mMorphBallState != kMS_Morphed) {
    mLeaveMorphDir = mMoveDir;
  } else {
    const float right = GetAnalogInput(mgr, input, NControlCommands::kC_BallRight);
    const float left = GetAnalogInput(mgr, input, NControlCommands::kC_BallLeft);
    const float forward = GetAnalogInput(mgr, input, NControlCommands::kC_BallForward);
    const float backward = GetAnalogInput(mgr, input, NControlCommands::kC_BallBackward);
    if (right > 0.3f || left > 0.3f || forward > 0.3f || backward > 0.3f) {
      if (GetSpeed(mgr) > 0.5f) {
        mLeaveMorphDir = mMoveDir;
      }
    }
  }
}

void CPlayerMP1::UpdatePlayerUnderWaterBubbles(CStateManager& mgr, float dt) {
  if (mUnderWaterBubbles.get() == nullptr) {
    return;
  }
  const bool generate = ShouldGenerateUnderWaterBubbles(mgr);
  if (mMorphBallState != kMS_Morphed && generate) {
    const float turnSpeed =
        CRelAngle::FromRadians(__builtin_fabsf(GetAngularVelocityWR(mgr).GetY())).AsDegrees();
    const float squareSpeed = GetVelocityWR(mgr).MagSquared();
    if (turnSpeed >= 20.f || squareSpeed >= 25.f) {
      mUnderWaterBubbles->Start(*GetOwnerGOC()->EntityGOC(), mgr, static_cast< NScriptEffect::EStartBehavior >(1),
                                mParticleData.mData, 2);
      const CVector3f forward = GetTransform().GetColumn(2);
      const CVector3f position = forward * 1.3f + (CVector3f::skUpVector * 0.75f + GetTranslation());
      mUnderWaterBubbles->SetupTransforms(CTransform4f::Translate(position));
      mUnderWaterBubblesTimer = 0.5f;
    }
  }
  mUnderWaterBubblesTimer = CMath::FastMax(0.f, mUnderWaterBubblesTimer - dt);
  if (!generate || mUnderWaterBubblesTimer <= 0.f) {
    mUnderWaterBubbles->Stop(static_cast< NScriptEffect::EStopBehavior >(0));
  }
  mUnderWaterBubbles->UpdateEffects(mgr, dt);
}

bool CPlayerMP1::ShouldGenerateUnderWaterBubbles(CStateManager& mgr) const {
  if (IsInFluid()) {
    const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
    if (const CScriptWaterMP1* water =
            TCastToConstPtr< CScriptWaterMP1 >(gameLogic.GetObjectById(InFluidId()))) {
      if (water->FluidPlane().GetFluidType() == CFluidPlaneMP1::kFT_NormalWater) {
        float depth;
        if (mMorphBallState == kMS_Morphed) {
          const CVector3f center = mMorphBall->GetBallCenter();
          const float surface = water->GetTriggerBoundsWR().GetMaxPoint().GetY();
          depth = surface - (center.GetY() + mMorphBall->GetBallRadius());
        } else {
          const CTransform4f camera = gameLogic.GetCameraManager()->GetCurrentCameraTransform(mgr);
          depth = water->GetTriggerBoundsWR().GetMaxPoint().GetY() - camera.GetColumn(3).GetY();
        }
        return depth >= 0.9f;
      }
    }
  }
  return false;
}

void CPlayerMP1::UpdateSurfaceNormal(const CStateManager& mgr) {
  mSurfaceNormal = CVector3f(0.f, 1.f, 0.f);
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  NPhysicsTypes::CPhysicsNearList nearList;
  const CVector3f position = GetTranslation();
  const CAABox box(position - CVector3f::skOneVector * 3.f, position + CVector3f::skOneVector * 3.f);
  NPhysicsCollision::FindOverlap(world, box, GetPhysicsObjectId(), nearList);
  CTerrainSurfaceIterator it(nearList, box, position);
  const CIncludeCollisionFilter filter(CCollisionFilterList(0x8000));
  CVector3f sum(0.f, 0.f, 0.f);
  float count = 0.f;
  while (it.NextSurface(mgr)) {
    if (NCollisionUtils::is_floor_normal(it.GetNormal())) {
      const CCollisionMaterial material = it.GetMaterial();
      const CPhysicsObject* object = world.GetPhysicsObjectById(it.GetPhysicsObjectId());
      if (filter.SurfaceCollisionPasses(*object->GetState().GetCollisionObject(), material, it.GetNormal())) {
        const rstl::optional_object< CCollisionTriangle > triangle = it.GetTriangle();
        if (triangle.valid() && NCollisionBoolean::AABox_Triangle(box, triangle->GetPointA(), triangle->GetPointB(),
                                                                  triangle->GetPointC())) {
          sum = sum + it.GetNormal();
          count += 1.f;
        }
      }
    }
  }
  if (count > 0.f) {
    const CVector3f average = sum / count;
    if (average.IsNormalizable()) {
      mSurfaceNormal = average.AsNormalized();
    }
  }
}

float CPlayerMP1::GetBallMaxVelocity() const {
  return gpTweakBall->GetBallTranslationMaxSpeed(GetSurfaceRestraint());
}

float CPlayerMP1::GetFirstPersonMaxVelocity() const {
  return ForRestraint(gpTweakPlayer->mTranslationMaxSpeed, GetSurfaceRestraint());
}

float CPlayerMP1::GetActualFirstPersonMaxVelocity(const CStateManager& mgr, float dt) const {
  const float friction = ForRestraint(gpTweakPlayer->mTranslationFriction, GetSurfaceRestraint()) * dt * 60.f;
  const float mass = GetMass(mgr);
  const float maxSpeed = ForRestraint(gpTweakPlayer->mTranslationMaxSpeed, GetSurfaceRestraint());
  const float acceleration = ForRestraint(gpTweakPlayer->mMaxTranslationalAcceleration, GetSurfaceRestraint());
  return -(mass * friction * maxSpeed / (acceleration * dt) - maxSpeed - friction);
}

float CPlayerMP1::GetActualBallMaxVelocity(const CStateManager& mgr, float dt) const {
  const float friction = gpTweakBall->GetBallTranslationFriction(GetSurfaceRestraint());
  const float mass = GetMass(mgr);
  const float maxSpeed = gpTweakBall->GetBallTranslationMaxSpeed(GetSurfaceRestraint());
  const float acceleration = gpTweakBall->GetMaxBallTranslationAcceleration(GetSurfaceRestraint());
#ifdef REPRIMED
  // A formula for steps of 1/60 s: with shorter ones it came out near 4, and the ball camera divides by what is above
  // 4 - it shook (issue #105).
  dt = 1.f / 60.f;
#endif
  return -(friction * mass * maxSpeed / (acceleration * dt) - maxSpeed - friction);
}

void CPlayerMP1::CollidedWithNew(CStateManager& mgr, const CCollisionInfoList& list) {
  if (mMorphBallState != kMS_Unmorphed) {
    mMorphBall->CollidedWithNew(mgr, list);
  }
  mSlidingOnWall = false;
  for (const CCollisionInfo& info : list.GetInfos()) {
    for (int i = 0; i < info.GetImpactCount(); ++i) {
      const CCollisionContact& contact =
          info.GetImpact(list, i).GetOtherContact(GetOwnerGOC()->GetUniqueId());
      if (NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal())) {
        if (mMovementState == NPlayer::kMS_ApplyJump) {
          mSlidingOnWall = true;
        }
        SetPlayerHitWallDuringMove();
        break;
      }
    }
  }
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  for (const CCollisionInfo& info : list.GetInfos()) {
    TUniqueId platformId = kInvalidUniqueId;
    for (int i = 0; i < info.GetImpactCount(); ++i) {
      const CCollisionContact& contact = info.GetImpact(list, i).GetOtherContact(GetPhysicsObjectId());
      if (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) {
        if (contact.GetMaterial().GetMaterialType() == NCollisionMaterial::kMT_Ice) {
          AcceptScriptMsg(kSM_OnIceSurface, platformId, mgr);
        } else if (contact.GetMaterial().GetMaterialType() == NCollisionMaterial::kMT_MudSlow) {
          AcceptScriptMsg(kSM_OnMudSlowSurface, platformId, mgr);
        } else {
          AcceptScriptMsg(kSM_OnNormalSurface, platformId, mgr);
        }
        const CPhysicsObject* object = GetPhysicsObject(mgr);
        if (object && object->GetState().GetRiderController() == contact.GetPhysicsObjectId()) {
          platformId = contact.GetScriptObjectId();
          break;
        }
      }
    }
    if (CScriptPlatformMP1* platform = TCastToPtr< CScriptPlatformMP1 >(gameLogic.ObjectById(platformId))) {
      platform->AcceptScriptMsg(kSM_AddPlatformRider, GetUniqueId(), mgr);
      AcceptScriptMsg(kSM_AddPlatformRider, platformId, mgr);
    }
  }
}

CTransform4f CPlayerMP1::GetPrimitiveTransform() const {
  return CPhysicsActorMP1::GetPrimitiveTransform();
}

rstl::ncrc_ptr< CCollidableObject > CPlayerMP1::GetCollidableBox() const { return mFirstPersonBox; }

rstl::ncrc_ptr< CCollidableObject > CPlayerMP1::GetCollidableSphere() const {
  return mMorphBall->GetCollisionSphere();
}

rstl::ncrc_ptr< CCollidableObject > CPlayerMP1::GetCollisionPrimitive() const {
  switch (mMorphBallState) {
  case kMS_Morphed:
    return GetCollidableSphere();
  case kMS_Unmorphed:
  case kMS_Morphing:
  case kMS_Unmorphing:
  default:
    return GetCollidableBox();
  }
}

CTransform4f CPlayerMP1::CreateTransformFromMovementDirection() const {
  CVector3f direction = mMoveDir;
  if (direction.IsNormalizable()) {
    direction.Normalize();
  } else {
    direction = CVector3f(-0.f, 0.f, 1.f);
  }
  const CVector3f right(direction.GetZ(), -0.f, -direction.GetX());
  return CTransform4f::FromColumns(right, CVector3f::skUpVector, direction, GetTranslation());
}

void CPlayerMP1::BombJump(const CVector3f& pos, CStateManager& mgr, bool b) {
  if (mMorphBallState != kMS_Morphed ||
      mMorphBall->GetBombJumpState() == CMorphBallMP1::kBJS_BombJumpDisabled) {
    return;
  }
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const float extent = gpTweakPlayer->GetPlayerBallHalfExtent();
  const CVector3f toBall = GetTranslation() + CVector3f(0.f, extent, 0.f) - pos;
  const float maxDistance = gpTweakPlayer->GetBombJumpHeight(); // the names are swapped in the data
  if (!(toBall.MagSquared() < maxDistance * maxDistance) ||
      !(CVector3f::Dot(toBall, CVector3f::skUpVector) >= -extent)) {
    return;
  }
  mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skPlayerBumpRumble, 0.3f);
  x444_ = 0.01f;
  x448_ = 0.01f;
  bool jump = true;
  const bool canJumpAgain = gameLogic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit) &&
                            (CheckSubmerged() || mTripleBombJumpHack);
  if (!canJumpAgain && b) {
    if (x161c_3_) {
      x161c_3_ = false;
    } else {
      jump = false;
    }
  }
  if (mMorphBall->GetSpiderBallState() == CMorphBallMP1::kSBS_Active) {
    x161c_3_ = true;
    jump = true;
  }
  if (jump) {
    SetVelocityWR(mgr, CVector3f(0.f, mMorphBall->CalculateJumpSpeed(mgr), 0.f));
  }
  mMorphBall->SetDisableSpiderBallTime(0.1f);
  mMorphBall->SetTimeSinceBombJump(0.f);
  mMorphBall->CancelBoosting();
  if (mBombJumpCount > 0) {
    if (mBombJumpCount > 2) {
      mBombJumpCount = 0;
      mBombJumpCheckDelayFrames = 0;
      SetBallJump(false);
    } else {
      ++mBombJumpCount;
    }
  } else {
    const CBallCameraMP1* camera = gameLogic.GetCameraManager()->GetBallCamera();
    if (camera->GetTooCloseActorId() != kInvalidUniqueId && camera->GetTooCloseActorDistance() < 5.f) {
      mBombJumpCount = 1;
      mBombJumpCheckDelayFrames = 2;
      SetBallJump(true);
    }
  }
  if (jump) {
    DoSfxEffects(NMP1AudioUtils::CSfxManager::AddEmitter(NMP1AudioSounds::SFXsam_b_bombjump_00_oneshot,
                                                         *GetOwnerGOC(), GetTransform(), CVector3f::skZeroVector,
                                                         false, false, 0x7f, 0));
  }
}

void CPlayerMP1::Teleport(const CTransform4f& xf, CStateManager& mgr, bool resetBallCam) {
  CVector3f direction = xf.GetColumn(2);
  direction.SetY(0.f);
  Stop(mgr);
  if (direction.IsNormalizable()) {
    direction.Normalize();
    SetTransform(CTransform4f::LookAt(CVector3f::skZeroVector, direction, CVector3f::skUpVector, 1.9073486e-06f));
    SetTranslation(xf.GetColumn(3));
    mFreeLookPitchAngle = CRelAngle::FromRadians(0.f);
    mVertFreeLookAngleVel = CRelAngle::FromRadians(0.f);
    if (mFreeLookFilter.get() != nullptr) {
      mFreeLookFilter->ResetTo(0.f);
    }
    mLookDir = direction;
    mMoveDir = direction;
    mGunDir = direction;
    mLastPosForDirCalc = xf.GetColumn(3);
    mMoveSpeed = 0.f;
    mFlatMoveSpeed = 0.f;
    mTimeMoving = 0.f;
    mMoveSpeedAvg.clear();
    mControlDir = direction;
    mControlDirFlat = direction;
  } else {
    SetTranslation(xf.GetColumn(3));
  }
  mStepCameraZBiasDirty = true;
  mEyeOffset = 0.f;
  SetLastNonCollidingState(GetMotionState(mgr));
  SetMoveState(NPlayer::kMS_OnGround, mgr);
  const CTransform4f eyeXf = GetTransform().WithTranslation(GetEyePosition());
  CCameraManagerMP1* const cameras = GameLogicMP1(mgr).GetCameraManager();
  cameras->GetFirstPersonCamera()->Reset(eyeXf, mgr);
  if (resetBallCam) {
    cameras->GetBallCamera()->Reset(eyeXf, mgr);
  }
  ForceGunOrientation(GetTransform(), mgr);
  BreakOrbit(kOB_Respawn, mgr);
}

CVector3f CPlayerMP1::GetEyePosition() const {
  return GetTranslation() + CVector3f(0.f, GetEyeHeight(), 0.f);
}

void CPlayerMP1::UpdateSubmerged(const CStateManager& mgr) {
  mInLava = false;
  mDistanceUnderWater = 0.f;
  if (!IsInFluid() || InFluidId() == kInvalidUniqueId) {
    return;
  }
  if (const CScriptWaterMP1* water =
          TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(InFluidId()))) {
    const CPlane surface(CUnitVector3f(0.f, 1.f, 0.f), water->GetTriggerBoundsWR().GetMaxPoint().GetY());
    mDistanceUnderWater = -surface.GetHeight(GetTranslation());
    const CFluidPlaneMP1::EFluidType type = water->FluidPlane().GetFluidType();
    mInLava = type == CFluidPlaneMP1::kFT_Lava || type == CFluidPlaneMP1::kFT_ThickLava;
  }
}

float CPlayerMP1::GetStepDownHeight() const {
  if (mMovementState == NPlayer::kMS_Jump) {
    return -1.f;
  }
  if (mMovementState == NPlayer::kMS_ApplyJump) {
    return 0.1f;
  }
  return CPhysicsActorMP1::GetStepDownHeight();
}

float CPlayerMP1::GetStepUpHeight() const {
  if (mMovementState == NPlayer::kMS_Jump || mMovementState == NPlayer::kMS_ApplyJump) {
    return 0.3f;
  }
  return CPhysicsActorMP1::GetStepUpHeight();
}

CVector3f CPlayerMP1::GetBallPosition() const {
  return GetTranslation() + CVector3f(0.f, gpTweakPlayer->GetPlayerBallHalfExtent(), 0.f);
}

void CPlayerMP1::ResetToTweaks(CStateManager& mgr) {
  x1074_2_ = true;
  mCanEnterMorphBall = true;
  mCanLeaveMorphBall = true;
  mSpiderBallControlXY = false;
  mControlDirOverride = false;
  mExtendTargetDistance = false;
  mOutOfBallLookAtHint = false;
  mDisableInput = false;
  mOutOfBallLookAtHintActor = false;
  x1077_2_ = false;
  mMorphBall->SetBoostEnabled(true);
  DisableControlInterpolation();
}

bool CPlayerMP1::OverridePlayerInfo(const CScriptPlayerHintMP1* hint, CStateManager& mgr) {
  x1074_2_ = (hint->GetOverrideFlags() & 0x1) != 0;
  mCanEnterMorphBall = !(hint->GetOverrideFlags() & 0x40);
  mCanLeaveMorphBall = !(hint->GetOverrideFlags() & 0x20);
  mControlDirOverride = (hint->GetOverrideFlags() & 0x2) != 0;
  if (mControlDirOverride) {
    mControlDirOverrideDir = hint->GetTransform().GetColumn(2);
  }
  mExtendTargetDistance = (hint->GetOverrideFlags() & 0x4) != 0;
  mOutOfBallLookAtHint = (hint->GetOverrideFlags() & 0x8) != 0;
  mSpiderBallControlXY = (hint->GetOverrideFlags() & 0x10) != 0;
  mDisableInput = (hint->GetOverrideFlags() & 0x80) != 0;
  mOutOfBallLookAtHintActor = (hint->GetOverrideFlags() & 0x4000) != 0;
  x1077_2_ = (hint->GetOverrideFlags() & 0x8000) != 0;
  mMorphBall->SetBoostEnabled(!(hint->GetOverrideFlags() & 0x100));
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  bool switchedVisor = false;
  if (hint->GetOverrideFlags() & 0x200) {
    if (gameLogic.PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_CombatVisor)) {
      gameLogic.PlayerState()->StartTransitionToVisor(mgr, CPlayerStateMP1::kPV_Combat);
    }
    switchedVisor = true;
  }
  if (hint->GetOverrideFlags() & 0x400) {
    if (gameLogic.PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_ScanVisor)) {
      gameLogic.PlayerState()->StartTransitionToVisor(mgr, CPlayerStateMP1::kPV_Scan);
    }
    switchedVisor = true;
  }
  if (hint->GetOverrideFlags() & 0x800) {
    if (gameLogic.PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_ThermalVisor)) {
      gameLogic.PlayerState()->StartTransitionToVisor(mgr, CPlayerStateMP1::kPV_Thermal);
    }
    switchedVisor = true;
  }
  if (hint->GetOverrideFlags() & 0x1000) {
    if (gameLogic.PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_XRayVisor)) {
      gameLogic.PlayerState()->StartTransitionToVisor(mgr, CPlayerStateMP1::kPV_XRay);
    }
    switchedVisor = true;
  }
  return switchedVisor;
}

void CPlayerMP1::UpdatePlayerHints(CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  bool removedHint = false;
  for (auto it = mPlayerHints.begin(); it != mPlayerHints.end();) {
    if (TCastToPtr< CScriptPlayerHintMP1 >(gameLogic.ObjectById(it->second)) == nullptr) {
      it = mPlayerHints.erase(it, it + 1);
      removedHint = true;
    } else {
      ++it;
    }
  }
  bool needsNewHint = false;
  if (!mPlayerHintsToRemove.empty()) {
    for (auto id = mPlayerHintsToRemove.begin(); id != mPlayerHintsToRemove.end(); ++id) {
      const TUniqueId uid = *id;
      const CScriptPlayerHintMP1* hint = TCastToConstPtr< CScriptPlayerHintMP1 >(gameLogic.GetObjectById(uid));
      if (hint && (hint->GetSenderCount() == 0 || hint->GetDeactivated())) {
        for (auto it = mPlayerHints.begin(); it != mPlayerHints.end(); ++it) {
          if (it->second == uid) {
            mPlayerHints.erase(it, it + 1);
            if (uid == mPlayerHint) {
              needsNewHint = true;
            }
            break;
          }
        }
      }
    }
    mPlayerHintsToRemove = rstl::growable_reserved_vector< TUniqueId, 64 >();
  }
  bool addedHint = false;
  if (!mPlayerHintsToAdd.empty()) {
    for (auto id = mPlayerHintsToAdd.begin(); id != mPlayerHintsToAdd.end(); ++id) {
      const TUniqueId uid = *id;
      const CScriptPlayerHintMP1* hint = TCastToConstPtr< CScriptPlayerHintMP1 >(gameLogic.GetObjectById(uid));
      if (hint) {
        bool exists = false;
        for (auto it = mPlayerHints.begin(); it != mPlayerHints.end(); ++it) {
          if (it->second == uid) {
            exists = true;
            break;
          }
        }
        if (!exists) {
          mPlayerHints.push_back(rstl::pair< int, TUniqueId >(hint->GetPriority(), uid));
          addedHint = true;
        }
      }
    }
    mPlayerHintsToAdd.clear();
  }
  if (!removedHint && !needsNewHint && !addedHint) {
    return;
  }
  rstl::sort(mPlayerHints.begin(), mPlayerHints.end(),
             rstl::pair_sorter_finder< rstl::pair< int, TUniqueId >, rstl::less< int > >());
  if ((!removedHint && !needsNewHint) || !mPlayerHints.empty()) {
    for (auto it = mPlayerHints.begin(); it != mPlayerHints.end(); ++it) {
      CScriptPlayerHintMP1* hint = TCastToPtr< CScriptPlayerHintMP1 >(gameLogic.ObjectById(it->second));
      if (hint && hint->GetAreaId() == gameLogic.GetCurrentAreaId()) {
        if (mPlayerHint != hint->GetUniqueId()) {
          mPlayerHint = hint->GetUniqueId();
          mPlayerHintPriority = hint->GetPriority();
          if (OverridePlayerInfo(hint, mgr)) {
            ReallyRemovePlayerHint(mPlayerHint, mgr);
          }
        }
        return;
      }
    }
  }
  mPlayerHint = kInvalidUniqueId;
  mPlayerHintPriority = 1000;
  ResetToTweaks(mgr);
}

void CPlayerMP1::ReallyRemovePlayerHint(TUniqueId id, CStateManager& mgr) {
  if (CScriptPlayerHintMP1* hint = TCastToPtr< CScriptPlayerHintMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    if (rstl::find(mPlayerHintsToRemove.begin(), mPlayerHintsToRemove.end(), id) == mPlayerHintsToRemove.end() &&
        mPlayerHintsToRemove.size() != mPlayerHintsToRemove.capacity()) {
      mPlayerHintsToRemove.push_back(id);
      hint->ClearSenders();
      hint->SetDeactivated();
    }
  }
}

void CPlayerMP1::AddPlayerHint(TUniqueId id, CStateManager& mgr) {
  if (TCastToPtr< CScriptPlayerHintMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    for (auto it = mPlayerHintsToAdd.begin(); it != mPlayerHintsToAdd.end(); ++it) {
      if (*it == id) {
        return;
      }
    }
    if (mPlayerHintsToAdd.size() != mPlayerHintsToAdd.capacity() && mPlayerHints.size() != mPlayerHints.capacity()) {
      mPlayerHintsToAdd.push_back(id);
    }
  }
}

void CPlayerMP1::DeletePlayerHint(TUniqueId id, CStateManager& mgr) {
  if (TCastToPtr< CScriptPlayerHintMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    if (rstl::find(mPlayerHintsToRemove.begin(), mPlayerHintsToRemove.end(), id) == mPlayerHintsToRemove.end() &&
        mPlayerHintsToRemove.size() != mPlayerHintsToRemove.capacity()) {
      mPlayerHintsToRemove.push_back(id);
    }
  }
}

float CPlayerMP1::UpdateCameraBob(float dt, CStateManager& mgr) {
#ifdef REPRIMED
  reprimed_player_frame(this, &mgr);
#endif
  const CVector3f velocity = GetVelocityWR(mgr);
  float magnitude;
  CPlayerCameraBobMP1::ECameraBobState state;
  if (GetDigitalHeldInput(mgr, mgr.GetFinalInput(), NControlCommands::kC_OrbitObject) ||
      mOrbitState != kOS_NoOrbit) {
    state = CPlayerCameraBobMP1::kCBS_Orbit;
    const float rightSpeed = CVector3f::Dot(GetTransform().GetColumn(0), velocity);
    const float forwardSpeed = CVector3f::Dot(GetTransform().GetColumn(2), velocity);
    const float maxSpeed = GetActualFirstPersonMaxVelocity(mgr, dt);
    const float strafeSpeed = skStrafeDistances[GetSurfaceRestraint()];
    const float maxMagnitude = CMath::SqrtF(maxSpeed * maxSpeed + strafeSpeed * strafeSpeed);
    magnitude = CMath::SqrtF(rightSpeed * rightSpeed + forwardSpeed * forwardSpeed) / maxMagnitude *
                CPlayerCameraBobMP1::GetOrbitBobScale();
    magnitude = rstl::min_val(magnitude, CPlayerCameraBobMP1::GetMaxOrbitBobScale());
    if (magnitude < 0.01f) {
      magnitude = 0.f;
    }
  } else {
    const float forwardSpeed = CVector3f::Dot(GetTransform().GetColumn(2), velocity);
    state = CPlayerCameraBobMP1::kCBS_Walk;
    magnitude = __builtin_fabsf(forwardSpeed / GetActualFirstPersonMaxVelocity(mgr, dt));
    if (magnitude < 0.01f) {
      if (!mAimingCursor.GetCursor2D().IsNormalizable()) {
        state = CPlayerCameraBobMP1::kCBS_WalkNoBob;
        magnitude = 0.f;
      }
    }
  }
  if (mMovementState != NPlayer::kMS_OnGround) {
    state = CPlayerCameraBobMP1::kCBS_InAir;
    magnitude = 0.f;
  } else if (magnitude < 0.01f) {
    if (mGun->GetFiring() != 0) {
      state = CPlayerCameraBobMP1::kCBS_GunFireNoBob;
      magnitude = 0.f;
    } else if (__builtin_fabsf(GetAngularVelocityOR(mgr).Magnitude()) > 0.01f) {
      state = CPlayerCameraBobMP1::kCBS_TurningNoBob;
      magnitude = 0.f;
    }
  }
  if (mInFreeLook || mLookButtonHeld) {
    const CGameOptionsMP1::EControlScheme scheme = gpGameState->GetGameOptions().GetCurrentControllerScheme();
    if (scheme == CGameOptionsMP1::kCS_Hybrid || scheme == CGameOptionsMP1::kCS_Classic) {
      state = CPlayerCameraBobMP1::kCBS_FreeLookNoBob;
      magnitude = 0.f;
    }
  }
  if (mOrbitState == kOS_Grapple) {
    state = CPlayerCameraBobMP1::kCBS_GrappleNoBob;
    magnitude = 0.f;
  }
  if (mScanState == kSS_ScanComplete) {
    magnitude = 0.f;
  }
  if (mDoneSidewaysDashing) {
    state = CPlayerCameraBobMP1::kCBS_FreeLookNoBob;
    magnitude *= 0.1f;
    if (mMovementState == NPlayer::kMS_OnGround) {
      mDoneSidewaysDashing = false;
    }
  }
  const CCameraManagerMP1* cameras = GameLogicMP1(mgr).GetCameraManager();
  if (cameras->IsInCinematicCamera()) {
    magnitude = 0.f;
  }
  magnitude *= cameras->GetFirstPersonPitchFactor();
  magnitude *= CMath::Clamp(0.f, 1.f - x160c_, 1.f);
  mCameraBob->SetPlayerVelocity(velocity);
  mCameraBob->SetState(state, mgr, *this);
  mCameraBob->SetBobMagnitude(magnitude);
  mCameraBob->SetBobTimeScale(CPlayerCameraBobMP1::GetSlowSpeedPeriodScale() +
                              (1.f - CPlayerCameraBobMP1::GetSlowSpeedPeriodScale()) * magnitude);
  mCameraBob->Update(dt, mgr, *this);
  return magnitude;
}

// The state of the morph ball's transitions; its parameter's 2 is the animation that gets ready for one.
static const int skBallTransitionState = 0x746d441a;

void CPlayerMP1::SetupReadyAnimation(CStateManager& mgr) {
  if (HasAnimation()) {
    const rstl::pair< float, int > anim = AnimationData()->FindFirstPASAnimation(
        CPASAnimParmData(skBallTransitionState, CPASAnimParm::FromEnum(2)), 100.f);
    AnimationData()->SetAnimation(
        CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::kL_No, false));
    ModelData()->AdvanceAnimation(0.f, mgr, *GetOwnerGOC()->EntityGOC()->GetArea());
    AnimationData()->SetIsAnimating(false);
  }
}

int CPlayerMP1::ChooseTransitionToAnimation(const CStateManager& mgr, float dt) const {
  if (mMovementState == NPlayer::kMS_ApplyJump) {
    return 3;
  }
  const CVector3f& velocity = GetVelocityWR(mgr);
  const CVector3f localVelocity = GetTransform().TransposeRotate(velocity);
  const CVector3f flatVelocity(localVelocity.GetX(), 0.f, localVelocity.GetZ());
  const float speed = flatVelocity.Magnitude();
  if (speed > 1.f) {
    const float twoPi = 2.f * CMath::skPi;
    float angle = atan2(flatVelocity.GetX(), flatVelocity.GetZ());
    if (angle > twoPi) {
      angle -= float(int(angle * (1.f / twoPi))) * twoPi;
    } else if (angle < 0.f) {
      angle = angle - float(int(angle * (1.f / twoPi))) * twoPi + twoPi;
    }
    const float degrees = CRelAngle::FromRadians(angle).AsDegrees();
    const float maxSpeed = GetActualFirstPersonMaxVelocity(mgr, dt);
    if (degrees > 315.f || degrees < 45.f) {
      return speed < 0.5f * maxSpeed ? 0 : 4;
    }
    return 1;
  }
  return 2;
}

int CPlayerMP1::ChooseTransitionFromAnimation(float dt, bool& loop, CStateManager& mgr) const {
  int anim = 12;
  const CVector3f& velocity = GetVelocityWR(mgr);
  const CVector3f flatVelocity(velocity.GetX(), 0.f, velocity.GetZ());
  loop = false;
  if (flatVelocity.IsNormalizable()) {
    const float speed = flatVelocity.Magnitude();
    const float maxSpeed = GetActualFirstPersonMaxVelocity(mgr, dt);
    if (speed > 0.2f * maxSpeed) {
      loop = true;
      anim = 15;
      if (speed >= maxSpeed) {
        anim = 13;
      }
      const CBallCameraMP1* camera = GameLogicMP1(mgr).GetCameraManager()->GetBallCamera();
      if (CVector3f::Dot(camera->GetTransform().GetColumn(2), flatVelocity) < -0.5f) {
        anim = 12;
      }
    }
  }
  return anim;
}

// What the ball can stand up on when it leaves the ground's height open.
static const CMaterialListMP1 skBallTransitionInclude(kMT_Solid);
static const CMaterialListMP1 skBallTransitionExclude(kMT_ProjectilePassthrough, kMT_CameraPassthrough, kMT_Player,
                                                      kMT_Character);
static const CMaterialFilterMP1 skBallTransitionCollide =
    CMaterialFilterMP1::MakeIncludeExclude(skBallTransitionInclude, skBallTransitionExclude);

void CPlayerMP1::TransitionToMorphBallState(float dt, CStateManager& mgr) {
  mMorphBall->ResetTransitionToMorphBallRotation();
  mBallTransitionAnim = ChooseTransitionToAnimation(mgr, dt);
  mTransitionVel = GetVelocityWR(mgr).Magnitude();
  if (HasAnimation()) {
    CAnimDataMP1* animData = AnimationData();
    const rstl::pair< float, int > anim = animData->FindFirstPASAnimation(
        CPASAnimParmData(skBallTransitionState, CPASAnimParm::FromEnum(mBallTransitionAnim)), 100.f);
    animData->SetAnimation(CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::kL_No, false));
  }
  HasModelData(); // what the GameCube game did with it is gone
  SetConstantForceWR(mgr, CVector3f::skZeroVector);
  Stop(mgr);
  SetMorphBallState(kMS_Morphing, mgr);
  SetCameraState(kCS_Transitioning, mgr);
  mLookDir = GetTransform().GetColumn(2);
  mMoveDir = mLookDir;
  mMoveDir.SetY(0.f);
  if (mMoveDir.IsNormalizable()) {
    mMoveDir.Normalize();
  } else {
    mLookDir = CVector3f(0.f, 0.f, 1.f);
    mMoveDir = CVector3f(0.f, 0.f, 1.f);
  }
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  CBallCameraMP1* ballCamera = gameLogic.GetCameraManager()->GetBallCamera();
  gameLogic.GetCameraManager()->CancelInterpolation(mgr, ballCamera->GetUniqueId());
  if (!gameLogic.GetCameraManager()->GetOverridingCameraHintActive(mgr)) {
    gameLogic.GetCameraManager()->ResetCameraHint(mgr);
    ballCamera->SetState(CBallCameraMP1::kBCS_ToBall, mgr);
    HolsterGun(mgr);
  } else {
    ballCamera->SetState(CBallCameraMP1::kBCS_Default, mgr);
    SetCameraState(kCS_Ball, mgr);
    const CTransform4f xf = gameLogic.GetCameraManager()->GetFirstPersonCamera()->GetTransform();
    ballCamera->SetTransform(xf);
    ballCamera->ForceCollidersPosition(xf.GetTranslation(), mgr);
    gameLogic.GetCameraManager()->ResetCameraHint(mgr);
    ballCamera->InterpolateFOV(gameLogic.GetCameraManager()->GetFirstPersonCamera()->GetFov(),
                               CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(), 1.f, 0.f);
    HolsterGunNow(mgr);
  }
  BreakOrbit(kOB_EnterMorphBall, mgr);
  mGun->CancelFiring(mgr, *this);
}

void CPlayerMP1::TransitionFromMorphBallState(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  mBallTransitionAnim = 14;
  const CVector3f& velocity = GetVelocityWR(mgr);
  mTransitionVel = CVector2f(velocity.GetX(), velocity.GetZ()).Magnitude();
  if (mTransitionVel < 1.f) {
    mBallTransitionAnim = 5;
  }
  if (mMovementState != NPlayer::kMS_OnGround) {
    const CVector3f ballPos = GetBallPosition();
    if (gameLogic.LineOfSightTest(ballPos, ballPos + CVector3f(0.f, -7.f, 0.f), skBallTransitionCollide, this)) {
      mBallTransitionAnim = 7;
    }
  }
  if (HasAnimation()) {
    CAnimDataMP1* animData = AnimationData();
    const rstl::pair< float, int > anim = animData->FindFirstPASAnimation(
        CPASAnimParmData(skBallTransitionState, CPASAnimParm::FromEnum(mBallTransitionAnim)), 100.f);
    animData->SetAnimation(CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::kL_No, false));
  }
  HasModelData();
  SetMorphBallState(kMS_Unmorphing, mgr);
  mMorphBall->LeaveMorphBallState(mgr);
  CBallCameraMP1* ballCamera = gameLogic.GetCameraManager()->GetBallCamera();
  gameLogic.GetCameraManager()->CancelInterpolation(
      mgr, gameLogic.GetCameraManager()->GetFirstPersonCamera()->GetUniqueId());
  CVector3f camToPlayer = GetTranslation() - ballCamera->GetTranslation();
  camToPlayer.SetY(0.f);
  if (camToPlayer.IsNormalizable()) {
    camToPlayer.Normalize();
    CVector3f direction = mLeaveMorphDir;
    CVector3f lookFlat = mLookDir;
    lookFlat.SetY(0.f);
    if (!lookFlat.IsNormalizable() || lookFlat.Magnitude() < 0.1f) {
      direction = camToPlayer;
    }
    if (mOutOfBallLookAtHint) {
      if (const CScriptPlayerHintMP1* hint =
              TCastToConstPtr< CScriptPlayerHintMP1 >(gameLogic.GetObjectById(mPlayerHint))) {
        CVector3f delta = hint->GetTranslation() - GetTranslation();
        delta.SetY(0.f);
        if (delta.IsNormalizable()) {
          direction = delta.AsNormalized();
        }
      }
    }
    if (mOutOfBallLookAtHintActor) {
      if (const CScriptPlayerHintMP1* hint =
              TCastToConstPtr< CScriptPlayerHintMP1 >(gameLogic.GetObjectById(mPlayerHint))) {
        if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(gameLogic.GetObjectById(hint->GetActorId()))) {
          CVector3f delta = actor->GetOrbitPosition(mgr) - GetTranslation();
          delta.SetY(0.f);
          if (delta.IsNormalizable()) {
            direction = delta.AsNormalized();
          }
        }
      }
    }
    if (acosf(CMath::Clamp(-1.f, CVector3f::Dot(direction, camToPlayer), 1.f)) < CMath::skPi / 1.2f ||
        mOutOfBallLookAtHintActor) {
      SetTransform(CTransform4f::LookAt(GetTranslation(), GetTranslation() + direction, CVector3f::skUpVector,
                                        1.9073486e-06f));
    } else {
      SetTransform(CTransform4f::LookAt(GetTranslation(), GetTranslation() + camToPlayer, CVector3f::skUpVector,
                                        1.9073486e-06f));
      UpdateArmAndGunTransforms(0.01f, mgr);
    }
  } else {
    SetTransform(CreateTransformFromMovementDirection());
  }
  const TUniqueId closeActorId = gameLogic.GetCameraManager()->GetBallCamera()->GetTooCloseActorId();
  if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(gameLogic.GetObjectById(closeActorId))) {
    if (ballCamera->GetTooCloseActorDistance() < 20.f && ballCamera->GetTooCloseActorDistance() > 1.f) {
      CVector3f delta = actor->GetTranslation() - GetTranslation();
      delta.SetY(0.f);
      CVector3f camDelta = actor->GetTranslation() - ballCamera->GetTranslation();
      camDelta.SetY(0.f);
      if (delta.IsNormalizable() && camDelta.IsNormalizable()) {
        delta.Normalize();
        CVector3f cameraLook = ballCamera->GetTransform().GetColumn(2);
        cameraLook.SetY(0.f);
        cameraLook.Normalize();
        camDelta.Normalize();
        if (CVector3f::Dot(delta, camDelta) >= 0.3f && CVector3f::Dot(camDelta, cameraLook) >= 0.7f) {
          SetTransform(CTransform4f::LookAt(GetTranslation(), GetTranslation() + delta, CVector3f::skUpVector,
                                            1.9073486e-06f));
        }
      }
    }
  }
  ForceGunOrientation(GetTransform(), mgr);
  DrawGun(mgr);
  gameLogic.GetCameraManager()->GetBallCamera()->SetState(CBallCameraMP1::kBCS_FromBall, mgr);
  ClearForcesAndTorques(mgr);
  SetAngularVelocityWR(mgr, CAxisAngle::ZeroRotation());
  const bool wasOffGround = !GetMaterialList().HasMaterial(kMT_GroundCollider);
  AddMaterial(kMT_GroundCollider, mgr);
  SetConstantForceWR(mgr, CVector3f::skZeroVector);
  SetCameraState(kCS_Transitioning, mgr);
  mTransitionFilterTimer = 0.01f;
  mBallTransitionStage = 0;
  x7a4_ = 0;
  if (!gameLogic.GetCameraManager()->GetBallCamera()->PrecalculateBallToFirstTransition(mgr)) {
    mTransitionFilterTimer = 0.95f;
    LeaveMorphBallState(mgr, wasOffGround);
  }
}

void CPlayerMP1::LeaveMorphBallState(CStateManager& mgr, bool offGround) {
  mTransitionModels.clear();
  SetConstantForceWR(mgr, CVector3f::skZeroVector);
  SetCollisionObject(mgr, GetCollidableBox());
  if (offGround) {
    RemoveMaterial(kMT_GroundCollider, mgr);
    SetMovementType(mgr, CPhysicsActorMP1::kMT_OffGround);
  } else if (mMovementState == NPlayer::kMS_OnGround) {
    AddMaterial(kMT_GroundCollider, mgr);
    SetMovementType(mgr, CPhysicsActorMP1::kMT_OnGround);
  } else {
    SetMovementType(mgr, CPhysicsActorMP1::kMT_OffGround);
  }
  SetMorphBallState(kMS_Unmorphed, mgr);
  SetHudDisable(1.1920929e-07f, 0.f, 2.f, kHD_Default);
  SetHudDisable(1.1920929e-07f, 0.f, 2.f, kHD_Default);
  SetupReadyAnimation(mgr);
  Stop(mgr);
  mFreeLookYawAngle = CRelAngle::FromRadians(0.f);
  mHorizFreeLookAngleVel = CRelAngle::FromRadians(0.f);
  mFreeLookPitchAngle = CRelAngle::FromRadians(0.f);
  mVertFreeLookAngleVel = CRelAngle::FromRadians(0.f);
  mMorphBall->LeaveMorphBallState(mgr);
  CCameraManagerMP1* cameras = GameLogicMP1(mgr).GetCameraManager();
  cameras->CancelInterpolation(mgr, cameras->GetFirstPersonCamera()->GetUniqueId());
  cameras->GetBallCamera()->SetState(CBallCameraMP1::kBCS_Default, mgr);
  SetCameraState(kCS_FirstPerson, mgr);
  cameras->GetFirstPersonCamera()->DeferBallTransitionProcessing();
  cameras->GetFirstPersonCamera()->Think(0.f, mgr);
  ForceGunOrientation(GetTransform(), mgr);
  DrawGun(mgr);
  rstl::optional_object< CVector3f > offset;
  RS14_CheckCollisionForMorphballTransformation(mgr, GetCollidableBox(), offset);
  if (offset.valid()) {
    SetTranslation(GetTranslation() + *offset);
  }
}

void CPlayerMP1::ResetBallCamera(CStateManager& mgr) {
  CBallCameraMP1* ballCamera = GameLogicMP1(mgr).GetCameraManager()->GetBallCamera();
  SetCameraState(kCS_Ball, mgr);
  ballCamera->SetState(CBallCameraMP1::kBCS_Default, mgr);
}

void CPlayerMP1::EnterMorphBallState(CStateManager& mgr) {
  SetMorphBallState(kMS_Morphed, mgr);
  RemoveMaterial(kMT_GroundCollider, mgr);
  SetCollisionObject(mgr, mMorphBall->GetCollisionSphere());
  SetMovementType(mgr, CPhysicsActorMP1::kMT_Swept);
  mTransitionModels.clear();
  SetAngularVelocityOR(
      mgr, CAxisAngle(CVector3f(GetVelocityWR(mgr).Magnitude() / gpTweakPlayer->GetPlayerBallHalfExtent(), 0.f, 0.f)));
  mMorphBall->EnterMorphBallState(mgr);
  mMorphBall->TakeDamage(-1.f);
  mMorphBall->SetDisableSpiderBallTime(0.f);
  GameLogicMP1(mgr).PlayerState()->StartTransitionToVisor(mgr, CPlayerStateMP1::kPV_Combat);
  rstl::optional_object< CVector3f > offset;
  RS14_CheckCollisionForMorphballTransformation(mgr, mMorphBall->GetCollisionSphere(), offset);
  if (offset.valid()) {
    SetTranslation(GetTranslation() + *offset);
  }
}

void CPlayerMP1::InitialiseAnimation() {
  if (HasAnimation()) {
    CAnimDataMP1* animData = AnimationData();
    const rstl::pair< float, int > anim = animData->FindFirstPASAnimation(
        CPASAnimParmData(skBallTransitionState, CPASAnimParm::FromEnum(2)), 100.f);
    animData->SetAnimation(CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::kL_Default, false));
  }
}

void CPlayerMP1::UpdateTransitionFilter(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  NCameraFilterMP1::CCameraFilterPass& filter =
      gameLogic.CameraFilterPass(CStateManagerGameLogicMP1::kCFS_Eight);
  if (mTransitionFilterTimer <= 0.f) {
    filter.DisableFilter(0.f);
    return;
  }
  mTransitionFilterTimer += dt;
  if (mTransitionFilterTimer > 1.25f || gameLogic.GetCameraManager()->IsInCinematicCamera()) {
    mTransitionFilterTimer = 0.f;
    filter.DisableFilter(0.f);
    return;
  }
  if (mTransitionFilterTimer < 0.95f) {
    return;
  }
  CColor4f color = CColor4f::FromBytes(255, 223, 137, 255);
  const float time = mTransitionFilterTimer - 0.95f;
  if (time < 0.1f) {
    color.SetAlpha(time * 0.3f / 0.1f);
  } else if (time >= 0.15f) {
    color.SetAlpha((1.f - CMath::Clamp(-1.f, (time - 0.15f) / 0.15f, 1.f)) * 0.3f);
  } else {
    color.SetAlpha(0.3f);
  }
  filter.SetFilter(NCameraFilterMP1::CCameraFilterPass::kFT_Add,
                   NCameraFilterMP1::CCameraFilterPass::kFS_ScanLinesEven, 0.f, color,
                   rstl::optional_object< CToken >(),
                   rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
}

void CPlayerMP1::UpdateMorphBallTransition(float dt, CStateManager& mgr) {
  const EPlayerMorphBallStateMP1 morphState = mMorphBallState;
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (morphState != kMS_Morphing && morphState != kMS_Unmorphing) {
    CPlayerStateMP1::EPlayerSuit suit = gameLogic.GetPlayerState()->GetCurrentSuitRaw();
    if (gameLogic.GetPlayerState()->IsRenderFusionSuit()) {
      suit = CPlayerStateMP1::EPlayerSuit(suit + 4);
    }
    if (mTransitionSuit == suit) {
      return;
    }
    mTransitionSuit = suit;
    const CAnimResMPT res(mAnimRes.GetId(), mAnimRes.GetScale(),
                          CPlayerStateMP1::GetTransitionSuitTypeNameFromEnum(suit).GetString(),
                          mAnimRes.GetDefaultAnim().GetString(), mAnimRes.GetIsLoop());
    SetModelData(CModelDataMP1(mgr, *GetOwnerGOC(), res, CAnimDataMP1::ETransformMode(0),
                               CModelLightingDataMP1::Default()),
                 mgr);
    ModelData()->SetCurrentAreaId(mgr, GetAreaId());
    SetupReadyAnimation(mgr);
    return;
  }
  if (morphState == kMS_Morphing) {
    mMorphBall->SetBallLightActive(mgr, mMorphTime >= 40.f / 60.f);
  } else if (morphState == kMS_Unmorphing && HasModelData()) {
    mMorphBall->SetBallLightActive(mgr, false);
    CAnimDataMP1* animData = AnimationData();
    if (mBallTransitionAnim != 5 && mBallTransitionAnim != 7) {
      if (mBallTransitionAnim == 14) {
        const float timeRemaining = animData->GetAnimTimeRemaining(false);
        if (timeRemaining / animData->GetAnimationDuration(mBallTransitionAnim) < 0.5f) {
          bool loop = false;
          mBallTransitionAnim = ChooseTransitionFromAnimation(dt, loop, mgr);
          if (HasAnimation()) {
            const rstl::pair< float, int > anim = animData->FindFirstPASAnimation(
                CPASAnimParmData(skBallTransitionState, CPASAnimParm::FromEnum(mBallTransitionAnim)), 100.f);
            animData->SetAnimation(CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::ELoop(loop), false));
          }
        }
      } else {
        const float maxSpeed = GetActualFirstPersonMaxVelocity(mgr, dt);
        const CVector3f& velocity = GetVelocityWR(mgr);
        const float speed = CVector2f(velocity.GetX(), velocity.GetZ()).Magnitude();
        if (speed < 1.f || __builtin_fabsf(mTransitionVel - speed) > maxSpeed * 0.4f) {
          bool loop = false;
          const int nextAnim = ChooseTransitionFromAnimation(dt, loop, mgr);
          if (HasAnimation() && mBallTransitionAnim != nextAnim && mBallTransitionAnim != 7) {
            mBallTransitionAnim = nextAnim;
            const rstl::pair< float, int > anim = animData->FindFirstPASAnimation(
                CPASAnimParmData(skBallTransitionState, CPASAnimParm::FromEnum(nextAnim)), 100.f);
            animData->SetAnimation(CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::ELoop(loop), false));
            mTransitionVel = speed;
          }
        }
      }
    }
  }
  const CAdvancementDeltas deltas = UpdateAnimation(dt, mgr, true);
  MoveInOneFrameOR(mgr, deltas.mPosDelta, dt);
  RotateInOneFrameOR(mgr, deltas.mRotDelta, dt);
  mMorphTime = rstl::min_val(mMorphTime + dt, mMorphDuration);
  if ((!(mMorphTime > dt + dt) || !(mMorphTime / mMorphDuration < 0.7f)) && !mTransitionModels.empty()) {
    mTransitionModels.erase(mTransitionModels.begin());
  }
  CGameArea& area = *GetOwnerGOC()->EntityGOC()->GetArea();
  for (int i = 0; i < mTransitionModels.size(); ++i) {
    mTransitionModels[i]->AdvanceAnimation(dt, mgr, area);
  }
  const CGameCameraMP1& camera = gameLogic.GetCameraManager()->GetCurrentCamera(mgr);
  mAlpha = GetTransitionAlpha(camera.GetTranslation(), camera.GetNearClipDistance());
  if (morphState == kMS_Morphing) {
    // The fade's start and end are the same moment now.
    const float fadeStart = 46.f / 60.f;
    const float fadeEnd = 46.f / 60.f;
    if (mMorphTime > fadeStart) {
      if (mMorphTime >= fadeEnd) {
        mAlpha = 0.f;
      } else {
        mAlpha *= (fadeEnd - mMorphTime) / (fadeEnd - fadeStart);
      }
    }
  } else if (morphState == kMS_Unmorphing) {
    const float fadeEnd = 5.f / 60.f;
    if (mMorphTime > 0.f) {
      if (mMorphTime < fadeEnd) {
        mAlpha *= 1.f - (fadeEnd - mMorphTime) / fadeEnd;
      }
    } else {
      mAlpha = 0.f;
    }
  }
  if (mAlpha < 1.f) {
    SetModelFlags(CModelFlagsMPT::AlphaBlended(mAlpha)
                      .DepthCompareUpdate(true, true)
                      .SetWriteZBufferBeforeRender(true, false));
  } else {
    SetModelFlags(CModelFlagsMPT::Normal());
  }
  mTransitionBeamTransforms.push_front(mGunWorldXf);
  mTransitionModelTransforms.push_front(GetTransform());
  mTransitionAlphas.push_front(mAlpha);
  if (morphState == kMS_Morphing) {
    ClearForcesAndTorques(mgr);
    SetAngularVelocityWR(mgr, CAxisAngle::ZeroRotation());
    mMorphBall->UpdateTransitionToMorphBallRotation(mgr, dt);
    if (gameLogic.GetCameraManager()->IsInCinematicCamera() || mMorphTime >= mMorphDuration) {
      if (CanEnterMorphBallState(mgr, 1.f)) {
        ResetBallCamera(mgr);
        EnterMorphBallState(mgr);
        SetModelFlags(CModelFlagsMPT::Normal());
      } else {
        mMorphTime = mMorphDuration - mMorphTime;
        TransitionFromMorphBallState(dt, mgr);
      }
    }
    if (mMorphTime >= 45.f / 60.f && !mMorphBall->IsMorphBallTransitionFlashValid()) {
      mMorphBall->ResetMorphBallTransitionFlash();
    }
  } else if (morphState == kMS_Unmorphing) {
    ClearForcesAndTorques(mgr);
    SetAngularVelocityWR(mgr, CAxisAngle::ZeroRotation());
    if (gameLogic.GetCameraManager()->IsInCinematicCamera() || mMorphTime >= mMorphDuration) {
      mTransitionFilterTimer = rstl::max_val(mTransitionFilterTimer, 0.95f);
      CVector3f offset(0.f, 0.f, 0.f);
      if (CanLeaveMorphBallState(mgr, offset)) {
        SetTranslation(GetTranslation() + offset);
        LeaveMorphBallState(mgr, false);
        SetModelFlags(CModelFlagsMPT::Normal());
      } else {
        mMorphTime = mMorphDuration - mMorphTime;
        TransitionToMorphBallState(dt, mgr);
      }
    }
  }
}

bool CPlayerMP1::GetRidingMovingPlatform(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const CScriptPlatformMP1* platform =
      TCastToConstPtr< CScriptPlatformMP1 >(gameLogic.GetObjectById(mRidingPlatform));
  if (mBallJumpFromPlatform) {
    platform = TCastToConstPtr< CScriptPlatformMP1 >(gameLogic.GetObjectById(mBallJumpPlatform));
  }
  return platform != nullptr;
}

void CPlayerMP1::EarlyOutTransition() {
  mTransitionFilterTimer = 0.95f;
  mMorphTime = 10000.f; // past any duration: the next update ends the transition
}
