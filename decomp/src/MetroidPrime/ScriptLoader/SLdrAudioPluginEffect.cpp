// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffect.hpp"

SLdrAudioPluginEffect::SLdrAudioPluginEffect()
: mEffectProcessor(ELdrEffectProcessor(0)) {}

SLdrAudioPluginEffect::~SLdrAudioPluginEffect() {}

void SLdrAudioPluginEffect::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioPluginEffect::Load(SLdrAudioPluginEffect& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77fb9701:
      SLdrAudioPluginEffectOptionSettings::Load(to.mAudioPluginEffectOptionSettings, in, context);
      break;
    case 0x7d2e9dcb:
      SLdrAudioPluginEffectVolumeSettings::Load(to.mAudioPluginEffectVolumeSettings, in, context);
      break;
    case 0x6326b06f:
      SLdrAudioBusSelectionSettings::Load(to.mAudioBusSelectionSettings, in, context);
      break;
    case 0x6b059f30:
      NScriptLoader::LoadStructures(to.xa8_, in, context);
      break;
    case 0x2e2d1fe9:
      SLdrChannelContributionModifiers::Load(to.mChannelContributionModifiers, in, context);
      break;
    case 0x1d2a42d2:
      to.mEffectProcessor = LdrToEnum_EffectProcessor(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioPluginEffect::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77fb9701:
      size += SLdrAudioPluginEffectOptionSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x7d2e9dcb:
      size += SLdrAudioPluginEffectVolumeSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x6326b06f:
      size += SLdrAudioBusSelectionSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x6b059f30:
      NScriptLoader::AddListSize< SLdrAudioPluginEffectSettings >(size, in);
      break;
    case 0x2e2d1fe9:
      size += SLdrChannelContributionModifiers::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioPluginEffect::DeepCopyTo(const SLdrAudioPluginEffect& from, SLdrAudioPluginEffect& to) {
  SLdrAudioPluginEffectOptionSettings::DeepCopyTo(from.mAudioPluginEffectOptionSettings, to.mAudioPluginEffectOptionSettings);
  SLdrAudioPluginEffectVolumeSettings::DeepCopyTo(from.mAudioPluginEffectVolumeSettings, to.mAudioPluginEffectVolumeSettings);
  SLdrAudioBusSelectionSettings::DeepCopyTo(from.mAudioBusSelectionSettings, to.mAudioBusSelectionSettings);
  NScriptLoader::DeepCopy(from.xa8_, to.xa8_);
  SLdrChannelContributionModifiers::DeepCopyTo(from.mChannelContributionModifiers, to.mChannelContributionModifiers);
  to.mEffectProcessor = from.mEffectProcessor;
}

SLdrAudioPluginEffect SLdrAudioPluginEffect::MakeCopy(const SLdrAudioPluginEffect& from) {
  SLdrAudioPluginEffect copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioPluginEffect);
