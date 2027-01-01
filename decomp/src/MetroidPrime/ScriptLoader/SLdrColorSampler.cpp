// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorSampler.hpp"

SLdrColorSampler::SLdrColorSampler()
: x8_(false) {}

SLdrColorSampler::~SLdrColorSampler() {}

void SLdrColorSampler::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrColorSampler::Load(SLdrColorSampler& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x54a00ac6:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorSampler::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrColorSampler::DeepCopyTo(const SLdrColorSampler& from, SLdrColorSampler& to) {
  to.x8_ = from.x8_;
}

SLdrColorSampler SLdrColorSampler::MakeCopy(const SLdrColorSampler& from) {
  SLdrColorSampler copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrColorSampler);
