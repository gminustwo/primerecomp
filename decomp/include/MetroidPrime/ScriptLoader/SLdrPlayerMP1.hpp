#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerMP1 final : SGOComponentProperties {
  SLdrPlayerMP1();
  SLdrPlayerMP1(SLdrPlayerMP1&& other) = default;
  ~SLdrPlayerMP1() override;
  SLdrPlayerMP1& operator=(SLdrPlayerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerMP1& from, SLdrPlayerMP1& to);
  static SLdrPlayerMP1 MakeCopy(const SLdrPlayerMP1& from);
};
CHECK_SIZEOF(SLdrPlayerMP1, 0x8);
