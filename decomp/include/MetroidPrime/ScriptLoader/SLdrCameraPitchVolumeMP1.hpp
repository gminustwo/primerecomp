#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraPitchVolumeMP1 final : SGOComponentProperties {
  float mUpPitch;
  float mDownPitch;
  float mMaxInterpDistance;

  SLdrCameraPitchVolumeMP1();
  SLdrCameraPitchVolumeMP1(SLdrCameraPitchVolumeMP1&& other) = default;
  ~SLdrCameraPitchVolumeMP1() override;
  SLdrCameraPitchVolumeMP1& operator=(SLdrCameraPitchVolumeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraPitchVolumeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraPitchVolumeMP1& from, SLdrCameraPitchVolumeMP1& to);
  static SLdrCameraPitchVolumeMP1 MakeCopy(const SLdrCameraPitchVolumeMP1& from);
};
CHECK_SIZEOF(SLdrCameraPitchVolumeMP1, 0x18);
