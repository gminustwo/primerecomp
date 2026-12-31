#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioPluginEffectActivationSettings final {
  float x0_;
  float x4_;
  bool x8_;
  bool x9_;

  SLdrAudioPluginEffectActivationSettings();
  SLdrAudioPluginEffectActivationSettings(SLdrAudioPluginEffectActivationSettings&& other) = default;
  ~SLdrAudioPluginEffectActivationSettings();
  SLdrAudioPluginEffectActivationSettings& operator=(SLdrAudioPluginEffectActivationSettings&& other) = default;

  static void Load(SLdrAudioPluginEffectActivationSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioPluginEffectActivationSettings& from, SLdrAudioPluginEffectActivationSettings& to);
  static SLdrAudioPluginEffectActivationSettings MakeCopy(const SLdrAudioPluginEffectActivationSettings& from);
};
CHECK_SIZEOF(SLdrAudioPluginEffectActivationSettings, 0xc);
