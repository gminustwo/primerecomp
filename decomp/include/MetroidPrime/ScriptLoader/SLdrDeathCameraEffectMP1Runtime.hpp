#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDeathCameraEffectMP1Runtime final : SGOComponentProperties {
  SLdrDeathCameraEffectMP1Runtime();
  SLdrDeathCameraEffectMP1Runtime(SLdrDeathCameraEffectMP1Runtime&& other) = default;
  ~SLdrDeathCameraEffectMP1Runtime() override;
  SLdrDeathCameraEffectMP1Runtime& operator=(SLdrDeathCameraEffectMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDeathCameraEffectMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDeathCameraEffectMP1Runtime& from, SLdrDeathCameraEffectMP1Runtime& to);
  static SLdrDeathCameraEffectMP1Runtime MakeCopy(const SLdrDeathCameraEffectMP1Runtime& from);
};
CHECK_SIZEOF(SLdrDeathCameraEffectMP1Runtime, 0x8);
