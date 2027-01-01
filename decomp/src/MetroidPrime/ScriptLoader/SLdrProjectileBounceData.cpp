// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileBounceData.hpp"

SLdrProjectileBounceData::SLdrProjectileBounceData()
: mVelocity(CVector3f(1.0f, 1.0f, 0.0f))
, mMaxBounces(1)
, mGravity(55.0f)
, mRestitution(1.0f)
, mKineticFriction(0.0f)
, mOriginatorVelocityOptions(ELdrOriginatorVelocityOptions(0))
, mReflectVelocity(false)
, mSetVelocity(false)
, mBounceOffFloors(true)
, mBounceOffWalls(true)
, mBounceOffCeilings(true)
, x5d_(false)
, mClearMover(true) {}

SLdrProjectileBounceData::~SLdrProjectileBounceData() {}

void SLdrProjectileBounceData::Load(SLdrProjectileBounceData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa1859146:
      SLdrExplosionData::Load(to.mExplosionData, in, context);
      break;
    case 0x5980032e:
      to.mVelocity = CVector3f(in);
      break;
    case 0x5b6fcb7f:
      to.mMaxBounces = in.ReadInt32();
      break;
    case 0x2446d920:
      to.mGravity = in.ReadReal32();
      break;
    case 0x77871f50:
      to.mRestitution = in.ReadReal32();
      break;
    case 0x94ef4630:
      to.mKineticFriction = in.ReadReal32();
      break;
    case 0x69fd9016:
      to.mOriginatorVelocityOptions = LdrToEnum_OriginatorVelocityOptions(in);
      break;
    case 0x51a1e45d:
      to.mReflectVelocity = in.ReadBool();
      break;
    case 0xb8ae2bc2:
      to.mSetVelocity = in.ReadBool();
      break;
    case 0xef5bf2da:
      to.mBounceOffFloors = in.ReadBool();
      break;
    case 0x30aae17c:
      to.mBounceOffWalls = in.ReadBool();
      break;
    case 0xeb7c7cc2:
      to.mBounceOffCeilings = in.ReadBool();
      break;
    case 0x3ceb1d0e:
      to.x5d_ = in.ReadBool();
      break;
    case 0x2d566f99:
      to.mClearMover = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileBounceData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa1859146:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileBounceData::DeepCopyTo(const SLdrProjectileBounceData& from, SLdrProjectileBounceData& to) {
  SLdrExplosionData::DeepCopyTo(from.mExplosionData, to.mExplosionData);
  to.mVelocity = from.mVelocity;
  to.mMaxBounces = from.mMaxBounces;
  to.mGravity = from.mGravity;
  to.mRestitution = from.mRestitution;
  to.mKineticFriction = from.mKineticFriction;
  to.mOriginatorVelocityOptions = from.mOriginatorVelocityOptions;
  to.mReflectVelocity = from.mReflectVelocity;
  to.mSetVelocity = from.mSetVelocity;
  to.mBounceOffFloors = from.mBounceOffFloors;
  to.mBounceOffWalls = from.mBounceOffWalls;
  to.mBounceOffCeilings = from.mBounceOffCeilings;
  to.x5d_ = from.x5d_;
  to.mClearMover = from.mClearMover;
}

SLdrProjectileBounceData SLdrProjectileBounceData::MakeCopy(const SLdrProjectileBounceData& from) {
  SLdrProjectileBounceData copy;
  DeepCopyTo(from, copy);
  return copy;
}
