#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimeDilationData.hpp"

struct SLdrTimeDilation final : SGOComponentProperties {
  SLdrTimeDilationData mTimeDilationData;
  bool x18_;

  SLdrTimeDilation();
  SLdrTimeDilation(SLdrTimeDilation&& other) = default;
  ~SLdrTimeDilation() override;
  SLdrTimeDilation& operator=(SLdrTimeDilation&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimeDilation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimeDilation& from, SLdrTimeDilation& to);
  static SLdrTimeDilation MakeCopy(const SLdrTimeDilation& from);
};
CHECK_SIZEOF(SLdrTimeDilation, 0x20);
