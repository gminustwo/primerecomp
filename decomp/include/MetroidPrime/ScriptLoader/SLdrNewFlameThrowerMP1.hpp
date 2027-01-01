#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrNewFlameThrowerMP1 final : SGOComponentProperties {
  SLdrNewFlameThrowerMP1();
  SLdrNewFlameThrowerMP1(SLdrNewFlameThrowerMP1&& other) = default;
  ~SLdrNewFlameThrowerMP1() override;
  SLdrNewFlameThrowerMP1& operator=(SLdrNewFlameThrowerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNewFlameThrowerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNewFlameThrowerMP1& from, SLdrNewFlameThrowerMP1& to);
  static SLdrNewFlameThrowerMP1 MakeCopy(const SLdrNewFlameThrowerMP1& from);
};
CHECK_SIZEOF(SLdrNewFlameThrowerMP1, 0x8);
