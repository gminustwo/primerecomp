#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRumbleEventResponderMP1 final : SGOComponentProperties {
  CDataEnumValue x8_;
  float xc_;

  SLdrRumbleEventResponderMP1();
  SLdrRumbleEventResponderMP1(SLdrRumbleEventResponderMP1&& other) = default;
  ~SLdrRumbleEventResponderMP1() override;
  SLdrRumbleEventResponderMP1& operator=(SLdrRumbleEventResponderMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRumbleEventResponderMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRumbleEventResponderMP1& from, SLdrRumbleEventResponderMP1& to);
  static SLdrRumbleEventResponderMP1 MakeCopy(const SLdrRumbleEventResponderMP1& from);
};
CHECK_SIZEOF(SLdrRumbleEventResponderMP1, 0x10);
