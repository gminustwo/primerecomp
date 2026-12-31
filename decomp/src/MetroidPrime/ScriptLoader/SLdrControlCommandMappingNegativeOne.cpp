// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingNegativeOne.hpp"

SLdrControlCommandMappingNegativeOne::SLdrControlCommandMappingNegativeOne() {}

SLdrControlCommandMappingNegativeOne::~SLdrControlCommandMappingNegativeOne() {}

void SLdrControlCommandMappingNegativeOne::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingNegativeOne::Load(SLdrControlCommandMappingNegativeOne& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingNegativeOne::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingNegativeOne::DeepCopyTo(const SLdrControlCommandMappingNegativeOne& from, SLdrControlCommandMappingNegativeOne& to) {
}

SLdrControlCommandMappingNegativeOne SLdrControlCommandMappingNegativeOne::MakeCopy(const SLdrControlCommandMappingNegativeOne& from) {
  SLdrControlCommandMappingNegativeOne copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingNegativeOne);
