#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrChromaticAberration final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  CMayaSpline mSpline;
  float x48_;
  float x4c_;
  float x50_;
  float x54_;
  float x58_;
  float x5c_;
  bool x60_;
  bool x61_;
  bool x62_;

  SLdrChromaticAberration();
  SLdrChromaticAberration(SLdrChromaticAberration&& other) = default;
  ~SLdrChromaticAberration() override;
  SLdrChromaticAberration& operator=(SLdrChromaticAberration&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrChromaticAberration& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChromaticAberration& from, SLdrChromaticAberration& to);
  static SLdrChromaticAberration MakeCopy(const SLdrChromaticAberration& from);
};
CHECK_SIZEOF(SLdrChromaticAberration, 0x68);
