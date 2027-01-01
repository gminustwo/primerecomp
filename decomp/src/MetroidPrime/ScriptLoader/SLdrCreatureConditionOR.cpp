// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionOR.hpp"

SLdrCreatureConditionOR::SLdrCreatureConditionOR() {}

SLdrCreatureConditionOR::~SLdrCreatureConditionOR() {}

ETypedefInterfaceType SLdrCreatureConditionOR::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9c71bb96); }

void SLdrCreatureConditionOR::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionOR::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionOR > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionOR >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionOR::Load(SLdrCreatureConditionOR& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x11710aeb:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionOR::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x11710aeb:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionOR::DeepCopyTo(const SLdrCreatureConditionOR& from, SLdrCreatureConditionOR& to) {
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
}

SLdrCreatureConditionOR SLdrCreatureConditionOR::MakeCopy(const SLdrCreatureConditionOR& from) {
  SLdrCreatureConditionOR copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionOR);
