#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayProbabilityGameModeData final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  bool x28_;

  SLdrRelayProbabilityGameModeData();
  SLdrRelayProbabilityGameModeData(SLdrRelayProbabilityGameModeData&& other) = default;
  ~SLdrRelayProbabilityGameModeData();
  SLdrRelayProbabilityGameModeData& operator=(SLdrRelayProbabilityGameModeData&& other) = default;

  static void Load(SLdrRelayProbabilityGameModeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayProbabilityGameModeData& from, SLdrRelayProbabilityGameModeData& to);
  static SLdrRelayProbabilityGameModeData MakeCopy(const SLdrRelayProbabilityGameModeData& from);
};
CHECK_SIZEOF(SLdrRelayProbabilityGameModeData, 0x2c);
