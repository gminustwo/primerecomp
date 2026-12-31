#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBossMeterState final : SGOComponentProperties {
  rstl::string x8_;

  SLdrBossMeterState();
  SLdrBossMeterState(SLdrBossMeterState&& other) = default;
  ~SLdrBossMeterState() override;
  SLdrBossMeterState& operator=(SLdrBossMeterState&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBossMeterState& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBossMeterState& from, SLdrBossMeterState& to);
  static SLdrBossMeterState MakeCopy(const SLdrBossMeterState& from);
};
CHECK_SIZEOF(SLdrBossMeterState, 0x20);
