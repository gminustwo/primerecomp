#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimer final : SGOComponentProperties {
  float x8_;
  float xc_;
  bool x10_;
  bool x11_;
  bool x12_;

  SLdrTimer();
  SLdrTimer(SLdrTimer&& other) = default;
  ~SLdrTimer() override;
  SLdrTimer& operator=(SLdrTimer&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimer& from, SLdrTimer& to);
  static SLdrTimer MakeCopy(const SLdrTimer& from);
};
CHECK_SIZEOF(SLdrTimer, 0x18);
