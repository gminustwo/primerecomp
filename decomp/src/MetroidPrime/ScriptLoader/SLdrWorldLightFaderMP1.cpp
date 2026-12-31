// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWorldLightFaderMP1.hpp"

SLdrWorldLightFaderMP1::SLdrWorldLightFaderMP1()
: x8_(1.0f)
, xc_(1.0f) {}

SLdrWorldLightFaderMP1::~SLdrWorldLightFaderMP1() {}

void SLdrWorldLightFaderMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWorldLightFaderMP1::Load(SLdrWorldLightFaderMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e243cf5:
      to.x8_ = in.ReadReal32();
      break;
    case 0xb681253e:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWorldLightFaderMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWorldLightFaderMP1::DeepCopyTo(const SLdrWorldLightFaderMP1& from, SLdrWorldLightFaderMP1& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrWorldLightFaderMP1 SLdrWorldLightFaderMP1::MakeCopy(const SLdrWorldLightFaderMP1& from) {
  SLdrWorldLightFaderMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWorldLightFaderMP1);
