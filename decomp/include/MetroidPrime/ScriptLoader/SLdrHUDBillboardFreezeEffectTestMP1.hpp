#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHUDBillboardFreezeEffectTestMP1 final : SGOComponentProperties {
  CObjectId x8_;
  CObjectId x18_;
  CObjectId x28_;
  CObjectId x38_;

  SLdrHUDBillboardFreezeEffectTestMP1();
  SLdrHUDBillboardFreezeEffectTestMP1(SLdrHUDBillboardFreezeEffectTestMP1&& other) = default;
  ~SLdrHUDBillboardFreezeEffectTestMP1() override;
  SLdrHUDBillboardFreezeEffectTestMP1& operator=(SLdrHUDBillboardFreezeEffectTestMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHUDBillboardFreezeEffectTestMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHUDBillboardFreezeEffectTestMP1& from, SLdrHUDBillboardFreezeEffectTestMP1& to);
  static SLdrHUDBillboardFreezeEffectTestMP1 MakeCopy(const SLdrHUDBillboardFreezeEffectTestMP1& from);
};
CHECK_SIZEOF(SLdrHUDBillboardFreezeEffectTestMP1, 0x48);
