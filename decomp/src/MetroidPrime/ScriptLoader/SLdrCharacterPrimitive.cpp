// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitive.hpp"

SLdrCharacterPrimitive::SLdrCharacterPrimitive()
: x0_(rstl::string_l(""))
, x110_(rstl::string_l(""))
, x1d8_(1)
, mIgnoreListMode(ELdrIgnoreListMode(1))
, mIgnoreOtherEntityTime(0.0f)
, x1e4_(0.1f)
, x1e8_(5.0f)
, mMaterialTypeEnum(ELdrMaterialTypeEnum(0))
, x1f0_(true)
, x1f1_(false)
, x1f2_(false)
, x1f3_(false)
, x1f4_(false)
, x1f5_(true)
, x1f6_(false)
, x1f7_(false) {}

SLdrCharacterPrimitive::~SLdrCharacterPrimitive() {}

void SLdrCharacterPrimitive::Load(SLdrCharacterPrimitive& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x89b7e671:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x52619d56:
      SLdrCommonTouchData::Load(to.mCommonTouchData, in, context);
      break;
    case 0x08048ecb:
      SLdrRuleSetData::Load(to.mRuleSetData, in, context);
      break;
    case 0x3cc25ea5:
      to.x110_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xafb7bd0c:
      SLdrCollisionFilters::Load(to.x128_, in, context);
      break;
    case 0xafba5f81:
      SLdrCollisionFilters::Load(to.x13e_, in, context);
      break;
    case 0xedd4d424:
      SLdrCollisionFilters::Load(to.x154_, in, context);
      break;
    case 0xeb60a266:
      SLdrCollisionBehaviors::Load(to.x16a_, in, context);
      break;
    case 0xcf650990:
      SLdrCollisionBehaviors::Load(to.x178_, in, context);
      break;
    case 0x22d8a2b8:
      NScriptLoader::LoadStructures(to.x188_, in, context);
      break;
    case 0x578e1222:
      NScriptLoader::LoadStructures(to.x1b0_, in, context);
      break;
    case 0x2e3b2553:
      to.x1d8_ = in.ReadInt32();
      break;
    case 0xc7a32b54:
      to.mIgnoreListMode = LdrToEnum_IgnoreListMode(in);
      break;
    case 0xc9846008:
      to.mIgnoreOtherEntityTime = in.ReadReal32();
      break;
    case 0xe77d4344:
      to.x1e4_ = in.ReadReal32();
      break;
    case 0x300c70ed:
      to.x1e8_ = in.ReadReal32();
      break;
    case 0x01e4b0ee:
      to.mMaterialTypeEnum = LdrToEnum_MaterialTypeEnum(in);
      break;
    case 0x5d5ba542:
      to.x1f0_ = in.ReadBool();
      break;
    case 0xa8b40ab5:
      to.x1f1_ = in.ReadBool();
      break;
    case 0x2664be54:
      to.x1f2_ = in.ReadBool();
      break;
    case 0xfc2a783c:
      to.x1f3_ = in.ReadBool();
      break;
    case 0x79301c5d:
      to.x1f4_ = in.ReadBool();
      break;
    case 0xc970d5d4:
      to.x1f5_ = in.ReadBool();
      break;
    case 0x722aec2c:
      to.x1f6_ = in.ReadBool();
      break;
    case 0x791211f9:
      to.x1f7_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCharacterPrimitive::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x52619d56:
      size += SLdrCommonTouchData::CalculateAllocatedMemorySize(in);
      break;
    case 0x08048ecb:
      size += SLdrRuleSetData::CalculateAllocatedMemorySize(in);
      break;
    case 0xafb7bd0c:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xafba5f81:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xedd4d424:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xeb60a266:
      size += SLdrCollisionBehaviors::CalculateAllocatedMemorySize(in);
      break;
    case 0xcf650990:
      size += SLdrCollisionBehaviors::CalculateAllocatedMemorySize(in);
      break;
    case 0x22d8a2b8:
      NScriptLoader::AddListSize< SLdrDamageInfo >(size, in);
      break;
    case 0x578e1222:
      NScriptLoader::AddListSize< SLdrDamageVulnerability >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCharacterPrimitive::DeepCopyTo(const SLdrCharacterPrimitive& from, SLdrCharacterPrimitive& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  SLdrCommonTouchData::DeepCopyTo(from.mCommonTouchData, to.mCommonTouchData);
  SLdrRuleSetData::DeepCopyTo(from.mRuleSetData, to.mRuleSetData);
  NScriptLoader::DeepCopy(from.x110_, to.x110_);
  SLdrCollisionFilters::DeepCopyTo(from.x128_, to.x128_);
  SLdrCollisionFilters::DeepCopyTo(from.x13e_, to.x13e_);
  SLdrCollisionFilters::DeepCopyTo(from.x154_, to.x154_);
  SLdrCollisionBehaviors::DeepCopyTo(from.x16a_, to.x16a_);
  SLdrCollisionBehaviors::DeepCopyTo(from.x178_, to.x178_);
  NScriptLoader::DeepCopy(from.x188_, to.x188_);
  NScriptLoader::DeepCopy(from.x1b0_, to.x1b0_);
  to.x1d8_ = from.x1d8_;
  to.mIgnoreListMode = from.mIgnoreListMode;
  to.mIgnoreOtherEntityTime = from.mIgnoreOtherEntityTime;
  to.x1e4_ = from.x1e4_;
  to.x1e8_ = from.x1e8_;
  to.mMaterialTypeEnum = from.mMaterialTypeEnum;
  to.x1f0_ = from.x1f0_;
  to.x1f1_ = from.x1f1_;
  to.x1f2_ = from.x1f2_;
  to.x1f3_ = from.x1f3_;
  to.x1f4_ = from.x1f4_;
  to.x1f5_ = from.x1f5_;
  to.x1f6_ = from.x1f6_;
  to.x1f7_ = from.x1f7_;
}

SLdrCharacterPrimitive SLdrCharacterPrimitive::MakeCopy(const SLdrCharacterPrimitive& from) {
  SLdrCharacterPrimitive copy;
  DeepCopyTo(from, copy);
  return copy;
}
