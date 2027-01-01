// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"

SLdrExplosionData::SLdrExplosionData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x30_(false)
, x31_(false)
, x32_(false)
, x33_(false)
, x34_(false)
, x35_(true) {}

SLdrExplosionData::~SLdrExplosionData() {}

void SLdrExplosionData::Load(SLdrExplosionData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbf7da848:
      to.x0_ = CObjectId(in);
      break;
    case 0x91ae3a03:
      to.x10_ = CObjectId(in);
      break;
    case 0x543b17ab:
      to.x20_ = CColor4f(in);
      break;
    case 0x39a81334:
      to.x30_ = in.ReadBool();
      break;
    case 0x8a5b3e91:
      to.x31_ = in.ReadBool();
      break;
    case 0xf4df8009:
      to.x32_ = in.ReadBool();
      break;
    case 0x5c91ac83:
      to.x33_ = in.ReadBool();
      break;
    case 0xaeb6d8c3:
      to.x34_ = in.ReadBool();
      break;
    case 0x3700367b:
      to.x35_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrExplosionData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrExplosionData::DeepCopyTo(const SLdrExplosionData& from, SLdrExplosionData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
  to.x33_ = from.x33_;
  to.x34_ = from.x34_;
  to.x35_ = from.x35_;
}

SLdrExplosionData SLdrExplosionData::MakeCopy(const SLdrExplosionData& from) {
  SLdrExplosionData copy;
  DeepCopyTo(from, copy);
  return copy;
}
