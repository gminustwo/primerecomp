#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupGroup final {
  CDataEnumValue mGroup;
  CDataEnumBitField mPickups;

  SLdrPickupGroup();
  SLdrPickupGroup(SLdrPickupGroup&& other) = default;
  ~SLdrPickupGroup();
  SLdrPickupGroup& operator=(SLdrPickupGroup&& other) = default;

  static void Load(SLdrPickupGroup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupGroup& from, SLdrPickupGroup& to);
  static SLdrPickupGroup MakeCopy(const SLdrPickupGroup& from);
};
CHECK_SIZEOF(SLdrPickupGroup, 0x70);
