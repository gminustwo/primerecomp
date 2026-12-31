#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAutoExposureHintMP1 final : SGOComponentProperties {
  SLdrAutoExposureHintMP1();
  SLdrAutoExposureHintMP1(SLdrAutoExposureHintMP1&& other) = default;
  ~SLdrAutoExposureHintMP1() override;
  SLdrAutoExposureHintMP1& operator=(SLdrAutoExposureHintMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAutoExposureHintMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAutoExposureHintMP1& from, SLdrAutoExposureHintMP1& to);
  static SLdrAutoExposureHintMP1 MakeCopy(const SLdrAutoExposureHintMP1& from);
};
CHECK_SIZEOF(SLdrAutoExposureHintMP1, 0x8);
