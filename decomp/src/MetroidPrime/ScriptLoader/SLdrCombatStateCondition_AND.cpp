// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_AND.hpp"

SLdrCombatStateCondition_AND::SLdrCombatStateCondition_AND() {}

SLdrCombatStateCondition_AND::~SLdrCombatStateCondition_AND() {}

ETypedefInterfaceType SLdrCombatStateCondition_AND::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1e1613f2); }

void SLdrCombatStateCondition_AND::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCombatStateCondition_AND::Clone() const {
  rstl::ncrc_ptr< SLdrCombatStateCondition_AND > copy = rstl::make_ncrc_ptr< SLdrCombatStateCondition_AND >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCombatStateCondition_AND::Load(SLdrCombatStateCondition_AND& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc80ca89f:
      SLdrCombatStateConditionCommonData::Load(to.mCombatStateConditionCommonData, in, context);
      break;
    case 0x49376fed:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatStateCondition_AND::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc80ca89f:
      size += SLdrCombatStateConditionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x49376fed:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICombatStateCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCombatStateCondition_AND::DeepCopyTo(const SLdrCombatStateCondition_AND& from, SLdrCombatStateCondition_AND& to) {
  SLdrCombatStateConditionCommonData::DeepCopyTo(from.mCombatStateConditionCommonData, to.mCombatStateConditionCommonData);
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
}

SLdrCombatStateCondition_AND SLdrCombatStateCondition_AND::MakeCopy(const SLdrCombatStateCondition_AND& from) {
  SLdrCombatStateCondition_AND copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCombatStateCondition_AND);
