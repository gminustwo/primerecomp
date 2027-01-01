#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrToneSelectorHint final : SGOComponentProperties {
  rstl::string x8_;
  uint x20_;

  SLdrToneSelectorHint();
  SLdrToneSelectorHint(SLdrToneSelectorHint&& other) = default;
  ~SLdrToneSelectorHint() override;
  SLdrToneSelectorHint& operator=(SLdrToneSelectorHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrToneSelectorHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrToneSelectorHint& from, SLdrToneSelectorHint& to);
  static SLdrToneSelectorHint MakeCopy(const SLdrToneSelectorHint& from);
};
CHECK_SIZEOF(SLdrToneSelectorHint, 0x28);
