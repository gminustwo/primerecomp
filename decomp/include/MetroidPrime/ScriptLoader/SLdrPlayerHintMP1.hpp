#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags7_MP1Typedef.hpp"

struct SLdrPlayerHintMP1 final : SGOComponentProperties {
  SLdrFlags7_MP1Typedef mOverrideFlags;
  int mPriority;

  SLdrPlayerHintMP1();
  SLdrPlayerHintMP1(SLdrPlayerHintMP1&& other) = default;
  ~SLdrPlayerHintMP1() override;
  SLdrPlayerHintMP1& operator=(SLdrPlayerHintMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerHintMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerHintMP1& from, SLdrPlayerHintMP1& to);
  static SLdrPlayerHintMP1 MakeCopy(const SLdrPlayerHintMP1& from);
};
CHECK_SIZEOF(SLdrPlayerHintMP1, 0x20);
