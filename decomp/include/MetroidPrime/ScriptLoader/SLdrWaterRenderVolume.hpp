#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterFeatureFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterMaterialData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterWaveParams.hpp"

struct SLdrWaterRenderVolume final : SGOComponentProperties {
  CObjectId x8_;
  CObjectId x18_;
  SLdrWaterFeatureFlags mWaterFeatureFlags;
  SLdrWaterWaveParams x34_;
  SLdrWaterWaveParams x48_;
  SLdrWaterMaterialData mWaterMaterialData;

  SLdrWaterRenderVolume();
  SLdrWaterRenderVolume(SLdrWaterRenderVolume&& other) = default;
  ~SLdrWaterRenderVolume() override;
  SLdrWaterRenderVolume& operator=(SLdrWaterRenderVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWaterRenderVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterRenderVolume& from, SLdrWaterRenderVolume& to);
  static SLdrWaterRenderVolume MakeCopy(const SLdrWaterRenderVolume& from);
};
CHECK_SIZEOF(SLdrWaterRenderVolume, 0x168);
