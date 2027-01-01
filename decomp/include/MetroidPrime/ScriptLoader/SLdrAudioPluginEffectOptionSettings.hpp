#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAcousticEffectBounds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectActivationSettings.hpp"

struct SLdrAudioPluginEffectOptionSettings final {
  SLdrAudioPluginEffectActivationSettings mAudioPluginEffectActivationSettings;
  SLdrAcousticEffectBounds mAcousticEffectBounds;

  SLdrAudioPluginEffectOptionSettings();
  SLdrAudioPluginEffectOptionSettings(SLdrAudioPluginEffectOptionSettings&& other) = default;
  ~SLdrAudioPluginEffectOptionSettings();
  SLdrAudioPluginEffectOptionSettings& operator=(SLdrAudioPluginEffectOptionSettings&& other) = default;

  static void Load(SLdrAudioPluginEffectOptionSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioPluginEffectOptionSettings& from, SLdrAudioPluginEffectOptionSettings& to);
  static SLdrAudioPluginEffectOptionSettings MakeCopy(const SLdrAudioPluginEffectOptionSettings& from);
};
CHECK_SIZEOF(SLdrAudioPluginEffectOptionSettings, 0x50);
