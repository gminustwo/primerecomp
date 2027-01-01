// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrImpulseDriverSoundData.hpp"

SLdrImpulseDriverSoundData::SLdrImpulseDriverSoundData()
: x0_(0)
, x4_(0.5f) {}

SLdrImpulseDriverSoundData::~SLdrImpulseDriverSoundData() {}

void SLdrImpulseDriverSoundData::Load(SLdrImpulseDriverSoundData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x438e6319:
      to.x0_ = in.ReadUint32();
      break;
    case 0x26121e34:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrImpulseDriverSoundData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrImpulseDriverSoundData::DeepCopyTo(const SLdrImpulseDriverSoundData& from, SLdrImpulseDriverSoundData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrImpulseDriverSoundData SLdrImpulseDriverSoundData::MakeCopy(const SLdrImpulseDriverSoundData& from) {
  SLdrImpulseDriverSoundData copy;
  DeepCopyTo(from, copy);
  return copy;
}
