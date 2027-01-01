#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrXRayHintMP1 final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  bool x24_;

  SLdrXRayHintMP1();
  SLdrXRayHintMP1(SLdrXRayHintMP1&& other) = default;
  ~SLdrXRayHintMP1() override;
  SLdrXRayHintMP1& operator=(SLdrXRayHintMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrXRayHintMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrXRayHintMP1& from, SLdrXRayHintMP1& to);
  static SLdrXRayHintMP1 MakeCopy(const SLdrXRayHintMP1& from);
};
CHECK_SIZEOF(SLdrXRayHintMP1, 0x28);
