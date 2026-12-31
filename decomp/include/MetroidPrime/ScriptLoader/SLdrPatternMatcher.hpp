#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatternMatcherSequenceElement.hpp"

struct SLdrPatternMatcher final : SGOComponentProperties {
  TSLdrVector< SLdrPatternMatcherSequenceElement > x8_;
  CObjectId x30_;
  CObjectId x40_;
  float x50_;
  float x54_;
  int x58_;
  int x5c_;
  int x60_;
  bool x64_;
  bool x65_;
  bool x66_;
  bool x67_;

  SLdrPatternMatcher();
  SLdrPatternMatcher(SLdrPatternMatcher&& other) = default;
  ~SLdrPatternMatcher() override;
  SLdrPatternMatcher& operator=(SLdrPatternMatcher&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPatternMatcher& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPatternMatcher& from, SLdrPatternMatcher& to);
  static SLdrPatternMatcher MakeCopy(const SLdrPatternMatcher& from);
};
CHECK_SIZEOF(SLdrPatternMatcher, 0x68);
