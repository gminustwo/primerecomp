#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusSelectionSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectOptionSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectVolumeSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChannelContributionModifiers.hpp"

struct SLdrAudioPluginEffect final : SGOComponentProperties {
  SLdrAudioPluginEffectOptionSettings mAudioPluginEffectOptionSettings;
  SLdrAudioPluginEffectVolumeSettings mAudioPluginEffectVolumeSettings;
  SLdrAudioBusSelectionSettings mAudioBusSelectionSettings;
  TSLdrVector< SLdrAudioPluginEffectSettings > xa8_;
  SLdrChannelContributionModifiers mChannelContributionModifiers;
  ELdrEffectProcessor mEffectProcessor;

  SLdrAudioPluginEffect();
  SLdrAudioPluginEffect(SLdrAudioPluginEffect&& other) = default;
  ~SLdrAudioPluginEffect() override;
  SLdrAudioPluginEffect& operator=(SLdrAudioPluginEffect&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioPluginEffect& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioPluginEffect& from, SLdrAudioPluginEffect& to);
  static SLdrAudioPluginEffect MakeCopy(const SLdrAudioPluginEffect& from);
};
CHECK_SIZEOF(SLdrAudioPluginEffect, 0xe8);
