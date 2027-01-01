#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPatternMatcherSequenceElement final {
  ELdrPatternMatcherTokens mPatternMatcherTokens;
  uint x4_;

  SLdrPatternMatcherSequenceElement();
  SLdrPatternMatcherSequenceElement(SLdrPatternMatcherSequenceElement&& other) = default;
  ~SLdrPatternMatcherSequenceElement();
  SLdrPatternMatcherSequenceElement& operator=(SLdrPatternMatcherSequenceElement&& other) = default;

  static void Load(SLdrPatternMatcherSequenceElement& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPatternMatcherSequenceElement& from, SLdrPatternMatcherSequenceElement& to);
  static SLdrPatternMatcherSequenceElement MakeCopy(const SLdrPatternMatcherSequenceElement& from);
};
CHECK_SIZEOF(SLdrPatternMatcherSequenceElement, 0x8);
