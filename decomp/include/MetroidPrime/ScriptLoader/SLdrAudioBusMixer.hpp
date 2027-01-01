#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusIdSettingsPair.hpp"

struct SLdrAudioBusMixer final : SGOComponentProperties {
  TSLdrVector< SLdrAudioBusIdSettingsPair > x8_;
  float x30_;
  float x34_;
  bool x38_;

  SLdrAudioBusMixer();
  SLdrAudioBusMixer(SLdrAudioBusMixer&& other) = default;
  ~SLdrAudioBusMixer() override;
  SLdrAudioBusMixer& operator=(SLdrAudioBusMixer&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioBusMixer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusMixer& from, SLdrAudioBusMixer& to);
  static SLdrAudioBusMixer MakeCopy(const SLdrAudioBusMixer& from);
};
CHECK_SIZEOF(SLdrAudioBusMixer, 0x40);
