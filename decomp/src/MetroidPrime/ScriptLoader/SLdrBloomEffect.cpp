// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBloomEffect.hpp"

SLdrBloomEffect::SLdrBloomEffect()
: x30_(0.9f) {}

SLdrBloomEffect::~SLdrBloomEffect() {}

void SLdrBloomEffect::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBloomEffect::Load(SLdrBloomEffect& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x033f2e2c:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0xa8e016d1:
      to.x30_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBloomEffect::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x033f2e2c:
      NScriptLoader::AddValuesSize< CColor4f >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBloomEffect::DeepCopyTo(const SLdrBloomEffect& from, SLdrBloomEffect& to) {
  to.x8_ = from.x8_;
  to.x30_ = from.x30_;
}

SLdrBloomEffect SLdrBloomEffect::MakeCopy(const SLdrBloomEffect& from) {
  SLdrBloomEffect copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBloomEffect);
