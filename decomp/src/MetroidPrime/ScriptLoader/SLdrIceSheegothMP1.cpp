// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIceSheegothMP1.hpp"

SLdrIceSheegothMP1::SLdrIceSheegothMP1()
: x30c_(CObjectId::Invalid())
, x31c_(CObjectId::Invalid())
, x32c_(CObjectId::Invalid())
, x33c_(CObjectId::Invalid())
, x34c_(CObjectId::Invalid())
, x35c_(CObjectId::Invalid())
, x36c_(CObjectId::Invalid())
, x37c_(CObjectId::Invalid())
, x38c_(CObjectId::Invalid())
, x39c_(CObjectId::Invalid())
, x3ac_(CObjectId::Invalid())
, x3bc_(CObjectId::Invalid())
, x3cc_(CObjectId::Invalid())
, x3dc_(CObjectId::Invalid())
, x3ec_(CObjectId::Invalid())
, x5d0_(3e+01f)
, x5d4_(3e+01f)
, x5d8_(5e+01f)
, x5dc_(1.2e+02f)
, x5e0_(0.0f)
, x5e4_(1.0f)
, x5e8_(3.0f)
, x5ec_(8.0f)
, x5f0_(1e+01f)
, mMaxInterestTime(3e+01f)
, x5f8_(false)
, x5f9_(false)
, x5fa_(false) {}

SLdrIceSheegothMP1::~SLdrIceSheegothMP1() {}

void SLdrIceSheegothMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrIceSheegothMP1::Load(SLdrIceSheegothMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcf7b1cc8:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x64abb67d:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x63d49e0d:
      SLdrVector_MP1Typedef::Load(to.mVector, in, context);
      break;
    case 0x2e766f2e:
      to.x30c_ = CObjectId(in);
      break;
    case 0xb47d7935:
      to.x31c_ = CObjectId(in);
      break;
    case 0xaa6bc548:
      to.x32c_ = CObjectId(in);
      break;
    case 0x1ad39d33:
      to.x33c_ = CObjectId(in);
      break;
    case 0xa97d1acb:
      to.x34c_ = CObjectId(in);
      break;
    case 0x27a38883:
      to.x35c_ = CObjectId(in);
      break;
    case 0x1e08a2ea:
      to.x36c_ = CObjectId(in);
      break;
    case 0x2520d76c:
      to.x37c_ = CObjectId(in);
      break;
    case 0x820bbf67:
      to.x38c_ = CObjectId(in);
      break;
    case 0x37da8cba:
      to.x39c_ = CObjectId(in);
      break;
    case 0xa00c3647:
      to.x3ac_ = CObjectId(in);
      break;
    case 0x25f9b69f:
      to.x3bc_ = CObjectId(in);
      break;
    case 0x63160959:
      to.x3cc_ = CObjectId(in);
      break;
    case 0x1e30b281:
      to.x3dc_ = CObjectId(in);
      break;
    case 0xc2e1387c:
      to.x3ec_ = CObjectId(in);
      break;
    case 0xe9ca28ad:
      SLdrVulnerability_MP1Typedef::Load(to.x3fc_, in, context);
      break;
    case 0x9e7b12ab:
      SLdrVulnerability_MP1Typedef::Load(to.x470_, in, context);
      break;
    case 0x5399fd48:
      SLdrVulnerability_MP1Typedef::Load(to.x4e4_, in, context);
      break;
    case 0x15231be9:
      SLdrContactDamage_MP1Typedef::Load(to.x558_, in, context);
      break;
    case 0xe16a6ae5:
      SLdrContactDamage_MP1Typedef::Load(to.mFireBreathDamage, in, context);
      break;
    case 0x8110ab9d:
      SLdrContactDamage_MP1Typedef::Load(to.x5a8_, in, context);
      break;
    case 0x2faaccb1:
      to.x5d0_ = in.ReadReal32();
      break;
    case 0xe1fea1ff:
      to.x5d4_ = in.ReadReal32();
      break;
    case 0xab6ad653:
      to.x5d8_ = in.ReadReal32();
      break;
    case 0xc0280cb8:
      to.x5dc_ = in.ReadReal32();
      break;
    case 0x07a5de2b:
      to.x5e0_ = in.ReadReal32();
      break;
    case 0xe372a62b:
      to.x5e4_ = in.ReadReal32();
      break;
    case 0x3a28577c:
      to.x5e8_ = in.ReadReal32();
      break;
    case 0x78ed6047:
      to.x5ec_ = in.ReadReal32();
      break;
    case 0x7e27ea6f:
      to.x5f0_ = in.ReadReal32();
      break;
    case 0x1f4c3adc:
      to.mMaxInterestTime = in.ReadReal32();
      break;
    case 0x1f79f3cb:
      to.x5f8_ = in.ReadBool();
      break;
    case 0x7992b18b:
      to.x5f9_ = in.ReadBool();
      break;
    case 0xf509a7fb:
      to.x5fa_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIceSheegothMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcf7b1cc8:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x64abb67d:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x63d49e0d:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe9ca28ad:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9e7b12ab:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5399fd48:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x15231be9:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe16a6ae5:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8110ab9d:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIceSheegothMP1::DeepCopyTo(const SLdrIceSheegothMP1& from, SLdrIceSheegothMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mVector, to.mVector);
  to.x30c_ = from.x30c_;
  to.x31c_ = from.x31c_;
  to.x32c_ = from.x32c_;
  to.x33c_ = from.x33c_;
  to.x34c_ = from.x34c_;
  to.x35c_ = from.x35c_;
  to.x36c_ = from.x36c_;
  to.x37c_ = from.x37c_;
  to.x38c_ = from.x38c_;
  to.x39c_ = from.x39c_;
  to.x3ac_ = from.x3ac_;
  to.x3bc_ = from.x3bc_;
  to.x3cc_ = from.x3cc_;
  to.x3dc_ = from.x3dc_;
  to.x3ec_ = from.x3ec_;
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.x3fc_, to.x3fc_);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.x470_, to.x470_);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.x4e4_, to.x4e4_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x558_, to.x558_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mFireBreathDamage, to.mFireBreathDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x5a8_, to.x5a8_);
  to.x5d0_ = from.x5d0_;
  to.x5d4_ = from.x5d4_;
  to.x5d8_ = from.x5d8_;
  to.x5dc_ = from.x5dc_;
  to.x5e0_ = from.x5e0_;
  to.x5e4_ = from.x5e4_;
  to.x5e8_ = from.x5e8_;
  to.x5ec_ = from.x5ec_;
  to.x5f0_ = from.x5f0_;
  to.mMaxInterestTime = from.mMaxInterestTime;
  to.x5f8_ = from.x5f8_;
  to.x5f9_ = from.x5f9_;
  to.x5fa_ = from.x5fa_;
}

SLdrIceSheegothMP1 SLdrIceSheegothMP1::MakeCopy(const SLdrIceSheegothMP1& from) {
  SLdrIceSheegothMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrIceSheegothMP1);
