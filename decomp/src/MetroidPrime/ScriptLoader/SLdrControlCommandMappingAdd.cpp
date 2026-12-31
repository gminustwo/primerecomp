// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingAdd.hpp"

SLdrControlCommandMappingAdd::SLdrControlCommandMappingAdd() {}

SLdrControlCommandMappingAdd::~SLdrControlCommandMappingAdd() {}

void SLdrControlCommandMappingAdd::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingAdd::Load(SLdrControlCommandMappingAdd& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingAdd::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingAdd::DeepCopyTo(const SLdrControlCommandMappingAdd& from, SLdrControlCommandMappingAdd& to) {
}

SLdrControlCommandMappingAdd SLdrControlCommandMappingAdd::MakeCopy(const SLdrControlCommandMappingAdd& from) {
  SLdrControlCommandMappingAdd copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingAdd);
