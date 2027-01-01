// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLimiterSettings.hpp"

SLdrLimiterSettings::SLdrLimiterSettings()
: x0_(15.0f)
, x4_(15.0f)
, x8_(0.0f) {}

SLdrLimiterSettings::~SLdrLimiterSettings() {}

void SLdrLimiterSettings::Load(SLdrLimiterSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4628ff85:
      to.x0_ = in.ReadReal32();
      break;
    case 0x307fe6bb:
      to.x4_ = in.ReadReal32();
      break;
    case 0x07c856e6:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLimiterSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLimiterSettings::DeepCopyTo(const SLdrLimiterSettings& from, SLdrLimiterSettings& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrLimiterSettings SLdrLimiterSettings::MakeCopy(const SLdrLimiterSettings& from) {
  SLdrLimiterSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
