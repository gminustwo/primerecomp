#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHeatDistortionLooseData final {
  CObjectId mTexture;
  float mSpeedX;
  float mSpeedY;
  float mScale;
  float x1c_;

  SLdrHeatDistortionLooseData();
  SLdrHeatDistortionLooseData(SLdrHeatDistortionLooseData&& other) = default;
  ~SLdrHeatDistortionLooseData();
  SLdrHeatDistortionLooseData& operator=(SLdrHeatDistortionLooseData&& other) = default;

  static void Load(SLdrHeatDistortionLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHeatDistortionLooseData& from, SLdrHeatDistortionLooseData& to);
  static SLdrHeatDistortionLooseData MakeCopy(const SLdrHeatDistortionLooseData& from);
};
CHECK_SIZEOF(SLdrHeatDistortionLooseData, 0x20);
