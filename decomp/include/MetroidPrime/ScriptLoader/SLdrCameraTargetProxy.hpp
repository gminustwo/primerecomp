#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraTargetProxy final : SGOComponentProperties {
  SLdrCameraTargetProxy();
  SLdrCameraTargetProxy(SLdrCameraTargetProxy&& other) = default;
  ~SLdrCameraTargetProxy() override;
  SLdrCameraTargetProxy& operator=(SLdrCameraTargetProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraTargetProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraTargetProxy& from, SLdrCameraTargetProxy& to);
  static SLdrCameraTargetProxy MakeCopy(const SLdrCameraTargetProxy& from);
};
CHECK_SIZEOF(SLdrCameraTargetProxy, 0x8);
