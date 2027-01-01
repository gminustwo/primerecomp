// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraHintMP1.hpp"

SLdrCameraHintMP1::SLdrCameraHintMP1()
: mPriority(10)
, mClampVelRange(1e+01f)
, mClampRotRange(1.2e+02f)
, mClampVelTime(2.0f)
, mInterpolateTime(1.0f)
, mControlInterpDur(1.0f)
, xa8_(false)
, xa9_(false) {}

SLdrCameraHintMP1::~SLdrCameraHintMP1() {}

void SLdrCameraHintMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraHintMP1::Load(SLdrCameraHintMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x620dfd29:
      SLdrVector_MP1Typedef::Load(to.mBallToCam, in, context);
      break;
    case 0xc4de3306:
      SLdrBehaviour_MP1Typedef::Load(to.mBehaviour, in, context);
      break;
    case 0xa7d17b09:
      SLdrFlags_MP1Typedef::Load(to.mOverrideFlags, in, context);
      break;
    case 0xccd69d31:
      SLdrMinSpeedDistance_MP1Typedef::Load(to.mMinDist, in, context);
      break;
    case 0xc102de2e:
      SLdrMinSpeedDistance_MP1Typedef::Load(to.mMaxDist, in, context);
      break;
    case 0x884666b0:
      SLdrMinSpeedDistance_MP1Typedef::Load(to.mBackwardsDist, in, context);
      break;
    case 0x9e7e189a:
      SLdrLookAtOffset_MP1Typedef::Load(to.mLookAtOffset, in, context);
      break;
    case 0x8625426a:
      SLdrLookAtOffset_MP1Typedef::Load(to.mChaseLookAtOffset, in, context);
      break;
    case 0x23034e58:
      SLdrFieldOfView_MP1Typedef::Load(to.mFov, in, context);
      break;
    case 0xeb05bd39:
      SLdrPitchConstraint_MP1Typedef::Load(to.mAttitudeRange, in, context);
      break;
    case 0x7fa77e1a:
      SLdrPitchConstraint_MP1Typedef::Load(to.mAzimuthRange, in, context);
      break;
    case 0x515e4424:
      SLdrAngularSpeed_MP1Typedef::Load(to.mAnglePerSecond, in, context);
      break;
    case 0x0c81a294:
      SLdrZOffset_MP1Typedef::Load(to.mElevation, in, context);
      break;
    case 0x76b8a32b:
      to.mPriority = in.ReadInt32();
      break;
    case 0xced82b12:
      to.mClampVelRange = in.ReadReal32();
      break;
    case 0x6aea7299:
      to.mClampRotRange = in.ReadReal32();
      break;
    case 0x0bee9826:
      to.mClampVelTime = in.ReadReal32();
      break;
    case 0xb7582c91:
      to.mInterpolateTime = in.ReadReal32();
      break;
    case 0x4b4d8996:
      to.mControlInterpDur = in.ReadReal32();
      break;
    case 0xbe0b0b8d:
      to.xa8_ = in.ReadBool();
      break;
    case 0x01a29e79:
      to.xa9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraHintMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x620dfd29:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc4de3306:
      size += SLdrBehaviour_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa7d17b09:
      size += SLdrFlags_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xccd69d31:
      size += SLdrMinSpeedDistance_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc102de2e:
      size += SLdrMinSpeedDistance_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x884666b0:
      size += SLdrMinSpeedDistance_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9e7e189a:
      size += SLdrLookAtOffset_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8625426a:
      size += SLdrLookAtOffset_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x23034e58:
      size += SLdrFieldOfView_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xeb05bd39:
      size += SLdrPitchConstraint_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7fa77e1a:
      size += SLdrPitchConstraint_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x515e4424:
      size += SLdrAngularSpeed_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0c81a294:
      size += SLdrZOffset_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraHintMP1::DeepCopyTo(const SLdrCameraHintMP1& from, SLdrCameraHintMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mBallToCam, to.mBallToCam);
  SLdrBehaviour_MP1Typedef::DeepCopyTo(from.mBehaviour, to.mBehaviour);
  SLdrFlags_MP1Typedef::DeepCopyTo(from.mOverrideFlags, to.mOverrideFlags);
  SLdrMinSpeedDistance_MP1Typedef::DeepCopyTo(from.mMinDist, to.mMinDist);
  SLdrMinSpeedDistance_MP1Typedef::DeepCopyTo(from.mMaxDist, to.mMaxDist);
  SLdrMinSpeedDistance_MP1Typedef::DeepCopyTo(from.mBackwardsDist, to.mBackwardsDist);
  SLdrLookAtOffset_MP1Typedef::DeepCopyTo(from.mLookAtOffset, to.mLookAtOffset);
  SLdrLookAtOffset_MP1Typedef::DeepCopyTo(from.mChaseLookAtOffset, to.mChaseLookAtOffset);
  SLdrFieldOfView_MP1Typedef::DeepCopyTo(from.mFov, to.mFov);
  SLdrPitchConstraint_MP1Typedef::DeepCopyTo(from.mAttitudeRange, to.mAttitudeRange);
  SLdrPitchConstraint_MP1Typedef::DeepCopyTo(from.mAzimuthRange, to.mAzimuthRange);
  SLdrAngularSpeed_MP1Typedef::DeepCopyTo(from.mAnglePerSecond, to.mAnglePerSecond);
  SLdrZOffset_MP1Typedef::DeepCopyTo(from.mElevation, to.mElevation);
  to.mPriority = from.mPriority;
  to.mClampVelRange = from.mClampVelRange;
  to.mClampRotRange = from.mClampRotRange;
  to.mClampVelTime = from.mClampVelTime;
  to.mInterpolateTime = from.mInterpolateTime;
  to.mControlInterpDur = from.mControlInterpDur;
  to.xa8_ = from.xa8_;
  to.xa9_ = from.xa9_;
}

SLdrCameraHintMP1 SLdrCameraHintMP1::MakeCopy(const SLdrCameraHintMP1& from) {
  SLdrCameraHintMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraHintMP1);
