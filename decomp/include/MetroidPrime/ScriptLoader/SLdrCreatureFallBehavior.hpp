#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureFallBehavior final : SGOComponentProperties {
  float mLiquidDrag;
  float xc_;
  float x10_;
  bool x14_;
  bool x15_;

  SLdrCreatureFallBehavior();
  SLdrCreatureFallBehavior(SLdrCreatureFallBehavior&& other) = default;
  ~SLdrCreatureFallBehavior() override;
  SLdrCreatureFallBehavior& operator=(SLdrCreatureFallBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureFallBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureFallBehavior& from, SLdrCreatureFallBehavior& to);
  static SLdrCreatureFallBehavior MakeCopy(const SLdrCreatureFallBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureFallBehavior, 0x18);
