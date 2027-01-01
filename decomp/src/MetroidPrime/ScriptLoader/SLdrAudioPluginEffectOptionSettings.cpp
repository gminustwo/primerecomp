// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectOptionSettings.hpp"

SLdrAudioPluginEffectOptionSettings::SLdrAudioPluginEffectOptionSettings() {}

SLdrAudioPluginEffectOptionSettings::~SLdrAudioPluginEffectOptionSettings() {}

void SLdrAudioPluginEffectOptionSettings::Load(SLdrAudioPluginEffectOptionSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6b87ec24:
      SLdrAudioPluginEffectActivationSettings::Load(to.mAudioPluginEffectActivationSettings, in, context);
      break;
    case 0x002d7198:
      SLdrAcousticEffectBounds::Load(to.mAcousticEffectBounds, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioPluginEffectOptionSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6b87ec24:
      size += SLdrAudioPluginEffectActivationSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x002d7198:
      size += SLdrAcousticEffectBounds::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioPluginEffectOptionSettings::DeepCopyTo(const SLdrAudioPluginEffectOptionSettings& from, SLdrAudioPluginEffectOptionSettings& to) {
  SLdrAudioPluginEffectActivationSettings::DeepCopyTo(from.mAudioPluginEffectActivationSettings, to.mAudioPluginEffectActivationSettings);
  SLdrAcousticEffectBounds::DeepCopyTo(from.mAcousticEffectBounds, to.mAcousticEffectBounds);
}

SLdrAudioPluginEffectOptionSettings SLdrAudioPluginEffectOptionSettings::MakeCopy(const SLdrAudioPluginEffectOptionSettings& from) {
  SLdrAudioPluginEffectOptionSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
