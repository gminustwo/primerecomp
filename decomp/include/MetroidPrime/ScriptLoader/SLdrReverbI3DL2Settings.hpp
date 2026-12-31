#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrReverbI3DL2Settings final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  CMayaSpline x70_;
  CMayaSpline xa8_;
  CMayaSpline xe0_;
  CMayaSpline x118_;
  CMayaSpline x150_;
  CMayaSpline x188_;
  CMayaSpline x1c0_;
  CMayaSpline x1f8_;
  CMayaSpline x230_;
  float x268_;
  float x26c_;
  float x270_;
  float x274_;
  float x278_;
  float x27c_;
  float x280_;
  float x284_;
  float x288_;
  float x28c_;
  float x290_;

  SLdrReverbI3DL2Settings();
  SLdrReverbI3DL2Settings(SLdrReverbI3DL2Settings&& other) = default;
  ~SLdrReverbI3DL2Settings();
  SLdrReverbI3DL2Settings& operator=(SLdrReverbI3DL2Settings&& other) = default;

  static void Load(SLdrReverbI3DL2Settings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrReverbI3DL2Settings& from, SLdrReverbI3DL2Settings& to);
  static SLdrReverbI3DL2Settings MakeCopy(const SLdrReverbI3DL2Settings& from);
};
CHECK_SIZEOF(SLdrReverbI3DL2Settings, 0x298);
