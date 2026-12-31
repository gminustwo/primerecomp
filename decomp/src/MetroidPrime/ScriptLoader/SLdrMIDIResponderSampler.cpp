// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIResponderSampler.hpp"

SLdrMIDIResponderSampler::SLdrMIDIResponderSampler()
: x30_(0) {}

SLdrMIDIResponderSampler::~SLdrMIDIResponderSampler() {}

void SLdrMIDIResponderSampler::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIResponderSampler::Load(SLdrMIDIResponderSampler& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x252f7485:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x63f4f3cd:
      to.x30_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIResponderSampler::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x252f7485:
      NScriptLoader::AddListSize< SLdrMIDINoteEventCriteriaElement >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMIDIResponderSampler::DeepCopyTo(const SLdrMIDIResponderSampler& from, SLdrMIDIResponderSampler& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrMIDIResponderSampler SLdrMIDIResponderSampler::MakeCopy(const SLdrMIDIResponderSampler& from) {
  SLdrMIDIResponderSampler copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIResponderSampler);
