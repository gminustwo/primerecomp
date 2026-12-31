// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingsDefinition.hpp"

SLdrControlCommandMappingsDefinition::SLdrControlCommandMappingsDefinition()
: mPriority(0.0f)
, x34_(false) {}

SLdrControlCommandMappingsDefinition::~SLdrControlCommandMappingsDefinition() {}

void SLdrControlCommandMappingsDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingsDefinition::Load(SLdrControlCommandMappingsDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67a57aa0:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x261abba3:
      to.mPriority = in.ReadReal32();
      break;
    case 0x14d53e92:
      to.x34_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingsDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67a57aa0:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlCommandMappingsDefinition::DeepCopyTo(const SLdrControlCommandMappingsDefinition& from, SLdrControlCommandMappingsDefinition& to) {
  to.x8_ = from.x8_;
  to.mPriority = from.mPriority;
  to.x34_ = from.x34_;
}

SLdrControlCommandMappingsDefinition SLdrControlCommandMappingsDefinition::MakeCopy(const SLdrControlCommandMappingsDefinition& from) {
  SLdrControlCommandMappingsDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingsDefinition);
