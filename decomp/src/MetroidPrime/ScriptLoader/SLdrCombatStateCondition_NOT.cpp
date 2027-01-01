// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_NOT.hpp"

SLdrCombatStateCondition_NOT::SLdrCombatStateCondition_NOT() {}

SLdrCombatStateCondition_NOT::~SLdrCombatStateCondition_NOT() {}

ETypedefInterfaceType SLdrCombatStateCondition_NOT::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xacb8ef4a); }

void SLdrCombatStateCondition_NOT::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCombatStateCondition_NOT::Clone() const {
  rstl::ncrc_ptr< SLdrCombatStateCondition_NOT > copy = rstl::make_ncrc_ptr< SLdrCombatStateCondition_NOT >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCombatStateCondition_NOT::Load(SLdrCombatStateCondition_NOT& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd5605db5:
      SLdrCombatStateConditionCommonData::Load(to.mCombatStateConditionCommonData, in, context);
      break;
    case 0xfe36abae:
      to.mCondition = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatStateCondition_NOT::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd5605db5:
      size += SLdrCombatStateConditionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0xfe36abae:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCombatStateCondition_NOT::DeepCopyTo(const SLdrCombatStateCondition_NOT& from, SLdrCombatStateCondition_NOT& to) {
  SLdrCombatStateConditionCommonData::DeepCopyTo(from.mCombatStateConditionCommonData, to.mCombatStateConditionCommonData);
  NScriptLoader::DeepCopy(from.mCondition, to.mCondition);
}

SLdrCombatStateCondition_NOT SLdrCombatStateCondition_NOT::MakeCopy(const SLdrCombatStateCondition_NOT& from) {
  SLdrCombatStateCondition_NOT copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCombatStateCondition_NOT);
