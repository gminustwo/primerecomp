#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInventoryTextPane final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrInventoryTextPane();
  SLdrInventoryTextPane(SLdrInventoryTextPane&& other) = default;
  ~SLdrInventoryTextPane() override;
  SLdrInventoryTextPane& operator=(SLdrInventoryTextPane&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrInventoryTextPane& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInventoryTextPane& from, SLdrInventoryTextPane& to);
  static SLdrInventoryTextPane MakeCopy(const SLdrInventoryTextPane& from);
};
CHECK_SIZEOF(SLdrInventoryTextPane, 0x10);
