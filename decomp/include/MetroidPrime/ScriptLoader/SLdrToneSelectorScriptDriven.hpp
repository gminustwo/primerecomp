#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrToneSelectorScriptDriven final : SGOComponentProperties {
  int x8_;

  SLdrToneSelectorScriptDriven();
  SLdrToneSelectorScriptDriven(SLdrToneSelectorScriptDriven&& other) = default;
  ~SLdrToneSelectorScriptDriven() override;
  SLdrToneSelectorScriptDriven& operator=(SLdrToneSelectorScriptDriven&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrToneSelectorScriptDriven& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrToneSelectorScriptDriven& from, SLdrToneSelectorScriptDriven& to);
  static SLdrToneSelectorScriptDriven MakeCopy(const SLdrToneSelectorScriptDriven& from);
};
CHECK_SIZEOF(SLdrToneSelectorScriptDriven, 0x10);
