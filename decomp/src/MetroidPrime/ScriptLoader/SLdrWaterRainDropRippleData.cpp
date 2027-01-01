// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterRainDropRippleData.hpp"

SLdrWaterRainDropRippleData::SLdrWaterRainDropRippleData()
: x0_(CObjectId::Invalid())
, x10_(0.75f)
, x14_(1.0f)
, x18_(0.5f)
, x1c_(0.8f)
, x20_(0.1f)
, x24_(1.0f)
, x28_(0.75f)
, x2c_(1.5f)
, x30_(0.5f)
, x34_(1.0f) {}

SLdrWaterRainDropRippleData::~SLdrWaterRainDropRippleData() {}

void SLdrWaterRainDropRippleData::Load(SLdrWaterRainDropRippleData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa61e08d3:
      to.x0_ = CObjectId(in);
      break;
    case 0xe4732770:
      to.x10_ = in.ReadReal32();
      break;
    case 0x5e94c719:
      to.x14_ = in.ReadReal32();
      break;
    case 0xe89f4385:
      to.x18_ = in.ReadReal32();
      break;
    case 0xc5dad5ec:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xbc212b78:
      to.x20_ = in.ReadReal32();
      break;
    case 0x7b56b6dd:
      to.x24_ = in.ReadReal32();
      break;
    case 0x3bda1181:
      to.x28_ = in.ReadReal32();
      break;
    case 0x6e5a8b34:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x851d5509:
      to.x30_ = in.ReadReal32();
      break;
    case 0x53160e29:
      to.x34_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterRainDropRippleData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterRainDropRippleData::DeepCopyTo(const SLdrWaterRainDropRippleData& from, SLdrWaterRainDropRippleData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
}

SLdrWaterRainDropRippleData SLdrWaterRainDropRippleData::MakeCopy(const SLdrWaterRainDropRippleData& from) {
  SLdrWaterRainDropRippleData copy;
  DeepCopyTo(from, copy);
  return copy;
}
