#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergenceTuner.hpp"

struct SLdrConvergence final {
  rstl::rc_ptr< STypedefInterfaceProperties > mData;
  SLdrConvergenceTuner mConvergenceTuner;

  SLdrConvergence();
  SLdrConvergence(SLdrConvergence&& other) = default;
  ~SLdrConvergence();
  SLdrConvergence& operator=(SLdrConvergence&& other) = default;

  static void Load(SLdrConvergence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrConvergence& from, SLdrConvergence& to);
  static SLdrConvergence MakeCopy(const SLdrConvergence& from);
};
CHECK_SIZEOF(SLdrConvergence, 0x30);
