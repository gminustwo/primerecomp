#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraWaterStateProxyMP1 final : SGOComponentProperties {
  SLdrCameraWaterStateProxyMP1();
  SLdrCameraWaterStateProxyMP1(SLdrCameraWaterStateProxyMP1&& other) = default;
  ~SLdrCameraWaterStateProxyMP1() override;
  SLdrCameraWaterStateProxyMP1& operator=(SLdrCameraWaterStateProxyMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraWaterStateProxyMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraWaterStateProxyMP1& from, SLdrCameraWaterStateProxyMP1& to);
  static SLdrCameraWaterStateProxyMP1 MakeCopy(const SLdrCameraWaterStateProxyMP1& from);
};
CHECK_SIZEOF(SLdrCameraWaterStateProxyMP1, 0x8);
