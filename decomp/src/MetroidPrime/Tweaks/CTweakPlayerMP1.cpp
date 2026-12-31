#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Player_MP1Typedef.hpp"

CTweakPlayerMP1::CTweakPlayerMP1(const SLdrTwk_Player_MP1Typedef& from)
: mMaxTranslationalAcceleration{from.mMaxTranslationalAcceleration0, from.mMaxTranslationalAcceleration1, from.mMaxTranslationalAcceleration2, from.mMaxTranslationalAcceleration3, from.mMaxTranslationalAcceleration4, from.mMaxTranslationalAcceleration5,
                                from.mMaxTranslationalAcceleration6, from.mMaxTranslationalAcceleration7}
, mMaxRotationalAcceleration{from.mMaxRotationalAcceleration0, from.mMaxRotationalAcceleration1, from.mMaxRotationalAcceleration2, from.mMaxRotationalAcceleration3, from.mMaxRotationalAcceleration4, from.mMaxRotationalAcceleration5,
                             from.mMaxRotationalAcceleration6, from.mMaxRotationalAcceleration7}
, mTranslationFriction{from.mTranslationFriction0, from.mTranslationFriction1, from.mTranslationFriction2, from.mTranslationFriction3, from.mTranslationFriction4, from.mTranslationFriction5, from.mTranslationFriction6,
                       from.mTranslationFriction7}
, mRotationFriction{from.mRotationFriction0, from.mRotationFriction1, from.mRotationFriction2, from.mRotationFriction3, from.mRotationFriction4, from.mRotationFriction5, from.mRotationFriction6,
                    from.mRotationFriction7}
, mRotationMaxSpeed{from.mRotationMaxSpeed0, from.mRotationMaxSpeed1, from.mRotationMaxSpeed2, from.mRotationMaxSpeed3, from.mRotationMaxSpeed4, from.mRotationMaxSpeed5, from.mRotationMaxSpeed6,
                    from.mRotationMaxSpeed7}
, mTranslationMaxSpeed{from.mTranslationMaxSpeed0, from.mTranslationMaxSpeed1, from.mTranslationMaxSpeed2, from.mTranslationMaxSpeed3, from.mTranslationMaxSpeed4, from.mTranslationMaxSpeed5, from.mTranslationMaxSpeed6,
                       from.mTranslationMaxSpeed7}
, mNormalGravAccel(from.mNormalGravAccel)
, mFluidGravAccel(from.mFluidGravAccel)
, mVerticalJumpAccel(from.mVerticalJumpAccel)
, mHorizontalJumpAccel(from.mHorizontalJumpAccel)
, mVerticalDoubleJumpAccel(from.mVerticalDoubleJumpAccel)
, mHorizontalDoubleJumpAccel(from.mHorizontalDoubleJumpAccel)
, mWaterJumpFactor(from.mWaterJumpFactor)
, mWaterBallJumpFactor(from.mWaterBallJumpFactor)
, mLavaJumpFactor(from.mLavaJumpFactor)
, mLavaBallJumpFactor(from.mLavaBallJumpFactor)
, mPhazonJumpFactor(from.mPhazonJumpFactor)
, mPhazonBallJumpFactor(from.mPhazonBallJumpFactor)
, mAllowedJumpTime(from.mAllowedJumpTime)
, mAllowedDoubleJumpTime(from.mAllowedDoubleJumpTime)
, mMinDoubleJumpWindow(from.mMinDoubleJumpWindow)
, mMaxDoubleJumpWindow(from.mMaxDoubleJumpWindow)
, x108_(from.x110_)
, mMinJumpTime(from.mMinJumpTime)
, mMinDoubleJumpTime(from.mMinDoubleJumpTime)
, mAllowedLedgeTime(from.mAllowedLedgeTime)
, mDoubleJumpImpulse(from.mDoubleJumpImpulse)
, mBackwardsForceMultiplier(from.mBackwardsForceMultiplier)
, mBombJumpRadius(from.mBombJumpRadius)
, mBombJumpHeight(from.mBombJumpHeight)
, mEyeOffset(from.mEyeOffset)
, mTurnSpeedMultiplier(from.mTurnSpeedMultiplier)
, mFreeLookTurnSpeedMultiplier(from.mFreelookTurnsPlayer ? 1.0f : 0.0f)
, mHorizontalFreeLookAngleVel(from.mHorizontalFreeLookAngleVel * (3.1415927f / 180.0f))
, mVerticalFreeLookAngleVel(from.mVerticalFreeLookAngleVel * (3.1415927f / 180.0f))
, mFreeLookSpeed(from.mFreeLookSpeed * (3.1415927f / 180.0f))
, mFreeLookSnapSpeed(from.mFreeLookSnapSpeed * (3.1415927f / 180.0f))
, x144_(from.x14c_ * (3.1415927f / 180.0f))
, mFreeLookCenteredThresholdAngle(from.mFreeLookCenteredThresholdAngle * (3.1415927f / 180.0f))
, mFreeLookCenteredTime(from.mFreeLookCenteredTime)
, mFreeLookDampenFactor(from.mFreeLookDampenFactor)
, mLeftDiv(from.mLeftDiv)
, mRightDiv(from.mRightDiv)
, mOrbitMinDistance{from.mOrbitMinDistance0, from.mOrbitMinDistance1, from.mOrbitMinDistance2}
, mOrbitNormalDistance{from.mOrbitNormalDistance0, from.mOrbitNormalDistance1, from.mOrbitNormalDistance2}
, mOrbitMaxDistance{from.mOrbitMaxDistance0, from.mOrbitMaxDistance1, from.mOrbitMaxDistance2}
, x180_(from.x1c8_ * (3.1415927f / 180.0f))
, mOrbitModeTimer(from.mOrbitModeTimer)
, mOrbitCameraSpeed(from.mOrbitCameraSpeed * (3.1415927f / 180.0f))
, mOrbitUpperAngle(from.mOrbitUpperAngle * (3.1415927f / 180.0f))
, mOrbitLowerAngle(from.mOrbitLowerAngle * (3.1415927f / 180.0f))
, mOrbitHorizAngle(from.mOrbitHorizAngle * (3.1415927f / 180.0f))
, x198_(from.x1e0_ * (3.1415927f / 180.0f))
, x19c_(from.x1e4_ * (3.1415927f / 180.0f))
, mOrbitMaxTargetDistance(from.mOrbitMaxTargetDistance)
, mOrbitMaxLockDistance(from.mOrbitMaxLockDistance)
, mOrbitDistanceThreshold(from.mOrbitDistanceThreshold)
, mOrbitScreenBoxHalfExtentX{from.mOrbitScreenBoxHalfExtentX0, from.mOrbitScreenBoxHalfExtentX1}
, mOrbitScreenBoxHalfExtentY{from.mOrbitScreenBoxHalfExtentY0, from.mOrbitScreenBoxHalfExtentY1}
, mOrbitScreenBoxCenterX{from.mOrbitScreenBoxCenterX0, from.mOrbitScreenBoxCenterX1}
, mOrbitScreenBoxCenterY{from.mOrbitScreenBoxCenterY0, from.mOrbitScreenBoxCenterY1}
, mOrbitZoneIdealX{from.mOrbitZoneIdealX0, from.mOrbitZoneIdealX0}
, mOrbitZoneIdealY{from.mOrbitZoneIdealY0, from.mOrbitZoneIdealY0}
, mOrbitNearX(from.mOrbitNearX)
, mOrbitNearZ(from.mOrbitNearZ)
, x1e4_(from.x22c_)
, x1e8_(from.x230_)
, mOrbitFixedOffsetZDiff(from.mOrbitFixedOffsetZDiff)
, mOrbitZRange(from.mOrbitZRange)
, x1f4_(from.x23c_ * (3.1415927f / 180.0f))
, x1f8_(from.x240_ * (3.1415927f / 180.0f))
, x1fc_(from.x244_)
, mOrbitPreventionTime(from.mOrbitPreventionTime)
, mDashEnabled(from.mDashEnabled)
, mDashOnButtonRelease(from.mDashOnButtonRelease)
, mDashButtonHoldCancelTime(from.mDashButtonHoldCancelTime)
, mDashStrafeInputThreshold(from.mDashStrafeInputThreshold)
, mSidewaysDoubleJumpImpulse(from.mSidewaysDoubleJumpImpulse)
, mSidewaysVerticalDoubleJumpAccel(from.mSidewaysVerticalDoubleJumpAccel)
, mSidewaysHorizontalDoubleJumpAccel(from.mSidewaysHorizontalDoubleJumpAccel)
, mScanningRange(from.mScanningRange)
, mScanRetention(from.mScanRetention)
, mScanFreezesGame(from.mScanFreezesGame)
, mOrbitWhileScanning(from.mOrbitWhileScanning)
, mScanMaxTargetDistance(from.mScanMaxTargetDistance)
, mScanMaxLockDistance(from.mScanMaxLockDistance)
, mFreelookTurnsPlayer(from.mFreelookTurnsPlayer)
, x22c_1_(from.x2f5_)
, x22c_2_(from.x2f6_)
, mMoveDuringFreeLook(from.mMoveDuringFreeLook)
, mHoldButtonsForFreeLook(from.mHoldButtonsForFreeLook)
, mTwoButtonsForFreeLook(from.mTwoButtonsForFreeLook)
, x22c_6_(from.x2fa_)
, x22c_7_(from.x2fb_)
, x22d_0_(from.x2fc_)
, mAimWhenOrbitingPoint(from.mAimWhenOrbitingPoint)
, mStayInFreeLookWhileFiring(from.mStayInFreeLookWhileFiring)
, x22d_3_(from.x2ff_)
, x22d_4_(from.x300_)
, mOrbitFixedOffset(from.mOrbitFixedOffset)
, mGunButtonTogglesHolster(from.mGunButtonTogglesHolster)
, mGunNotFiringHolstersGun(from.mGunNotFiringHolstersGun)
, mFallingDoubleJump(from.mFallingDoubleJump)
, mImpulseDoubleJump(from.mImpulseDoubleJump)
, mFiringCancelsCameraPitch(from.mFiringCancelsCameraPitch)
, mAssistedAimingIgnoreHorizontal(from.mAssistedAimingIgnoreHorizontal)
, mAssistedAimingIgnoreVertical(from.mAssistedAimingIgnoreVertical)
, x230_(from.x164_)
, x234_(from.x168_)
, mAimMaxDistance(from.mAimMaxDistance)
, x23c_(from.x170_ * (3.1415927f / 180.0f))
, x240_(from.x174_ * (3.1415927f / 180.0f))
, x244_(from.x178_ * (3.1415927f / 180.0f))
, x248_(from.x17c_ * (3.1415927f / 180.0f))
, x24c_(from.x180_ * (3.1415927f / 180.0f))
, mAimThresholdDistance(from.mAimThresholdDistance)
, x254_(from.x188_ * (3.1415927f / 180.0f))
, x258_(from.x18c_)
, mAimBoxWidth(from.mAimBoxWidth)
, mAimBoxHeight(from.mAimBoxHeight)
, mAimTargetTimer(from.mAimTargetTimer)
, mAimAssistHorizontalAngle(from.mAimAssistHorizontalAngle * (3.1415927f / 180.0f))
, mAimAssistVerticalAngle(from.mAimAssistVerticalAngle * (3.1415927f / 180.0f))
, mPlayerHeight(from.mPlayerHeight)
, mPlayerXYHalfExtent(from.mPlayerXYHalfExtent)
, mStepUpHeight(from.mStepUpHeight)
, mStepDownHeight(from.mStepDownHeight)
, mPlayerBallHalfExtent(from.mPlayerBallHalfExtent)
, mFirstPersonCameraSpeed(from.mFirstPersonCameraSpeed * (3.1415927f / 180.0f))
, x288_(from.x2b8_ * (3.1415927f / 180.0f))
, mJumpCameraPitchDownStart(from.mJumpCameraPitchDownStart)
, mJumpCameraPitchDownFull(from.mJumpCameraPitchDownFull)
, mJumpCameraPitchDownAngle(from.mJumpCameraPitchDownAngle * (3.1415927f / 180.0f))
, mFallCameraPitchDownStart(from.mFallCameraPitchDownStart)
, mFallCameraPitchDownFull(from.mFallCameraPitchDownFull)
, mFallCameraPitchDownAngle(from.mFallCameraPitchDownAngle * (3.1415927f / 180.0f))
, mOrbitDistanceMax(from.mOrbitDistanceMax)
, mGrappleSwingLength(from.mGrappleSwingLength)
, mGrappleSwingPeriod(from.mGrappleSwingPeriod)
, mGrapplePullSpeedMin(from.mGrapplePullSpeedMin)
, mGrappleCameraSpeed(from.mGrappleCameraSpeed * (3.1415927f / 180.0f))
, mMaxGrappleLockedTurnAlignDistance(from.mMaxGrappleLockedTurnAlignDistance)
, mGrapplePullSpeedProportion(from.mGrapplePullSpeedProportion)
, mGrapplePullSpeedMax(from.mGrapplePullSpeedMax)
, mGrappleLookCenterSpeed(from.mGrappleLookCenterSpeed * (3.1415927f / 180.0f))
, mMaxGrappleTurnSpeed(from.mMaxGrappleTurnSpeed)
, mGrappleJumpForce(from.mGrappleJumpForce)
, mGrappleReleaseTime(from.mGrappleReleaseTime)
, mGrappleJumpMode(from.mGrappleJumpMode)
, mOrbitReleaseBreaksGrapple(from.mOrbitReleaseBreaksGrapple)
, mInvertGrappleTurn(from.mInvertGrappleTurn)
, mGrappleBeamSpeed(from.mTwk_Grapple_Beam_Typedef.mGrappleBeamSpeed)
, mGrappleBeamXWaveAmplitude(from.mTwk_Grapple_Beam_Typedef.mGrappleBeamXWaveAmplitude)
, mGrappleBeamZWaveAmplitude(from.mTwk_Grapple_Beam_Typedef.mGrappleBeamZWaveAmplitude)
, mGrappleBeamAnglePhaseDelta(from.mTwk_Grapple_Beam_Typedef.mGrappleBeamAnglePhaseDelta)
, x2ec_(from.x2d4_)
, x2f0_(from.x2d8_)
, x2f4_(from.x2dc_)
, x2f8_(from.x310_)
, mFrozenTimeout(from.mFrozenTimeout)
, mIceBreakJumpCount(from.mIceBreakJumpCount)
, mVariaDamageReduction(from.mVariaDamageReduction)
, mGravityDamageReduction(from.mGravityDamageReduction)
, mPhazonDamageReduction(from.mPhazonDamageReduction) {}

// The sizes in the file are for the old game's screen of 640 by 448.
float CTweakPlayerMP1::GetAspectRatioScalarForAimAndOrbit(const CStateManager& mgr) {
  return 1.0f / mgr.GetDisplayManager()->GetAspectRatio();
}

int CTweakPlayerMP1::GetViewportOrbitWidth() { return int(float(NRenderUtilMPT::GetViewportWidth())); }

int CTweakPlayerMP1::GetViewportOrbitHeight() {
  return int(float(NRenderUtilMPT::GetViewportHeight()) * (448.0f / 480.0f));
}

int CTweakPlayerMP1::GetOrbitZoneWidth(const CStateManager& mgr, CPlayerMP1::EPlayerZoneInfo zone) const {
  const float scale = GetAspectRatioScalarForAimAndOrbit(mgr);
  const float part = mOrbitScreenBoxHalfExtentX[zone] / 640.0f;
  return int(part * GetViewportOrbitWidth() * 0.65f / scale);
}

int CTweakPlayerMP1::GetOrbitZoneHeight(CPlayerMP1::EPlayerZoneInfo zone) const {
  return int(mOrbitScreenBoxHalfExtentY[zone] / 448.0f * GetViewportOrbitHeight() * 0.65f);
}

static inline CVector3f GetCursorOnScreen(const CStateManager& mgr) {
  const CPlayerMP1& player = *static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetPlayer();
  const CVector3f cursor = player.GetAimingCursor().GetCursorInWorld();
  return mgr.GetDisplayManager()->ConvertToNormalizedSpace(mgr, cursor);
}

int CTweakPlayerMP1::GetOrbitZoneCentreX(CPlayerMP1::EPlayerZoneInfo zone, const CStateManager& mgr) const {
  const float center = mOrbitScreenBoxCenterX[zone] / 640.0f * GetViewportOrbitWidth();
  return int(center + center * GetCursorOnScreen(mgr).GetX());
}

int CTweakPlayerMP1::GetOrbitZoneCentreY(CPlayerMP1::EPlayerZoneInfo zone, const CStateManager& mgr) const {
  const float center = mOrbitScreenBoxCenterY[zone] / 448.0f * GetViewportOrbitHeight();
  return int(center + center * GetCursorOnScreen(mgr).GetY());
}
