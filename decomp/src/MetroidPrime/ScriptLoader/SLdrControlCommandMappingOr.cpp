// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingOr.hpp"

SLdrControlCommandMappingOr::SLdrControlCommandMappingOr() {}

SLdrControlCommandMappingOr::~SLdrControlCommandMappingOr() {}

void SLdrControlCommandMappingOr::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingOr::Load(SLdrControlCommandMappingOr& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingOr::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingOr::DeepCopyTo(const SLdrControlCommandMappingOr& from, SLdrControlCommandMappingOr& to) {
}

SLdrControlCommandMappingOr SLdrControlCommandMappingOr::MakeCopy(const SLdrControlCommandMappingOr& from) {
  SLdrControlCommandMappingOr copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingOr);
