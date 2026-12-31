// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioObstructionOcclusionOverride.hpp"

SLdrAudioObstructionOcclusionOverride::SLdrAudioObstructionOcclusionOverride()
: x8_(true)
, x9_(true) {}

SLdrAudioObstructionOcclusionOverride::~SLdrAudioObstructionOcclusionOverride() {}

void SLdrAudioObstructionOcclusionOverride::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioObstructionOcclusionOverride::Load(SLdrAudioObstructionOcclusionOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x528074f5:
      to.x8_ = in.ReadBool();
      break;
    case 0x1ea43711:
      to.x9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioObstructionOcclusionOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioObstructionOcclusionOverride::DeepCopyTo(const SLdrAudioObstructionOcclusionOverride& from, SLdrAudioObstructionOcclusionOverride& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
}

SLdrAudioObstructionOcclusionOverride SLdrAudioObstructionOcclusionOverride::MakeCopy(const SLdrAudioObstructionOcclusionOverride& from) {
  SLdrAudioObstructionOcclusionOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioObstructionOcclusionOverride);
