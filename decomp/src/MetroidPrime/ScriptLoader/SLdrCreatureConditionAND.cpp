// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionAND.hpp"

SLdrCreatureConditionAND::SLdrCreatureConditionAND() {}

SLdrCreatureConditionAND::~SLdrCreatureConditionAND() {}

ETypedefInterfaceType SLdrCreatureConditionAND::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xda097ca1); }

void SLdrCreatureConditionAND::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionAND::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionAND > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionAND >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionAND::Load(SLdrCreatureConditionAND& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x53503400:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionAND::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x53503400:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionAND::DeepCopyTo(const SLdrCreatureConditionAND& from, SLdrCreatureConditionAND& to) {
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
}

SLdrCreatureConditionAND SLdrCreatureConditionAND::MakeCopy(const SLdrCreatureConditionAND& from) {
  SLdrCreatureConditionAND copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionAND);
