#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseLooper final : SGOComponentProperties {
  TSLdrVector< CDataEnumValue > x8_;
  uint x30_;
  float x34_;
  float x38_;

  SLdrPhaseLooper();
  SLdrPhaseLooper(SLdrPhaseLooper&& other) = default;
  ~SLdrPhaseLooper() override;
  SLdrPhaseLooper& operator=(SLdrPhaseLooper&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhaseLooper& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseLooper& from, SLdrPhaseLooper& to);
  static SLdrPhaseLooper MakeCopy(const SLdrPhaseLooper& from);
};
CHECK_SIZEOF(SLdrPhaseLooper, 0x40);
