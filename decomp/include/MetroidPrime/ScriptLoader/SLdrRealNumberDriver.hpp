#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealNumberDriver final : SGOComponentProperties {
  CMayaSpline mSpline;
  bool x40_;
  bool x41_;
  bool x42_;

  SLdrRealNumberDriver();
  SLdrRealNumberDriver(SLdrRealNumberDriver&& other) = default;
  ~SLdrRealNumberDriver() override;
  SLdrRealNumberDriver& operator=(SLdrRealNumberDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRealNumberDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealNumberDriver& from, SLdrRealNumberDriver& to);
  static SLdrRealNumberDriver MakeCopy(const SLdrRealNumberDriver& from);
};
CHECK_SIZEOF(SLdrRealNumberDriver, 0x48);
