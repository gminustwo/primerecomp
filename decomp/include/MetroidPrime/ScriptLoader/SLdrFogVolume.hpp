#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogColorDynamic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogDynamicAttributes.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogVolumeFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogVolumeFresnel.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogVolumeTexture.hpp"

struct SLdrFogVolume final : SGOComponentProperties {
  SLdrFogDynamicAttributes mFogDynamicAttributes;
  CObjectId x10_;
  CMayaSpline mSpline;
  CColor4f x58_;
  SLdrFogColorDynamic mFogColorDynamic;
  SLdrFogVolumeTexture mFogVolumeTexture;
  SLdrFogVolumeFresnel mFogVolumeFresnel;
  SLdrFogVolumeFlags mFogVolumeFlags;
  float x1c4_;
  ELdrRenderTargetScene mRenderTargetScene;
  bool x1cc_;

  SLdrFogVolume();
  SLdrFogVolume(SLdrFogVolume&& other) = default;
  ~SLdrFogVolume() override;
  SLdrFogVolume& operator=(SLdrFogVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFogVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogVolume& from, SLdrFogVolume& to);
  static SLdrFogVolume MakeCopy(const SLdrFogVolume& from);
};
CHECK_SIZEOF(SLdrFogVolume, 0x1d0);
