// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingMultiply.hpp"

SLdrControlCommandMappingMultiply::SLdrControlCommandMappingMultiply() {}

SLdrControlCommandMappingMultiply::~SLdrControlCommandMappingMultiply() {}

void SLdrControlCommandMappingMultiply::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingMultiply::Load(SLdrControlCommandMappingMultiply& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlCommandMappingMultiply::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingMultiply::DeepCopyTo(const SLdrControlCommandMappingMultiply& from, SLdrControlCommandMappingMultiply& to) {
}

SLdrControlCommandMappingMultiply SLdrControlCommandMappingMultiply::MakeCopy(const SLdrControlCommandMappingMultiply& from) {
  SLdrControlCommandMappingMultiply copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingMultiply);
