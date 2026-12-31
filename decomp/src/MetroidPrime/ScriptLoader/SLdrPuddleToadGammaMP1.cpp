// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPuddleToadGammaMP1.hpp"

SLdrPuddleToadGammaMP1::SLdrPuddleToadGammaMP1()
: mDcln(CObjectId::Invalid())
, mFlavor(0)
, mSuckForceMultiplier(2e+01f)
, mSuckAngle(6e+01f)
, mPlayerSuckRange(2e+01f)
, mPlayerShootSpeed(4e+01f)
, mShouldAttackWaitTime(2.0f)
, mSpotPlayerWaitTime(2.0f) {}

SLdrPuddleToadGammaMP1::~SLdrPuddleToadGammaMP1() {}

void SLdrPuddleToadGammaMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPuddleToadGammaMP1::Load(SLdrPuddleToadGammaMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4dcce4a8:
      SLdrVector_MP1Typedef::Load(to.mLocalShootDir, in, context);
      break;
    case 0xd32e0a1c:
      to.mDcln = CObjectId(in);
      break;
    case 0x235af0a1:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x58cb0059:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xf6aae31f:
      SLdrContactDamage_MP1Typedef::Load(to.mPlayerShootDamage, in, context);
      break;
    case 0xa3a416bb:
      SLdrContactDamage_MP1Typedef::Load(to.x348_, in, context);
      break;
    case 0xdfb4cc61:
      to.mFlavor = in.ReadInt32();
      break;
    case 0x91567e32:
      to.mSuckForceMultiplier = in.ReadReal32();
      break;
    case 0x11db2884:
      to.mSuckAngle = in.ReadReal32();
      break;
    case 0x0dc563b2:
      to.mPlayerSuckRange = in.ReadReal32();
      break;
    case 0x1768ada0:
      to.mPlayerShootSpeed = in.ReadReal32();
      break;
    case 0xcdc3f492:
      to.mShouldAttackWaitTime = in.ReadReal32();
      break;
    case 0x9b7e051f:
      to.mSpotPlayerWaitTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPuddleToadGammaMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4dcce4a8:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x235af0a1:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x58cb0059:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf6aae31f:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa3a416bb:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPuddleToadGammaMP1::DeepCopyTo(const SLdrPuddleToadGammaMP1& from, SLdrPuddleToadGammaMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mLocalShootDir, to.mLocalShootDir);
  to.mDcln = from.mDcln;
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mPlayerShootDamage, to.mPlayerShootDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x348_, to.x348_);
  to.mFlavor = from.mFlavor;
  to.mSuckForceMultiplier = from.mSuckForceMultiplier;
  to.mSuckAngle = from.mSuckAngle;
  to.mPlayerSuckRange = from.mPlayerSuckRange;
  to.mPlayerShootSpeed = from.mPlayerShootSpeed;
  to.mShouldAttackWaitTime = from.mShouldAttackWaitTime;
  to.mSpotPlayerWaitTime = from.mSpotPlayerWaitTime;
}

SLdrPuddleToadGammaMP1 SLdrPuddleToadGammaMP1::MakeCopy(const SLdrPuddleToadGammaMP1& from) {
  SLdrPuddleToadGammaMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPuddleToadGammaMP1);
