#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraAdditiveFOV final : SGOComponentProperties {
  float mAdditiveFOV;
  float xc_;
  float x10_;
  float x14_;
  bool x18_;

  SLdrCameraAdditiveFOV();
  SLdrCameraAdditiveFOV(SLdrCameraAdditiveFOV&& other) = default;
  ~SLdrCameraAdditiveFOV() override;
  SLdrCameraAdditiveFOV& operator=(SLdrCameraAdditiveFOV&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraAdditiveFOV& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraAdditiveFOV& from, SLdrCameraAdditiveFOV& to);
  static SLdrCameraAdditiveFOV MakeCopy(const SLdrCameraAdditiveFOV& from);
};
CHECK_SIZEOF(SLdrCameraAdditiveFOV, 0x20);
