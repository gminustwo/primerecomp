#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHUDManagerMP1 final : SGOComponentProperties {
  SLdrHUDManagerMP1();
  SLdrHUDManagerMP1(SLdrHUDManagerMP1&& other) = default;
  ~SLdrHUDManagerMP1() override;
  SLdrHUDManagerMP1& operator=(SLdrHUDManagerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHUDManagerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHUDManagerMP1& from, SLdrHUDManagerMP1& to);
  static SLdrHUDManagerMP1 MakeCopy(const SLdrHUDManagerMP1& from);
};
CHECK_SIZEOF(SLdrHUDManagerMP1, 0x8);
