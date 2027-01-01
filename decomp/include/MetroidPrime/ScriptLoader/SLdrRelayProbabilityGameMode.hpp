#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayProbabilityGameModeData.hpp"

struct SLdrRelayProbabilityGameMode final : SGOComponentProperties {
  SLdrRelayProbabilityGameModeData mRelayProbabilityGameModeData;

  SLdrRelayProbabilityGameMode();
  SLdrRelayProbabilityGameMode(SLdrRelayProbabilityGameMode&& other) = default;
  ~SLdrRelayProbabilityGameMode() override;
  SLdrRelayProbabilityGameMode& operator=(SLdrRelayProbabilityGameMode&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayProbabilityGameMode& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayProbabilityGameMode& from, SLdrRelayProbabilityGameMode& to);
  static SLdrRelayProbabilityGameMode MakeCopy(const SLdrRelayProbabilityGameMode& from);
};
CHECK_SIZEOF(SLdrRelayProbabilityGameMode, 0x38);
