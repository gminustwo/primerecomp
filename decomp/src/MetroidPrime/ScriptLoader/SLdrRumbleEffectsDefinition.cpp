// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRumbleEffectsDefinition.hpp"

SLdrRumbleEffectsDefinition::SLdrRumbleEffectsDefinition()
: x30_(0) {}

SLdrRumbleEffectsDefinition::~SLdrRumbleEffectsDefinition() {}

void SLdrRumbleEffectsDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRumbleEffectsDefinition::Load(SLdrRumbleEffectsDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeb196a51:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x32bf4862:
      to.x30_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRumbleEffectsDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeb196a51:
      NScriptLoader::AddListSize< SLdrRumbleEffectData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRumbleEffectsDefinition::DeepCopyTo(const SLdrRumbleEffectsDefinition& from, SLdrRumbleEffectsDefinition& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrRumbleEffectsDefinition SLdrRumbleEffectsDefinition::MakeCopy(const SLdrRumbleEffectsDefinition& from) {
  SLdrRumbleEffectsDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRumbleEffectsDefinition);
