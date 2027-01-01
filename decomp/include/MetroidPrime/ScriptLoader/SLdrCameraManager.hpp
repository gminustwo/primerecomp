#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraManager final : SGOComponentProperties {
  bool x8_;

  SLdrCameraManager();
  SLdrCameraManager(SLdrCameraManager&& other) = default;
  ~SLdrCameraManager() override;
  SLdrCameraManager& operator=(SLdrCameraManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraManager& from, SLdrCameraManager& to);
  static SLdrCameraManager MakeCopy(const SLdrCameraManager& from);
};
CHECK_SIZEOF(SLdrCameraManager, 0x10);
