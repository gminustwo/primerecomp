#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPerformanceHint final : SGOComponentProperties {
  ELdrDynamicResolutionMode mDynamicResolutionMode;
  float xc_;
  float x10_;
  float x14_;
  ELdrDynamicResolutionTransition mDynamicResolutionTransition;
  float x1c_;
  float x20_;
  int x24_;
  bool x28_;

  SLdrPerformanceHint();
  SLdrPerformanceHint(SLdrPerformanceHint&& other) = default;
  ~SLdrPerformanceHint() override;
  SLdrPerformanceHint& operator=(SLdrPerformanceHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPerformanceHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPerformanceHint& from, SLdrPerformanceHint& to);
  static SLdrPerformanceHint MakeCopy(const SLdrPerformanceHint& from);
};
CHECK_SIZEOF(SLdrPerformanceHint, 0x30);
