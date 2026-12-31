#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInventoryItem final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrInventoryItem();
  SLdrInventoryItem(SLdrInventoryItem&& other) = default;
  ~SLdrInventoryItem() override;
  SLdrInventoryItem& operator=(SLdrInventoryItem&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrInventoryItem& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInventoryItem& from, SLdrInventoryItem& to);
  static SLdrInventoryItem MakeCopy(const SLdrInventoryItem& from);
};
CHECK_SIZEOF(SLdrInventoryItem, 0x10);
