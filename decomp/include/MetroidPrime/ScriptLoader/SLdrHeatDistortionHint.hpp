#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHeatDistortionHint final : SGOComponentProperties {
  float x8_;
  int xc_;
  float x10_;
  float x14_;
  bool x18_;

  SLdrHeatDistortionHint();
  SLdrHeatDistortionHint(SLdrHeatDistortionHint&& other) = default;
  ~SLdrHeatDistortionHint() override;
  SLdrHeatDistortionHint& operator=(SLdrHeatDistortionHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHeatDistortionHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHeatDistortionHint& from, SLdrHeatDistortionHint& to);
  static SLdrHeatDistortionHint MakeCopy(const SLdrHeatDistortionHint& from);
};
CHECK_SIZEOF(SLdrHeatDistortionHint, 0x20);
