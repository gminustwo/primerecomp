// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerSteeringStateData.hpp"

SLdrPlayerSteeringStateData::SLdrPlayerSteeringStateData()
: x0_(2.4e+02f)
, x4_(9e+01f)
, x8_(1e+01f) {}

SLdrPlayerSteeringStateData::~SLdrPlayerSteeringStateData() {}

void SLdrPlayerSteeringStateData::Load(SLdrPlayerSteeringStateData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa4957a7d:
      to.x0_ = in.ReadReal32();
      break;
    case 0x96758e0e:
      to.x4_ = in.ReadReal32();
      break;
    case 0x9c468171:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerSteeringStateData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerSteeringStateData::DeepCopyTo(const SLdrPlayerSteeringStateData& from, SLdrPlayerSteeringStateData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrPlayerSteeringStateData SLdrPlayerSteeringStateData::MakeCopy(const SLdrPlayerSteeringStateData& from) {
  SLdrPlayerSteeringStateData copy;
  DeepCopyTo(from, copy);
  return copy;
}
