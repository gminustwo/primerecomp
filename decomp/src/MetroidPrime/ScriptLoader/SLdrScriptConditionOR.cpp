// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionOR.hpp"

SLdrScriptConditionOR::SLdrScriptConditionOR() {}

SLdrScriptConditionOR::~SLdrScriptConditionOR() {}

ETypedefInterfaceType SLdrScriptConditionOR::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbda5ef31); }

void SLdrScriptConditionOR::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionOR::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionOR > copy = rstl::make_ncrc_ptr< SLdrScriptConditionOR >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionOR::Load(SLdrScriptConditionOR& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x64cf8935:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionOR::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x64cf8935:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIScriptCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptConditionOR::DeepCopyTo(const SLdrScriptConditionOR& from, SLdrScriptConditionOR& to) {
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
}

SLdrScriptConditionOR SLdrScriptConditionOR::MakeCopy(const SLdrScriptConditionOR& from) {
  SLdrScriptConditionOR copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionOR);
