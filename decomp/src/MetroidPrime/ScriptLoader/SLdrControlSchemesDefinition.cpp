// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlSchemesDefinition.hpp"

SLdrControlSchemesDefinition::SLdrControlSchemesDefinition()
: x58_(0) {}

SLdrControlSchemesDefinition::~SLdrControlSchemesDefinition() {}

void SLdrControlSchemesDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlSchemesDefinition::Load(SLdrControlSchemesDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x40206ea9:
      SLdrGameControlsContainer::Load(to.mGameControlsContainer, in, context);
      break;
    case 0x5740b64b:
      to.x58_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlSchemesDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x40206ea9:
      size += SLdrGameControlsContainer::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlSchemesDefinition::DeepCopyTo(const SLdrControlSchemesDefinition& from, SLdrControlSchemesDefinition& to) {
  SLdrGameControlsContainer::DeepCopyTo(from.mGameControlsContainer, to.mGameControlsContainer);
  to.x58_ = from.x58_;
}

SLdrControlSchemesDefinition SLdrControlSchemesDefinition::MakeCopy(const SLdrControlSchemesDefinition& from) {
  SLdrControlSchemesDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlSchemesDefinition);
