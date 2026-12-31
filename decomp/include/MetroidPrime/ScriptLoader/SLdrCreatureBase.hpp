#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureBase final : SGOComponentProperties {
  SLdrCreatureBase();
  SLdrCreatureBase(SLdrCreatureBase&& other) = default;
  ~SLdrCreatureBase() override;
  SLdrCreatureBase& operator=(SLdrCreatureBase&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureBase& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureBase& from, SLdrCreatureBase& to);
  static SLdrCreatureBase MakeCopy(const SLdrCreatureBase& from);
};
CHECK_SIZEOF(SLdrCreatureBase, 0x8);
