#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

struct SLdrCreatureMeleeCombatBehavior final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x30_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > x40_;
  rstl::rc_ptr< STypedefInterfaceProperties > x68_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > x78_;
  rstl::rc_ptr< STypedefInterfaceProperties > xa0_;
  float xb0_;
  float xb4_;
  float xb8_;
  float xbc_;
  float xc0_;
  float xc4_;
  float xc8_;
  float xcc_;
  float xd0_;
  float xd4_;
  bool xd8_;
  bool xd9_;

  SLdrCreatureMeleeCombatBehavior();
  SLdrCreatureMeleeCombatBehavior(SLdrCreatureMeleeCombatBehavior&& other) = default;
  ~SLdrCreatureMeleeCombatBehavior() override;
  SLdrCreatureMeleeCombatBehavior& operator=(SLdrCreatureMeleeCombatBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureMeleeCombatBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureMeleeCombatBehavior& from, SLdrCreatureMeleeCombatBehavior& to);
  static SLdrCreatureMeleeCombatBehavior MakeCopy(const SLdrCreatureMeleeCombatBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureMeleeCombatBehavior, 0xe0);
