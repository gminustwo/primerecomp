// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Ball_MP1Typedef.hpp"

SLdrTwk_Ball_MP1Typedef::SLdrTwk_Ball_MP1Typedef()
: mMaxTranslationAcceleration0(1.2e+04f)
, mMaxTranslationAcceleration1(3e+03f)
, mMaxTranslationAcceleration2(1.2e+04f)
, mMaxTranslationAcceleration3(1.2e+04f)
, mMaxTranslationAcceleration4(8e+03f)
, mMaxTranslationAcceleration5(8e+03f)
, mMaxTranslationAcceleration6(8e+03f)
, mMaxTranslationAcceleration7(8e+03f)
, mTranslationFriction0(0.15f)
, mTranslationFriction1(0.15f)
, mTranslationFriction2(0.15f)
, mTranslationFriction3(0.15f)
, mTranslationFriction4(0.25f)
, mTranslationFriction5(0.15f)
, mTranslationFriction6(0.15f)
, mTranslationFriction7(0.15f)
, mTranslationMaxSpeed0(25.0f)
, mTranslationMaxSpeed1(1e+01f)
, mTranslationMaxSpeed2(25.0f)
, mTranslationMaxSpeed3(25.0f)
, mTranslationMaxSpeed4(15.0f)
, mTranslationMaxSpeed5(15.0f)
, mTranslationMaxSpeed6(5.0f)
, mTranslationMaxSpeed7(5.0f)
, x60_(1e+02f)
, x64_(0.0f)
, x68_(2e+01f)
, x6c_(35.0f)
, mBallForwardBrakingAcceleration0(1.2e+04f)
, mBallForwardBrakingAcceleration1(3e+03f)
, mBallForwardBrakingAcceleration2(1.2e+04f)
, mBallForwardBrakingAcceleration3(1.2e+04f)
, mBallForwardBrakingAcceleration4(1.2e+04f)
, mBallForwardBrakingAcceleration5(1.2e+04f)
, mBallForwardBrakingAcceleration6(1.2e+04f)
, mBallForwardBrakingAcceleration7(1.2e+04f)
, mBallGravity(76.0f)
, mBallWaterGravity(35.0f)
, x98_(3.2f)
, x9c_(0.0f)
, xa0_(9e+01f)
, mMinimumAlignmentSpeed(5.0f)
, mTireness(1.2e+02f)
, mMaxLeanAngle(3e+01f)
, mTireToMarbleThresholdSpeed(5.0f)
, mMarbleToTireThresholdSpeed(1e+01f)
, mForceToLeanGain(4.0f)
, mLeanTrackingGain(4.0f)
, mBallCameraAnglePerSecond(1.2e+03f)
, mBallCameraOffsetX(0.0f)
, mBallCameraOffsetY(4.0f)
, mBallCameraOffsetZ(1.0f)
, mBallCameraMinSpeedDistance(6.0f)
, mBallCameraMaxSpeedDistance(5.0f)
, mBallCameraBackwardsDistance(1e+01f)
, xdc_(3e+01f)
, mBallCameraSpringConstant(1e+01f)
, mBallCameraSpringMax(0.01f)
, mBallCameraSpringTardis(1.0f)
, mBallCameraCentroidSpringConstant(8e+01f)
, mBallCameraCentroidSpringMax(4.0f)
, mBallCameraCentroidSpringTardis(1.0f)
, mBallCameraCentroidDistanceSpringConstant(3e+01f)
, mBallCameraCentroidDistanceSpringMax(8.0f)
, mBallCameraCentroidDistanceSpringTardis(2.5f)
, mBallCameraLookAtSpringConstant(2e+01f)
, mBallCameraLookAtSpringMax(1e+01f)
, mBallCameraLookAtSpringTardis(1.5f)
, x110_(0.75f)
, x114_(8e+01f)
, x118_(1e+01f)
, x11c_(5.0f)
, x120_(6.0f)
, x124_(89.0f)
, mConservativeDoorCamDistance(3.0f)
, x12c_(25.0f)
, mBallCameraChaseElevation(4.0f)
, mBallCameraChaseDampenAngle(1e+01f)
, mBallCameraChaseDistance(6e+01f)
, mBallCameraChaseYawSpeed(9e+01f)
, mBallCameraChaseAnglePerSecond(1.2e+03f)
, mBallCameraChaseLookAtOffsetX(0.0f)
, mBallCameraChaseLookAtOffsetY(1e+01f)
, mBallCameraChaseLookAtOffsetZ(1.0f)
, mBallCameraChaseSpringConstant(2e+01f)
, mBallCameraChaseSpringMax(5.0f)
, mBallCameraChaseSpringTardis(5.5f)
, mBallCameraBoostElevation(4.0f)
, mBallCameraBoostDampenAngle(1e+01f)
, mBallCameraBoostDistance(8e+01f)
, mBallCameraBoostYawSpeed(9e+01f)
, mBallCameraBoostAnglePerSecond(2.4e+03f)
, mBallCameraBoostLookAtOffsetX(0.0f)
, mBallCameraBoostLookAtOffsetY(1.0f)
, mBallCameraBoostLookAtOffsetZ(1.0f)
, mBallCameraBoostSpringConstant(2e+01f)
, mBallCameraBoostSpringMax(5.0f)
, mBallCameraBoostSpringTardis(5.5f)
, mBallCameraControlDistance(3.0f)
, x18c_(4.0f)
, x190_(0.4f)
, mLeftStickDivisor(0.7f)
, mRightStickDivisor(1.0f)
, x19c_(2e+02f)
, mBallTouchRadius(0.7f)
, mBoostBallDrainTime(0.33f)
, mBoostBallMinChargeTime(0.25f)
, mBoostBallMinRelativeSpeedForDamage(1e+01f)
, mBoostBallChargeTime0(0.75f)
, mBoostBallChargeTime1(1.25f)
, mBoostBallMaxChargeTime(2.0f)
, mBoostBallIncrementalSpeed0(2e+01f)
, mBoostBallIncrementalSpeed1(25.0f)
, mBoostBallIncrementalSpeed2(3e+01f) {}

SLdrTwk_Ball_MP1Typedef::~SLdrTwk_Ball_MP1Typedef() {}

void SLdrTwk_Ball_MP1Typedef::Load(SLdrTwk_Ball_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a3a1b81:
      to.mMaxTranslationAcceleration0 = in.ReadReal32();
      break;
    case 0xa25005ff:
      to.mMaxTranslationAcceleration1 = in.ReadReal32();
      break;
    case 0x47457377:
      to.mMaxTranslationAcceleration2 = in.ReadReal32();
      break;
    case 0x850352f8:
      to.mMaxTranslationAcceleration3 = in.ReadReal32();
      break;
    case 0x2cb3ee2a:
      to.mMaxTranslationAcceleration4 = in.ReadReal32();
      break;
    case 0x6d942b29:
      to.mMaxTranslationAcceleration5 = in.ReadReal32();
      break;
    case 0x67b30f5a:
      to.mMaxTranslationAcceleration6 = in.ReadReal32();
      break;
    case 0xc08747e3:
      to.mMaxTranslationAcceleration7 = in.ReadReal32();
      break;
    case 0x5658f7f2:
      to.mTranslationFriction0 = in.ReadReal32();
      break;
    case 0x81818cd6:
      to.mTranslationFriction1 = in.ReadReal32();
      break;
    case 0xf5bbef4b:
      to.mTranslationFriction2 = in.ReadReal32();
      break;
    case 0x6c1f44e5:
      to.mTranslationFriction3 = in.ReadReal32();
      break;
    case 0xeb104b00:
      to.mTranslationFriction4 = in.ReadReal32();
      break;
    case 0x710d74aa:
      to.mTranslationFriction5 = in.ReadReal32();
      break;
    case 0x9cb2714a:
      to.mTranslationFriction6 = in.ReadReal32();
      break;
    case 0x824e21c6:
      to.mTranslationFriction7 = in.ReadReal32();
      break;
    case 0x2144df79:
      to.mTranslationMaxSpeed0 = in.ReadReal32();
      break;
    case 0x45c1acb3:
      to.mTranslationMaxSpeed1 = in.ReadReal32();
      break;
    case 0x771ccf61:
      to.mTranslationMaxSpeed2 = in.ReadReal32();
      break;
    case 0x13310ce7:
      to.mTranslationMaxSpeed3 = in.ReadReal32();
      break;
    case 0xeb83d92a:
      to.mTranslationMaxSpeed4 = in.ReadReal32();
      break;
    case 0x55c87ff3:
      to.mTranslationMaxSpeed5 = in.ReadReal32();
      break;
    case 0xff39d5de:
      to.mTranslationMaxSpeed6 = in.ReadReal32();
      break;
    case 0x78c7aadf:
      to.mTranslationMaxSpeed7 = in.ReadReal32();
      break;
    case 0x4406a719:
      to.x60_ = in.ReadReal32();
      break;
    case 0x357d20de:
      to.x64_ = in.ReadReal32();
      break;
    case 0xadf14d96:
      to.x68_ = in.ReadReal32();
      break;
    case 0x392ed490:
      to.x6c_ = in.ReadReal32();
      break;
    case 0x1a1d59d7:
      to.mBallForwardBrakingAcceleration0 = in.ReadReal32();
      break;
    case 0x5469a5cf:
      to.mBallForwardBrakingAcceleration1 = in.ReadReal32();
      break;
    case 0xea3c463a:
      to.mBallForwardBrakingAcceleration2 = in.ReadReal32();
      break;
    case 0x7db80bff:
      to.mBallForwardBrakingAcceleration3 = in.ReadReal32();
      break;
    case 0x42ab5761:
      to.mBallForwardBrakingAcceleration4 = in.ReadReal32();
      break;
    case 0xbcb0162a:
      to.mBallForwardBrakingAcceleration5 = in.ReadReal32();
      break;
    case 0x11366d3d:
      to.mBallForwardBrakingAcceleration6 = in.ReadReal32();
      break;
    case 0x3b1c0eec:
      to.mBallForwardBrakingAcceleration7 = in.ReadReal32();
      break;
    case 0x60f7c3ca:
      to.mBallGravity = in.ReadReal32();
      break;
    case 0xb7d8c998:
      to.mBallWaterGravity = in.ReadReal32();
      break;
    case 0x1b270212:
      to.x98_ = in.ReadReal32();
      break;
    case 0x32838e61:
      to.x9c_ = in.ReadReal32();
      break;
    case 0x9f966103:
      to.xa0_ = in.ReadReal32();
      break;
    case 0xac509389:
      to.mMinimumAlignmentSpeed = in.ReadReal32();
      break;
    case 0x38ad97e6:
      to.mTireness = in.ReadReal32();
      break;
    case 0x9aae9884:
      to.mMaxLeanAngle = in.ReadReal32();
      break;
    case 0x9136b77c:
      to.mTireToMarbleThresholdSpeed = in.ReadReal32();
      break;
    case 0x68e9e2be:
      to.mMarbleToTireThresholdSpeed = in.ReadReal32();
      break;
    case 0x67c112a1:
      to.mForceToLeanGain = in.ReadReal32();
      break;
    case 0x1fed6932:
      to.mLeanTrackingGain = in.ReadReal32();
      break;
    case 0xa716eb25:
      to.mBallCameraAnglePerSecond = in.ReadReal32();
      break;
    case 0xf8b25c09:
      to.mBallCameraOffsetX = in.ReadReal32();
      break;
    case 0x9dad467c:
      to.mBallCameraOffsetY = in.ReadReal32();
      break;
    case 0xa6de619f:
      to.mBallCameraOffsetZ = in.ReadReal32();
      break;
    case 0x8d29d726:
      to.mBallCameraMinSpeedDistance = in.ReadReal32();
      break;
    case 0x02f90de2:
      to.mBallCameraMaxSpeedDistance = in.ReadReal32();
      break;
    case 0xe1362a44:
      to.mBallCameraBackwardsDistance = in.ReadReal32();
      break;
    case 0xf4dc31a7:
      to.xdc_ = in.ReadReal32();
      break;
    case 0x9eed7d52:
      to.mBallCameraSpringConstant = in.ReadReal32();
      break;
    case 0x1d2b789b:
      to.mBallCameraSpringMax = in.ReadReal32();
      break;
    case 0x02aa0e52:
      to.mBallCameraSpringTardis = in.ReadReal32();
      break;
    case 0x80145e7e:
      to.mBallCameraCentroidSpringConstant = in.ReadReal32();
      break;
    case 0x718cf8bd:
      to.mBallCameraCentroidSpringMax = in.ReadReal32();
      break;
    case 0x18c7509c:
      to.mBallCameraCentroidSpringTardis = in.ReadReal32();
      break;
    case 0x63a86cb9:
      to.mBallCameraCentroidDistanceSpringConstant = in.ReadReal32();
      break;
    case 0x16397abd:
      to.mBallCameraCentroidDistanceSpringMax = in.ReadReal32();
      break;
    case 0x7f14a04d:
      to.mBallCameraCentroidDistanceSpringTardis = in.ReadReal32();
      break;
    case 0x1ee2f01f:
      to.mBallCameraLookAtSpringConstant = in.ReadReal32();
      break;
    case 0xaa271531:
      to.mBallCameraLookAtSpringMax = in.ReadReal32();
      break;
    case 0xa94bb7d3:
      to.mBallCameraLookAtSpringTardis = in.ReadReal32();
      break;
    case 0x1d8e2138:
      to.x110_ = in.ReadReal32();
      break;
    case 0xd943fee4:
      to.x114_ = in.ReadReal32();
      break;
    case 0xf9f5574c:
      to.x118_ = in.ReadReal32();
      break;
    case 0x6bd1a97f:
      to.x11c_ = in.ReadReal32();
      break;
    case 0xfe0ba67e:
      to.x120_ = in.ReadReal32();
      break;
    case 0xa0f63046:
      to.x124_ = in.ReadReal32();
      break;
    case 0x10e43fbd:
      to.mConservativeDoorCamDistance = in.ReadReal32();
      break;
    case 0x68baf018:
      to.x12c_ = in.ReadReal32();
      break;
    case 0x89a0cf4c:
      to.mBallCameraChaseElevation = in.ReadReal32();
      break;
    case 0xc87d28d7:
      to.mBallCameraChaseDampenAngle = in.ReadReal32();
      break;
    case 0x71f18310:
      to.mBallCameraChaseDistance = in.ReadReal32();
      break;
    case 0xe642d4d5:
      to.mBallCameraChaseYawSpeed = in.ReadReal32();
      break;
    case 0xebe0f8b0:
      to.mBallCameraChaseAnglePerSecond = in.ReadReal32();
      break;
    case 0xa0c70beb:
      to.mBallCameraChaseLookAtOffsetX = in.ReadReal32();
      break;
    case 0xe3687db8:
      to.mBallCameraChaseLookAtOffsetY = in.ReadReal32();
      break;
    case 0x844dcca4:
      to.mBallCameraChaseLookAtOffsetZ = in.ReadReal32();
      break;
    case 0xc96bb24b:
      to.mBallCameraChaseSpringConstant = in.ReadReal32();
      break;
    case 0x20bd1985:
      to.mBallCameraChaseSpringMax = in.ReadReal32();
      break;
    case 0xfa252806:
      to.mBallCameraChaseSpringTardis = in.ReadReal32();
      break;
    case 0x5ec1f894:
      to.mBallCameraBoostElevation = in.ReadReal32();
      break;
    case 0xb8641299:
      to.mBallCameraBoostDampenAngle = in.ReadReal32();
      break;
    case 0xc8c1191d:
      to.mBallCameraBoostDistance = in.ReadReal32();
      break;
    case 0xe9b5b856:
      to.mBallCameraBoostYawSpeed = in.ReadReal32();
      break;
    case 0x53f2f67f:
      to.mBallCameraBoostAnglePerSecond = in.ReadReal32();
      break;
    case 0x795e0cdd:
      to.mBallCameraBoostLookAtOffsetX = in.ReadReal32();
      break;
    case 0x256dc7bb:
      to.mBallCameraBoostLookAtOffsetY = in.ReadReal32();
      break;
    case 0xb55fd19c:
      to.mBallCameraBoostLookAtOffsetZ = in.ReadReal32();
      break;
    case 0x29128cd0:
      to.mBallCameraBoostSpringConstant = in.ReadReal32();
      break;
    case 0x9b39e47b:
      to.mBallCameraBoostSpringMax = in.ReadReal32();
      break;
    case 0x287aa8f1:
      to.mBallCameraBoostSpringTardis = in.ReadReal32();
      break;
    case 0xdf34131a:
      to.mBallCameraControlDistance = in.ReadReal32();
      break;
    case 0x3a1e3d62:
      to.x18c_ = in.ReadReal32();
      break;
    case 0x8c9174e8:
      to.x190_ = in.ReadReal32();
      break;
    case 0x2752f009:
      to.mLeftStickDivisor = in.ReadReal32();
      break;
    case 0xbd3c0a73:
      to.mRightStickDivisor = in.ReadReal32();
      break;
    case 0x57e76365:
      to.x19c_ = in.ReadReal32();
      break;
    case 0xefd8e8bb:
      to.mBallTouchRadius = in.ReadReal32();
      break;
    case 0xc336347e:
      to.mBoostBallDrainTime = in.ReadReal32();
      break;
    case 0x6faf78ce:
      to.mBoostBallMinChargeTime = in.ReadReal32();
      break;
    case 0x3218da62:
      to.mBoostBallMinRelativeSpeedForDamage = in.ReadReal32();
      break;
    case 0x6b2a558f:
      to.mBoostBallChargeTime0 = in.ReadReal32();
      break;
    case 0x65e1d06a:
      to.mBoostBallChargeTime1 = in.ReadReal32();
      break;
    case 0xe56de6a4:
      to.mBoostBallMaxChargeTime = in.ReadReal32();
      break;
    case 0xf8176024:
      to.mBoostBallIncrementalSpeed0 = in.ReadReal32();
      break;
    case 0xec2e9ef1:
      to.mBoostBallIncrementalSpeed1 = in.ReadReal32();
      break;
    case 0xd54cec7b:
      to.mBoostBallIncrementalSpeed2 = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Ball_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_Ball_MP1Typedef::DeepCopyTo(const SLdrTwk_Ball_MP1Typedef& from, SLdrTwk_Ball_MP1Typedef& to) {
  to.mMaxTranslationAcceleration0 = from.mMaxTranslationAcceleration0;
  to.mMaxTranslationAcceleration1 = from.mMaxTranslationAcceleration1;
  to.mMaxTranslationAcceleration2 = from.mMaxTranslationAcceleration2;
  to.mMaxTranslationAcceleration3 = from.mMaxTranslationAcceleration3;
  to.mMaxTranslationAcceleration4 = from.mMaxTranslationAcceleration4;
  to.mMaxTranslationAcceleration5 = from.mMaxTranslationAcceleration5;
  to.mMaxTranslationAcceleration6 = from.mMaxTranslationAcceleration6;
  to.mMaxTranslationAcceleration7 = from.mMaxTranslationAcceleration7;
  to.mTranslationFriction0 = from.mTranslationFriction0;
  to.mTranslationFriction1 = from.mTranslationFriction1;
  to.mTranslationFriction2 = from.mTranslationFriction2;
  to.mTranslationFriction3 = from.mTranslationFriction3;
  to.mTranslationFriction4 = from.mTranslationFriction4;
  to.mTranslationFriction5 = from.mTranslationFriction5;
  to.mTranslationFriction6 = from.mTranslationFriction6;
  to.mTranslationFriction7 = from.mTranslationFriction7;
  to.mTranslationMaxSpeed0 = from.mTranslationMaxSpeed0;
  to.mTranslationMaxSpeed1 = from.mTranslationMaxSpeed1;
  to.mTranslationMaxSpeed2 = from.mTranslationMaxSpeed2;
  to.mTranslationMaxSpeed3 = from.mTranslationMaxSpeed3;
  to.mTranslationMaxSpeed4 = from.mTranslationMaxSpeed4;
  to.mTranslationMaxSpeed5 = from.mTranslationMaxSpeed5;
  to.mTranslationMaxSpeed6 = from.mTranslationMaxSpeed6;
  to.mTranslationMaxSpeed7 = from.mTranslationMaxSpeed7;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
  to.mBallForwardBrakingAcceleration0 = from.mBallForwardBrakingAcceleration0;
  to.mBallForwardBrakingAcceleration1 = from.mBallForwardBrakingAcceleration1;
  to.mBallForwardBrakingAcceleration2 = from.mBallForwardBrakingAcceleration2;
  to.mBallForwardBrakingAcceleration3 = from.mBallForwardBrakingAcceleration3;
  to.mBallForwardBrakingAcceleration4 = from.mBallForwardBrakingAcceleration4;
  to.mBallForwardBrakingAcceleration5 = from.mBallForwardBrakingAcceleration5;
  to.mBallForwardBrakingAcceleration6 = from.mBallForwardBrakingAcceleration6;
  to.mBallForwardBrakingAcceleration7 = from.mBallForwardBrakingAcceleration7;
  to.mBallGravity = from.mBallGravity;
  to.mBallWaterGravity = from.mBallWaterGravity;
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.xa0_ = from.xa0_;
  to.mMinimumAlignmentSpeed = from.mMinimumAlignmentSpeed;
  to.mTireness = from.mTireness;
  to.mMaxLeanAngle = from.mMaxLeanAngle;
  to.mTireToMarbleThresholdSpeed = from.mTireToMarbleThresholdSpeed;
  to.mMarbleToTireThresholdSpeed = from.mMarbleToTireThresholdSpeed;
  to.mForceToLeanGain = from.mForceToLeanGain;
  to.mLeanTrackingGain = from.mLeanTrackingGain;
  to.mBallCameraAnglePerSecond = from.mBallCameraAnglePerSecond;
  to.mBallCameraOffsetX = from.mBallCameraOffsetX;
  to.mBallCameraOffsetY = from.mBallCameraOffsetY;
  to.mBallCameraOffsetZ = from.mBallCameraOffsetZ;
  to.mBallCameraMinSpeedDistance = from.mBallCameraMinSpeedDistance;
  to.mBallCameraMaxSpeedDistance = from.mBallCameraMaxSpeedDistance;
  to.mBallCameraBackwardsDistance = from.mBallCameraBackwardsDistance;
  to.xdc_ = from.xdc_;
  to.mBallCameraSpringConstant = from.mBallCameraSpringConstant;
  to.mBallCameraSpringMax = from.mBallCameraSpringMax;
  to.mBallCameraSpringTardis = from.mBallCameraSpringTardis;
  to.mBallCameraCentroidSpringConstant = from.mBallCameraCentroidSpringConstant;
  to.mBallCameraCentroidSpringMax = from.mBallCameraCentroidSpringMax;
  to.mBallCameraCentroidSpringTardis = from.mBallCameraCentroidSpringTardis;
  to.mBallCameraCentroidDistanceSpringConstant = from.mBallCameraCentroidDistanceSpringConstant;
  to.mBallCameraCentroidDistanceSpringMax = from.mBallCameraCentroidDistanceSpringMax;
  to.mBallCameraCentroidDistanceSpringTardis = from.mBallCameraCentroidDistanceSpringTardis;
  to.mBallCameraLookAtSpringConstant = from.mBallCameraLookAtSpringConstant;
  to.mBallCameraLookAtSpringMax = from.mBallCameraLookAtSpringMax;
  to.mBallCameraLookAtSpringTardis = from.mBallCameraLookAtSpringTardis;
  to.x110_ = from.x110_;
  to.x114_ = from.x114_;
  to.x118_ = from.x118_;
  to.x11c_ = from.x11c_;
  to.x120_ = from.x120_;
  to.x124_ = from.x124_;
  to.mConservativeDoorCamDistance = from.mConservativeDoorCamDistance;
  to.x12c_ = from.x12c_;
  to.mBallCameraChaseElevation = from.mBallCameraChaseElevation;
  to.mBallCameraChaseDampenAngle = from.mBallCameraChaseDampenAngle;
  to.mBallCameraChaseDistance = from.mBallCameraChaseDistance;
  to.mBallCameraChaseYawSpeed = from.mBallCameraChaseYawSpeed;
  to.mBallCameraChaseAnglePerSecond = from.mBallCameraChaseAnglePerSecond;
  to.mBallCameraChaseLookAtOffsetX = from.mBallCameraChaseLookAtOffsetX;
  to.mBallCameraChaseLookAtOffsetY = from.mBallCameraChaseLookAtOffsetY;
  to.mBallCameraChaseLookAtOffsetZ = from.mBallCameraChaseLookAtOffsetZ;
  to.mBallCameraChaseSpringConstant = from.mBallCameraChaseSpringConstant;
  to.mBallCameraChaseSpringMax = from.mBallCameraChaseSpringMax;
  to.mBallCameraChaseSpringTardis = from.mBallCameraChaseSpringTardis;
  to.mBallCameraBoostElevation = from.mBallCameraBoostElevation;
  to.mBallCameraBoostDampenAngle = from.mBallCameraBoostDampenAngle;
  to.mBallCameraBoostDistance = from.mBallCameraBoostDistance;
  to.mBallCameraBoostYawSpeed = from.mBallCameraBoostYawSpeed;
  to.mBallCameraBoostAnglePerSecond = from.mBallCameraBoostAnglePerSecond;
  to.mBallCameraBoostLookAtOffsetX = from.mBallCameraBoostLookAtOffsetX;
  to.mBallCameraBoostLookAtOffsetY = from.mBallCameraBoostLookAtOffsetY;
  to.mBallCameraBoostLookAtOffsetZ = from.mBallCameraBoostLookAtOffsetZ;
  to.mBallCameraBoostSpringConstant = from.mBallCameraBoostSpringConstant;
  to.mBallCameraBoostSpringMax = from.mBallCameraBoostSpringMax;
  to.mBallCameraBoostSpringTardis = from.mBallCameraBoostSpringTardis;
  to.mBallCameraControlDistance = from.mBallCameraControlDistance;
  to.x18c_ = from.x18c_;
  to.x190_ = from.x190_;
  to.mLeftStickDivisor = from.mLeftStickDivisor;
  to.mRightStickDivisor = from.mRightStickDivisor;
  to.x19c_ = from.x19c_;
  to.mBallTouchRadius = from.mBallTouchRadius;
  to.mBoostBallDrainTime = from.mBoostBallDrainTime;
  to.mBoostBallMinChargeTime = from.mBoostBallMinChargeTime;
  to.mBoostBallMinRelativeSpeedForDamage = from.mBoostBallMinRelativeSpeedForDamage;
  to.mBoostBallChargeTime0 = from.mBoostBallChargeTime0;
  to.mBoostBallChargeTime1 = from.mBoostBallChargeTime1;
  to.mBoostBallMaxChargeTime = from.mBoostBallMaxChargeTime;
  to.mBoostBallIncrementalSpeed0 = from.mBoostBallIncrementalSpeed0;
  to.mBoostBallIncrementalSpeed1 = from.mBoostBallIncrementalSpeed1;
  to.mBoostBallIncrementalSpeed2 = from.mBoostBallIncrementalSpeed2;
}

SLdrTwk_Ball_MP1Typedef SLdrTwk_Ball_MP1Typedef::MakeCopy(const SLdrTwk_Ball_MP1Typedef& from) {
  SLdrTwk_Ball_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
