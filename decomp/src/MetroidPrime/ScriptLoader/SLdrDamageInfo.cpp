// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageInfo.hpp"

SLdrDamageInfo::SLdrDamageInfo()
: x0_(CDataEnumValue::Invalid())
, x4_(CDataEnumValue::Invalid())
, x30_(CVector3f(0.0f, 0.0f, 0.0f))
, mDamageSource(ELdrDamageSource(0))
, mAttackPriority(ELdrAttackPriority(2))
, mIgnoreOffscreenDamage(ELdrIgnoreOffscreenDamage(0))
, xb4_(0)
, mRadiusDamageTest(ELdrRadiusDamageTest(1))
, xbc_(0)
, xc0_(4.0f)
, mOverrideKnockbackCalculation(ELdrOverrideKnockbackCalculation(0))
, xc8_(0)
, xcc_(2.0f)
, xd0_(0)
, xd4_(false)
, xd5_(false)
, xd6_(false)
, xd7_(false)
, xd8_(false) {}

SLdrDamageInfo::~SLdrDamageInfo() {}

void SLdrDamageInfo::Load(SLdrDamageInfo& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x00e0c0fc:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x1389297a:
      to.x4_ = CDataEnumValue(in);
      break;
    case 0xd75f2f5c:
      SLdrDamageTypeAmount::Load(to.mDamageTypeAmount, in, context);
      break;
    case 0xec5c73eb:
      to.x20_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x98e22fc5:
      to.x30_ = CVector3f(in);
      break;
    case 0xdb8f73ff:
      SLdrDamageOverTime::Load(to.mDamageOverTime, in, context);
      break;
    case 0x915dc547:
      to.mDamageSource = LdrToEnum_DamageSource(in);
      break;
    case 0xe43bf77b:
      to.mAttackPriority = LdrToEnum_AttackPriority(in);
      break;
    case 0x21b1ddef:
      to.mIgnoreOffscreenDamage = LdrToEnum_IgnoreOffscreenDamage(in);
      break;
    case 0x408d70c8:
      to.xb4_ = in.ReadUint32();
      break;
    case 0xef76dfd7:
      to.mRadiusDamageTest = LdrToEnum_RadiusDamageTest(in);
      break;
    case 0x911fc643:
      to.xbc_ = in.ReadUint32();
      break;
    case 0x339dbeb2:
      to.xc0_ = in.ReadReal32();
      break;
    case 0x0737203f:
      to.mOverrideKnockbackCalculation = LdrToEnum_OverrideKnockbackCalculation(in);
      break;
    case 0x671526e0:
      to.xc8_ = in.ReadUint32();
      break;
    case 0x5246174a:
      to.xcc_ = in.ReadReal32();
      break;
    case 0x12726501:
      to.xd0_ = in.ReadUint32();
      break;
    case 0xc6f3a4f4:
      to.xd4_ = in.ReadBool();
      break;
    case 0x109ef7ff:
      to.xd5_ = in.ReadBool();
      break;
    case 0xeaaa51bd:
      to.xd6_ = in.ReadBool();
      break;
    case 0xa2416f49:
      to.xd7_ = in.ReadBool();
      break;
    case 0x1f090f6c:
      to.xd8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageInfo::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd75f2f5c:
      size += SLdrDamageTypeAmount::CalculateAllocatedMemorySize(in);
      break;
    case 0xec5c73eb:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xdb8f73ff:
      size += SLdrDamageOverTime::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDamageInfo::DeepCopyTo(const SLdrDamageInfo& from, SLdrDamageInfo& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  SLdrDamageTypeAmount::DeepCopyTo(from.mDamageTypeAmount, to.mDamageTypeAmount);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  to.x30_ = from.x30_;
  SLdrDamageOverTime::DeepCopyTo(from.mDamageOverTime, to.mDamageOverTime);
  to.mDamageSource = from.mDamageSource;
  to.mAttackPriority = from.mAttackPriority;
  to.mIgnoreOffscreenDamage = from.mIgnoreOffscreenDamage;
  to.xb4_ = from.xb4_;
  to.mRadiusDamageTest = from.mRadiusDamageTest;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.mOverrideKnockbackCalculation = from.mOverrideKnockbackCalculation;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xd0_ = from.xd0_;
  to.xd4_ = from.xd4_;
  to.xd5_ = from.xd5_;
  to.xd6_ = from.xd6_;
  to.xd7_ = from.xd7_;
  to.xd8_ = from.xd8_;
}

SLdrDamageInfo SLdrDamageInfo::MakeCopy(const SLdrDamageInfo& from) {
  SLdrDamageInfo copy;
  DeepCopyTo(from, copy);
  return copy;
}
