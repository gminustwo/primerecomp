#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptRelayMP1 final : SGOComponentProperties {
  SLdrScriptRelayMP1();
  SLdrScriptRelayMP1(SLdrScriptRelayMP1&& other) = default;
  ~SLdrScriptRelayMP1() override;
  SLdrScriptRelayMP1& operator=(SLdrScriptRelayMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScriptRelayMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptRelayMP1& from, SLdrScriptRelayMP1& to);
  static SLdrScriptRelayMP1 MakeCopy(const SLdrScriptRelayMP1& from);
};
CHECK_SIZEOF(SLdrScriptRelayMP1, 0x8);
