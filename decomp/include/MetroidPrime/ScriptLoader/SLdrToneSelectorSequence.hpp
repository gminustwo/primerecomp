#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrToneSelectorSequence final : SGOComponentProperties {
  TSLdrVector< int > x8_;

  SLdrToneSelectorSequence();
  SLdrToneSelectorSequence(SLdrToneSelectorSequence&& other) = default;
  ~SLdrToneSelectorSequence() override;
  SLdrToneSelectorSequence& operator=(SLdrToneSelectorSequence&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrToneSelectorSequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrToneSelectorSequence& from, SLdrToneSelectorSequence& to);
  static SLdrToneSelectorSequence MakeCopy(const SLdrToneSelectorSequence& from);
};
CHECK_SIZEOF(SLdrToneSelectorSequence, 0x30);
