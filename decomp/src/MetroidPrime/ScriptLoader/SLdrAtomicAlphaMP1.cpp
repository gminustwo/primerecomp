// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAtomicAlphaMP1.hpp"

SLdrAtomicAlphaMP1::SLdrAtomicAlphaMP1()
: mBombWeapon(CObjectId::Invalid())
, mModel(CObjectId::Invalid())
, mBombDropDelay(3.0f)
, mBombReappearDelay(2.0f)
, mBombReappearTime(1.5f)
, mInvisible(false)
, mApplyBeamAttraction(true) {}

SLdrAtomicAlphaMP1::~SLdrAtomicAlphaMP1() {}

void SLdrAtomicAlphaMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAtomicAlphaMP1::Load(SLdrAtomicAlphaMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x87323a75:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x466e2a55:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x4dbfb0c8:
      to.mBombWeapon = CObjectId(in);
      break;
    case 0xe1ad44b4:
      to.mModel = CObjectId(in);
      break;
    case 0xffdefd32:
      SLdrContactDamage_MP1Typedef::Load(to.mBombDamage, in, context);
      break;
    case 0x606af8e0:
      to.mBombDropDelay = in.ReadReal32();
      break;
    case 0x616b9b8a:
      to.mBombReappearDelay = in.ReadReal32();
      break;
    case 0xd652c4da:
      to.mBombReappearTime = in.ReadReal32();
      break;
    case 0xe75d23ef:
      to.mInvisible = in.ReadBool();
      break;
    case 0x5182d9c5:
      to.mApplyBeamAttraction = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAtomicAlphaMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x87323a75:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x466e2a55:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xffdefd32:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAtomicAlphaMP1::DeepCopyTo(const SLdrAtomicAlphaMP1& from, SLdrAtomicAlphaMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mBombWeapon = from.mBombWeapon;
  to.mModel = from.mModel;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mBombDamage, to.mBombDamage);
  to.mBombDropDelay = from.mBombDropDelay;
  to.mBombReappearDelay = from.mBombReappearDelay;
  to.mBombReappearTime = from.mBombReappearTime;
  to.mInvisible = from.mInvisible;
  to.mApplyBeamAttraction = from.mApplyBeamAttraction;
}

SLdrAtomicAlphaMP1 SLdrAtomicAlphaMP1::MakeCopy(const SLdrAtomicAlphaMP1& from) {
  SLdrAtomicAlphaMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAtomicAlphaMP1);
