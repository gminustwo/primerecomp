#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

struct SLdrCreatureRangedCombatBehavior final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x30_;
  float x40_;
  float x44_;
  float x48_;

  SLdrCreatureRangedCombatBehavior();
  SLdrCreatureRangedCombatBehavior(SLdrCreatureRangedCombatBehavior&& other) = default;
  ~SLdrCreatureRangedCombatBehavior() override;
  SLdrCreatureRangedCombatBehavior& operator=(SLdrCreatureRangedCombatBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureRangedCombatBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureRangedCombatBehavior& from, SLdrCreatureRangedCombatBehavior& to);
  static SLdrCreatureRangedCombatBehavior MakeCopy(const SLdrCreatureRangedCombatBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureRangedCombatBehavior, 0x50);
