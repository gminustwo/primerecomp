#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSubtitle.hpp"

struct SLdrSubtitleSequence final : SGOComponentProperties {
  TSLdrVector< SLdrSubtitle > x8_;

  SLdrSubtitleSequence();
  SLdrSubtitleSequence(SLdrSubtitleSequence&& other) = default;
  ~SLdrSubtitleSequence() override;
  SLdrSubtitleSequence& operator=(SLdrSubtitleSequence&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSubtitleSequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSubtitleSequence& from, SLdrSubtitleSequence& to);
  static SLdrSubtitleSequence MakeCopy(const SLdrSubtitleSequence& from);
};
CHECK_SIZEOF(SLdrSubtitleSequence, 0x30);
