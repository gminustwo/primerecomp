#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"

struct SLdrTouchSet final : SGOComponentProperties {
  SLdrCommonTouchData mCommonTouchData;

  SLdrTouchSet();
  SLdrTouchSet(SLdrTouchSet&& other) = default;
  ~SLdrTouchSet() override;
  SLdrTouchSet& operator=(SLdrTouchSet&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTouchSet& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTouchSet& from, SLdrTouchSet& to);
  static SLdrTouchSet MakeCopy(const SLdrTouchSet& from);
};
CHECK_SIZEOF(SLdrTouchSet, 0xd8);
