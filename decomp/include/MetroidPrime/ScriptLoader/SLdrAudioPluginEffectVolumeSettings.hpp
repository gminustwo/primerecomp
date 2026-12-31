#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioPluginEffectVolumeSettings final {
  uint x0_;
  uint x4_;
  float x8_;

  SLdrAudioPluginEffectVolumeSettings();
  SLdrAudioPluginEffectVolumeSettings(SLdrAudioPluginEffectVolumeSettings&& other) = default;
  ~SLdrAudioPluginEffectVolumeSettings();
  SLdrAudioPluginEffectVolumeSettings& operator=(SLdrAudioPluginEffectVolumeSettings&& other) = default;

  static void Load(SLdrAudioPluginEffectVolumeSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioPluginEffectVolumeSettings& from, SLdrAudioPluginEffectVolumeSettings& to);
  static SLdrAudioPluginEffectVolumeSettings MakeCopy(const SLdrAudioPluginEffectVolumeSettings& from);
};
CHECK_SIZEOF(SLdrAudioPluginEffectVolumeSettings, 0xc);
