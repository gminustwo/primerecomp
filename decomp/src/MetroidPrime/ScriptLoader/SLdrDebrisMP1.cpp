// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebrisMP1.hpp"

SLdrDebrisMP1::SLdrDebrisMP1()
: mModel(CObjectId::Invalid())
, mParticleId(CObjectId::Invalid())
, mZImpulse(2e+01f)
, mMass(12.0f)
, mRestitution(0.375f)
, mDuration(1.0f)
, mScaleType(0)
, mRandomAngImpulse(true)
, x14d_(true) {}

SLdrDebrisMP1::~SLdrDebrisMP1() {}

void SLdrDebrisMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDebrisMP1::Load(SLdrDebrisMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ddc61ad:
      SLdrVector_MP1Typedef::Load(to.mVelocity, in, context);
      break;
    case 0x34fc45e5:
      SLdrColor_MP1Typedef::Load(to.mEndsColor, in, context);
      break;
    case 0x51f32824:
      to.mModel = CObjectId(in);
      break;
    case 0x95ce1d11:
      to.mParticleId = CObjectId(in);
      break;
    case 0xb1ca3d98:
      SLdrVector_MP1Typedef::Load(to.mParticleScale, in, context);
      break;
    case 0xa50dab6b:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xfa022e8f:
      to.mZImpulse = in.ReadReal32();
      break;
    case 0x693d0090:
      to.mMass = in.ReadReal32();
      break;
    case 0xb696d9a7:
      to.mRestitution = in.ReadReal32();
      break;
    case 0xc9f32694:
      to.mDuration = in.ReadReal32();
      break;
    case 0x7ca4908e:
      to.mScaleType = in.ReadInt32();
      break;
    case 0x8820ba43:
      to.mRandomAngImpulse = in.ReadBool();
      break;
    case 0x624f39c1:
      to.x14d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebrisMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ddc61ad:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x34fc45e5:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb1ca3d98:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa50dab6b:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDebrisMP1::DeepCopyTo(const SLdrDebrisMP1& from, SLdrDebrisMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mVelocity, to.mVelocity);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEndsColor, to.mEndsColor);
  to.mModel = from.mModel;
  to.mParticleId = from.mParticleId;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mParticleScale, to.mParticleScale);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mZImpulse = from.mZImpulse;
  to.mMass = from.mMass;
  to.mRestitution = from.mRestitution;
  to.mDuration = from.mDuration;
  to.mScaleType = from.mScaleType;
  to.mRandomAngImpulse = from.mRandomAngImpulse;
  to.x14d_ = from.x14d_;
}

SLdrDebrisMP1 SLdrDebrisMP1::MakeCopy(const SLdrDebrisMP1& from) {
  SLdrDebrisMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDebrisMP1);
