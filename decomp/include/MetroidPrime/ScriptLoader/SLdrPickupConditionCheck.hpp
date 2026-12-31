#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupProbability.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayConditionalTest.hpp"

struct SLdrPickupConditionCheck final {
  TSLdrVector< SLdrRelayConditionalTest > mTests;
  TSLdrVector< SLdrPickupProbability > mProbabilities;

  SLdrPickupConditionCheck();
  SLdrPickupConditionCheck(SLdrPickupConditionCheck&& other) = default;
  ~SLdrPickupConditionCheck();
  SLdrPickupConditionCheck& operator=(SLdrPickupConditionCheck&& other) = default;

  static void Load(SLdrPickupConditionCheck& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupConditionCheck& from, SLdrPickupConditionCheck& to);
  static SLdrPickupConditionCheck MakeCopy(const SLdrPickupConditionCheck& from);
};
CHECK_SIZEOF(SLdrPickupConditionCheck, 0x50);
