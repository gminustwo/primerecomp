#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCheckpoint final : SGOComponentProperties {
  TSLdrVector< CGuid > x8_;
  uint x30_;
  float x34_;
  bool x38_;
  bool x39_;
  bool x3a_;

  SLdrCheckpoint();
  SLdrCheckpoint(SLdrCheckpoint&& other) = default;
  ~SLdrCheckpoint() override;
  SLdrCheckpoint& operator=(SLdrCheckpoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCheckpoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCheckpoint& from, SLdrCheckpoint& to);
  static SLdrCheckpoint MakeCopy(const SLdrCheckpoint& from);
};
CHECK_SIZEOF(SLdrCheckpoint, 0x40);
