// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingNegate.hpp"

SLdrControlCommandMappingNegate::SLdrControlCommandMappingNegate() {}

SLdrControlCommandMappingNegate::~SLdrControlCommandMappingNegate() {}

void SLdrControlCommandMappingNegate::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingNegate::Load(SLdrControlCommandMappingNegate& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingNegate::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingNegate::DeepCopyTo(const SLdrControlCommandMappingNegate& from, SLdrControlCommandMappingNegate& to) {
}

SLdrControlCommandMappingNegate SLdrControlCommandMappingNegate::MakeCopy(const SLdrControlCommandMappingNegate& from) {
  SLdrControlCommandMappingNegate copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingNegate);
