// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionAND.hpp"

SLdrScriptConditionAND::SLdrScriptConditionAND() {}

SLdrScriptConditionAND::~SLdrScriptConditionAND() {}

ETypedefInterfaceType SLdrScriptConditionAND::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf8e103c7); }

void SLdrScriptConditionAND::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionAND::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionAND > copy = rstl::make_ncrc_ptr< SLdrScriptConditionAND >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionAND::Load(SLdrScriptConditionAND& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa985d557:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionAND::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa985d557:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIScriptCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptConditionAND::DeepCopyTo(const SLdrScriptConditionAND& from, SLdrScriptConditionAND& to) {
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
}

SLdrScriptConditionAND SLdrScriptConditionAND::MakeCopy(const SLdrScriptConditionAND& from) {
  SLdrScriptConditionAND copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionAND);
