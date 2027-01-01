#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrToneTapHoldPair.hpp"

struct SLdrToneData final : SGOComponentProperties {
  TSLdrVector< SLdrToneTapHoldPair > x8_;
  float x30_;
  bool x34_;
  bool x35_;

  SLdrToneData();
  SLdrToneData(SLdrToneData&& other) = default;
  ~SLdrToneData() override;
  SLdrToneData& operator=(SLdrToneData&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrToneData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrToneData& from, SLdrToneData& to);
  static SLdrToneData MakeCopy(const SLdrToneData& from);
};
CHECK_SIZEOF(SLdrToneData, 0x38);
