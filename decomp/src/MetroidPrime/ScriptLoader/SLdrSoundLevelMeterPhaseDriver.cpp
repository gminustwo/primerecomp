// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSoundLevelMeterPhaseDriver.hpp"

SLdrSoundLevelMeterPhaseDriver::SLdrSoundLevelMeterPhaseDriver()
: x48_(-96)
, x4c_(0.0f)
, x50_(0.0f)
, x54_(0.0f)
, x58_(0.0f)
, x5c_(false) {}

SLdrSoundLevelMeterPhaseDriver::~SLdrSoundLevelMeterPhaseDriver() {}

void SLdrSoundLevelMeterPhaseDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSoundLevelMeterPhaseDriver::Load(SLdrSoundLevelMeterPhaseDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdc4d1f16:
      SLdrAudioBusSelectionSettings::Load(to.mAudioBusSelectionSettings, in, context);
      break;
    case 0x2276a0f6:
      to.x48_ = in.ReadInt32();
      break;
    case 0xd2224466:
      to.x4c_ = in.ReadReal32();
      break;
    case 0x1bf02353:
      to.x50_ = in.ReadReal32();
      break;
    case 0xaf2c5db9:
      to.x54_ = in.ReadReal32();
      break;
    case 0x6eabec97:
      to.x58_ = in.ReadReal32();
      break;
    case 0x7162e8be:
      to.x5c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSoundLevelMeterPhaseDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdc4d1f16:
      size += SLdrAudioBusSelectionSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSoundLevelMeterPhaseDriver::DeepCopyTo(const SLdrSoundLevelMeterPhaseDriver& from, SLdrSoundLevelMeterPhaseDriver& to) {
  SLdrAudioBusSelectionSettings::DeepCopyTo(from.mAudioBusSelectionSettings, to.mAudioBusSelectionSettings);
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
}

SLdrSoundLevelMeterPhaseDriver SLdrSoundLevelMeterPhaseDriver::MakeCopy(const SLdrSoundLevelMeterPhaseDriver& from) {
  SLdrSoundLevelMeterPhaseDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSoundLevelMeterPhaseDriver);
