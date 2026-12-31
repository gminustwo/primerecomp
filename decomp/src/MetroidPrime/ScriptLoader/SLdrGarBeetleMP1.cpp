// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGarBeetleMP1.hpp"

SLdrGarBeetleMP1::SLdrGarBeetleMP1()
: mTailModel(CObjectId::Invalid())
, mFlavor(0)
, x434_(1.5f)
, mEntranceType(0)
, mInitialAttackDelay(0.0f)
, mRetreatTime(0.75f)
, x444_(false) {}

SLdrGarBeetleMP1::~SLdrGarBeetleMP1() {}

void SLdrGarBeetleMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGarBeetleMP1::Load(SLdrGarBeetleMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x934a89f3:
      SLdrVector_MP1Typedef::Load(to.mTailAimReference, in, context);
      break;
    case 0x2b2be156:
      to.mTailModel = CObjectId(in);
      break;
    case 0x2a1e8ff4:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xae205383:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x7e2e058f:
      SLdrContactDamage_MP1Typedef::Load(to.mTouchDamage, in, context);
      break;
    case 0xc4c36d07:
      SLdrVulnerability_MP1Typedef::Load(to.mTailVuln, in, context);
      break;
    case 0xb139ff37:
      SLdrVulnerability_MP1Typedef::Load(to.mPlatingVuln, in, context);
      break;
    case 0x56496792:
      to.mFlavor = in.ReadInt32();
      break;
    case 0x2d28aac0:
      to.x434_ = in.ReadReal32();
      break;
    case 0x40b02f08:
      to.mEntranceType = in.ReadInt32();
      break;
    case 0xc115e4f2:
      to.mInitialAttackDelay = in.ReadReal32();
      break;
    case 0xce53c199:
      to.mRetreatTime = in.ReadReal32();
      break;
    case 0x6c914e96:
      to.x444_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGarBeetleMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x934a89f3:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2a1e8ff4:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xae205383:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7e2e058f:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc4c36d07:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb139ff37:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGarBeetleMP1::DeepCopyTo(const SLdrGarBeetleMP1& from, SLdrGarBeetleMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mTailAimReference, to.mTailAimReference);
  to.mTailModel = from.mTailModel;
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mTouchDamage, to.mTouchDamage);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mTailVuln, to.mTailVuln);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mPlatingVuln, to.mPlatingVuln);
  to.mFlavor = from.mFlavor;
  to.x434_ = from.x434_;
  to.mEntranceType = from.mEntranceType;
  to.mInitialAttackDelay = from.mInitialAttackDelay;
  to.mRetreatTime = from.mRetreatTime;
  to.x444_ = from.x444_;
}

SLdrGarBeetleMP1 SLdrGarBeetleMP1::MakeCopy(const SLdrGarBeetleMP1& from) {
  SLdrGarBeetleMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGarBeetleMP1);
