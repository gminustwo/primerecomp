// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraShakerOldMP1.hpp"

SLdrCameraShakerOldMP1::SLdrCameraShakerOldMP1()
: x8_(0.2f)
, xc_(0.2f)
, x10_(0.2f)
, x14_(0.2f)
, x18_(0.0f)
, x1c_(0.0f)
, mDuration(1.0f)
, mOverrideDuration(-1.0f)
, mOverrideDistance(-1.0f)
, mCameraShakerOverrideTypeMP1(ELdrCameraShakerOverrideTypeMP1(1))
, mOverrideMagnitude(0.3f)
, mOscillationMagnitude(0.4f)
, mOscillationPeriod(0.15f)
, x3c_(5e+02f)
, x40_(5.0f)
, x44_(15.0f)
, mCameraShakerRotationOverrideDirection(ELdrCameraShakerRotationOverrideDirection(0))
, mUseOverride(false)
, mUseRotation(false) {}

SLdrCameraShakerOldMP1::~SLdrCameraShakerOldMP1() {}

void SLdrCameraShakerOldMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraShakerOldMP1::Load(SLdrCameraShakerOldMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x380c338c:
      to.x8_ = in.ReadReal32();
      break;
    case 0x1b79b22d:
      to.xc_ = in.ReadReal32();
      break;
    case 0x7abc1398:
      to.x10_ = in.ReadReal32();
      break;
    case 0xc376680f:
      to.x14_ = in.ReadReal32();
      break;
    case 0x4dbaec12:
      to.x18_ = in.ReadReal32();
      break;
    case 0xd7215cba:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x9d4bb1af:
      to.mDuration = in.ReadReal32();
      break;
    case 0xe3c9260f:
      to.mOverrideDuration = in.ReadReal32();
      break;
    case 0xc95eb50c:
      to.mOverrideDistance = in.ReadReal32();
      break;
    case 0x92a61f4e:
      to.mCameraShakerOverrideTypeMP1 = LdrToEnum_CameraShakerOverrideTypeMP1(in);
      break;
    case 0x551bbc0b:
      to.mOverrideMagnitude = in.ReadReal32();
      break;
    case 0x0225e368:
      to.mOscillationMagnitude = in.ReadReal32();
      break;
    case 0xac8f1902:
      to.mOscillationPeriod = in.ReadReal32();
      break;
    case 0x97c1572e:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xa24d0c0d:
      to.x40_ = in.ReadReal32();
      break;
    case 0xf360c51d:
      to.x44_ = in.ReadReal32();
      break;
    case 0x9ca883ec:
      to.mCameraShakerRotationOverrideDirection = LdrToEnum_CameraShakerRotationOverrideDirection(in);
      break;
    case 0x63e42b47:
      to.mUseOverride = in.ReadBool();
      break;
    case 0x24ab2d1a:
      to.mUseRotation = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraShakerOldMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraShakerOldMP1::DeepCopyTo(const SLdrCameraShakerOldMP1& from, SLdrCameraShakerOldMP1& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.mDuration = from.mDuration;
  to.mOverrideDuration = from.mOverrideDuration;
  to.mOverrideDistance = from.mOverrideDistance;
  to.mCameraShakerOverrideTypeMP1 = from.mCameraShakerOverrideTypeMP1;
  to.mOverrideMagnitude = from.mOverrideMagnitude;
  to.mOscillationMagnitude = from.mOscillationMagnitude;
  to.mOscillationPeriod = from.mOscillationPeriod;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.mCameraShakerRotationOverrideDirection = from.mCameraShakerRotationOverrideDirection;
  to.mUseOverride = from.mUseOverride;
  to.mUseRotation = from.mUseRotation;
}

SLdrCameraShakerOldMP1 SLdrCameraShakerOldMP1::MakeCopy(const SLdrCameraShakerOldMP1& from) {
  SLdrCameraShakerOldMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraShakerOldMP1);
