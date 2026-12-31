#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrBacklight final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  bool x1c_;

  SLdrBacklight();
  SLdrBacklight(SLdrBacklight&& other) = default;
  ~SLdrBacklight() override;
  SLdrBacklight& operator=(SLdrBacklight&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBacklight& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBacklight& from, SLdrBacklight& to);
  static SLdrBacklight MakeCopy(const SLdrBacklight& from);
};
CHECK_SIZEOF(SLdrBacklight, 0x20);
