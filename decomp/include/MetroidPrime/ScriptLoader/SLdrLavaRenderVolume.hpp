#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFluidSurfaceSimParams.hpp"

struct SLdrLavaRenderVolume final : SGOComponentProperties {
  CObjectId x8_;
  SLdrFluidSurfaceSimParams mFluidSurfaceSimParams;
  float x50_;
  float x54_;
  float x58_;
  float x5c_;
  float x60_;
  float x64_;
  float x68_;
  float x6c_;

  SLdrLavaRenderVolume();
  SLdrLavaRenderVolume(SLdrLavaRenderVolume&& other) = default;
  ~SLdrLavaRenderVolume() override;
  SLdrLavaRenderVolume& operator=(SLdrLavaRenderVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLavaRenderVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLavaRenderVolume& from, SLdrLavaRenderVolume& to);
  static SLdrLavaRenderVolume MakeCopy(const SLdrLavaRenderVolume& from);
};
CHECK_SIZEOF(SLdrLavaRenderVolume, 0x70);
