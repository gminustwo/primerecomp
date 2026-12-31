// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayProbabilityGameModeData.hpp"

SLdrRelayProbabilityGameModeData::SLdrRelayProbabilityGameModeData()
: x0_(1e+02f)
, x4_(0.0f)
, x8_(0.0f)
, xc_(0.0f)
, x10_(0.0f)
, x14_(0.0f)
, x18_(0.0f)
, x1c_(0.0f)
, x20_(0.0f)
, x24_(0.0f)
, x28_(false) {}

SLdrRelayProbabilityGameModeData::~SLdrRelayProbabilityGameModeData() {}

void SLdrRelayProbabilityGameModeData::Load(SLdrRelayProbabilityGameModeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc78402d5:
      to.x0_ = in.ReadReal32();
      break;
    case 0x2a20b180:
      to.x4_ = in.ReadReal32();
      break;
    case 0x6e386824:
      to.x8_ = in.ReadReal32();
      break;
    case 0xa4198c41:
      to.xc_ = in.ReadReal32();
      break;
    case 0x58df2013:
      to.x10_ = in.ReadReal32();
      break;
    case 0xa7e440e4:
      to.x14_ = in.ReadReal32();
      break;
    case 0x0d793710:
      to.x18_ = in.ReadReal32();
      break;
    case 0xd4dee41e:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x84bb91f2:
      to.x20_ = in.ReadReal32();
      break;
    case 0x63f6dac4:
      to.x24_ = in.ReadReal32();
      break;
    case 0x087b1112:
      to.x28_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayProbabilityGameModeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelayProbabilityGameModeData::DeepCopyTo(const SLdrRelayProbabilityGameModeData& from, SLdrRelayProbabilityGameModeData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
}

SLdrRelayProbabilityGameModeData SLdrRelayProbabilityGameModeData::MakeCopy(const SLdrRelayProbabilityGameModeData& from) {
  SLdrRelayProbabilityGameModeData copy;
  DeepCopyTo(from, copy);
  return copy;
}
