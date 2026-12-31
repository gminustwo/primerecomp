// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlSplineMappingsDefinition.hpp"

SLdrControlSplineMappingsDefinition::SLdrControlSplineMappingsDefinition() {}

SLdrControlSplineMappingsDefinition::~SLdrControlSplineMappingsDefinition() {}

void SLdrControlSplineMappingsDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlSplineMappingsDefinition::Load(SLdrControlSplineMappingsDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd69bffee:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlSplineMappingsDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd69bffee:
      NScriptLoader::AddListSize< SLdrControlSplineMappings >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlSplineMappingsDefinition::DeepCopyTo(const SLdrControlSplineMappingsDefinition& from, SLdrControlSplineMappingsDefinition& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrControlSplineMappingsDefinition SLdrControlSplineMappingsDefinition::MakeCopy(const SLdrControlSplineMappingsDefinition& from) {
  SLdrControlSplineMappingsDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlSplineMappingsDefinition);
