// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAtomicBetaMP1.hpp"

SLdrAtomicBetaMP1::SLdrAtomicBetaMP1()
: mElectricId(CObjectId::Invalid())
, mWeaponId(CObjectId::Invalid())
, mParticleId(CObjectId::Invalid())
, x330_(CObjectId::Invalid())
, x340_(CObjectId::Invalid())
, x350_(CObjectId::Invalid())
, mBeamFadeSpeed(1.0f)
, mBeamRadius(0.1f)
, mMoveSpeed(3.0f)
, mMinSpeed(1.5f)
, mMaxSpeed(5.0f)
, mSpeedStep(1.0f)
, mBeamDamageInterval(1.0f) {}

SLdrAtomicBetaMP1::~SLdrAtomicBetaMP1() {}

void SLdrAtomicBetaMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAtomicBetaMP1::Load(SLdrAtomicBetaMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x99a2a9d2:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xa53545bc:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xb460f7fc:
      to.mElectricId = CObjectId(in);
      break;
    case 0x63702e8b:
      to.mWeaponId = CObjectId(in);
      break;
    case 0xba962f58:
      to.mParticleId = CObjectId(in);
      break;
    case 0xde043bcc:
      to.x330_ = CObjectId(in);
      break;
    case 0x4fa3d0e1:
      to.x340_ = CObjectId(in);
      break;
    case 0x562df1b8:
      to.x350_ = CObjectId(in);
      break;
    case 0x492f05ef:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x0416f489:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0xf059412d:
      to.mBeamFadeSpeed = in.ReadReal32();
      break;
    case 0xbb0143c3:
      to.mBeamRadius = in.ReadReal32();
      break;
    case 0xac51cd46:
      to.mMoveSpeed = in.ReadReal32();
      break;
    case 0x128c6b6f:
      to.mMinSpeed = in.ReadReal32();
      break;
    case 0xf9d01b6a:
      to.mMaxSpeed = in.ReadReal32();
      break;
    case 0x57e72c84:
      to.mSpeedStep = in.ReadReal32();
      break;
    case 0xc4c561c9:
      to.mBeamDamageInterval = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAtomicBetaMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x99a2a9d2:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa53545bc:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x492f05ef:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0416f489:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAtomicBetaMP1::DeepCopyTo(const SLdrAtomicBetaMP1& from, SLdrAtomicBetaMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mElectricId = from.mElectricId;
  to.mWeaponId = from.mWeaponId;
  to.mParticleId = from.mParticleId;
  to.x330_ = from.x330_;
  to.x340_ = from.x340_;
  to.x350_ = from.x350_;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  to.mBeamFadeSpeed = from.mBeamFadeSpeed;
  to.mBeamRadius = from.mBeamRadius;
  to.mMoveSpeed = from.mMoveSpeed;
  to.mMinSpeed = from.mMinSpeed;
  to.mMaxSpeed = from.mMaxSpeed;
  to.mSpeedStep = from.mSpeedStep;
  to.mBeamDamageInterval = from.mBeamDamageInterval;
}

SLdrAtomicBetaMP1 SLdrAtomicBetaMP1::MakeCopy(const SLdrAtomicBetaMP1& from) {
  SLdrAtomicBetaMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAtomicBetaMP1);
