// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Player_MP1Typedef.hpp"

SLdrTwk_Player_MP1Typedef::SLdrTwk_Player_MP1Typedef()
: mMaxTranslationalAcceleration0(3.5e+04f)
, mMaxTranslationalAcceleration1(8e+03f)
, mMaxTranslationalAcceleration2(3.5e+04f)
, mMaxTranslationalAcceleration3(3.5e+04f)
, mMaxTranslationalAcceleration4(2e+04f)
, mMaxTranslationalAcceleration5(2e+04f)
, mMaxTranslationalAcceleration6(2e+04f)
, mMaxTranslationalAcceleration7(2e+04f)
, mMaxRotationalAcceleration0(1.4e+04f)
, mMaxRotationalAcceleration1(1.4e+04f)
, mMaxRotationalAcceleration2(1.4e+04f)
, mMaxRotationalAcceleration3(1.4e+04f)
, mMaxRotationalAcceleration4(1.4e+04f)
, mMaxRotationalAcceleration5(1.4e+04f)
, mMaxRotationalAcceleration6(1.4e+04f)
, mMaxRotationalAcceleration7(1.4e+04f)
, mTranslationFriction0(1.0f)
, mTranslationFriction1(0.75f)
, mTranslationFriction2(1.0f)
, mTranslationFriction3(1.0f)
, mTranslationFriction4(1.0f)
, mTranslationFriction5(1.0f)
, mTranslationFriction6(1.0f)
, mTranslationFriction7(1.0f)
, mRotationFriction0(0.45f)
, mRotationFriction1(0.45f)
, mRotationFriction2(0.45f)
, mRotationFriction3(0.45f)
, mRotationFriction4(0.45f)
, mRotationFriction5(0.45f)
, mRotationFriction6(0.45f)
, mRotationFriction7(0.45f)
, mRotationMaxSpeed0(2.5f)
, mRotationMaxSpeed1(2.5f)
, mRotationMaxSpeed2(2.5f)
, mRotationMaxSpeed3(2.5f)
, mRotationMaxSpeed4(2.5f)
, mRotationMaxSpeed5(2.5f)
, mRotationMaxSpeed6(2.5f)
, mRotationMaxSpeed7(2.5f)
, mTranslationMaxSpeed0(16.5f)
, mTranslationMaxSpeed1(16.5f)
, mTranslationMaxSpeed2(16.5f)
, mTranslationMaxSpeed3(16.5f)
, mTranslationMaxSpeed4(12.5f)
, mTranslationMaxSpeed5(12.5f)
, mTranslationMaxSpeed6(12.5f)
, mTranslationMaxSpeed7(12.5f)
, mNormalGravAccel(-35.0f)
, mFluidGravAccel(-1e+01f)
, mVerticalJumpAccel(5e+01f)
, mHorizontalJumpAccel(5e+01f)
, mVerticalDoubleJumpAccel(6e+01f)
, mHorizontalDoubleJumpAccel(6e+01f)
, mWaterJumpFactor(0.37f)
, mWaterBallJumpFactor(0.37f)
, mLavaJumpFactor(0.37f)
, mLavaBallJumpFactor(0.37f)
, mPhazonJumpFactor(0.37f)
, mPhazonBallJumpFactor(0.37f)
, mAllowedJumpTime(0.25f)
, mAllowedDoubleJumpTime(0.117f)
, mMinDoubleJumpWindow(0.0f)
, mMaxDoubleJumpWindow(2.0f)
, x110_(0.0f)
, mMinJumpTime(0.25f)
, mMinDoubleJumpTime(0.117f)
, mAllowedLedgeTime(0.05f)
, mDoubleJumpImpulse(8.0f)
, mBackwardsForceMultiplier(1.0f)
, mBombJumpRadius(7.9f)
, mBombJumpHeight(1.5f)
, mEyeOffset(0.2f)
, mTurnSpeedMultiplier(1.0f)
, mFreeLookTurnSpeedMultiplier(1.0f)
, mHorizontalFreeLookAngleVel(1e+02f)
, mVerticalFreeLookAngleVel(7e+01f)
, mFreeLookSpeed(1e+02f)
, mFreeLookSnapSpeed(2e+02f)
, x14c_(5.0f)
, mFreeLookCenteredThresholdAngle(0.1f)
, mFreeLookCenteredTime(0.25f)
, mFreeLookDampenFactor(8e+01f)
, mLeftDiv(1.0f)
, mRightDiv(1.0f)
, x164_(0.1f)
, x168_(0.25f)
, mAimMaxDistance(1e+02f)
, x170_(3e+01f)
, x174_(3e+01f)
, x178_(5e+01f)
, x17c_(6e+01f)
, x180_(1.1e+02f)
, mAimThresholdDistance(5.0f)
, x188_(3.6e+02f)
, x18c_(1e+01f)
, mAimBoxWidth(2e+01f)
, mAimBoxHeight(1e+01f)
, mAimTargetTimer(0.01f)
, mAimAssistHorizontalAngle(5.0f)
, mAimAssistVerticalAngle(5.0f)
, mOrbitMinDistance0(27.0f)
, mOrbitNormalDistance0(75.0f)
, mOrbitMaxDistance0(1e+02f)
, mOrbitMinDistance1(27.0f)
, mOrbitNormalDistance1(75.0f)
, mOrbitMaxDistance1(1e+02f)
, mOrbitMinDistance2(2.5f)
, mOrbitNormalDistance2(75.0f)
, mOrbitMaxDistance2(1e+02f)
, x1c8_(3.6e+02f)
, mOrbitModeTimer(0.2f)
, mOrbitCameraSpeed(3.6e+02f)
, mOrbitUpperAngle(7e+01f)
, mOrbitLowerAngle(7e+01f)
, mOrbitHorizAngle(45.0f)
, x1e0_(25.0f)
, x1e4_(25.0f)
, mOrbitMaxTargetDistance(1e+02f)
, mOrbitMaxLockDistance(1e+02f)
, mOrbitDistanceThreshold(2.0f)
, mOrbitScreenBoxHalfExtentX0(180)
, mOrbitScreenBoxHalfExtentY0(180)
, mOrbitScreenBoxCenterX0(320)
, mOrbitScreenBoxCenterY0(224)
, mOrbitZoneIdealX0(320)
, mOrbitZoneIdealY0(224)
, mOrbitScreenBoxHalfExtentX1(126)
, mOrbitScreenBoxHalfExtentY1(44)
, mOrbitScreenBoxCenterX1(320)
, mOrbitScreenBoxCenterY1(224)
, mOrbitZoneIdealX1(320)
, mOrbitZoneIdealY1(224)
, mOrbitNearX(2e+01f)
, mOrbitNearZ(1e+01f)
, x22c_(3.0f)
, x230_(6.0f)
, mOrbitFixedOffsetZDiff(0.2f)
, mOrbitZRange(0.2f)
, x23c_(5.0f)
, x240_(9e+01f)
, x244_(2.0f)
, mOrbitPreventionTime(2.0f)
, mDashButtonHoldCancelTime(0.3f)
, mDashStrafeInputThreshold(0.4f)
, mSidewaysDoubleJumpImpulse(8.0f)
, mSidewaysVerticalDoubleJumpAccel(5.0f)
, mSidewaysHorizontalDoubleJumpAccel(5e+01f)
, mScanningRange(5e+01f)
, mScanMaxTargetDistance(1e+02f)
, mScanMaxLockDistance(1e+02f)
, mOrbitDistanceMax(25.0f)
, mGrappleSwingLength(1e+01f)
, mGrappleSwingPeriod(3.3f)
, mGrapplePullSpeedMin(23.0f)
, mGrappleCameraSpeed(9e+01f)
, mMaxGrappleLockedTurnAlignDistance(0.5f)
, mGrapplePullSpeedProportion(2.0f)
, mGrapplePullSpeedMax(3e+01f)
, mGrappleLookCenterSpeed(9e+01f)
, mMaxGrappleTurnSpeed(35.0f)
, mGrappleJumpForce(13.0f)
, mGrappleReleaseTime(1.0f)
, mGrappleJumpMode(2)
, mPlayerHeight(2.7f)
, mPlayerXYHalfExtent(0.5f)
, mStepUpHeight(1.0f)
, mStepDownHeight(0.8f)
, mPlayerBallHalfExtent(0.7f)
, mFirstPersonCameraSpeed(6e+01f)
, x2b8_(0.0f)
, mJumpCameraPitchDownStart(0.1f)
, mJumpCameraPitchDownFull(4.0f)
, mJumpCameraPitchDownAngle(73.0f)
, mFallCameraPitchDownStart(0.3f)
, mFallCameraPitchDownFull(4.0f)
, mFallCameraPitchDownAngle(73.0f)
, x2d4_(2.0f)
, x2d8_(1.5f)
, x2dc_(0.5f)
, mFrozenTimeout(18.0f)
, mIceBreakJumpCount(4)
, mVariaDamageReduction(0.1f)
, mGravityDamageReduction(0.2f)
, mPhazonDamageReduction(0.5f)
, mFreelookTurnsPlayer(true)
, x2f5_(true)
, x2f6_(false)
, mMoveDuringFreeLook(false)
, mHoldButtonsForFreeLook(true)
, mTwoButtonsForFreeLook(false)
, x2fa_(false)
, x2fb_(false)
, x2fc_(true)
, mAimWhenOrbitingPoint(true)
, mStayInFreeLookWhileFiring(true)
, x2ff_(true)
, x300_(false)
, mOrbitFixedOffset(false)
, mGunButtonTogglesHolster(false)
, mGunNotFiringHolstersGun(true)
, mFallingDoubleJump(false)
, mImpulseDoubleJump(true)
, mFiringCancelsCameraPitch(true)
, mAssistedAimingIgnoreHorizontal(true)
, mAssistedAimingIgnoreVertical(true)
, mDashEnabled(true)
, mDashOnButtonRelease(true)
, mScanRetention(true)
, mScanFreezesGame(true)
, mOrbitWhileScanning(true)
, mOrbitReleaseBreaksGrapple(true)
, mInvertGrappleTurn(true)
, x310_(true) {}

SLdrTwk_Player_MP1Typedef::~SLdrTwk_Player_MP1Typedef() {}

void SLdrTwk_Player_MP1Typedef::Load(SLdrTwk_Player_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa39a772e:
      SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::Load(to.mTwk_Grapple_Beam_Typedef, in, context);
      break;
    case 0xf89253c9:
      to.mMaxTranslationalAcceleration0 = in.ReadReal32();
      break;
    case 0x208b26d4:
      to.mMaxTranslationalAcceleration1 = in.ReadReal32();
      break;
    case 0x6bf54cc0:
      to.mMaxTranslationalAcceleration2 = in.ReadReal32();
      break;
    case 0xb534718c:
      to.mMaxTranslationalAcceleration3 = in.ReadReal32();
      break;
    case 0x540a57a1:
      to.mMaxTranslationalAcceleration4 = in.ReadReal32();
      break;
    case 0xbd48980d:
      to.mMaxTranslationalAcceleration5 = in.ReadReal32();
      break;
    case 0x887cfc1e:
      to.mMaxTranslationalAcceleration6 = in.ReadReal32();
      break;
    case 0x3de651a4:
      to.mMaxTranslationalAcceleration7 = in.ReadReal32();
      break;
    case 0xdbdf5ded:
      to.mMaxRotationalAcceleration0 = in.ReadReal32();
      break;
    case 0xdbe7da7b:
      to.mMaxRotationalAcceleration1 = in.ReadReal32();
      break;
    case 0x90e6cfc7:
      to.mMaxRotationalAcceleration2 = in.ReadReal32();
      break;
    case 0xc4f10a8a:
      to.mMaxRotationalAcceleration3 = in.ReadReal32();
      break;
    case 0x66065028:
      to.mMaxRotationalAcceleration4 = in.ReadReal32();
      break;
    case 0x02368f74:
      to.mMaxRotationalAcceleration5 = in.ReadReal32();
      break;
    case 0xb88a0c5a:
      to.mMaxRotationalAcceleration6 = in.ReadReal32();
      break;
    case 0x346b79f9:
      to.mMaxRotationalAcceleration7 = in.ReadReal32();
      break;
    case 0x273faadb:
      to.mTranslationFriction0 = in.ReadReal32();
      break;
    case 0x5dbc263a:
      to.mTranslationFriction1 = in.ReadReal32();
      break;
    case 0x70c03110:
      to.mTranslationFriction2 = in.ReadReal32();
      break;
    case 0x75635352:
      to.mTranslationFriction3 = in.ReadReal32();
      break;
    case 0x41256373:
      to.mTranslationFriction4 = in.ReadReal32();
      break;
    case 0x9f6032e5:
      to.mTranslationFriction5 = in.ReadReal32();
      break;
    case 0x8abe729b:
      to.mTranslationFriction6 = in.ReadReal32();
      break;
    case 0xdf51e744:
      to.mTranslationFriction7 = in.ReadReal32();
      break;
    case 0x3fc4c449:
      to.mRotationFriction0 = in.ReadReal32();
      break;
    case 0xbabc92e2:
      to.mRotationFriction1 = in.ReadReal32();
      break;
    case 0x6f175667:
      to.mRotationFriction2 = in.ReadReal32();
      break;
    case 0x4b064da9:
      to.mRotationFriction3 = in.ReadReal32();
      break;
    case 0xefdcffca:
      to.mRotationFriction4 = in.ReadReal32();
      break;
    case 0x46d257c6:
      to.mRotationFriction5 = in.ReadReal32();
      break;
    case 0xc59fc39e:
      to.mRotationFriction6 = in.ReadReal32();
      break;
    case 0x39f1cf04:
      to.mRotationFriction7 = in.ReadReal32();
      break;
    case 0x46a4b206:
      to.mRotationMaxSpeed0 = in.ReadReal32();
      break;
    case 0x820528c7:
      to.mRotationMaxSpeed1 = in.ReadReal32();
      break;
    case 0x4ef0ca13:
      to.mRotationMaxSpeed2 = in.ReadReal32();
      break;
    case 0xa91e48df:
      to.mRotationMaxSpeed3 = in.ReadReal32();
      break;
    case 0x54fcb5d3:
      to.mRotationMaxSpeed4 = in.ReadReal32();
      break;
    case 0xdbf928c9:
      to.mRotationMaxSpeed5 = in.ReadReal32();
      break;
    case 0x77e4f94e:
      to.mRotationMaxSpeed6 = in.ReadReal32();
      break;
    case 0xabab87a7:
      to.mRotationMaxSpeed7 = in.ReadReal32();
      break;
    case 0x444625cf:
      to.mTranslationMaxSpeed0 = in.ReadReal32();
      break;
    case 0xf51503c1:
      to.mTranslationMaxSpeed1 = in.ReadReal32();
      break;
    case 0x317b7186:
      to.mTranslationMaxSpeed2 = in.ReadReal32();
      break;
    case 0x70be5db1:
      to.mTranslationMaxSpeed3 = in.ReadReal32();
      break;
    case 0x3d4be2ff:
      to.mTranslationMaxSpeed4 = in.ReadReal32();
      break;
    case 0x291d0aab:
      to.mTranslationMaxSpeed5 = in.ReadReal32();
      break;
    case 0x47063a83:
      to.mTranslationMaxSpeed6 = in.ReadReal32();
      break;
    case 0xac2f696a:
      to.mTranslationMaxSpeed7 = in.ReadReal32();
      break;
    case 0x4e6fb494:
      to.mNormalGravAccel = in.ReadReal32();
      break;
    case 0x9cdc6557:
      to.mFluidGravAccel = in.ReadReal32();
      break;
    case 0x0108ef3a:
      to.mVerticalJumpAccel = in.ReadReal32();
      break;
    case 0xe2a83e82:
      to.mHorizontalJumpAccel = in.ReadReal32();
      break;
    case 0xa24a5661:
      to.mVerticalDoubleJumpAccel = in.ReadReal32();
      break;
    case 0x05905196:
      to.mHorizontalDoubleJumpAccel = in.ReadReal32();
      break;
    case 0xe361812d:
      to.mWaterJumpFactor = in.ReadReal32();
      break;
    case 0x9a25fdf0:
      to.mWaterBallJumpFactor = in.ReadReal32();
      break;
    case 0xafd93705:
      to.mLavaJumpFactor = in.ReadReal32();
      break;
    case 0x1777746a:
      to.mLavaBallJumpFactor = in.ReadReal32();
      break;
    case 0xcfc85b0e:
      to.mPhazonJumpFactor = in.ReadReal32();
      break;
    case 0x44b97824:
      to.mPhazonBallJumpFactor = in.ReadReal32();
      break;
    case 0xc1943052:
      to.mAllowedJumpTime = in.ReadReal32();
      break;
    case 0x999e784c:
      to.mAllowedDoubleJumpTime = in.ReadReal32();
      break;
    case 0x1d6bd1e2:
      to.mMinDoubleJumpWindow = in.ReadReal32();
      break;
    case 0xe866b8e1:
      to.mMaxDoubleJumpWindow = in.ReadReal32();
      break;
    case 0x6af4fdef:
      to.x110_ = in.ReadReal32();
      break;
    case 0xe6e3d614:
      to.mMinJumpTime = in.ReadReal32();
      break;
    case 0xbce27db0:
      to.mMinDoubleJumpTime = in.ReadReal32();
      break;
    case 0xce4956f3:
      to.mAllowedLedgeTime = in.ReadReal32();
      break;
    case 0x3064499b:
      to.mDoubleJumpImpulse = in.ReadReal32();
      break;
    case 0xf1ce5034:
      to.mBackwardsForceMultiplier = in.ReadReal32();
      break;
    case 0x9f052640:
      to.mBombJumpRadius = in.ReadReal32();
      break;
    case 0xc9ceef7f:
      to.mBombJumpHeight = in.ReadReal32();
      break;
    case 0xa594f7ea:
      to.mEyeOffset = in.ReadReal32();
      break;
    case 0x4d5285b6:
      to.mTurnSpeedMultiplier = in.ReadReal32();
      break;
    case 0x8fa764c3:
      to.mFreeLookTurnSpeedMultiplier = in.ReadReal32();
      break;
    case 0xb83beb2b:
      to.mHorizontalFreeLookAngleVel = in.ReadReal32();
      break;
    case 0xed820360:
      to.mVerticalFreeLookAngleVel = in.ReadReal32();
      break;
    case 0x3ad8f1a2:
      to.mFreeLookSpeed = in.ReadReal32();
      break;
    case 0xfc83bed6:
      to.mFreeLookSnapSpeed = in.ReadReal32();
      break;
    case 0x72b9ee27:
      to.x14c_ = in.ReadReal32();
      break;
    case 0xfa368db4:
      to.mFreeLookCenteredThresholdAngle = in.ReadReal32();
      break;
    case 0x54ca287c:
      to.mFreeLookCenteredTime = in.ReadReal32();
      break;
    case 0xe538c563:
      to.mFreeLookDampenFactor = in.ReadReal32();
      break;
    case 0xb9a12b79:
      to.mLeftDiv = in.ReadReal32();
      break;
    case 0xb16d0765:
      to.mRightDiv = in.ReadReal32();
      break;
    case 0x4f41658f:
      to.x164_ = in.ReadReal32();
      break;
    case 0x2257cfa4:
      to.x168_ = in.ReadReal32();
      break;
    case 0x0f6beb62:
      to.mAimMaxDistance = in.ReadReal32();
      break;
    case 0xc1f2aa5c:
      to.x170_ = in.ReadReal32();
      break;
    case 0x2d721ecb:
      to.x174_ = in.ReadReal32();
      break;
    case 0x7675656b:
      to.x178_ = in.ReadReal32();
      break;
    case 0xe520cde9:
      to.x17c_ = in.ReadReal32();
      break;
    case 0x1380df5d:
      to.x180_ = in.ReadReal32();
      break;
    case 0x6a239d2b:
      to.mAimThresholdDistance = in.ReadReal32();
      break;
    case 0x419afc62:
      to.x188_ = in.ReadReal32();
      break;
    case 0xa578ddc9:
      to.x18c_ = in.ReadReal32();
      break;
    case 0xe1ba913a:
      to.mAimBoxWidth = in.ReadReal32();
      break;
    case 0xfd016af9:
      to.mAimBoxHeight = in.ReadReal32();
      break;
    case 0xfc8896f2:
      to.mAimTargetTimer = in.ReadReal32();
      break;
    case 0x5b4e59dc:
      to.mAimAssistHorizontalAngle = in.ReadReal32();
      break;
    case 0x3a38d1b2:
      to.mAimAssistVerticalAngle = in.ReadReal32();
      break;
    case 0x59a8c4d5:
      to.mOrbitMinDistance0 = in.ReadReal32();
      break;
    case 0x109e1693:
      to.mOrbitNormalDistance0 = in.ReadReal32();
      break;
    case 0x16ab4fc8:
      to.mOrbitMaxDistance0 = in.ReadReal32();
      break;
    case 0x2d2ad9ee:
      to.mOrbitMinDistance1 = in.ReadReal32();
      break;
    case 0xb5f98fe1:
      to.mOrbitNormalDistance1 = in.ReadReal32();
      break;
    case 0x0ed4f44a:
      to.mOrbitMaxDistance1 = in.ReadReal32();
      break;
    case 0xe47d2b74:
      to.mOrbitMinDistance2 = in.ReadReal32();
      break;
    case 0xee222aa3:
      to.mOrbitNormalDistance2 = in.ReadReal32();
      break;
    case 0x2f697175:
      to.mOrbitMaxDistance2 = in.ReadReal32();
      break;
    case 0xee6a4e51:
      to.x1c8_ = in.ReadReal32();
      break;
    case 0x2a4dd2f5:
      to.mOrbitModeTimer = in.ReadReal32();
      break;
    case 0x71eba540:
      to.mOrbitCameraSpeed = in.ReadReal32();
      break;
    case 0x440ff802:
      to.mOrbitUpperAngle = in.ReadReal32();
      break;
    case 0x0e4524fe:
      to.mOrbitLowerAngle = in.ReadReal32();
      break;
    case 0xba2a8be8:
      to.mOrbitHorizAngle = in.ReadReal32();
      break;
    case 0xdc4711f5:
      to.x1e0_ = in.ReadReal32();
      break;
    case 0x5d11fdca:
      to.x1e4_ = in.ReadReal32();
      break;
    case 0x3441a7fb:
      to.mOrbitMaxTargetDistance = in.ReadReal32();
      break;
    case 0x975eee61:
      to.mOrbitMaxLockDistance = in.ReadReal32();
      break;
    case 0x548b84b9:
      to.mOrbitDistanceThreshold = in.ReadReal32();
      break;
    case 0xc8b826e2:
      to.mOrbitScreenBoxHalfExtentX0 = in.ReadInt32();
      break;
    case 0xdef90fa6:
      to.mOrbitScreenBoxHalfExtentY0 = in.ReadInt32();
      break;
    case 0x06887974:
      to.mOrbitScreenBoxCenterX0 = in.ReadInt32();
      break;
    case 0xbe93d2d2:
      to.mOrbitScreenBoxCenterY0 = in.ReadInt32();
      break;
    case 0xc01473b9:
      to.mOrbitZoneIdealX0 = in.ReadInt32();
      break;
    case 0x83bb07b8:
      to.mOrbitZoneIdealY0 = in.ReadInt32();
      break;
    case 0xf5a3d9ba:
      to.mOrbitScreenBoxHalfExtentX1 = in.ReadInt32();
      break;
    case 0x68b6c592:
      to.mOrbitScreenBoxHalfExtentY1 = in.ReadInt32();
      break;
    case 0xfb03b71e:
      to.mOrbitScreenBoxCenterX1 = in.ReadInt32();
      break;
    case 0xa2927100:
      to.mOrbitScreenBoxCenterY1 = in.ReadInt32();
      break;
    case 0x114db825:
      to.mOrbitZoneIdealX1 = in.ReadInt32();
      break;
    case 0x43106c1e:
      to.mOrbitZoneIdealY1 = in.ReadInt32();
      break;
    case 0x4af86019:
      to.mOrbitNearX = in.ReadReal32();
      break;
    case 0x3ad77199:
      to.mOrbitNearZ = in.ReadReal32();
      break;
    case 0x934eabaa:
      to.x22c_ = in.ReadReal32();
      break;
    case 0x59b1316e:
      to.x230_ = in.ReadReal32();
      break;
    case 0x1db43a2c:
      to.mOrbitFixedOffsetZDiff = in.ReadReal32();
      break;
    case 0xaf6d3f1c:
      to.mOrbitZRange = in.ReadReal32();
      break;
    case 0x70e03b70:
      to.x23c_ = in.ReadReal32();
      break;
    case 0x9149d77b:
      to.x240_ = in.ReadReal32();
      break;
    case 0x4b004bfe:
      to.x244_ = in.ReadReal32();
      break;
    case 0x0e4123d5:
      to.mOrbitPreventionTime = in.ReadReal32();
      break;
    case 0xeab842a6:
      to.mDashButtonHoldCancelTime = in.ReadReal32();
      break;
    case 0xac2ac8b5:
      to.mDashStrafeInputThreshold = in.ReadReal32();
      break;
    case 0x9f549f82:
      to.mSidewaysDoubleJumpImpulse = in.ReadReal32();
      break;
    case 0x4f46a6f1:
      to.mSidewaysVerticalDoubleJumpAccel = in.ReadReal32();
      break;
    case 0x620fa6f0:
      to.mSidewaysHorizontalDoubleJumpAccel = in.ReadReal32();
      break;
    case 0x2061581c:
      to.mScanningRange = in.ReadReal32();
      break;
    case 0xe6dbd8a6:
      to.mScanMaxTargetDistance = in.ReadReal32();
      break;
    case 0x942ccfd8:
      to.mScanMaxLockDistance = in.ReadReal32();
      break;
    case 0x1cebabbc:
      to.mOrbitDistanceMax = in.ReadReal32();
      break;
    case 0x622bd08a:
      to.mGrappleSwingLength = in.ReadReal32();
      break;
    case 0x3c2a4e60:
      to.mGrappleSwingPeriod = in.ReadReal32();
      break;
    case 0x2dabac68:
      to.mGrapplePullSpeedMin = in.ReadReal32();
      break;
    case 0xde934f3f:
      to.mGrappleCameraSpeed = in.ReadReal32();
      break;
    case 0x468b0349:
      to.mMaxGrappleLockedTurnAlignDistance = in.ReadReal32();
      break;
    case 0xe73975f3:
      to.mGrapplePullSpeedProportion = in.ReadReal32();
      break;
    case 0x2611dd8a:
      to.mGrapplePullSpeedMax = in.ReadReal32();
      break;
    case 0x30118d45:
      to.mGrappleLookCenterSpeed = in.ReadReal32();
      break;
    case 0x47b4dc2d:
      to.mMaxGrappleTurnSpeed = in.ReadReal32();
      break;
    case 0xf3fec605:
      to.mGrappleJumpForce = in.ReadReal32();
      break;
    case 0x482af18c:
      to.mGrappleReleaseTime = in.ReadReal32();
      break;
    case 0x66b13dcb:
      to.mGrappleJumpMode = in.ReadInt32();
      break;
    case 0x682fc375:
      to.mPlayerHeight = in.ReadReal32();
      break;
    case 0x5f1a5d00:
      to.mPlayerXYHalfExtent = in.ReadReal32();
      break;
    case 0x297a9ce8:
      to.mStepUpHeight = in.ReadReal32();
      break;
    case 0xaf34a487:
      to.mStepDownHeight = in.ReadReal32();
      break;
    case 0xee8d0e48:
      to.mPlayerBallHalfExtent = in.ReadReal32();
      break;
    case 0x3aed5048:
      to.mFirstPersonCameraSpeed = in.ReadReal32();
      break;
    case 0xa3aa8e2e:
      to.x2b8_ = in.ReadReal32();
      break;
    case 0xcc1be30a:
      to.mJumpCameraPitchDownStart = in.ReadReal32();
      break;
    case 0xc74ba7ba:
      to.mJumpCameraPitchDownFull = in.ReadReal32();
      break;
    case 0x609dd80e:
      to.mJumpCameraPitchDownAngle = in.ReadReal32();
      break;
    case 0x489ee738:
      to.mFallCameraPitchDownStart = in.ReadReal32();
      break;
    case 0x98cc16a6:
      to.mFallCameraPitchDownFull = in.ReadReal32();
      break;
    case 0x165be702:
      to.mFallCameraPitchDownAngle = in.ReadReal32();
      break;
    case 0xa1df8dbb:
      to.x2d4_ = in.ReadReal32();
      break;
    case 0xcacdae69:
      to.x2d8_ = in.ReadReal32();
      break;
    case 0x9b82d755:
      to.x2dc_ = in.ReadReal32();
      break;
    case 0xd0f15c5b:
      to.mFrozenTimeout = in.ReadReal32();
      break;
    case 0xaf266418:
      to.mIceBreakJumpCount = in.ReadInt32();
      break;
    case 0x2b29bc57:
      to.mVariaDamageReduction = in.ReadReal32();
      break;
    case 0xda2eaa02:
      to.mGravityDamageReduction = in.ReadReal32();
      break;
    case 0x74e0ab70:
      to.mPhazonDamageReduction = in.ReadReal32();
      break;
    case 0x48a0f6ad:
      to.mFreelookTurnsPlayer = in.ReadBool();
      break;
    case 0x681e3f4f:
      to.x2f5_ = in.ReadBool();
      break;
    case 0x122692b5:
      to.x2f6_ = in.ReadBool();
      break;
    case 0xba76b637:
      to.mMoveDuringFreeLook = in.ReadBool();
      break;
    case 0x1e25fa82:
      to.mHoldButtonsForFreeLook = in.ReadBool();
      break;
    case 0xe8a54af4:
      to.mTwoButtonsForFreeLook = in.ReadBool();
      break;
    case 0x94748caf:
      to.x2fa_ = in.ReadBool();
      break;
    case 0x3eced620:
      to.x2fb_ = in.ReadBool();
      break;
    case 0xb3586112:
      to.x2fc_ = in.ReadBool();
      break;
    case 0x421fe583:
      to.mAimWhenOrbitingPoint = in.ReadBool();
      break;
    case 0xe7bb8e81:
      to.mStayInFreeLookWhileFiring = in.ReadBool();
      break;
    case 0x312a72c8:
      to.x2ff_ = in.ReadBool();
      break;
    case 0xdfe55fa9:
      to.x300_ = in.ReadBool();
      break;
    case 0x4322f85c:
      to.mOrbitFixedOffset = in.ReadBool();
      break;
    case 0x4b2d0af1:
      to.mGunButtonTogglesHolster = in.ReadBool();
      break;
    case 0x9e1f0be8:
      to.mGunNotFiringHolstersGun = in.ReadBool();
      break;
    case 0x87412740:
      to.mFallingDoubleJump = in.ReadBool();
      break;
    case 0xf619ac3d:
      to.mImpulseDoubleJump = in.ReadBool();
      break;
    case 0x88d73e05:
      to.mFiringCancelsCameraPitch = in.ReadBool();
      break;
    case 0x10862166:
      to.mAssistedAimingIgnoreHorizontal = in.ReadBool();
      break;
    case 0xfe9f1a4a:
      to.mAssistedAimingIgnoreVertical = in.ReadBool();
      break;
    case 0x1f4ebd03:
      to.mDashEnabled = in.ReadBool();
      break;
    case 0xe6f832a0:
      to.mDashOnButtonRelease = in.ReadBool();
      break;
    case 0xdf965aa1:
      to.mScanRetention = in.ReadBool();
      break;
    case 0x27b8d7d6:
      to.mScanFreezesGame = in.ReadBool();
      break;
    case 0x24bfd8b1:
      to.mOrbitWhileScanning = in.ReadBool();
      break;
    case 0xebabcb27:
      to.mOrbitReleaseBreaksGrapple = in.ReadBool();
      break;
    case 0x1a55a118:
      to.mInvertGrappleTurn = in.ReadBool();
      break;
    case 0x60687e69:
      to.x310_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Player_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa39a772e:
      size += SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_Player_MP1Typedef::DeepCopyTo(const SLdrTwk_Player_MP1Typedef& from, SLdrTwk_Player_MP1Typedef& to) {
  SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::DeepCopyTo(from.mTwk_Grapple_Beam_Typedef, to.mTwk_Grapple_Beam_Typedef);
  to.mMaxTranslationalAcceleration0 = from.mMaxTranslationalAcceleration0;
  to.mMaxTranslationalAcceleration1 = from.mMaxTranslationalAcceleration1;
  to.mMaxTranslationalAcceleration2 = from.mMaxTranslationalAcceleration2;
  to.mMaxTranslationalAcceleration3 = from.mMaxTranslationalAcceleration3;
  to.mMaxTranslationalAcceleration4 = from.mMaxTranslationalAcceleration4;
  to.mMaxTranslationalAcceleration5 = from.mMaxTranslationalAcceleration5;
  to.mMaxTranslationalAcceleration6 = from.mMaxTranslationalAcceleration6;
  to.mMaxTranslationalAcceleration7 = from.mMaxTranslationalAcceleration7;
  to.mMaxRotationalAcceleration0 = from.mMaxRotationalAcceleration0;
  to.mMaxRotationalAcceleration1 = from.mMaxRotationalAcceleration1;
  to.mMaxRotationalAcceleration2 = from.mMaxRotationalAcceleration2;
  to.mMaxRotationalAcceleration3 = from.mMaxRotationalAcceleration3;
  to.mMaxRotationalAcceleration4 = from.mMaxRotationalAcceleration4;
  to.mMaxRotationalAcceleration5 = from.mMaxRotationalAcceleration5;
  to.mMaxRotationalAcceleration6 = from.mMaxRotationalAcceleration6;
  to.mMaxRotationalAcceleration7 = from.mMaxRotationalAcceleration7;
  to.mTranslationFriction0 = from.mTranslationFriction0;
  to.mTranslationFriction1 = from.mTranslationFriction1;
  to.mTranslationFriction2 = from.mTranslationFriction2;
  to.mTranslationFriction3 = from.mTranslationFriction3;
  to.mTranslationFriction4 = from.mTranslationFriction4;
  to.mTranslationFriction5 = from.mTranslationFriction5;
  to.mTranslationFriction6 = from.mTranslationFriction6;
  to.mTranslationFriction7 = from.mTranslationFriction7;
  to.mRotationFriction0 = from.mRotationFriction0;
  to.mRotationFriction1 = from.mRotationFriction1;
  to.mRotationFriction2 = from.mRotationFriction2;
  to.mRotationFriction3 = from.mRotationFriction3;
  to.mRotationFriction4 = from.mRotationFriction4;
  to.mRotationFriction5 = from.mRotationFriction5;
  to.mRotationFriction6 = from.mRotationFriction6;
  to.mRotationFriction7 = from.mRotationFriction7;
  to.mRotationMaxSpeed0 = from.mRotationMaxSpeed0;
  to.mRotationMaxSpeed1 = from.mRotationMaxSpeed1;
  to.mRotationMaxSpeed2 = from.mRotationMaxSpeed2;
  to.mRotationMaxSpeed3 = from.mRotationMaxSpeed3;
  to.mRotationMaxSpeed4 = from.mRotationMaxSpeed4;
  to.mRotationMaxSpeed5 = from.mRotationMaxSpeed5;
  to.mRotationMaxSpeed6 = from.mRotationMaxSpeed6;
  to.mRotationMaxSpeed7 = from.mRotationMaxSpeed7;
  to.mTranslationMaxSpeed0 = from.mTranslationMaxSpeed0;
  to.mTranslationMaxSpeed1 = from.mTranslationMaxSpeed1;
  to.mTranslationMaxSpeed2 = from.mTranslationMaxSpeed2;
  to.mTranslationMaxSpeed3 = from.mTranslationMaxSpeed3;
  to.mTranslationMaxSpeed4 = from.mTranslationMaxSpeed4;
  to.mTranslationMaxSpeed5 = from.mTranslationMaxSpeed5;
  to.mTranslationMaxSpeed6 = from.mTranslationMaxSpeed6;
  to.mTranslationMaxSpeed7 = from.mTranslationMaxSpeed7;
  to.mNormalGravAccel = from.mNormalGravAccel;
  to.mFluidGravAccel = from.mFluidGravAccel;
  to.mVerticalJumpAccel = from.mVerticalJumpAccel;
  to.mHorizontalJumpAccel = from.mHorizontalJumpAccel;
  to.mVerticalDoubleJumpAccel = from.mVerticalDoubleJumpAccel;
  to.mHorizontalDoubleJumpAccel = from.mHorizontalDoubleJumpAccel;
  to.mWaterJumpFactor = from.mWaterJumpFactor;
  to.mWaterBallJumpFactor = from.mWaterBallJumpFactor;
  to.mLavaJumpFactor = from.mLavaJumpFactor;
  to.mLavaBallJumpFactor = from.mLavaBallJumpFactor;
  to.mPhazonJumpFactor = from.mPhazonJumpFactor;
  to.mPhazonBallJumpFactor = from.mPhazonBallJumpFactor;
  to.mAllowedJumpTime = from.mAllowedJumpTime;
  to.mAllowedDoubleJumpTime = from.mAllowedDoubleJumpTime;
  to.mMinDoubleJumpWindow = from.mMinDoubleJumpWindow;
  to.mMaxDoubleJumpWindow = from.mMaxDoubleJumpWindow;
  to.x110_ = from.x110_;
  to.mMinJumpTime = from.mMinJumpTime;
  to.mMinDoubleJumpTime = from.mMinDoubleJumpTime;
  to.mAllowedLedgeTime = from.mAllowedLedgeTime;
  to.mDoubleJumpImpulse = from.mDoubleJumpImpulse;
  to.mBackwardsForceMultiplier = from.mBackwardsForceMultiplier;
  to.mBombJumpRadius = from.mBombJumpRadius;
  to.mBombJumpHeight = from.mBombJumpHeight;
  to.mEyeOffset = from.mEyeOffset;
  to.mTurnSpeedMultiplier = from.mTurnSpeedMultiplier;
  to.mFreeLookTurnSpeedMultiplier = from.mFreeLookTurnSpeedMultiplier;
  to.mHorizontalFreeLookAngleVel = from.mHorizontalFreeLookAngleVel;
  to.mVerticalFreeLookAngleVel = from.mVerticalFreeLookAngleVel;
  to.mFreeLookSpeed = from.mFreeLookSpeed;
  to.mFreeLookSnapSpeed = from.mFreeLookSnapSpeed;
  to.x14c_ = from.x14c_;
  to.mFreeLookCenteredThresholdAngle = from.mFreeLookCenteredThresholdAngle;
  to.mFreeLookCenteredTime = from.mFreeLookCenteredTime;
  to.mFreeLookDampenFactor = from.mFreeLookDampenFactor;
  to.mLeftDiv = from.mLeftDiv;
  to.mRightDiv = from.mRightDiv;
  to.x164_ = from.x164_;
  to.x168_ = from.x168_;
  to.mAimMaxDistance = from.mAimMaxDistance;
  to.x170_ = from.x170_;
  to.x174_ = from.x174_;
  to.x178_ = from.x178_;
  to.x17c_ = from.x17c_;
  to.x180_ = from.x180_;
  to.mAimThresholdDistance = from.mAimThresholdDistance;
  to.x188_ = from.x188_;
  to.x18c_ = from.x18c_;
  to.mAimBoxWidth = from.mAimBoxWidth;
  to.mAimBoxHeight = from.mAimBoxHeight;
  to.mAimTargetTimer = from.mAimTargetTimer;
  to.mAimAssistHorizontalAngle = from.mAimAssistHorizontalAngle;
  to.mAimAssistVerticalAngle = from.mAimAssistVerticalAngle;
  to.mOrbitMinDistance0 = from.mOrbitMinDistance0;
  to.mOrbitNormalDistance0 = from.mOrbitNormalDistance0;
  to.mOrbitMaxDistance0 = from.mOrbitMaxDistance0;
  to.mOrbitMinDistance1 = from.mOrbitMinDistance1;
  to.mOrbitNormalDistance1 = from.mOrbitNormalDistance1;
  to.mOrbitMaxDistance1 = from.mOrbitMaxDistance1;
  to.mOrbitMinDistance2 = from.mOrbitMinDistance2;
  to.mOrbitNormalDistance2 = from.mOrbitNormalDistance2;
  to.mOrbitMaxDistance2 = from.mOrbitMaxDistance2;
  to.x1c8_ = from.x1c8_;
  to.mOrbitModeTimer = from.mOrbitModeTimer;
  to.mOrbitCameraSpeed = from.mOrbitCameraSpeed;
  to.mOrbitUpperAngle = from.mOrbitUpperAngle;
  to.mOrbitLowerAngle = from.mOrbitLowerAngle;
  to.mOrbitHorizAngle = from.mOrbitHorizAngle;
  to.x1e0_ = from.x1e0_;
  to.x1e4_ = from.x1e4_;
  to.mOrbitMaxTargetDistance = from.mOrbitMaxTargetDistance;
  to.mOrbitMaxLockDistance = from.mOrbitMaxLockDistance;
  to.mOrbitDistanceThreshold = from.mOrbitDistanceThreshold;
  to.mOrbitScreenBoxHalfExtentX0 = from.mOrbitScreenBoxHalfExtentX0;
  to.mOrbitScreenBoxHalfExtentY0 = from.mOrbitScreenBoxHalfExtentY0;
  to.mOrbitScreenBoxCenterX0 = from.mOrbitScreenBoxCenterX0;
  to.mOrbitScreenBoxCenterY0 = from.mOrbitScreenBoxCenterY0;
  to.mOrbitZoneIdealX0 = from.mOrbitZoneIdealX0;
  to.mOrbitZoneIdealY0 = from.mOrbitZoneIdealY0;
  to.mOrbitScreenBoxHalfExtentX1 = from.mOrbitScreenBoxHalfExtentX1;
  to.mOrbitScreenBoxHalfExtentY1 = from.mOrbitScreenBoxHalfExtentY1;
  to.mOrbitScreenBoxCenterX1 = from.mOrbitScreenBoxCenterX1;
  to.mOrbitScreenBoxCenterY1 = from.mOrbitScreenBoxCenterY1;
  to.mOrbitZoneIdealX1 = from.mOrbitZoneIdealX1;
  to.mOrbitZoneIdealY1 = from.mOrbitZoneIdealY1;
  to.mOrbitNearX = from.mOrbitNearX;
  to.mOrbitNearZ = from.mOrbitNearZ;
  to.x22c_ = from.x22c_;
  to.x230_ = from.x230_;
  to.mOrbitFixedOffsetZDiff = from.mOrbitFixedOffsetZDiff;
  to.mOrbitZRange = from.mOrbitZRange;
  to.x23c_ = from.x23c_;
  to.x240_ = from.x240_;
  to.x244_ = from.x244_;
  to.mOrbitPreventionTime = from.mOrbitPreventionTime;
  to.mDashButtonHoldCancelTime = from.mDashButtonHoldCancelTime;
  to.mDashStrafeInputThreshold = from.mDashStrafeInputThreshold;
  to.mSidewaysDoubleJumpImpulse = from.mSidewaysDoubleJumpImpulse;
  to.mSidewaysVerticalDoubleJumpAccel = from.mSidewaysVerticalDoubleJumpAccel;
  to.mSidewaysHorizontalDoubleJumpAccel = from.mSidewaysHorizontalDoubleJumpAccel;
  to.mScanningRange = from.mScanningRange;
  to.mScanMaxTargetDistance = from.mScanMaxTargetDistance;
  to.mScanMaxLockDistance = from.mScanMaxLockDistance;
  to.mOrbitDistanceMax = from.mOrbitDistanceMax;
  to.mGrappleSwingLength = from.mGrappleSwingLength;
  to.mGrappleSwingPeriod = from.mGrappleSwingPeriod;
  to.mGrapplePullSpeedMin = from.mGrapplePullSpeedMin;
  to.mGrappleCameraSpeed = from.mGrappleCameraSpeed;
  to.mMaxGrappleLockedTurnAlignDistance = from.mMaxGrappleLockedTurnAlignDistance;
  to.mGrapplePullSpeedProportion = from.mGrapplePullSpeedProportion;
  to.mGrapplePullSpeedMax = from.mGrapplePullSpeedMax;
  to.mGrappleLookCenterSpeed = from.mGrappleLookCenterSpeed;
  to.mMaxGrappleTurnSpeed = from.mMaxGrappleTurnSpeed;
  to.mGrappleJumpForce = from.mGrappleJumpForce;
  to.mGrappleReleaseTime = from.mGrappleReleaseTime;
  to.mGrappleJumpMode = from.mGrappleJumpMode;
  to.mPlayerHeight = from.mPlayerHeight;
  to.mPlayerXYHalfExtent = from.mPlayerXYHalfExtent;
  to.mStepUpHeight = from.mStepUpHeight;
  to.mStepDownHeight = from.mStepDownHeight;
  to.mPlayerBallHalfExtent = from.mPlayerBallHalfExtent;
  to.mFirstPersonCameraSpeed = from.mFirstPersonCameraSpeed;
  to.x2b8_ = from.x2b8_;
  to.mJumpCameraPitchDownStart = from.mJumpCameraPitchDownStart;
  to.mJumpCameraPitchDownFull = from.mJumpCameraPitchDownFull;
  to.mJumpCameraPitchDownAngle = from.mJumpCameraPitchDownAngle;
  to.mFallCameraPitchDownStart = from.mFallCameraPitchDownStart;
  to.mFallCameraPitchDownFull = from.mFallCameraPitchDownFull;
  to.mFallCameraPitchDownAngle = from.mFallCameraPitchDownAngle;
  to.x2d4_ = from.x2d4_;
  to.x2d8_ = from.x2d8_;
  to.x2dc_ = from.x2dc_;
  to.mFrozenTimeout = from.mFrozenTimeout;
  to.mIceBreakJumpCount = from.mIceBreakJumpCount;
  to.mVariaDamageReduction = from.mVariaDamageReduction;
  to.mGravityDamageReduction = from.mGravityDamageReduction;
  to.mPhazonDamageReduction = from.mPhazonDamageReduction;
  to.mFreelookTurnsPlayer = from.mFreelookTurnsPlayer;
  to.x2f5_ = from.x2f5_;
  to.x2f6_ = from.x2f6_;
  to.mMoveDuringFreeLook = from.mMoveDuringFreeLook;
  to.mHoldButtonsForFreeLook = from.mHoldButtonsForFreeLook;
  to.mTwoButtonsForFreeLook = from.mTwoButtonsForFreeLook;
  to.x2fa_ = from.x2fa_;
  to.x2fb_ = from.x2fb_;
  to.x2fc_ = from.x2fc_;
  to.mAimWhenOrbitingPoint = from.mAimWhenOrbitingPoint;
  to.mStayInFreeLookWhileFiring = from.mStayInFreeLookWhileFiring;
  to.x2ff_ = from.x2ff_;
  to.x300_ = from.x300_;
  to.mOrbitFixedOffset = from.mOrbitFixedOffset;
  to.mGunButtonTogglesHolster = from.mGunButtonTogglesHolster;
  to.mGunNotFiringHolstersGun = from.mGunNotFiringHolstersGun;
  to.mFallingDoubleJump = from.mFallingDoubleJump;
  to.mImpulseDoubleJump = from.mImpulseDoubleJump;
  to.mFiringCancelsCameraPitch = from.mFiringCancelsCameraPitch;
  to.mAssistedAimingIgnoreHorizontal = from.mAssistedAimingIgnoreHorizontal;
  to.mAssistedAimingIgnoreVertical = from.mAssistedAimingIgnoreVertical;
  to.mDashEnabled = from.mDashEnabled;
  to.mDashOnButtonRelease = from.mDashOnButtonRelease;
  to.mScanRetention = from.mScanRetention;
  to.mScanFreezesGame = from.mScanFreezesGame;
  to.mOrbitWhileScanning = from.mOrbitWhileScanning;
  to.mOrbitReleaseBreaksGrapple = from.mOrbitReleaseBreaksGrapple;
  to.mInvertGrappleTurn = from.mInvertGrappleTurn;
  to.x310_ = from.x310_;
}

SLdrTwk_Player_MP1Typedef SLdrTwk_Player_MP1Typedef::MakeCopy(const SLdrTwk_Player_MP1Typedef& from) {
  SLdrTwk_Player_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
