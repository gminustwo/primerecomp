// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterFog.hpp"

SLdrWaterFog::SLdrWaterFog()
: x0_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x10_(4e+01f) {}

SLdrWaterFog::~SLdrWaterFog() {}

void SLdrWaterFog::Load(SLdrWaterFog& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6f7355a3:
      to.x0_ = CColor4f(in);
      break;
    case 0x3b29e512:
      to.x10_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterFog::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterFog::DeepCopyTo(const SLdrWaterFog& from, SLdrWaterFog& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
}

SLdrWaterFog SLdrWaterFog::MakeCopy(const SLdrWaterFog& from) {
  SLdrWaterFog copy;
  DeepCopyTo(from, copy);
  return copy;
}
