#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedJumpData final : SGOComponentProperties {
  CDataEnumValue x8_;
  uint xc_;
  float x10_;
  float x14_;

  SLdrScriptedJumpData();
  SLdrScriptedJumpData(SLdrScriptedJumpData&& other) = default;
  ~SLdrScriptedJumpData() override;
  SLdrScriptedJumpData& operator=(SLdrScriptedJumpData&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScriptedJumpData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedJumpData& from, SLdrScriptedJumpData& to);
  static SLdrScriptedJumpData MakeCopy(const SLdrScriptedJumpData& from);
};
CHECK_SIZEOF(SLdrScriptedJumpData, 0x18);
