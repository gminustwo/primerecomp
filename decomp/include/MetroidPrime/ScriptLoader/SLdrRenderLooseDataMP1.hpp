#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAshMaterialLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIcyMaterialLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSamusFaceReflectionLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShadowDecalLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSilhouetteShellMaterialLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrStaticVisorLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrThermalVisorLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrXRayModelMaterialData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrXRayVisorLooseData.hpp"

struct SLdrRenderLooseDataMP1 final {
  SLdrEnvFxLooseData mEnvFxLooseData;
  SLdrShadowDecalLooseData mShadowDecalLooseData;
  SLdrAshMaterialLooseData x94_;
  SLdrThermalVisorLooseData mThermalVisorLooseData;
  SLdrIcyMaterialLooseData mIcyMaterialLooseData;
  SLdrSilhouetteShellMaterialLooseData mSilhouetteShellMaterialLooseData;
  SLdrStaticVisorLooseData mStaticVisorLooseData;
  SLdrSamusFaceReflectionLooseData mSamusFaceReflectionLooseData;
  SLdrXRayVisorLooseData mXRayVisorLooseData;
  SLdrXRayModelMaterialData mXRayModelMaterialData;
  SLdrAshMaterialLooseData x24c_;

  SLdrRenderLooseDataMP1();
  SLdrRenderLooseDataMP1(SLdrRenderLooseDataMP1&& other) = default;
  ~SLdrRenderLooseDataMP1();
  SLdrRenderLooseDataMP1& operator=(SLdrRenderLooseDataMP1&& other) = default;

  static void Load(SLdrRenderLooseDataMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderLooseDataMP1& from, SLdrRenderLooseDataMP1& to);
  static SLdrRenderLooseDataMP1 MakeCopy(const SLdrRenderLooseDataMP1& from);
};
CHECK_SIZEOF(SLdrRenderLooseDataMP1, 0x260);
