#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioCrossfadeSettings.hpp"

struct SLdrAudioPluginEffectCrossfadePhaseResponder final : SGOComponentProperties {
  SLdrAudioCrossfadeSettings x8_;
  SLdrAudioCrossfadeSettings x48_;
  SLdrAudioCrossfadeSettings x88_;
  bool xc8_;
  bool xc9_;
  bool xca_;

  SLdrAudioPluginEffectCrossfadePhaseResponder();
  SLdrAudioPluginEffectCrossfadePhaseResponder(SLdrAudioPluginEffectCrossfadePhaseResponder&& other) = default;
  ~SLdrAudioPluginEffectCrossfadePhaseResponder() override;
  SLdrAudioPluginEffectCrossfadePhaseResponder& operator=(SLdrAudioPluginEffectCrossfadePhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioPluginEffectCrossfadePhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioPluginEffectCrossfadePhaseResponder& from, SLdrAudioPluginEffectCrossfadePhaseResponder& to);
  static SLdrAudioPluginEffectCrossfadePhaseResponder MakeCopy(const SLdrAudioPluginEffectCrossfadePhaseResponder& from);
};
CHECK_SIZEOF(SLdrAudioPluginEffectCrossfadePhaseResponder, 0xd0);
