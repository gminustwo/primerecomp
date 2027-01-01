#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrPickupGeneratorMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mPosition;
  float mFrequency;

  SLdrPickupGeneratorMP1();
  SLdrPickupGeneratorMP1(SLdrPickupGeneratorMP1&& other) = default;
  ~SLdrPickupGeneratorMP1() override;
  SLdrPickupGeneratorMP1& operator=(SLdrPickupGeneratorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPickupGeneratorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupGeneratorMP1& from, SLdrPickupGeneratorMP1& to);
  static SLdrPickupGeneratorMP1 MakeCopy(const SLdrPickupGeneratorMP1& from);
};
CHECK_SIZEOF(SLdrPickupGeneratorMP1, 0x18);
