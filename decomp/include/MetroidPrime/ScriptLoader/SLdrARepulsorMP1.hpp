#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrARepulsorMP1 final : SGOComponentProperties {
  float mRadius;

  SLdrARepulsorMP1();
  SLdrARepulsorMP1(SLdrARepulsorMP1&& other) = default;
  ~SLdrARepulsorMP1() override;
  SLdrARepulsorMP1& operator=(SLdrARepulsorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrARepulsorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrARepulsorMP1& from, SLdrARepulsorMP1& to);
  static SLdrARepulsorMP1 MakeCopy(const SLdrARepulsorMP1& from);
};
CHECK_SIZEOF(SLdrARepulsorMP1, 0x10);
