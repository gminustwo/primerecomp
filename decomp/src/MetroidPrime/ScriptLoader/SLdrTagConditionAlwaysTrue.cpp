// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTagConditionAlwaysTrue.hpp"

SLdrTagConditionAlwaysTrue::SLdrTagConditionAlwaysTrue() {}

SLdrTagConditionAlwaysTrue::~SLdrTagConditionAlwaysTrue() {}

ETypedefInterfaceType SLdrTagConditionAlwaysTrue::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xaf5b8805); }

void SLdrTagConditionAlwaysTrue::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTagConditionAlwaysTrue::Clone() const {
  rstl::ncrc_ptr< SLdrTagConditionAlwaysTrue > copy = rstl::make_ncrc_ptr< SLdrTagConditionAlwaysTrue >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTagConditionAlwaysTrue::Load(SLdrTagConditionAlwaysTrue& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTagConditionAlwaysTrue::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTagConditionAlwaysTrue::DeepCopyTo(const SLdrTagConditionAlwaysTrue& from, SLdrTagConditionAlwaysTrue& to) {
}

SLdrTagConditionAlwaysTrue SLdrTagConditionAlwaysTrue::MakeCopy(const SLdrTagConditionAlwaysTrue& from) {
  SLdrTagConditionAlwaysTrue copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTagConditionAlwaysTrue);
