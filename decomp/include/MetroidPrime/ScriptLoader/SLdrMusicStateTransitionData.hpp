#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMixStateTransitionData.hpp"

struct SLdrMusicStateTransitionData final : SGOComponentProperties {
  TSLdrVector< SLdrMixStateTransitionData > x8_;

  SLdrMusicStateTransitionData();
  SLdrMusicStateTransitionData(SLdrMusicStateTransitionData&& other) = default;
  ~SLdrMusicStateTransitionData() override;
  SLdrMusicStateTransitionData& operator=(SLdrMusicStateTransitionData&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMusicStateTransitionData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMusicStateTransitionData& from, SLdrMusicStateTransitionData& to);
  static SLdrMusicStateTransitionData MakeCopy(const SLdrMusicStateTransitionData& from);
};
CHECK_SIZEOF(SLdrMusicStateTransitionData, 0x30);
