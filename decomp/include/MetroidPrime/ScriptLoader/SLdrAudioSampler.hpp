#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioSampleBankData.hpp"

struct SLdrAudioSampler final : SGOComponentProperties {
  TSLdrVector< SLdrAudioSampleBankData > x8_;
  ELdrAudioSamplerPositionSource mAudioSamplerPositionSource;
  uint x34_;
  int x38_;
  int x3c_;
  int x40_;
  float x44_;
  uint x48_;
  bool x4c_;
  bool x4d_;

  SLdrAudioSampler();
  SLdrAudioSampler(SLdrAudioSampler&& other) = default;
  ~SLdrAudioSampler() override;
  SLdrAudioSampler& operator=(SLdrAudioSampler&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioSampler& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioSampler& from, SLdrAudioSampler& to);
  static SLdrAudioSampler MakeCopy(const SLdrAudioSampler& from);
};
CHECK_SIZEOF(SLdrAudioSampler, 0x50);
