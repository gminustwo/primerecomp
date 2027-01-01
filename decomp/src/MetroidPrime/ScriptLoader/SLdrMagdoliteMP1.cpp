// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMagdoliteMP1.hpp"

SLdrMagdoliteMP1::SLdrMagdoliteMP1()
: mHeadlessModel(CObjectId::Invalid())
, mHeadlessSkin(CObjectId::Invalid())
, mHeadTrackAngle(6e+01f)
, mLosAngle(45.0f)
, mInitialDelay(1.0f)
, mMinDelay(2.0f)
, mMaxDelay(5.0f)
, mMinHp(5e+01f)
, x4a8_(0.75f)
, x4ac_(15.0f)
, x4b0_(2.8f)
, x4b4_(false) {}

SLdrMagdoliteMP1::~SLdrMagdoliteMP1() {}

void SLdrMagdoliteMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMagdoliteMP1::Load(SLdrMagdoliteMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x701c864f:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x76f5df45:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xb6c6ed4c:
      to.mHeadlessModel = CObjectId(in);
      break;
    case 0xd2a15c0b:
      to.mHeadlessSkin = CObjectId(in);
      break;
    case 0x96687d65:
      SLdrContactDamage_MP1Typedef::Load(to.mFlameThrowerDamage, in, context);
      break;
    case 0xdb68d592:
      SLdrContactDamage_MP1Typedef::Load(to.mHeadContactDamage, in, context);
      break;
    case 0xc2090460:
      SLdrVulnerability_MP1Typedef::Load(to.mHeadVuln, in, context);
      break;
    case 0x8a55c20a:
      SLdrVulnerability_MP1Typedef::Load(to.mBodyVuln, in, context);
      break;
    case 0x5e5f8de7:
      SLdrFlameThrowerInfo_MP1Typedef::Load(to.mFlameThrowerInfo, in, context);
      break;
    case 0x5fb08470:
      to.mHeadTrackAngle = in.ReadReal32();
      break;
    case 0x7f235e81:
      to.mLosAngle = in.ReadReal32();
      break;
    case 0xf1f4da13:
      to.mInitialDelay = in.ReadReal32();
      break;
    case 0xba466104:
      to.mMinDelay = in.ReadReal32();
      break;
    case 0x7a7e1a9b:
      to.mMaxDelay = in.ReadReal32();
      break;
    case 0xdca5a4fa:
      to.mMinHp = in.ReadReal32();
      break;
    case 0x86a536cd:
      to.x4a8_ = in.ReadReal32();
      break;
    case 0x3b088b75:
      to.x4ac_ = in.ReadReal32();
      break;
    case 0x794d299c:
      to.x4b0_ = in.ReadReal32();
      break;
    case 0xb86d2854:
      to.x4b4_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMagdoliteMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x701c864f:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x76f5df45:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x96687d65:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdb68d592:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc2090460:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8a55c20a:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5e5f8de7:
      size += SLdrFlameThrowerInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMagdoliteMP1::DeepCopyTo(const SLdrMagdoliteMP1& from, SLdrMagdoliteMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mHeadlessModel = from.mHeadlessModel;
  to.mHeadlessSkin = from.mHeadlessSkin;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mFlameThrowerDamage, to.mFlameThrowerDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mHeadContactDamage, to.mHeadContactDamage);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mHeadVuln, to.mHeadVuln);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mBodyVuln, to.mBodyVuln);
  SLdrFlameThrowerInfo_MP1Typedef::DeepCopyTo(from.mFlameThrowerInfo, to.mFlameThrowerInfo);
  to.mHeadTrackAngle = from.mHeadTrackAngle;
  to.mLosAngle = from.mLosAngle;
  to.mInitialDelay = from.mInitialDelay;
  to.mMinDelay = from.mMinDelay;
  to.mMaxDelay = from.mMaxDelay;
  to.mMinHp = from.mMinHp;
  to.x4a8_ = from.x4a8_;
  to.x4ac_ = from.x4ac_;
  to.x4b0_ = from.x4b0_;
  to.x4b4_ = from.x4b4_;
}

SLdrMagdoliteMP1 SLdrMagdoliteMP1::MakeCopy(const SLdrMagdoliteMP1& from) {
  SLdrMagdoliteMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMagdoliteMP1);
