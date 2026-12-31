// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSoundRoutingSettings.hpp"

SLdrSoundRoutingSettings::SLdrSoundRoutingSettings()
: mSoundRoutingMode(ELdrSoundRoutingMode(4))
, x4_(0.0f)
, x8_(0.0f)
, xc_(-96.0f) {}

SLdrSoundRoutingSettings::~SLdrSoundRoutingSettings() {}

void SLdrSoundRoutingSettings::Load(SLdrSoundRoutingSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7a0c1603:
      to.mSoundRoutingMode = LdrToEnum_SoundRoutingMode(in);
      break;
    case 0x323b47fe:
      to.x4_ = in.ReadReal32();
      break;
    case 0x1287d8fe:
      to.x8_ = in.ReadReal32();
      break;
    case 0x3775b17c:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSoundRoutingSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSoundRoutingSettings::DeepCopyTo(const SLdrSoundRoutingSettings& from, SLdrSoundRoutingSettings& to) {
  to.mSoundRoutingMode = from.mSoundRoutingMode;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrSoundRoutingSettings SLdrSoundRoutingSettings::MakeCopy(const SLdrSoundRoutingSettings& from) {
  SLdrSoundRoutingSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
