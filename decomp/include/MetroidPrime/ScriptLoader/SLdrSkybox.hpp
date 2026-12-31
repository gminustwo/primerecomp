#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSkybox final : SGOComponentProperties {
  CObjectId x8_;
  CColor4f x18_;
  float x28_;

  SLdrSkybox();
  SLdrSkybox(SLdrSkybox&& other) = default;
  ~SLdrSkybox() override;
  SLdrSkybox& operator=(SLdrSkybox&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSkybox& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSkybox& from, SLdrSkybox& to);
  static SLdrSkybox MakeCopy(const SLdrSkybox& from);
};
CHECK_SIZEOF(SLdrSkybox, 0x30);
