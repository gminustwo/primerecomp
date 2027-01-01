// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingAnd.hpp"

SLdrControlCommandMappingAnd::SLdrControlCommandMappingAnd() {}

SLdrControlCommandMappingAnd::~SLdrControlCommandMappingAnd() {}

void SLdrControlCommandMappingAnd::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingAnd::Load(SLdrControlCommandMappingAnd& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingAnd::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingAnd::DeepCopyTo(const SLdrControlCommandMappingAnd& from, SLdrControlCommandMappingAnd& to) {
}

SLdrControlCommandMappingAnd SLdrControlCommandMappingAnd::MakeCopy(const SLdrControlCommandMappingAnd& from) {
  SLdrControlCommandMappingAnd copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingAnd);
