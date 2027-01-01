#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightDistanceAttenuation.hpp"

struct SLdrSimpleShadow final : SGOComponentProperties {
  CObjectId x8_;
  rstl::string x18_;
  SLdrLightDistanceAttenuation x30_;
  SLdrLightDistanceAttenuation x3c_;
  float x48_;
  float x4c_;
  float x50_;
  float x54_;
  float x58_;
  float x5c_;
  float x60_;
  float x64_;
  uint x68_;
  int x6c_;
  float x70_;
  bool x74_;

  SLdrSimpleShadow();
  SLdrSimpleShadow(SLdrSimpleShadow&& other) = default;
  ~SLdrSimpleShadow() override;
  SLdrSimpleShadow& operator=(SLdrSimpleShadow&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSimpleShadow& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSimpleShadow& from, SLdrSimpleShadow& to);
  static SLdrSimpleShadow MakeCopy(const SLdrSimpleShadow& from);
};
CHECK_SIZEOF(SLdrSimpleShadow, 0x78);
