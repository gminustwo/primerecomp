// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerActorMP1.hpp"

SLdrPlayerActorMP1::SLdrPlayerActorMP1()
: x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, mMass(1.0f)
, mZMomentum(0.0f)
, mBeam(0)
, x1fc_(-0.015f)
, mLoop(true)
, mImmovable(true)
, mSolid(true)
, x203_(false)
, x204_(false) {}

SLdrPlayerActorMP1::~SLdrPlayerActorMP1() {}

void SLdrPlayerActorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerActorMP1::Load(SLdrPlayerActorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbd8b914a:
      SLdrVector_MP1Typedef::Load(to.x8_, in, context);
      break;
    case 0xd1805ef7:
      SLdrVector_MP1Typedef::Load(to.x14_, in, context);
      break;
    case 0xa9873b95:
      to.x20_ = CObjectId(in);
      break;
    case 0x98c2432f:
      to.x30_ = CObjectId(in);
      break;
    case 0xfa32cf4e:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x3740c830:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0x21390154:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0xaaa7d8d5:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xb0c43cbb:
      SLdrFlags6_MP1Typedef::Load(to.mFlags, in, context);
      break;
    case 0xb51ea8b8:
      to.mMass = in.ReadReal32();
      break;
    case 0xabe97e2e:
      to.mZMomentum = in.ReadReal32();
      break;
    case 0x58f8c0c6:
      to.mBeam = in.ReadInt32();
      break;
    case 0xd38a9b12:
      to.x1fc_ = in.ReadReal32();
      break;
    case 0xd8a42f75:
      to.mLoop = in.ReadBool();
      break;
    case 0xe409bfc9:
      to.mImmovable = in.ReadBool();
      break;
    case 0xf47933bd:
      to.mSolid = in.ReadBool();
      break;
    case 0x4f659908:
      to.x203_ = in.ReadBool();
      break;
    case 0xc9fdd145:
      to.x204_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerActorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbd8b914a:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd1805ef7:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfa32cf4e:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3740c830:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x21390154:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xaaa7d8d5:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb0c43cbb:
      size += SLdrFlags6_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerActorMP1::DeepCopyTo(const SLdrPlayerActorMP1& from, SLdrPlayerActorMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.x8_, to.x8_);
  SLdrVector_MP1Typedef::DeepCopyTo(from.x14_, to.x14_);
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrFlags6_MP1Typedef::DeepCopyTo(from.mFlags, to.mFlags);
  to.mMass = from.mMass;
  to.mZMomentum = from.mZMomentum;
  to.mBeam = from.mBeam;
  to.x1fc_ = from.x1fc_;
  to.mLoop = from.mLoop;
  to.mImmovable = from.mImmovable;
  to.mSolid = from.mSolid;
  to.x203_ = from.x203_;
  to.x204_ = from.x204_;
}

SLdrPlayerActorMP1 SLdrPlayerActorMP1::MakeCopy(const SLdrPlayerActorMP1& from) {
  SLdrPlayerActorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerActorMP1);
