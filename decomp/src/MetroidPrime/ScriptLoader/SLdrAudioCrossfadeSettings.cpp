// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioCrossfadeSettings.hpp"

SLdrAudioCrossfadeSettings::SLdrAudioCrossfadeSettings()
: mAudioCrossfadeMode(ELdrAudioCrossfadeMode(1)) {}

SLdrAudioCrossfadeSettings::~SLdrAudioCrossfadeSettings() {}

void SLdrAudioCrossfadeSettings::Load(SLdrAudioCrossfadeSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x37349deb:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x335a43b5:
      to.mAudioCrossfadeMode = LdrToEnum_AudioCrossfadeMode(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioCrossfadeSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x37349deb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioCrossfadeSettings::DeepCopyTo(const SLdrAudioCrossfadeSettings& from, SLdrAudioCrossfadeSettings& to) {
  to.mSpline = from.mSpline;
  to.mAudioCrossfadeMode = from.mAudioCrossfadeMode;
}

SLdrAudioCrossfadeSettings SLdrAudioCrossfadeSettings::MakeCopy(const SLdrAudioCrossfadeSettings& from) {
  SLdrAudioCrossfadeSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
