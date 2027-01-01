#pragma once

#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"

class CStateManager;
struct SLdrTwk_Player_MP1Typedef;

class CTweakPlayerMP1 : public ITweakObjectMP1, public TOneStatic< CTweakPlayerMP1 > {
public:
  CTweakPlayerMP1(const SLdrTwk_Player_MP1Typedef& from);

  static float GetAspectRatioScalarForAimAndOrbit(const CStateManager& mgr);
  static int GetViewportOrbitWidth();
  static int GetViewportOrbitHeight();
  // In pixels. The targeting zone follows the free aim's cursor.
  int GetOrbitZoneCentreX(CPlayerMP1::EPlayerZoneInfo zone, const CStateManager& mgr) const;
  int GetOrbitZoneCentreY(CPlayerMP1::EPlayerZoneInfo zone, const CStateManager& mgr) const;
  int GetOrbitZoneWidth(const CStateManager& mgr, CPlayerMP1::EPlayerZoneInfo zone) const;
  int GetOrbitZoneHeight(CPlayerMP1::EPlayerZoneInfo zone) const;

  inline float GetNormalGravAccel() const { return mNormalGravAccel; }
  inline float GetFluidGravAccel() const { return mFluidGravAccel; }
  inline float GetVerticalJumpAccel() const { return mVerticalJumpAccel; }
  inline float GetHorizontalJumpAccel() const { return mHorizontalJumpAccel; }
  inline float GetVerticalDoubleJumpAccel() const { return mVerticalDoubleJumpAccel; }
  inline float GetHorizontalDoubleJumpAccel() const { return mHorizontalDoubleJumpAccel; }
  inline float GetWaterJumpFactor() const { return mWaterJumpFactor; }
  inline float GetWaterBallJumpFactor() const { return mWaterBallJumpFactor; }
  inline float GetLavaJumpFactor() const { return mLavaJumpFactor; }
  inline float GetLavaBallJumpFactor() const { return mLavaBallJumpFactor; }
  inline float GetPhazonJumpFactor() const { return mPhazonJumpFactor; }
  inline float GetPhazonBallJumpFactor() const { return mPhazonBallJumpFactor; }
  inline float GetAllowedJumpTime() const { return mAllowedJumpTime; }
  inline float GetAllowedDoubleJumpTime() const { return mAllowedDoubleJumpTime; }
  inline float GetMinDoubleJumpWindow() const { return mMinDoubleJumpWindow; }
  inline float GetMaxDoubleJumpWindow() const { return mMaxDoubleJumpWindow; }
  inline float GetMinJumpTime() const { return mMinJumpTime; }
  inline float GetMinDoubleJumpTime() const { return mMinDoubleJumpTime; }
  inline float GetAllowedLedgeTime() const { return mAllowedLedgeTime; }
  inline float GetDoubleJumpImpulse() const { return mDoubleJumpImpulse; }
  inline float GetBackwardsForceMultiplier() const { return mBackwardsForceMultiplier; }
  inline float GetBombJumpRadius() const { return mBombJumpRadius; }
  inline float GetBombJumpHeight() const { return mBombJumpHeight; }
  inline float GetEyeOffset() const { return mEyeOffset; }
  inline float GetTurnSpeedMultiplier() const { return mTurnSpeedMultiplier; }
  inline float GetFreeLookTurnSpeedMultiplier() const { return mFreeLookTurnSpeedMultiplier; }
  inline float GetFreeLookSpeed() const { return mFreeLookSpeed; }
  inline float GetFreeLookSnapSpeed() const { return mFreeLookSnapSpeed; }
  inline float GetFreeLookCenteredThresholdAngle() const { return mFreeLookCenteredThresholdAngle; }
  inline float GetFreeLookCenteredTime() const { return mFreeLookCenteredTime; }
  inline float GetOrbitModeTimer() const { return mOrbitModeTimer; }
  inline float GetOrbitUpperAngle() const { return mOrbitUpperAngle; }
  inline float GetOrbitLowerAngle() const { return mOrbitLowerAngle; }
  inline float GetOrbitHorizAngle() const { return mOrbitHorizAngle; }
  inline float GetOrbitMaxTargetDistance() const { return mOrbitMaxTargetDistance; }
  inline float GetOrbitMaxLockDistance() const { return mOrbitMaxLockDistance; }
  inline float GetOrbitDistanceThreshold() const { return mOrbitDistanceThreshold; }
  inline float GetOrbitNearX() const { return mOrbitNearX; }
  inline float GetOrbitNearZ() const { return mOrbitNearZ; }
  inline float GetOrbitFixedOffsetZDiff() const { return mOrbitFixedOffsetZDiff; }
  inline float GetOrbitZRange() const { return mOrbitZRange; }
  inline bool GetDashEnabled() const { return mDashEnabled; }
  inline bool GetDashOnButtonRelease() const { return mDashOnButtonRelease; }
  inline float GetDashButtonHoldCancelTime() const { return mDashButtonHoldCancelTime; }
  inline float GetDashStrafeInputThreshold() const { return mDashStrafeInputThreshold; }
  inline float GetSidewaysDoubleJumpImpulse() const { return mSidewaysDoubleJumpImpulse; }
  inline float GetSidewaysVerticalDoubleJumpAccel() const {
    return mSidewaysVerticalDoubleJumpAccel;
  }
  inline float GetSidewaysHorizontalDoubleJumpAccel() const {
    return mSidewaysHorizontalDoubleJumpAccel;
  }
  inline float GetScanningRange() const { return mScanningRange; }
  inline bool GetScanRetention() const { return mScanRetention; }
  inline bool GetScanFreezesGame() const { return mScanFreezesGame; }
  inline bool GetOrbitWhileScanning() const { return mOrbitWhileScanning; }
  inline float GetScanMaxTargetDistance() const { return mScanMaxTargetDistance; }
  inline float GetScanMaxLockDistance() const { return mScanMaxLockDistance; }
  inline bool GetMoveDuringFreeLook() const { return mMoveDuringFreeLook; }
  inline bool GetHoldButtonsForFreeLook() const { return mHoldButtonsForFreeLook; }
  inline bool GetTwoButtonsForFreeLook() const { return mTwoButtonsForFreeLook; }
  inline bool GetAimWhenOrbitingPoint() const { return mAimWhenOrbitingPoint; }
  inline bool GetStayInFreeLookWhileFiring() const { return mStayInFreeLookWhileFiring; }
  inline bool GetOrbitFixedOffset() const { return mOrbitFixedOffset; }
  inline bool GetGunButtonTogglesHolster() const { return mGunButtonTogglesHolster; }
  inline bool GetGunNotFiringHolstersGun() const { return mGunNotFiringHolstersGun; }
  inline bool GetFallingDoubleJump() const { return mFallingDoubleJump; }
  inline bool GetImpulseDoubleJump() const { return mImpulseDoubleJump; }
  inline bool GetFiringCancelsCameraPitch() const { return mFiringCancelsCameraPitch; }
  inline bool GetAssistedAimingIgnoreHorizontal() const { return mAssistedAimingIgnoreHorizontal; }
  inline bool GetAssistedAimingIgnoreVertical() const { return mAssistedAimingIgnoreVertical; }
  inline float GetAimMaxDistance() const { return mAimMaxDistance; }
  inline float GetAimThresholdDistance() const { return mAimThresholdDistance; }
  inline float GetAimBoxWidth() const { return mAimBoxWidth; }
  inline float GetAimBoxHeight() const { return mAimBoxHeight; }
  inline float GetAimTargetTimer() const { return mAimTargetTimer; }
  inline float GetAimAssistHorizontalAngle() const { return mAimAssistHorizontalAngle; }
  inline float GetAimAssistVerticalAngle() const { return mAimAssistVerticalAngle; }
  inline float GetPlayerHeight() const { return mPlayerHeight; }
  inline float GetPlayerXYHalfExtent() const { return mPlayerXYHalfExtent; }
  inline float GetStepUpHeight() const { return mStepUpHeight; }
  inline float GetStepDownHeight() const { return mStepDownHeight; }
  inline float GetPlayerBallHalfExtent() const { return mPlayerBallHalfExtent; }
  inline float GetOrbitDistanceMax() const { return mOrbitDistanceMax; }
  inline float GetGrappleSwingLength() const { return mGrappleSwingLength; }
  inline float GetGrappleSwingPeriod() const { return mGrappleSwingPeriod; }
  inline float GetGrapplePullSpeedMin() const { return mGrapplePullSpeedMin; }
  inline float GetMaxGrappleLockedTurnAlignDistance() const {
    return mMaxGrappleLockedTurnAlignDistance;
  }
  inline float GetGrapplePullSpeedProportion() const { return mGrapplePullSpeedProportion; }
  inline float GetGrapplePullSpeedMax() const { return mGrapplePullSpeedMax; }
  inline float GetGrappleLookCenterSpeed() const { return mGrappleLookCenterSpeed; }
  inline float GetMaxGrappleTurnSpeed() const { return mMaxGrappleTurnSpeed; }
  inline float GetGrappleJumpForce() const { return mGrappleJumpForce; }
  inline float GetGrappleReleaseTime() const { return mGrappleReleaseTime; }
  inline int GetGrappleJumpMode() const { return mGrappleJumpMode; }
  inline bool GetOrbitReleaseBreaksGrapple() const { return mOrbitReleaseBreaksGrapple; }
  inline bool GetInvertGrappleTurn() const { return mInvertGrappleTurn; }
  inline float GetGrappleBeamSpeed() const { return mGrappleBeamSpeed; }
  inline float GetGrappleBeamXWaveAmplitude() const { return mGrappleBeamXWaveAmplitude; }
  inline float GetGrappleBeamZWaveAmplitude() const { return mGrappleBeamZWaveAmplitude; }
  inline float GetGrappleBeamAnglePhaseDelta() const { return mGrappleBeamAnglePhaseDelta; }
  inline float GetHorizontalFreeLookAngleVel() const { return mHorizontalFreeLookAngleVel; }
  inline float GetVerticalFreeLookAngleVel() const { return mVerticalFreeLookAngleVel; }
  inline float GetOrbitCameraSpeed() const { return mOrbitCameraSpeed; }
  inline float GetOrbitPreventionTime() const { return mOrbitPreventionTime; }
  inline bool GetFreeLookTurnsPlayer() const { return mFreelookTurnsPlayer; }
  inline float GetJumpCameraPitchDownStart() const { return mJumpCameraPitchDownStart; }
  inline float GetJumpCameraPitchDownFull() const { return mJumpCameraPitchDownFull; }
  inline float GetJumpCameraPitchDownAngle() const { return mJumpCameraPitchDownAngle; }
  inline float GetFallCameraPitchDownStart() const { return mFallCameraPitchDownStart; }
  inline float GetFallCameraPitchDownFull() const { return mFallCameraPitchDownFull; }
  inline float GetFallCameraPitchDownAngle() const { return mFallCameraPitchDownAngle; }
  inline float GetFirstPersonCameraSpeed() const { return mFirstPersonCameraSpeed; }
  inline float GetGrappleCameraSpeed() const { return mGrappleCameraSpeed; }
  inline float GetFreeLookDampenFactor() const { return mFreeLookDampenFactor; }
  inline float GetLeftAnalogMax() const { return mLeftDiv; }
  inline float GetRightAnalogMax() const { return mRightDiv; }
  inline float GetOrbitMinDistance(int type) const { return mOrbitMinDistance[type]; }
  inline float GetOrbitNormalDistance(int type) const { return mOrbitNormalDistance[type]; }
  inline float GetOrbitMaxDistance(int type) const { return mOrbitMaxDistance[type]; }
  inline float GetFrozenTimeout() const { return mFrozenTimeout; }
  inline int GetIceBreakJumpCount() const { return mIceBreakJumpCount; }
  inline float GetVariaDamageReduction() const { return mVariaDamageReduction; }
  inline float GetGravityDamageReduction() const { return mGravityDamageReduction; }
  inline float GetPhazonDamageReduction() const { return mPhazonDamageReduction; }

  float mMaxTranslationalAcceleration[8];
  float mMaxRotationalAcceleration[8];
  float mTranslationFriction[8];
  float mRotationFriction[8];
  float mRotationMaxSpeed[8];
  float mTranslationMaxSpeed[8];
  float mNormalGravAccel;
  float mFluidGravAccel;
  float mVerticalJumpAccel;
  float mHorizontalJumpAccel;
  float mVerticalDoubleJumpAccel;
  float mHorizontalDoubleJumpAccel;
  float mWaterJumpFactor;
  float mWaterBallJumpFactor;
  float mLavaJumpFactor;
  float mLavaBallJumpFactor;
  float mPhazonJumpFactor;
  float mPhazonBallJumpFactor;
  float mAllowedJumpTime;
  float mAllowedDoubleJumpTime;
  float mMinDoubleJumpWindow;
  float mMaxDoubleJumpWindow;
  float x108_;
  float mMinJumpTime;
  float mMinDoubleJumpTime;
  float mAllowedLedgeTime;
  float mDoubleJumpImpulse;
  float mBackwardsForceMultiplier;
  float mBombJumpRadius;
  float mBombJumpHeight;
  float mEyeOffset;
  float mTurnSpeedMultiplier;
  float mFreeLookTurnSpeedMultiplier;
  float mHorizontalFreeLookAngleVel;
  float mVerticalFreeLookAngleVel;
  float mFreeLookSpeed;
  float mFreeLookSnapSpeed;
  float x144_;
  float mFreeLookCenteredThresholdAngle;
  float mFreeLookCenteredTime;
  float mFreeLookDampenFactor;
  float mLeftDiv;
  float mRightDiv;
  float mOrbitMinDistance[3];
  float mOrbitNormalDistance[3];
  float mOrbitMaxDistance[3];
  float x180_;
  float mOrbitModeTimer;
  float mOrbitCameraSpeed;
  float mOrbitUpperAngle;
  float mOrbitLowerAngle;
  float mOrbitHorizAngle;
  float x198_;
  float x19c_;
  float mOrbitMaxTargetDistance;
  float mOrbitMaxLockDistance;
  float mOrbitDistanceThreshold;
  int mOrbitScreenBoxHalfExtentX[2];
  int mOrbitScreenBoxHalfExtentY[2];
  int mOrbitScreenBoxCenterX[2];
  int mOrbitScreenBoxCenterY[2];
  int mOrbitZoneIdealX[2];
  int mOrbitZoneIdealY[2];
  float mOrbitNearX;
  float mOrbitNearZ;
  float x1e4_;
  float x1e8_;
  float mOrbitFixedOffsetZDiff;
  float mOrbitZRange;
  float x1f4_;
  float x1f8_;
  float x1fc_;
  float mOrbitPreventionTime;
  bool mDashEnabled : 1;
  bool mDashOnButtonRelease : 1;
  float mDashButtonHoldCancelTime;
  float mDashStrafeInputThreshold;
  float mSidewaysDoubleJumpImpulse;
  float mSidewaysVerticalDoubleJumpAccel;
  float mSidewaysHorizontalDoubleJumpAccel;
  float mScanningRange;
  bool mScanRetention : 1;
  bool mScanFreezesGame : 1;
  bool mOrbitWhileScanning : 1;
  float mScanMaxTargetDistance;
  float mScanMaxLockDistance;
  bool mFreelookTurnsPlayer : 1;
  bool x22c_1_ : 1;
  bool x22c_2_ : 1;
  bool mMoveDuringFreeLook : 1;
  bool mHoldButtonsForFreeLook : 1;
  bool mTwoButtonsForFreeLook : 1;
  bool x22c_6_ : 1;
  bool x22c_7_ : 1;
  bool x22d_0_ : 1;
  bool mAimWhenOrbitingPoint : 1;
  bool mStayInFreeLookWhileFiring : 1;
  bool x22d_3_ : 1;
  bool x22d_4_ : 1;
  bool mOrbitFixedOffset : 1;
  bool mGunButtonTogglesHolster : 1;
  bool mGunNotFiringHolstersGun : 1;
  bool mFallingDoubleJump : 1;
  bool mImpulseDoubleJump : 1;
  bool mFiringCancelsCameraPitch : 1;
  bool mAssistedAimingIgnoreHorizontal : 1;
  bool mAssistedAimingIgnoreVertical : 1;
  float x230_;
  float x234_;
  float mAimMaxDistance;
  float x23c_;
  float x240_;
  float x244_;
  float x248_;
  float x24c_;
  float mAimThresholdDistance;
  float x254_;
  float x258_;
  float mAimBoxWidth;
  float mAimBoxHeight;
  float mAimTargetTimer;
  float mAimAssistHorizontalAngle;
  float mAimAssistVerticalAngle;
  float mPlayerHeight;
  float mPlayerXYHalfExtent;
  float mStepUpHeight;
  float mStepDownHeight;
  float mPlayerBallHalfExtent;
  float mFirstPersonCameraSpeed;
  float x288_;
  float mJumpCameraPitchDownStart;
  float mJumpCameraPitchDownFull;
  float mJumpCameraPitchDownAngle;
  float mFallCameraPitchDownStart;
  float mFallCameraPitchDownFull;
  float mFallCameraPitchDownAngle;
  float mOrbitDistanceMax;
  float mGrappleSwingLength;
  float mGrappleSwingPeriod;
  float mGrapplePullSpeedMin;
  float mGrappleCameraSpeed;
  float mMaxGrappleLockedTurnAlignDistance;
  float mGrapplePullSpeedProportion;
  float mGrapplePullSpeedMax;
  float mGrappleLookCenterSpeed;
  float mMaxGrappleTurnSpeed;
  float mGrappleJumpForce;
  float mGrappleReleaseTime;
  int mGrappleJumpMode;
  bool mOrbitReleaseBreaksGrapple;
  bool mInvertGrappleTurn;
  float mGrappleBeamSpeed;
  float mGrappleBeamXWaveAmplitude;
  float mGrappleBeamZWaveAmplitude;
  float mGrappleBeamAnglePhaseDelta;
  float x2ec_;
  float x2f0_;
  float x2f4_;
  bool x2f8_;
  float mFrozenTimeout;
  int mIceBreakJumpCount;
  float mVariaDamageReduction;
  float mGravityDamageReduction;
  float mPhazonDamageReduction;
};

CHECK_OFFSETOF(CTweakPlayerMP1, mMinJumpTime, 0x10c);
CHECK_OFFSETOF(CTweakPlayerMP1, x180_, 0x180);
CHECK_OFFSETOF(CTweakPlayerMP1, x1f4_, 0x1f4);
CHECK_OFFSETOF(CTweakPlayerMP1, mAimBoxWidth, 0x25c);
CHECK_OFFSETOF(CTweakPlayerMP1, mMaxGrappleLockedTurnAlignDistance, 0x2b8);
CHECK_OFFSETOF(CTweakPlayerMP1, mPhazonDamageReduction, 0x30c);
CHECK_SIZEOF(CTweakPlayerMP1, 0x310);

extern CTweakPlayerMP1* gpTweakPlayer;
