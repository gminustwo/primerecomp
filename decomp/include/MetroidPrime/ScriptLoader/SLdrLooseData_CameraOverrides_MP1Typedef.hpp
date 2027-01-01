#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLooseData_CameraOverrides_MP1Typedef final {
  float x0_;
  float x4_;

  SLdrLooseData_CameraOverrides_MP1Typedef();
  SLdrLooseData_CameraOverrides_MP1Typedef(SLdrLooseData_CameraOverrides_MP1Typedef&& other) = default;
  ~SLdrLooseData_CameraOverrides_MP1Typedef();
  SLdrLooseData_CameraOverrides_MP1Typedef& operator=(SLdrLooseData_CameraOverrides_MP1Typedef&& other) = default;

  static void Load(SLdrLooseData_CameraOverrides_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLooseData_CameraOverrides_MP1Typedef& from, SLdrLooseData_CameraOverrides_MP1Typedef& to);
  static SLdrLooseData_CameraOverrides_MP1Typedef MakeCopy(const SLdrLooseData_CameraOverrides_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrLooseData_CameraOverrides_MP1Typedef, 0x8);
