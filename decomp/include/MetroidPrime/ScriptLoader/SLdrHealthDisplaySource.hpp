#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHealthDisplaySource final : SGOComponentProperties {
  SLdrHealthDisplaySource();
  SLdrHealthDisplaySource(SLdrHealthDisplaySource&& other) = default;
  ~SLdrHealthDisplaySource() override;
  SLdrHealthDisplaySource& operator=(SLdrHealthDisplaySource&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHealthDisplaySource& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHealthDisplaySource& from, SLdrHealthDisplaySource& to);
  static SLdrHealthDisplaySource MakeCopy(const SLdrHealthDisplaySource& from);
};
CHECK_SIZEOF(SLdrHealthDisplaySource, 0x8);
