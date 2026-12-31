// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusSelectionSettings.hpp"

SLdrAudioBusSelectionSettings::SLdrAudioBusSelectionSettings()
: x0_(CObjectId::Invalid())
, mAudioBusSettingsApplyMode(ELdrAudioBusSettingsApplyMode(0))
, x3c_(false) {}

SLdrAudioBusSelectionSettings::~SLdrAudioBusSelectionSettings() {}

void SLdrAudioBusSelectionSettings::Load(SLdrAudioBusSelectionSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xea8babfc:
      to.x0_ = CObjectId(in);
      break;
    case 0xc3517901:
      NScriptLoader::LoadValues(to.x10_, in, context);
      break;
    case 0xac014391:
      to.mAudioBusSettingsApplyMode = LdrToEnum_AudioBusSettingsApplyMode(in);
      break;
    case 0x4ef4a927:
      to.x3c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusSelectionSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc3517901:
      NScriptLoader::AddValuesSize< uchar >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioBusSelectionSettings::DeepCopyTo(const SLdrAudioBusSelectionSettings& from, SLdrAudioBusSelectionSettings& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.mAudioBusSettingsApplyMode = from.mAudioBusSettingsApplyMode;
  to.x3c_ = from.x3c_;
}

SLdrAudioBusSelectionSettings SLdrAudioBusSelectionSettings::MakeCopy(const SLdrAudioBusSelectionSettings& from) {
  SLdrAudioBusSelectionSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
