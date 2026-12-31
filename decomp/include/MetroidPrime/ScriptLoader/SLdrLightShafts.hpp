#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightShaftsCameraFollowParams.hpp"

struct SLdrLightShafts final : SGOComponentProperties {
  SLdrLightShaftsCameraFollowParams mLightShaftsCameraFollowParams;
  CColor4f x14_;
  CObjectId x24_;
  float x34_;
  int x38_;
  float x3c_;
  float x40_;

  SLdrLightShafts();
  SLdrLightShafts(SLdrLightShafts&& other) = default;
  ~SLdrLightShafts() override;
  SLdrLightShafts& operator=(SLdrLightShafts&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLightShafts& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightShafts& from, SLdrLightShafts& to);
  static SLdrLightShafts MakeCopy(const SLdrLightShafts& from);
};
CHECK_SIZEOF(SLdrLightShafts, 0x48);
