#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAIPostScoringCriterion.hpp"

struct SLdrCreatureWanderBehavior final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIAIPostScoringCriterion > > x8_;
  float x30_;
  ELdrLocomotionAnimation mLocomotionAnimation;
  float x38_;
  float x3c_;
  bool x40_;
  bool x41_;
  bool x42_;

  SLdrCreatureWanderBehavior();
  SLdrCreatureWanderBehavior(SLdrCreatureWanderBehavior&& other) = default;
  ~SLdrCreatureWanderBehavior() override;
  SLdrCreatureWanderBehavior& operator=(SLdrCreatureWanderBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureWanderBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureWanderBehavior& from, SLdrCreatureWanderBehavior& to);
  static SLdrCreatureWanderBehavior MakeCopy(const SLdrCreatureWanderBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureWanderBehavior, 0x48);
