#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureTargetable final : SGOComponentProperties {
  SLdrCreatureTargetable();
  SLdrCreatureTargetable(SLdrCreatureTargetable&& other) = default;
  ~SLdrCreatureTargetable() override;
  SLdrCreatureTargetable& operator=(SLdrCreatureTargetable&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureTargetable& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureTargetable& from, SLdrCreatureTargetable& to);
  static SLdrCreatureTargetable MakeCopy(const SLdrCreatureTargetable& from);
};
CHECK_SIZEOF(SLdrCreatureTargetable, 0x8);
