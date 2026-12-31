#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioEffectSettings final {
  rstl::string x0_;
  rstl::string x18_;
  int x30_;
  float x34_;
  float x38_;

  SLdrAudioEffectSettings();
  SLdrAudioEffectSettings(SLdrAudioEffectSettings&& other) = default;
  ~SLdrAudioEffectSettings();
  SLdrAudioEffectSettings& operator=(SLdrAudioEffectSettings&& other) = default;

  static void Load(SLdrAudioEffectSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioEffectSettings& from, SLdrAudioEffectSettings& to);
  static SLdrAudioEffectSettings MakeCopy(const SLdrAudioEffectSettings& from);
};
CHECK_SIZEOF(SLdrAudioEffectSettings, 0x40);
