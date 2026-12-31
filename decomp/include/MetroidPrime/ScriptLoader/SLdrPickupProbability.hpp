#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupProbability final {
  CDataEnumValue mPickup;
  float mProbability;

  SLdrPickupProbability();
  SLdrPickupProbability(SLdrPickupProbability&& other) = default;
  ~SLdrPickupProbability();
  SLdrPickupProbability& operator=(SLdrPickupProbability&& other) = default;

  static void Load(SLdrPickupProbability& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupProbability& from, SLdrPickupProbability& to);
  static SLdrPickupProbability MakeCopy(const SLdrPickupProbability& from);
};
CHECK_SIZEOF(SLdrPickupProbability, 0x8);
