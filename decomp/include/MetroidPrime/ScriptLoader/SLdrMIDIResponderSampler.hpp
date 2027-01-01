#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteriaElement.hpp"

struct SLdrMIDIResponderSampler final : SGOComponentProperties {
  TSLdrVector< SLdrMIDINoteEventCriteriaElement > x8_;
  int x30_;

  SLdrMIDIResponderSampler();
  SLdrMIDIResponderSampler(SLdrMIDIResponderSampler&& other) = default;
  ~SLdrMIDIResponderSampler() override;
  SLdrMIDIResponderSampler& operator=(SLdrMIDIResponderSampler&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIResponderSampler& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIResponderSampler& from, SLdrMIDIResponderSampler& to);
  static SLdrMIDIResponderSampler MakeCopy(const SLdrMIDIResponderSampler& from);
};
CHECK_SIZEOF(SLdrMIDIResponderSampler, 0x38);
