#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDetectionPlane final : SGOComponentProperties {
  bool x8_;
  bool x9_;

  SLdrDetectionPlane();
  SLdrDetectionPlane(SLdrDetectionPlane&& other) = default;
  ~SLdrDetectionPlane() override;
  SLdrDetectionPlane& operator=(SLdrDetectionPlane&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDetectionPlane& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDetectionPlane& from, SLdrDetectionPlane& to);
  static SLdrDetectionPlane MakeCopy(const SLdrDetectionPlane& from);
};
CHECK_SIZEOF(SLdrDetectionPlane, 0x10);
