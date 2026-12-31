#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrThermalHeatFaderMP1 final : SGOComponentProperties {
  float x8_;
  float xc_;

  SLdrThermalHeatFaderMP1();
  SLdrThermalHeatFaderMP1(SLdrThermalHeatFaderMP1&& other) = default;
  ~SLdrThermalHeatFaderMP1() override;
  SLdrThermalHeatFaderMP1& operator=(SLdrThermalHeatFaderMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrThermalHeatFaderMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrThermalHeatFaderMP1& from, SLdrThermalHeatFaderMP1& to);
  static SLdrThermalHeatFaderMP1 MakeCopy(const SLdrThermalHeatFaderMP1& from);
};
CHECK_SIZEOF(SLdrThermalHeatFaderMP1, 0x10);
