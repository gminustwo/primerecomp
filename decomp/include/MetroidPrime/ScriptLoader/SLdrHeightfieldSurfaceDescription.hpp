#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHeightfieldSurfaceDescription final : SGOComponentProperties {
  CObjectId x8_;
  float mSampleDistance;
  float mElevationMinimum;
  float mElevationMaximum;

  SLdrHeightfieldSurfaceDescription();
  SLdrHeightfieldSurfaceDescription(SLdrHeightfieldSurfaceDescription&& other) = default;
  ~SLdrHeightfieldSurfaceDescription() override;
  SLdrHeightfieldSurfaceDescription& operator=(SLdrHeightfieldSurfaceDescription&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHeightfieldSurfaceDescription& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHeightfieldSurfaceDescription& from, SLdrHeightfieldSurfaceDescription& to);
  static SLdrHeightfieldSurfaceDescription MakeCopy(const SLdrHeightfieldSurfaceDescription& from);
};
CHECK_SIZEOF(SLdrHeightfieldSurfaceDescription, 0x28);
