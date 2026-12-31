// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingZero.hpp"

SLdrControlCommandMappingZero::SLdrControlCommandMappingZero() {}

SLdrControlCommandMappingZero::~SLdrControlCommandMappingZero() {}

void SLdrControlCommandMappingZero::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingZero::Load(SLdrControlCommandMappingZero& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingZero::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingZero::DeepCopyTo(const SLdrControlCommandMappingZero& from, SLdrControlCommandMappingZero& to) {
}

SLdrControlCommandMappingZero SLdrControlCommandMappingZero::MakeCopy(const SLdrControlCommandMappingZero& from) {
  SLdrControlCommandMappingZero copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingZero);
