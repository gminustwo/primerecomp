#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRandomRelayMP1 final : SGOComponentProperties {
  int mSendSetSize;
  int mSendSetVariance;
  bool mPercentSize;

  SLdrRandomRelayMP1();
  SLdrRandomRelayMP1(SLdrRandomRelayMP1&& other) = default;
  ~SLdrRandomRelayMP1() override;
  SLdrRandomRelayMP1& operator=(SLdrRandomRelayMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRandomRelayMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRandomRelayMP1& from, SLdrRandomRelayMP1& to);
  static SLdrRandomRelayMP1 MakeCopy(const SLdrRandomRelayMP1& from);
};
CHECK_SIZEOF(SLdrRandomRelayMP1, 0x18);
