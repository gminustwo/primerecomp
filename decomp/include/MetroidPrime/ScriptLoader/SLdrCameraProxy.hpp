#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraProxy final : SGOComponentProperties {
  SLdrCameraProxy();
  SLdrCameraProxy(SLdrCameraProxy&& other) = default;
  ~SLdrCameraProxy() override;
  SLdrCameraProxy& operator=(SLdrCameraProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraProxy& from, SLdrCameraProxy& to);
  static SLdrCameraProxy MakeCopy(const SLdrCameraProxy& from);
};
CHECK_SIZEOF(SLdrCameraProxy, 0x8);
