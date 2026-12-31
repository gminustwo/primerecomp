// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectVolumeSettings.hpp"

SLdrAudioPluginEffectVolumeSettings::SLdrAudioPluginEffectVolumeSettings()
: x0_(0)
, x4_(0)
, x8_(0.0f) {}

SLdrAudioPluginEffectVolumeSettings::~SLdrAudioPluginEffectVolumeSettings() {}

void SLdrAudioPluginEffectVolumeSettings::Load(SLdrAudioPluginEffectVolumeSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc0c39ced:
      to.x0_ = in.ReadUint32();
      break;
    case 0xa7db4078:
      to.x4_ = in.ReadUint32();
      break;
    case 0xe69047f9:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioPluginEffectVolumeSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioPluginEffectVolumeSettings::DeepCopyTo(const SLdrAudioPluginEffectVolumeSettings& from, SLdrAudioPluginEffectVolumeSettings& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrAudioPluginEffectVolumeSettings SLdrAudioPluginEffectVolumeSettings::MakeCopy(const SLdrAudioPluginEffectVolumeSettings& from) {
  SLdrAudioPluginEffectVolumeSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
