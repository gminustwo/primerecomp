#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupCounter final {
  CDataEnumValue mPickup;
  int mCount;

  SLdrPickupCounter();
  SLdrPickupCounter(SLdrPickupCounter&& other) = default;
  ~SLdrPickupCounter();
  SLdrPickupCounter& operator=(SLdrPickupCounter&& other) = default;

  static void Load(SLdrPickupCounter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupCounter& from, SLdrPickupCounter& to);
  static SLdrPickupCounter MakeCopy(const SLdrPickupCounter& from);
};
CHECK_SIZEOF(SLdrPickupCounter, 0x8);
