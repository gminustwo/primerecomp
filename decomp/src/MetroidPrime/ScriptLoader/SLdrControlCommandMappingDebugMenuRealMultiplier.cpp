// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuRealMultiplier.hpp"

SLdrControlCommandMappingDebugMenuRealMultiplier::SLdrControlCommandMappingDebugMenuRealMultiplier()
: x8_(rstl::string_l("Controller/Control Scheme/Example/Entry")) {}

SLdrControlCommandMappingDebugMenuRealMultiplier::~SLdrControlCommandMappingDebugMenuRealMultiplier() {}

void SLdrControlCommandMappingDebugMenuRealMultiplier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingDebugMenuRealMultiplier::Load(SLdrControlCommandMappingDebugMenuRealMultiplier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1aad6ce5:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingDebugMenuRealMultiplier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingDebugMenuRealMultiplier::DeepCopyTo(const SLdrControlCommandMappingDebugMenuRealMultiplier& from, SLdrControlCommandMappingDebugMenuRealMultiplier& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrControlCommandMappingDebugMenuRealMultiplier SLdrControlCommandMappingDebugMenuRealMultiplier::MakeCopy(const SLdrControlCommandMappingDebugMenuRealMultiplier& from) {
  SLdrControlCommandMappingDebugMenuRealMultiplier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingDebugMenuRealMultiplier);
