#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDirectionalShadowMapData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightAngleAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightColors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightDistanceAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightGobo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightReflectionProbeInfluence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightShape.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightingSetFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLumaIntensity.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPointShadowMapData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpotShadowMapData.hpp"

struct SLdrLightStatic final : SGOComponentProperties {
  SLdrLightShape mLightShape;
  SLdrLightDistanceAttenuation mLightDistanceAttenuation;
  SLdrLightAngleAttenuation mLightAngleAttenuation;
  SLdrLightColors mLightColors;
  SLdrLumaIntensity mLumaIntensity;
  SLdrLightReflectionProbeInfluence mLightReflectionProbeInfluence;
  SLdrLightFlags mLightFlags;
  SLdrLightingSetFlags mLightingSetFlags;
  SLdrLightGobo mLightGobo;
  SLdrPointShadowMapData mPointShadowMapData;
  SLdrSpotShadowMapData mSpotShadowMapData;
  SLdrDirectionalShadowMapData mDirectionalShadowMapData;
  int x160_;
  ELdrRenderTargetScene mRenderTargetScene;
  bool x168_;
  bool x169_;
  bool x16a_;

  SLdrLightStatic();
  SLdrLightStatic(SLdrLightStatic&& other) = default;
  ~SLdrLightStatic() override;
  SLdrLightStatic& operator=(SLdrLightStatic&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLightStatic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightStatic& from, SLdrLightStatic& to);
  static SLdrLightStatic MakeCopy(const SLdrLightStatic& from);
};
CHECK_SIZEOF(SLdrLightStatic, 0x170);
