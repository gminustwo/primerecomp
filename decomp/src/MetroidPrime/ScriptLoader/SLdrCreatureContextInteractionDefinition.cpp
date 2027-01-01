// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureContextInteractionDefinition.hpp"

SLdrCreatureContextInteractionDefinition::SLdrCreatureContextInteractionDefinition()
: x0_(rstl::string_l(""))
, x48_(rstl::string_l("ContextInteraction"))
, x60_(CObjectId::Invalid())
, x98_(rstl::string_l(""))
, xb0_(CObjectId::Invalid())
, xe8_(0)
, mContextInteractionInterruptType(ELdrContextInteractionInterruptType(2))
, xf0_(true)
, xf1_(true)
, xf2_(false)
, xf3_(false) {}

SLdrCreatureContextInteractionDefinition::~SLdrCreatureContextInteractionDefinition() {}

void SLdrCreatureContextInteractionDefinition::Load(SLdrCreatureContextInteractionDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x41ed9f64:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb74edc53:
      SLdrMinMaxDouble::Load(to.x18_, in, context);
      break;
    case 0xe1e02eec:
      SLdrMinMaxDouble::Load(to.x20_, in, context);
      break;
    case 0x03ea6036:
      to.x28_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xbaab4615:
      to.x38_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xdd7ce740:
      to.x48_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x8829654a:
      to.x60_ = CObjectId(in);
      break;
    case 0x53105310:
      NScriptLoader::LoadStructures(to.x70_, in, context);
      break;
    case 0xd7e420b9:
      to.x98_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x98e6f47a:
      to.xb0_ = CObjectId(in);
      break;
    case 0x9e7819a6:
      NScriptLoader::LoadStructures(to.xc0_, in, context);
      break;
    case 0xb98227a7:
      to.xe8_ = in.ReadUint32();
      break;
    case 0xe6be4ee6:
      to.mContextInteractionInterruptType = LdrToEnum_ContextInteractionInterruptType(in);
      break;
    case 0xd583e686:
      to.xf0_ = in.ReadBool();
      break;
    case 0x7e693c8b:
      to.xf1_ = in.ReadBool();
      break;
    case 0xd40b8cbd:
      to.xf2_ = in.ReadBool();
      break;
    case 0x459d19fc:
      to.xf3_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureContextInteractionDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb74edc53:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0xe1e02eec:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x03ea6036:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xbaab4615:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x53105310:
      NScriptLoader::AddListSize< SLdrFSMVariableOverride >(size, in);
      break;
    case 0x9e7819a6:
      NScriptLoader::AddListSize< SLdrFSMVariableOverride >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureContextInteractionDefinition::DeepCopyTo(const SLdrCreatureContextInteractionDefinition& from, SLdrCreatureContextInteractionDefinition& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  SLdrMinMaxDouble::DeepCopyTo(from.x18_, to.x18_);
  SLdrMinMaxDouble::DeepCopyTo(from.x20_, to.x20_);
  NScriptLoader::DeepCopy(from.x28_, to.x28_);
  NScriptLoader::DeepCopy(from.x38_, to.x38_);
  NScriptLoader::DeepCopy(from.x48_, to.x48_);
  to.x60_ = from.x60_;
  NScriptLoader::DeepCopy(from.x70_, to.x70_);
  NScriptLoader::DeepCopy(from.x98_, to.x98_);
  to.xb0_ = from.xb0_;
  NScriptLoader::DeepCopy(from.xc0_, to.xc0_);
  to.xe8_ = from.xe8_;
  to.mContextInteractionInterruptType = from.mContextInteractionInterruptType;
  to.xf0_ = from.xf0_;
  to.xf1_ = from.xf1_;
  to.xf2_ = from.xf2_;
  to.xf3_ = from.xf3_;
}

SLdrCreatureContextInteractionDefinition SLdrCreatureContextInteractionDefinition::MakeCopy(const SLdrCreatureContextInteractionDefinition& from) {
  SLdrCreatureContextInteractionDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}
