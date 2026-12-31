#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlameThrowerMP1 final : SGOComponentProperties {
  SLdrFlameThrowerMP1();
  SLdrFlameThrowerMP1(SLdrFlameThrowerMP1&& other) = default;
  ~SLdrFlameThrowerMP1() override;
  SLdrFlameThrowerMP1& operator=(SLdrFlameThrowerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlameThrowerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlameThrowerMP1& from, SLdrFlameThrowerMP1& to);
  static SLdrFlameThrowerMP1 MakeCopy(const SLdrFlameThrowerMP1& from);
};
CHECK_SIZEOF(SLdrFlameThrowerMP1, 0x8);
