#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogVolumeTileOptions.hpp"

struct SLdrFogVolumeTexture final {
  SLdrFogVolumeTileOptions mFogVolumeTileOptions;
  CVector3f x4_;
  CVector3f x10_;
  CObjectId x1c_;

  SLdrFogVolumeTexture();
  SLdrFogVolumeTexture(SLdrFogVolumeTexture&& other) = default;
  ~SLdrFogVolumeTexture();
  SLdrFogVolumeTexture& operator=(SLdrFogVolumeTexture&& other) = default;

  static void Load(SLdrFogVolumeTexture& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogVolumeTexture& from, SLdrFogVolumeTexture& to);
  static SLdrFogVolumeTexture MakeCopy(const SLdrFogVolumeTexture& from);
};
CHECK_SIZEOF(SLdrFogVolumeTexture, 0x2c);
