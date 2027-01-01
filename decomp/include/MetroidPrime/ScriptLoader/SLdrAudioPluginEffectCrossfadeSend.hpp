#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioCrossfadeSettings.hpp"

struct SLdrAudioPluginEffectCrossfadeSend final : SGOComponentProperties {
  SLdrAudioCrossfadeSettings mAudioCrossfadeSettings;
  bool x48_;

  SLdrAudioPluginEffectCrossfadeSend();
  SLdrAudioPluginEffectCrossfadeSend(SLdrAudioPluginEffectCrossfadeSend&& other) = default;
  ~SLdrAudioPluginEffectCrossfadeSend() override;
  SLdrAudioPluginEffectCrossfadeSend& operator=(SLdrAudioPluginEffectCrossfadeSend&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioPluginEffectCrossfadeSend& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioPluginEffectCrossfadeSend& from, SLdrAudioPluginEffectCrossfadeSend& to);
  static SLdrAudioPluginEffectCrossfadeSend MakeCopy(const SLdrAudioPluginEffectCrossfadeSend& from);
};
CHECK_SIZEOF(SLdrAudioPluginEffectCrossfadeSend, 0x50);
