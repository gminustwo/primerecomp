// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPuddleSporeMP1.hpp"

SLdrPuddleSporeMP1::SLdrPuddleSporeMP1()
: mGlowFx(CObjectId::Invalid())
, mWeapon(CObjectId::Invalid())
, mFlavor(0)
, mGlowDuration(3.0f)
, mAttackDelay(3.0f)
, mTurnDelay(7.0f)
, x358_(3e+01f)
, mKnockPlayerImpulse(5.0f)
, x360_(4.0f)
, x364_(true) {}

SLdrPuddleSporeMP1::~SLdrPuddleSporeMP1() {}

void SLdrPuddleSporeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPuddleSporeMP1::Load(SLdrPuddleSporeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26b603af:
      to.mGlowFx = CObjectId(in);
      break;
    case 0x17336ce6:
      to.mWeapon = CObjectId(in);
      break;
    case 0xbd501dc5:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xf1656ba6:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x20ece2e2:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x07558fde:
      to.mFlavor = in.ReadInt32();
      break;
    case 0xdf0b5003:
      to.mGlowDuration = in.ReadReal32();
      break;
    case 0xa8831beb:
      to.mAttackDelay = in.ReadReal32();
      break;
    case 0x2b59b5fd:
      to.mTurnDelay = in.ReadReal32();
      break;
    case 0x85613188:
      to.x358_ = in.ReadReal32();
      break;
    case 0x67708832:
      to.mKnockPlayerImpulse = in.ReadReal32();
      break;
    case 0x33aada20:
      to.x360_ = in.ReadReal32();
      break;
    case 0x7d83de89:
      to.x364_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPuddleSporeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbd501dc5:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf1656ba6:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x20ece2e2:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPuddleSporeMP1::DeepCopyTo(const SLdrPuddleSporeMP1& from, SLdrPuddleSporeMP1& to) {
  to.mGlowFx = from.mGlowFx;
  to.mWeapon = from.mWeapon;
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  to.mFlavor = from.mFlavor;
  to.mGlowDuration = from.mGlowDuration;
  to.mAttackDelay = from.mAttackDelay;
  to.mTurnDelay = from.mTurnDelay;
  to.x358_ = from.x358_;
  to.mKnockPlayerImpulse = from.mKnockPlayerImpulse;
  to.x360_ = from.x360_;
  to.x364_ = from.x364_;
}

SLdrPuddleSporeMP1 SLdrPuddleSporeMP1::MakeCopy(const SLdrPuddleSporeMP1& from) {
  SLdrPuddleSporeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPuddleSporeMP1);
