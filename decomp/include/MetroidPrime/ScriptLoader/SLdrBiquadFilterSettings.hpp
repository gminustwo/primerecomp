#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBiquadFilterSettings final {
  rstl::string x0_;
  uint x18_;

  SLdrBiquadFilterSettings();
  SLdrBiquadFilterSettings(SLdrBiquadFilterSettings&& other) = default;
  ~SLdrBiquadFilterSettings();
  SLdrBiquadFilterSettings& operator=(SLdrBiquadFilterSettings&& other) = default;

  static void Load(SLdrBiquadFilterSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBiquadFilterSettings& from, SLdrBiquadFilterSettings& to);
  static SLdrBiquadFilterSettings MakeCopy(const SLdrBiquadFilterSettings& from);
};
CHECK_SIZEOF(SLdrBiquadFilterSettings, 0x20);
