#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreaturePatrolBehavior final : SGOComponentProperties {
  float x8_;
  ELdrLocomotionAnimation mLocomotionAnimation;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  bool x28_;
  bool x29_;
  bool x2a_;
  bool x2b_;
  bool x2c_;

  SLdrCreaturePatrolBehavior();
  SLdrCreaturePatrolBehavior(SLdrCreaturePatrolBehavior&& other) = default;
  ~SLdrCreaturePatrolBehavior() override;
  SLdrCreaturePatrolBehavior& operator=(SLdrCreaturePatrolBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreaturePatrolBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePatrolBehavior& from, SLdrCreaturePatrolBehavior& to);
  static SLdrCreaturePatrolBehavior MakeCopy(const SLdrCreaturePatrolBehavior& from);
};
CHECK_SIZEOF(SLdrCreaturePatrolBehavior, 0x30);
