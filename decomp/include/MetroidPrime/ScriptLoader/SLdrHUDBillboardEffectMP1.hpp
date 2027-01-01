#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHUDBillboardEffectMP1 final : SGOComponentProperties {
  SLdrHUDBillboardEffectMP1();
  SLdrHUDBillboardEffectMP1(SLdrHUDBillboardEffectMP1&& other) = default;
  ~SLdrHUDBillboardEffectMP1() override;
  SLdrHUDBillboardEffectMP1& operator=(SLdrHUDBillboardEffectMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHUDBillboardEffectMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHUDBillboardEffectMP1& from, SLdrHUDBillboardEffectMP1& to);
  static SLdrHUDBillboardEffectMP1 MakeCopy(const SLdrHUDBillboardEffectMP1& from);
};
CHECK_SIZEOF(SLdrHUDBillboardEffectMP1, 0x8);
