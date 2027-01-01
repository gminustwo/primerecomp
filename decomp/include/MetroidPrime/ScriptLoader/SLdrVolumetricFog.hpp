#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogWind.hpp"

struct SLdrVolumetricFog final : SGOComponentProperties {
  CColor4f x8_;
  CColor4f x18_;
  CMayaSpline mSpline;
  SLdrVolumetricFogAttenuation mVolumetricFogAttenuation;
  SLdrVolumetricFogWind mVolumetricFogWind;
  float x7c_;
  float x80_;
  float x84_;
  float x88_;
  float x8c_;
  float x90_;
  float x94_;
  float x98_;
  float x9c_;
  bool xa0_;

  SLdrVolumetricFog();
  SLdrVolumetricFog(SLdrVolumetricFog&& other) = default;
  ~SLdrVolumetricFog() override;
  SLdrVolumetricFog& operator=(SLdrVolumetricFog&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVolumetricFog& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFog& from, SLdrVolumetricFog& to);
  static SLdrVolumetricFog MakeCopy(const SLdrVolumetricFog& from);
};
CHECK_SIZEOF(SLdrVolumetricFog, 0xa8);
