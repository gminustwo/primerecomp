#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWorldLightFaderMP1 final : SGOComponentProperties {
  float x8_;
  float xc_;

  SLdrWorldLightFaderMP1();
  SLdrWorldLightFaderMP1(SLdrWorldLightFaderMP1&& other) = default;
  ~SLdrWorldLightFaderMP1() override;
  SLdrWorldLightFaderMP1& operator=(SLdrWorldLightFaderMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWorldLightFaderMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWorldLightFaderMP1& from, SLdrWorldLightFaderMP1& to);
  static SLdrWorldLightFaderMP1 MakeCopy(const SLdrWorldLightFaderMP1& from);
};
CHECK_SIZEOF(SLdrWorldLightFaderMP1, 0x10);
