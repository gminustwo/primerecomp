#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureProneBehavior final : SGOComponentProperties {
  float x8_;
  float xc_;
  bool x10_;
  bool x11_;

  SLdrCreatureProneBehavior();
  SLdrCreatureProneBehavior(SLdrCreatureProneBehavior&& other) = default;
  ~SLdrCreatureProneBehavior() override;
  SLdrCreatureProneBehavior& operator=(SLdrCreatureProneBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureProneBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureProneBehavior& from, SLdrCreatureProneBehavior& to);
  static SLdrCreatureProneBehavior MakeCopy(const SLdrCreatureProneBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureProneBehavior, 0x18);
