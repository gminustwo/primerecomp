#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraOverrideMP1 final : SGOComponentProperties {
  float mNearClipDistance;
  float mFarClipDistance;

  SLdrCameraOverrideMP1();
  SLdrCameraOverrideMP1(SLdrCameraOverrideMP1&& other) = default;
  ~SLdrCameraOverrideMP1() override;
  SLdrCameraOverrideMP1& operator=(SLdrCameraOverrideMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraOverrideMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraOverrideMP1& from, SLdrCameraOverrideMP1& to);
  static SLdrCameraOverrideMP1 MakeCopy(const SLdrCameraOverrideMP1& from);
};
CHECK_SIZEOF(SLdrCameraOverrideMP1, 0x10);
