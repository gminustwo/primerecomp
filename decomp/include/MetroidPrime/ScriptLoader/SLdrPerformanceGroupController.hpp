#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPerformanceGroupController final : SGOComponentProperties {
  TSLdrVector< CGuid > x8_;

  SLdrPerformanceGroupController();
  SLdrPerformanceGroupController(SLdrPerformanceGroupController&& other) = default;
  ~SLdrPerformanceGroupController() override;
  SLdrPerformanceGroupController& operator=(SLdrPerformanceGroupController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPerformanceGroupController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPerformanceGroupController& from, SLdrPerformanceGroupController& to);
  static SLdrPerformanceGroupController MakeCopy(const SLdrPerformanceGroupController& from);
};
CHECK_SIZEOF(SLdrPerformanceGroupController, 0x30);
