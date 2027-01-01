#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInventoryItemSettings final {
  CDataEnumValue x0_;
  uint x4_;
  uint x8_;
  uint xc_;

  SLdrInventoryItemSettings();
  SLdrInventoryItemSettings(SLdrInventoryItemSettings&& other) = default;
  ~SLdrInventoryItemSettings();
  SLdrInventoryItemSettings& operator=(SLdrInventoryItemSettings&& other) = default;

  static void Load(SLdrInventoryItemSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInventoryItemSettings& from, SLdrInventoryItemSettings& to);
  static SLdrInventoryItemSettings MakeCopy(const SLdrInventoryItemSettings& from);
};
CHECK_SIZEOF(SLdrInventoryItemSettings, 0x10);
