#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptHUDBillboardEffectMP1 final : SGOComponentProperties {
  CObjectId x8_;
  CObjectId x18_;
  CColor4f x28_;
  ELdrHUDBillboardEffectTypeMP1 mHUDBillboardEffectTypeMP1;
  int x3c_;
  uint x40_;
  uint x44_;
  bool x48_;
  bool x49_;
  bool x4a_;

  SLdrScriptHUDBillboardEffectMP1();
  SLdrScriptHUDBillboardEffectMP1(SLdrScriptHUDBillboardEffectMP1&& other) = default;
  ~SLdrScriptHUDBillboardEffectMP1() override;
  SLdrScriptHUDBillboardEffectMP1& operator=(SLdrScriptHUDBillboardEffectMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScriptHUDBillboardEffectMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptHUDBillboardEffectMP1& from, SLdrScriptHUDBillboardEffectMP1& to);
  static SLdrScriptHUDBillboardEffectMP1 MakeCopy(const SLdrScriptHUDBillboardEffectMP1& from);
};
CHECK_SIZEOF(SLdrScriptHUDBillboardEffectMP1, 0x50);
