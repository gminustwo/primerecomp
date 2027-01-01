#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrConvergenceTuner final {
  rstl::string x0_;
  float x18_;
  bool x1c_;

  SLdrConvergenceTuner();
  SLdrConvergenceTuner(SLdrConvergenceTuner&& other) = default;
  ~SLdrConvergenceTuner();
  SLdrConvergenceTuner& operator=(SLdrConvergenceTuner&& other) = default;

  static void Load(SLdrConvergenceTuner& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrConvergenceTuner& from, SLdrConvergenceTuner& to);
  static SLdrConvergenceTuner MakeCopy(const SLdrConvergenceTuner& from);
};
CHECK_SIZEOF(SLdrConvergenceTuner, 0x20);
