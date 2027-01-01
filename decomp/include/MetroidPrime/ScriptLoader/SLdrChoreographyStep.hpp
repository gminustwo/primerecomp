#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrChoreographyStep final {
  int x0_;
  ELdrChoreographyColor mChoreographyColor;

  SLdrChoreographyStep();
  SLdrChoreographyStep(SLdrChoreographyStep&& other) = default;
  ~SLdrChoreographyStep();
  SLdrChoreographyStep& operator=(SLdrChoreographyStep&& other) = default;

  static void Load(SLdrChoreographyStep& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChoreographyStep& from, SLdrChoreographyStep& to);
  static SLdrChoreographyStep MakeCopy(const SLdrChoreographyStep& from);
};
CHECK_SIZEOF(SLdrChoreographyStep, 0x8);
