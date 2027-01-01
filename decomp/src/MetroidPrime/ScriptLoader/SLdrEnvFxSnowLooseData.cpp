// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvFxSnowLooseData.hpp"

SLdrEnvFxSnowLooseData::SLdrEnvFxSnowLooseData()
: x0_(CObjectId::Invalid())
, x10_(-2.0f)
, x14_(-4.0f)
, x18_(0.2f)
, x1c_(52.0f)
, x20_(57.0f) {}

SLdrEnvFxSnowLooseData::~SLdrEnvFxSnowLooseData() {}

void SLdrEnvFxSnowLooseData::Load(SLdrEnvFxSnowLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3ae98363:
      to.x0_ = CObjectId(in);
      break;
    case 0x2be90553:
      to.x10_ = in.ReadReal32();
      break;
    case 0x69aca50d:
      to.x14_ = in.ReadReal32();
      break;
    case 0x0f10784c:
      to.x18_ = in.ReadReal32();
      break;
    case 0xd07fda94:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x11cf60c1:
      to.x20_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvFxSnowLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvFxSnowLooseData::DeepCopyTo(const SLdrEnvFxSnowLooseData& from, SLdrEnvFxSnowLooseData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
}

SLdrEnvFxSnowLooseData SLdrEnvFxSnowLooseData::MakeCopy(const SLdrEnvFxSnowLooseData& from) {
  SLdrEnvFxSnowLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
