#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags8_MP1Typedef.hpp"

struct SLdrRumbleEffectMP1 final : SGOComponentProperties {
  SLdrFlags8_MP1Typedef mFlags;
  float xc_;
  int x10_;

  SLdrRumbleEffectMP1();
  SLdrRumbleEffectMP1(SLdrRumbleEffectMP1&& other) = default;
  ~SLdrRumbleEffectMP1() override;
  SLdrRumbleEffectMP1& operator=(SLdrRumbleEffectMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRumbleEffectMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRumbleEffectMP1& from, SLdrRumbleEffectMP1& to);
  static SLdrRumbleEffectMP1 MakeCopy(const SLdrRumbleEffectMP1& from);
};
CHECK_SIZEOF(SLdrRumbleEffectMP1, 0x18);
