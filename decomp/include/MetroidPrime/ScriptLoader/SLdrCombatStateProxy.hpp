#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICombatStateCondition.hpp"

struct SLdrCombatStateProxy final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICombatStateCondition > > x8_;

  SLdrCombatStateProxy();
  SLdrCombatStateProxy(SLdrCombatStateProxy&& other) = default;
  ~SLdrCombatStateProxy() override;
  SLdrCombatStateProxy& operator=(SLdrCombatStateProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCombatStateProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatStateProxy& from, SLdrCombatStateProxy& to);
  static SLdrCombatStateProxy MakeCopy(const SLdrCombatStateProxy& from);
};
CHECK_SIZEOF(SLdrCombatStateProxy, 0x30);
