#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMemoryRelayMP1 final : SGOComponentProperties {
  bool mDefaultActive;
  bool mSkipSendActive;
  bool xa_;

  SLdrMemoryRelayMP1();
  SLdrMemoryRelayMP1(SLdrMemoryRelayMP1&& other) = default;
  ~SLdrMemoryRelayMP1() override;
  SLdrMemoryRelayMP1& operator=(SLdrMemoryRelayMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMemoryRelayMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMemoryRelayMP1& from, SLdrMemoryRelayMP1& to);
  static SLdrMemoryRelayMP1 MakeCopy(const SLdrMemoryRelayMP1& from);
};
CHECK_SIZEOF(SLdrMemoryRelayMP1, 0x10);
