// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlaahgraMP1.hpp"

SLdrFlaahgraMP1::SLdrFlaahgraMP1()
: mProjectileRes(CObjectId::Invalid())
, mChargedProjectileRes(CObjectId::Invalid())
, mGrowingPlantsRes(CObjectId::Invalid())
, x370_(CObjectId::Invalid())
, x554_(1.5f)
, x558_(3.5f)
, x55c_(5e+02f)
, mFaintToSmallHP(1e+01f)
, x564_(5e+01f)
, x568_(1e+01f)
, x56c_(3.0f) {}

SLdrFlaahgraMP1::~SLdrFlaahgraMP1() {}

void SLdrFlaahgraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlaahgraMP1::Load(SLdrFlaahgraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe497f8ff:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x2702eda7:
      SLdrActorInformation_MP1Typedef::Load(to.x218_, in, context);
      break;
    case 0xce95dc25:
      to.mProjectileRes = CObjectId(in);
      break;
    case 0xc21704ad:
      to.mChargedProjectileRes = CObjectId(in);
      break;
    case 0x48e340b3:
      to.mGrowingPlantsRes = CObjectId(in);
      break;
    case 0x9dedf0b9:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimationParameters, in, context);
      break;
    case 0x732084a0:
      to.x370_ = CObjectId(in);
      break;
    case 0xf8271079:
      SLdrVulnerability_MP1Typedef::Load(to.mSnakeVulnerability, in, context);
      break;
    case 0x4f9be01e:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x947e40ac:
      SLdrContactDamage_MP1Typedef::Load(to.mChargedProjectileDamage, in, context);
      break;
    case 0x814a43e1:
      SLdrContactDamage_MP1Typedef::Load(to.mBombSlotDamage, in, context);
      break;
    case 0x6a07b79e:
      SLdrActorInformation_MP1Typedef::Load(to.mActorParameters, in, context);
      break;
    case 0x95bd653d:
      to.x554_ = in.ReadReal32();
      break;
    case 0x8a3c9175:
      to.x558_ = in.ReadReal32();
      break;
    case 0xb00654c8:
      to.x55c_ = in.ReadReal32();
      break;
    case 0x448caee1:
      to.mFaintToSmallHP = in.ReadReal32();
      break;
    case 0x226bd6cf:
      to.x564_ = in.ReadReal32();
      break;
    case 0x7272cc0d:
      to.x568_ = in.ReadReal32();
      break;
    case 0x28fb8e31:
      to.x56c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlaahgraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe497f8ff:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2702eda7:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9dedf0b9:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf8271079:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4f9be01e:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x947e40ac:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x814a43e1:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6a07b79e:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlaahgraMP1::DeepCopyTo(const SLdrFlaahgraMP1& from, SLdrFlaahgraMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.x218_, to.x218_);
  to.mProjectileRes = from.mProjectileRes;
  to.mChargedProjectileRes = from.mChargedProjectileRes;
  to.mGrowingPlantsRes = from.mGrowingPlantsRes;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimationParameters, to.mAnimationParameters);
  to.x370_ = from.x370_;
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mSnakeVulnerability, to.mSnakeVulnerability);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mChargedProjectileDamage, to.mChargedProjectileDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mBombSlotDamage, to.mBombSlotDamage);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorParameters, to.mActorParameters);
  to.x554_ = from.x554_;
  to.x558_ = from.x558_;
  to.x55c_ = from.x55c_;
  to.mFaintToSmallHP = from.mFaintToSmallHP;
  to.x564_ = from.x564_;
  to.x568_ = from.x568_;
  to.x56c_ = from.x56c_;
}

SLdrFlaahgraMP1 SLdrFlaahgraMP1::MakeCopy(const SLdrFlaahgraMP1& from) {
  SLdrFlaahgraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlaahgraMP1);
