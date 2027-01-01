#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrToneSelectorMIDI final : SGOComponentProperties {
  uint x8_;
  uint xc_;
  ELdrAudioSamplerPositionSource mAudioSamplerPositionSource;
  float x14_;

  SLdrToneSelectorMIDI();
  SLdrToneSelectorMIDI(SLdrToneSelectorMIDI&& other) = default;
  ~SLdrToneSelectorMIDI() override;
  SLdrToneSelectorMIDI& operator=(SLdrToneSelectorMIDI&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrToneSelectorMIDI& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrToneSelectorMIDI& from, SLdrToneSelectorMIDI& to);
  static SLdrToneSelectorMIDI MakeCopy(const SLdrToneSelectorMIDI& from);
};
CHECK_SIZEOF(SLdrToneSelectorMIDI, 0x18);
