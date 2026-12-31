// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterDirection.hpp"

SLdrWaterDirection::SLdrWaterDirection()
: x0_(0)
, x4_(0) {}

SLdrWaterDirection::~SLdrWaterDirection() {}

void SLdrWaterDirection::Load(SLdrWaterDirection& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb9303984:
      to.x0_ = in.ReadUint32();
      break;
    case 0x51f42492:
      to.x4_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterDirection::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterDirection::DeepCopyTo(const SLdrWaterDirection& from, SLdrWaterDirection& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrWaterDirection SLdrWaterDirection::MakeCopy(const SLdrWaterDirection& from) {
  SLdrWaterDirection copy;
  DeepCopyTo(from, copy);
  return copy;
}
