// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingNot.hpp"

SLdrControlCommandMappingNot::SLdrControlCommandMappingNot() {}

SLdrControlCommandMappingNot::~SLdrControlCommandMappingNot() {}

void SLdrControlCommandMappingNot::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingNot::Load(SLdrControlCommandMappingNot& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingNot::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingNot::DeepCopyTo(const SLdrControlCommandMappingNot& from, SLdrControlCommandMappingNot& to) {
}

SLdrControlCommandMappingNot SLdrControlCommandMappingNot::MakeCopy(const SLdrControlCommandMappingNot& from) {
  SLdrControlCommandMappingNot copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingNot);
