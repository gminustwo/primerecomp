#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBombMP1 final : SGOComponentProperties {
  SLdrBombMP1();
  SLdrBombMP1(SLdrBombMP1&& other) = default;
  ~SLdrBombMP1() override;
  SLdrBombMP1& operator=(SLdrBombMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBombMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBombMP1& from, SLdrBombMP1& to);
  static SLdrBombMP1 MakeCopy(const SLdrBombMP1& from);
};
CHECK_SIZEOF(SLdrBombMP1, 0x8);
