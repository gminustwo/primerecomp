// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSoundLevelMeterSettings.hpp"

SLdrSoundLevelMeterSettings::SLdrSoundLevelMeterSettings()
: mMeterMode(ELdrMeterMode(0)) {}

SLdrSoundLevelMeterSettings::~SLdrSoundLevelMeterSettings() {}

void SLdrSoundLevelMeterSettings::Load(SLdrSoundLevelMeterSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4cbc258e:
      to.mMeterMode = LdrToEnum_MeterMode(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSoundLevelMeterSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSoundLevelMeterSettings::DeepCopyTo(const SLdrSoundLevelMeterSettings& from, SLdrSoundLevelMeterSettings& to) {
  to.mMeterMode = from.mMeterMode;
}

SLdrSoundLevelMeterSettings SLdrSoundLevelMeterSettings::MakeCopy(const SLdrSoundLevelMeterSettings& from) {
  SLdrSoundLevelMeterSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
