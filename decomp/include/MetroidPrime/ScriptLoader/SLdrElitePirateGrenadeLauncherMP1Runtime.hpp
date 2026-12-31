#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrElitePirateGrenadeLauncherMP1Runtime final : SGOComponentProperties {
  SLdrElitePirateGrenadeLauncherMP1Runtime();
  SLdrElitePirateGrenadeLauncherMP1Runtime(SLdrElitePirateGrenadeLauncherMP1Runtime&& other) = default;
  ~SLdrElitePirateGrenadeLauncherMP1Runtime() override;
  SLdrElitePirateGrenadeLauncherMP1Runtime& operator=(SLdrElitePirateGrenadeLauncherMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrElitePirateGrenadeLauncherMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrElitePirateGrenadeLauncherMP1Runtime& from, SLdrElitePirateGrenadeLauncherMP1Runtime& to);
  static SLdrElitePirateGrenadeLauncherMP1Runtime MakeCopy(const SLdrElitePirateGrenadeLauncherMP1Runtime& from);
};
CHECK_SIZEOF(SLdrElitePirateGrenadeLauncherMP1Runtime, 0x8);
