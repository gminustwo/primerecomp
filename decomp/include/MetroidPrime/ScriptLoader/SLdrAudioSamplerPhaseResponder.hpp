#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioSamplerPhaseResponder final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  float x78_;

  SLdrAudioSamplerPhaseResponder();
  SLdrAudioSamplerPhaseResponder(SLdrAudioSamplerPhaseResponder&& other) = default;
  ~SLdrAudioSamplerPhaseResponder() override;
  SLdrAudioSamplerPhaseResponder& operator=(SLdrAudioSamplerPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioSamplerPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioSamplerPhaseResponder& from, SLdrAudioSamplerPhaseResponder& to);
  static SLdrAudioSamplerPhaseResponder MakeCopy(const SLdrAudioSamplerPhaseResponder& from);
};
CHECK_SIZEOF(SLdrAudioSamplerPhaseResponder, 0x80);
