// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionLogic.hpp"

SLdrCollisionLogic::SLdrCollisionLogic()
: x90_(rstl::string_l(""))
, xe8_(2.0f)
, xec_(9.0f)
, xf0_(5.0f)
, xf4_(45.0f)
, xf8_(1.0f)
, xfc_(false)
, xfd_(false)
, xfe_(true)
, xff_(false)
, x100_(false)
, x101_(true) {}

SLdrCollisionLogic::~SLdrCollisionLogic() {}

void SLdrCollisionLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCollisionLogic::Load(SLdrCollisionLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfae72bc0:
      SLdrRuleSetData::Load(to.mRuleSetData, in, context);
      break;
    case 0x95b4f88b:
      SLdrCollisionFilters::Load(to.x30_, in, context);
      break;
    case 0xf8c2d6e7:
      SLdrCollisionFilters::Load(to.x46_, in, context);
      break;
    case 0xb690f783:
      SLdrCollisionFilters::Load(to.x5c_, in, context);
      break;
    case 0x9ccbe048:
      SLdrCollisionBehaviors::Load(to.x72_, in, context);
      break;
    case 0x2e935f5b:
      SLdrCollisionBehaviors::Load(to.x80_, in, context);
      break;
    case 0xffc07099:
      to.x90_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xedc879d5:
      SLdrMaterialType::Load(to.mMaterialType, in, context);
      break;
    case 0x33fc489c:
      SLdrWorldType::Load(to.mWorldType, in, context);
      break;
    case 0x53b50be5:
      NScriptLoader::LoadStructures(to.xb0_, in, context);
      break;
    case 0xc9687d4d:
      to.xd8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xf6723103:
      to.xe8_ = in.ReadReal32();
      break;
    case 0xed59cc7c:
      to.xec_ = in.ReadReal32();
      break;
    case 0xd5a16cc5:
      to.xf0_ = in.ReadReal32();
      break;
    case 0xac48d42e:
      to.xf4_ = in.ReadReal32();
      break;
    case 0x497a5703:
      to.xf8_ = in.ReadReal32();
      break;
    case 0x1068fbd2:
      to.xfc_ = in.ReadBool();
      break;
    case 0x3b8406f1:
      to.xfd_ = in.ReadBool();
      break;
    case 0x694b8e8d:
      to.xfe_ = in.ReadBool();
      break;
    case 0x84f189e9:
      to.xff_ = in.ReadBool();
      break;
    case 0xd36aee20:
      to.x100_ = in.ReadBool();
      break;
    case 0x6ac7bda7:
      to.x101_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfae72bc0:
      size += SLdrRuleSetData::CalculateAllocatedMemorySize(in);
      break;
    case 0x95b4f88b:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xf8c2d6e7:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xb690f783:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0x9ccbe048:
      size += SLdrCollisionBehaviors::CalculateAllocatedMemorySize(in);
      break;
    case 0x2e935f5b:
      size += SLdrCollisionBehaviors::CalculateAllocatedMemorySize(in);
      break;
    case 0xedc879d5:
      size += SLdrMaterialType::CalculateAllocatedMemorySize(in);
      break;
    case 0x33fc489c:
      size += SLdrWorldType::CalculateAllocatedMemorySize(in);
      break;
    case 0x53b50be5:
      NScriptLoader::AddListSize< SLdrClippingAvoidanceJoint >(size, in);
      break;
    case 0xc9687d4d:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionLogic::DeepCopyTo(const SLdrCollisionLogic& from, SLdrCollisionLogic& to) {
  SLdrRuleSetData::DeepCopyTo(from.mRuleSetData, to.mRuleSetData);
  SLdrCollisionFilters::DeepCopyTo(from.x30_, to.x30_);
  SLdrCollisionFilters::DeepCopyTo(from.x46_, to.x46_);
  SLdrCollisionFilters::DeepCopyTo(from.x5c_, to.x5c_);
  SLdrCollisionBehaviors::DeepCopyTo(from.x72_, to.x72_);
  SLdrCollisionBehaviors::DeepCopyTo(from.x80_, to.x80_);
  NScriptLoader::DeepCopy(from.x90_, to.x90_);
  SLdrMaterialType::DeepCopyTo(from.mMaterialType, to.mMaterialType);
  SLdrWorldType::DeepCopyTo(from.mWorldType, to.mWorldType);
  NScriptLoader::DeepCopy(from.xb0_, to.xb0_);
  NScriptLoader::DeepCopy(from.xd8_, to.xd8_);
  to.xe8_ = from.xe8_;
  to.xec_ = from.xec_;
  to.xf0_ = from.xf0_;
  to.xf4_ = from.xf4_;
  to.xf8_ = from.xf8_;
  to.xfc_ = from.xfc_;
  to.xfd_ = from.xfd_;
  to.xfe_ = from.xfe_;
  to.xff_ = from.xff_;
  to.x100_ = from.x100_;
  to.x101_ = from.x101_;
}

SLdrCollisionLogic SLdrCollisionLogic::MakeCopy(const SLdrCollisionLogic& from) {
  SLdrCollisionLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCollisionLogic);
