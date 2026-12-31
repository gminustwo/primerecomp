#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureAttackPathBehavior final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  float x18_;
  ELdrLocomotionAnimation mLocomotionAnimation;
  bool x20_;
  bool x21_;

  SLdrCreatureAttackPathBehavior();
  SLdrCreatureAttackPathBehavior(SLdrCreatureAttackPathBehavior&& other) = default;
  ~SLdrCreatureAttackPathBehavior() override;
  SLdrCreatureAttackPathBehavior& operator=(SLdrCreatureAttackPathBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureAttackPathBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureAttackPathBehavior& from, SLdrCreatureAttackPathBehavior& to);
  static SLdrCreatureAttackPathBehavior MakeCopy(const SLdrCreatureAttackPathBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureAttackPathBehavior, 0x28);
