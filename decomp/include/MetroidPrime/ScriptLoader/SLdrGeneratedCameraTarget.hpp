#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGeneratedCameraTarget final : SGOComponentProperties {
  SLdrGeneratedCameraTarget();
  SLdrGeneratedCameraTarget(SLdrGeneratedCameraTarget&& other) = default;
  ~SLdrGeneratedCameraTarget() override;
  SLdrGeneratedCameraTarget& operator=(SLdrGeneratedCameraTarget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGeneratedCameraTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGeneratedCameraTarget& from, SLdrGeneratedCameraTarget& to);
  static SLdrGeneratedCameraTarget MakeCopy(const SLdrGeneratedCameraTarget& from);
};
CHECK_SIZEOF(SLdrGeneratedCameraTarget, 0x8);
