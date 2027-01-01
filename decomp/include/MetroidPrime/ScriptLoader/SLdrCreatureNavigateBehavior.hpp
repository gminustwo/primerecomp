#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureNavigationLogic.hpp"

struct SLdrCreatureNavigateBehavior final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureNavigationLogic > > x8_;
  float x30_;
  float x34_;
  float x38_;
  float x3c_;
  bool x40_;
  bool x41_;
  bool x42_;
  bool x43_;

  SLdrCreatureNavigateBehavior();
  SLdrCreatureNavigateBehavior(SLdrCreatureNavigateBehavior&& other) = default;
  ~SLdrCreatureNavigateBehavior() override;
  SLdrCreatureNavigateBehavior& operator=(SLdrCreatureNavigateBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureNavigateBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureNavigateBehavior& from, SLdrCreatureNavigateBehavior& to);
  static SLdrCreatureNavigateBehavior MakeCopy(const SLdrCreatureNavigateBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureNavigateBehavior, 0x48);
