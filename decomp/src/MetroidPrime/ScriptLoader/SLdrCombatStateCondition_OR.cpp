// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_OR.hpp"

SLdrCombatStateCondition_OR::SLdrCombatStateCondition_OR() {}

SLdrCombatStateCondition_OR::~SLdrCombatStateCondition_OR() {}

ETypedefInterfaceType SLdrCombatStateCondition_OR::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcdeeb8f3); }

void SLdrCombatStateCondition_OR::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCombatStateCondition_OR::Clone() const {
  rstl::ncrc_ptr< SLdrCombatStateCondition_OR > copy = rstl::make_ncrc_ptr< SLdrCombatStateCondition_OR >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCombatStateCondition_OR::Load(SLdrCombatStateCondition_OR& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9183b35c:
      SLdrCombatStateConditionCommonData::Load(to.mCombatStateConditionCommonData, in, context);
      break;
    case 0x883532a4:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatStateCondition_OR::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9183b35c:
      size += SLdrCombatStateConditionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x883532a4:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICombatStateCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCombatStateCondition_OR::DeepCopyTo(const SLdrCombatStateCondition_OR& from, SLdrCombatStateCondition_OR& to) {
  SLdrCombatStateConditionCommonData::DeepCopyTo(from.mCombatStateConditionCommonData, to.mCombatStateConditionCommonData);
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
}

SLdrCombatStateCondition_OR SLdrCombatStateCondition_OR::MakeCopy(const SLdrCombatStateCondition_OR& from) {
  SLdrCombatStateCondition_OR copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCombatStateCondition_OR);
