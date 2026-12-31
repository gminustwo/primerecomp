#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPeriodicAdditiveAnimation final {
  rstl::string x0_;
  rstl::string x18_;
  uint x30_;
  float x34_;
  bool x38_;

  SLdrPeriodicAdditiveAnimation();
  SLdrPeriodicAdditiveAnimation(SLdrPeriodicAdditiveAnimation&& other) = default;
  ~SLdrPeriodicAdditiveAnimation();
  SLdrPeriodicAdditiveAnimation& operator=(SLdrPeriodicAdditiveAnimation&& other) = default;

  static void Load(SLdrPeriodicAdditiveAnimation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPeriodicAdditiveAnimation& from, SLdrPeriodicAdditiveAnimation& to);
  static SLdrPeriodicAdditiveAnimation MakeCopy(const SLdrPeriodicAdditiveAnimation& from);
};
CHECK_SIZEOF(SLdrPeriodicAdditiveAnimation, 0x40);
