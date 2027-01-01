#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriverSettings.hpp"

struct SLdrAudioBusPhaseResponder final : SGOComponentProperties {
  TSLdrVector< SLdrAudioBusDriverSettings > x8_;
  ELdrAudioPhaseSampleMode mAudioPhaseSampleMode;
  bool x34_;

  SLdrAudioBusPhaseResponder();
  SLdrAudioBusPhaseResponder(SLdrAudioBusPhaseResponder&& other) = default;
  ~SLdrAudioBusPhaseResponder() override;
  SLdrAudioBusPhaseResponder& operator=(SLdrAudioBusPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioBusPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusPhaseResponder& from, SLdrAudioBusPhaseResponder& to);
  static SLdrAudioBusPhaseResponder MakeCopy(const SLdrAudioBusPhaseResponder& from);
};
CHECK_SIZEOF(SLdrAudioBusPhaseResponder, 0x38);
