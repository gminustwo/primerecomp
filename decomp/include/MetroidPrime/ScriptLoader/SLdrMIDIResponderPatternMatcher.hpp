#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIResponderPatternMatcher final : SGOComponentProperties {
  SLdrMIDIResponderPatternMatcher();
  SLdrMIDIResponderPatternMatcher(SLdrMIDIResponderPatternMatcher&& other) = default;
  ~SLdrMIDIResponderPatternMatcher() override;
  SLdrMIDIResponderPatternMatcher& operator=(SLdrMIDIResponderPatternMatcher&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIResponderPatternMatcher& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIResponderPatternMatcher& from, SLdrMIDIResponderPatternMatcher& to);
  static SLdrMIDIResponderPatternMatcher MakeCopy(const SLdrMIDIResponderPatternMatcher& from);
};
CHECK_SIZEOF(SLdrMIDIResponderPatternMatcher, 0x8);
