#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAutoExposureHint final : SGOComponentProperties {
  int x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  ELdrAutoExposureFluidVisibilityEnum mAutoExposureFluidVisibilityEnum;

  SLdrAutoExposureHint();
  SLdrAutoExposureHint(SLdrAutoExposureHint&& other) = default;
  ~SLdrAutoExposureHint() override;
  SLdrAutoExposureHint& operator=(SLdrAutoExposureHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAutoExposureHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAutoExposureHint& from, SLdrAutoExposureHint& to);
  static SLdrAutoExposureHint MakeCopy(const SLdrAutoExposureHint& from);
};
CHECK_SIZEOF(SLdrAutoExposureHint, 0x28);
