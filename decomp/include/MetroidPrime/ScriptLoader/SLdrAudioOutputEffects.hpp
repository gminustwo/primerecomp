#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectSettings.hpp"

struct SLdrAudioOutputEffects final : SGOComponentProperties {
  TSLdrVector< SLdrAudioPluginEffectSettings > x8_;
  TSLdrVector< SLdrAudioPluginEffectSettings > x30_;
  TSLdrVector< SLdrAudioPluginEffectSettings > x58_;
  TSLdrVector< SLdrAudioPluginEffectSettings > x80_;

  SLdrAudioOutputEffects();
  SLdrAudioOutputEffects(SLdrAudioOutputEffects&& other) = default;
  ~SLdrAudioOutputEffects() override;
  SLdrAudioOutputEffects& operator=(SLdrAudioOutputEffects&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioOutputEffects& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioOutputEffects& from, SLdrAudioOutputEffects& to);
  static SLdrAudioOutputEffects MakeCopy(const SLdrAudioOutputEffects& from);
};
CHECK_SIZEOF(SLdrAudioOutputEffects, 0xa8);
