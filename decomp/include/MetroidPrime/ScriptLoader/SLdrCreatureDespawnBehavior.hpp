#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureDespawnBehavior final : SGOComponentProperties {
  bool x8_;
  bool x9_;

  SLdrCreatureDespawnBehavior();
  SLdrCreatureDespawnBehavior(SLdrCreatureDespawnBehavior&& other) = default;
  ~SLdrCreatureDespawnBehavior() override;
  SLdrCreatureDespawnBehavior& operator=(SLdrCreatureDespawnBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureDespawnBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureDespawnBehavior& from, SLdrCreatureDespawnBehavior& to);
  static SLdrCreatureDespawnBehavior MakeCopy(const SLdrCreatureDespawnBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureDespawnBehavior, 0x10);
