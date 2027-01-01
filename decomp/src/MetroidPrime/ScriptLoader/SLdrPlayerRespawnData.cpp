// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerRespawnData.hpp"

SLdrPlayerRespawnData::SLdrPlayerRespawnData()
: x0_(0.8f)
, x4_(1.5f)
, x8_(1.5f)
, xc_(2.15f)
, x10_(true) {}

SLdrPlayerRespawnData::~SLdrPlayerRespawnData() {}

void SLdrPlayerRespawnData::Load(SLdrPlayerRespawnData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7be6dda1:
      to.x0_ = in.ReadReal32();
      break;
    case 0x2e214f22:
      to.x4_ = in.ReadReal32();
      break;
    case 0xd74606ac:
      to.x8_ = in.ReadReal32();
      break;
    case 0x9c7d3ad6:
      to.xc_ = in.ReadReal32();
      break;
    case 0x639b32c0:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerRespawnData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerRespawnData::DeepCopyTo(const SLdrPlayerRespawnData& from, SLdrPlayerRespawnData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrPlayerRespawnData SLdrPlayerRespawnData::MakeCopy(const SLdrPlayerRespawnData& from) {
  SLdrPlayerRespawnData copy;
  DeepCopyTo(from, copy);
  return copy;
}
