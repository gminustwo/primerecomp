// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvFxRainLooseData.hpp"

SLdrEnvFxRainLooseData::SLdrEnvFxRainLooseData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(0.0125f)
, x24_(1.0f)
, x28_(3.0f)
, x2c_(-4e+01f)
, x30_(0.15f) {}

SLdrEnvFxRainLooseData::~SLdrEnvFxRainLooseData() {}

void SLdrEnvFxRainLooseData::Load(SLdrEnvFxRainLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x301f6f83:
      to.x0_ = CObjectId(in);
      break;
    case 0xf0b44cdf:
      to.x10_ = CObjectId(in);
      break;
    case 0x637286c9:
      to.x20_ = in.ReadReal32();
      break;
    case 0xe941fc39:
      to.x24_ = in.ReadReal32();
      break;
    case 0xeabae474:
      to.x28_ = in.ReadReal32();
      break;
    case 0x14b9f3b8:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x888498c7:
      to.x30_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvFxRainLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvFxRainLooseData::DeepCopyTo(const SLdrEnvFxRainLooseData& from, SLdrEnvFxRainLooseData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
}

SLdrEnvFxRainLooseData SLdrEnvFxRainLooseData::MakeCopy(const SLdrEnvFxRainLooseData& from) {
  SLdrEnvFxRainLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
