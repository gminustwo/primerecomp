// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAmbientAIMP1.hpp"

SLdrAmbientAIMP1::SLdrAmbientAIMP1()
: mMass(1.0f)
, mAlertRange(7.0f)
, mImpactRange(1.5f)
, mAlertAnim(0)
, mImpactAnim(0)
, x1dc_(false) {}

SLdrAmbientAIMP1::~SLdrAmbientAIMP1() {}

void SLdrAmbientAIMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAmbientAIMP1::Load(SLdrAmbientAIMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4f8dd617:
      SLdrVector_MP1Typedef::Load(to.mCollisionExtent, in, context);
      break;
    case 0xaaa66b1f:
      SLdrVector_MP1Typedef::Load(to.mCollisionOffset, in, context);
      break;
    case 0x2eafb832:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0xcdcff117:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0x161d9b31:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0x7cecad52:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x4e00b5c4:
      to.mMass = in.ReadReal32();
      break;
    case 0xeb851911:
      to.mAlertRange = in.ReadReal32();
      break;
    case 0xcbf754c6:
      to.mImpactRange = in.ReadReal32();
      break;
    case 0x0aabda89:
      to.mAlertAnim = in.ReadInt32();
      break;
    case 0x8d2dbaff:
      to.mImpactAnim = in.ReadInt32();
      break;
    case 0xa03f483d:
      to.x1dc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAmbientAIMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4f8dd617:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xaaa66b1f:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2eafb832:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcdcff117:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x161d9b31:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7cecad52:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAmbientAIMP1::DeepCopyTo(const SLdrAmbientAIMP1& from, SLdrAmbientAIMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionExtent, to.mCollisionExtent);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionOffset, to.mCollisionOffset);
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mMass = from.mMass;
  to.mAlertRange = from.mAlertRange;
  to.mImpactRange = from.mImpactRange;
  to.mAlertAnim = from.mAlertAnim;
  to.mImpactAnim = from.mImpactAnim;
  to.x1dc_ = from.x1dc_;
}

SLdrAmbientAIMP1 SLdrAmbientAIMP1::MakeCopy(const SLdrAmbientAIMP1& from) {
  SLdrAmbientAIMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAmbientAIMP1);
