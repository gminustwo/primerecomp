#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSwitchMP1 final : SGOComponentProperties {
  bool mOpened;
  bool mCloseOnOpened;

  SLdrSwitchMP1();
  SLdrSwitchMP1(SLdrSwitchMP1&& other) = default;
  ~SLdrSwitchMP1() override;
  SLdrSwitchMP1& operator=(SLdrSwitchMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSwitchMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSwitchMP1& from, SLdrSwitchMP1& to);
  static SLdrSwitchMP1 MakeCopy(const SLdrSwitchMP1& from);
};
CHECK_SIZEOF(SLdrSwitchMP1, 0x10);
