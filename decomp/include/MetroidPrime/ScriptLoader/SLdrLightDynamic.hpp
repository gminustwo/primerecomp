#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDirectionalShadowMapData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightAngleAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightAngleAttenuationDynamic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightColors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightColorsDynamic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightDistanceAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightDistanceAttenuationDynamic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightDynamicAttributes.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightGobo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightIntensity.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightIntensityDynamic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightingSetFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPointShadowMapData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpotShadowMapData.hpp"

struct SLdrLightDynamic final : SGOComponentProperties {
  SLdrLightDynamicAttributes mLightDynamicAttributes;
  SLdrLightDistanceAttenuation mLightDistanceAttenuation;
  SLdrLightDistanceAttenuationDynamic mLightDistanceAttenuationDynamic;
  SLdrLightAngleAttenuation mLightAngleAttenuation;
  SLdrLightAngleAttenuationDynamic mLightAngleAttenuationDynamic;
  SLdrLightIntensity mLightIntensity;
  SLdrLightIntensityDynamic mLightIntensityDynamic;
  SLdrLightColors mLightColors;
  SLdrLightColorsDynamic mLightColorsDynamic;
  SLdrLightFlags mLightFlags;
  SLdrLightingSetFlags mLightingSetFlags;
  SLdrLightGobo mLightGobo;
  SLdrPointShadowMapData mPointShadowMapData;
  SLdrSpotShadowMapData mSpotShadowMapData;
  SLdrDirectionalShadowMapData mDirectionalShadowMapData;
  int x388_;
  float x38c_;
  ELdrRenderTargetScene mRenderTargetScene;
  bool x394_;

  SLdrLightDynamic();
  SLdrLightDynamic(SLdrLightDynamic&& other) = default;
  ~SLdrLightDynamic() override;
  SLdrLightDynamic& operator=(SLdrLightDynamic&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLightDynamic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightDynamic& from, SLdrLightDynamic& to);
  static SLdrLightDynamic MakeCopy(const SLdrLightDynamic& from);
};
CHECK_SIZEOF(SLdrLightDynamic, 0x398);
