// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterWaveParams.hpp"

SLdrWaterWaveParams::SLdrWaterWaveParams()
: x0_(0.0f)
, x4_(0.2f)
, x8_(0.2f)
, xc_(1.0f)
, x10_(0.0f) {}

SLdrWaterWaveParams::~SLdrWaterWaveParams() {}

void SLdrWaterWaveParams::Load(SLdrWaterWaveParams& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd1edd7b5:
      to.x0_ = in.ReadReal32();
      break;
    case 0xabe1bacd:
      to.x4_ = in.ReadReal32();
      break;
    case 0xf6266364:
      to.x8_ = in.ReadReal32();
      break;
    case 0x4574de4f:
      to.xc_ = in.ReadReal32();
      break;
    case 0x921415eb:
      to.x10_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterWaveParams::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterWaveParams::DeepCopyTo(const SLdrWaterWaveParams& from, SLdrWaterWaveParams& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrWaterWaveParams SLdrWaterWaveParams::MakeCopy(const SLdrWaterWaveParams& from) {
  SLdrWaterWaveParams copy;
  DeepCopyTo(from, copy);
  return copy;
}
