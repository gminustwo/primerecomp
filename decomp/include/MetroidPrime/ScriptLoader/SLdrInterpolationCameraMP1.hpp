#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInterpolationCameraMP1 final : SGOComponentProperties {
  SLdrInterpolationCameraMP1();
  SLdrInterpolationCameraMP1(SLdrInterpolationCameraMP1&& other) = default;
  ~SLdrInterpolationCameraMP1() override;
  SLdrInterpolationCameraMP1& operator=(SLdrInterpolationCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrInterpolationCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInterpolationCameraMP1& from, SLdrInterpolationCameraMP1& to);
  static SLdrInterpolationCameraMP1 MakeCopy(const SLdrInterpolationCameraMP1& from);
};
CHECK_SIZEOF(SLdrInterpolationCameraMP1, 0x8);
