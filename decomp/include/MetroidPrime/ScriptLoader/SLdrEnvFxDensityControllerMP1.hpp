#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvFxDensityControllerMP1 final : SGOComponentProperties {
  float mDensity;
  int mMaxDensityDeltaSpeed;
  float x10_;

  SLdrEnvFxDensityControllerMP1();
  SLdrEnvFxDensityControllerMP1(SLdrEnvFxDensityControllerMP1&& other) = default;
  ~SLdrEnvFxDensityControllerMP1() override;
  SLdrEnvFxDensityControllerMP1& operator=(SLdrEnvFxDensityControllerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnvFxDensityControllerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvFxDensityControllerMP1& from, SLdrEnvFxDensityControllerMP1& to);
  static SLdrEnvFxDensityControllerMP1 MakeCopy(const SLdrEnvFxDensityControllerMP1& from);
};
CHECK_SIZEOF(SLdrEnvFxDensityControllerMP1, 0x18);
