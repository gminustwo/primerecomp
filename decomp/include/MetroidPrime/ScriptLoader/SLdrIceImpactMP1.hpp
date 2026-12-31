#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIceImpactMP1 final : SGOComponentProperties {
  SLdrIceImpactMP1();
  SLdrIceImpactMP1(SLdrIceImpactMP1&& other) = default;
  ~SLdrIceImpactMP1() override;
  SLdrIceImpactMP1& operator=(SLdrIceImpactMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrIceImpactMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIceImpactMP1& from, SLdrIceImpactMP1& to);
  static SLdrIceImpactMP1 MakeCopy(const SLdrIceImpactMP1& from);
};
CHECK_SIZEOF(SLdrIceImpactMP1, 0x8);
