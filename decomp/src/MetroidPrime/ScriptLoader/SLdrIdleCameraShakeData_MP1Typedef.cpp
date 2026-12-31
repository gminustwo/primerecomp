// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIdleCameraShakeData_MP1Typedef.hpp"

SLdrIdleCameraShakeData_MP1Typedef::SLdrIdleCameraShakeData_MP1Typedef()
: mDuration(1.0f)
, mSfxDist(1e+01f)
, mOverrideDuration(-1.0f)
, mOverrideDistance(-1.0f)
, mCameraShakerOverrideTypeMP1(ELdrCameraShakerOverrideTypeMP1(1))
, mOverrideMagnitude(0.4f)
, mOscillationMagnitude(0.2f)
, mOscillationPeriod(0.15f)
, x8c_(5e+02f)
, x90_(5.0f)
, x94_(15.0f)
, mCameraShakerRotationOverrideDirection(ELdrCameraShakerRotationOverrideDirection(0))
, mUseDistance(false)
, mUseOverride(true)
, mUseRotation(true) {}

SLdrIdleCameraShakeData_MP1Typedef::~SLdrIdleCameraShakeData_MP1Typedef() {}

void SLdrIdleCameraShakeData_MP1Typedef::Load(SLdrIdleCameraShakeData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf7836c73:
      SLdrHorizontalMotion_MP1Typedef::Load(to.mShakerX, in, context);
      break;
    case 0x8e6a99a9:
      SLdrHorizontalMotion_MP1Typedef::Load(to.mShakerY, in, context);
      break;
    case 0xde96f7d1:
      SLdrHorizontalMotion_MP1Typedef::Load(to.mShakerZ, in, context);
      break;
    case 0x1b364730:
      to.mDuration = in.ReadReal32();
      break;
    case 0x71544d2b:
      to.mSfxDist = in.ReadReal32();
      break;
    case 0xda44ea2c:
      to.mOverrideDuration = in.ReadReal32();
      break;
    case 0xdff392e2:
      to.mOverrideDistance = in.ReadReal32();
      break;
    case 0xd769cf02:
      to.mCameraShakerOverrideTypeMP1 = LdrToEnum_CameraShakerOverrideTypeMP1(in);
      break;
    case 0x6df4bc0b:
      to.mOverrideMagnitude = in.ReadReal32();
      break;
    case 0x6b2e86d2:
      to.mOscillationMagnitude = in.ReadReal32();
      break;
    case 0xaf69d890:
      to.mOscillationPeriod = in.ReadReal32();
      break;
    case 0xfb4065dd:
      to.x8c_ = in.ReadReal32();
      break;
    case 0x2fe0b76b:
      to.x90_ = in.ReadReal32();
      break;
    case 0xa0f24594:
      to.x94_ = in.ReadReal32();
      break;
    case 0x1d2401ee:
      to.mCameraShakerRotationOverrideDirection = LdrToEnum_CameraShakerRotationOverrideDirection(in);
      break;
    case 0x422f7725:
      to.mUseDistance = in.ReadBool();
      break;
    case 0x2b767a1e:
      to.mUseOverride = in.ReadBool();
      break;
    case 0xed7a539c:
      to.mUseRotation = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIdleCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf7836c73:
      size += SLdrHorizontalMotion_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8e6a99a9:
      size += SLdrHorizontalMotion_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xde96f7d1:
      size += SLdrHorizontalMotion_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIdleCameraShakeData_MP1Typedef::DeepCopyTo(const SLdrIdleCameraShakeData_MP1Typedef& from, SLdrIdleCameraShakeData_MP1Typedef& to) {
  SLdrHorizontalMotion_MP1Typedef::DeepCopyTo(from.mShakerX, to.mShakerX);
  SLdrHorizontalMotion_MP1Typedef::DeepCopyTo(from.mShakerY, to.mShakerY);
  SLdrHorizontalMotion_MP1Typedef::DeepCopyTo(from.mShakerZ, to.mShakerZ);
  to.mDuration = from.mDuration;
  to.mSfxDist = from.mSfxDist;
  to.mOverrideDuration = from.mOverrideDuration;
  to.mOverrideDistance = from.mOverrideDistance;
  to.mCameraShakerOverrideTypeMP1 = from.mCameraShakerOverrideTypeMP1;
  to.mOverrideMagnitude = from.mOverrideMagnitude;
  to.mOscillationMagnitude = from.mOscillationMagnitude;
  to.mOscillationPeriod = from.mOscillationPeriod;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.mCameraShakerRotationOverrideDirection = from.mCameraShakerRotationOverrideDirection;
  to.mUseDistance = from.mUseDistance;
  to.mUseOverride = from.mUseOverride;
  to.mUseRotation = from.mUseRotation;
}

SLdrIdleCameraShakeData_MP1Typedef SLdrIdleCameraShakeData_MP1Typedef::MakeCopy(const SLdrIdleCameraShakeData_MP1Typedef& from) {
  SLdrIdleCameraShakeData_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
