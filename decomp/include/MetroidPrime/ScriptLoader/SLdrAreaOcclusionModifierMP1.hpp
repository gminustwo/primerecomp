#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAreaOcclusionModifierMP1 final : SGOComponentProperties {
  SLdrAreaOcclusionModifierMP1();
  SLdrAreaOcclusionModifierMP1(SLdrAreaOcclusionModifierMP1&& other) = default;
  ~SLdrAreaOcclusionModifierMP1() override;
  SLdrAreaOcclusionModifierMP1& operator=(SLdrAreaOcclusionModifierMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAreaOcclusionModifierMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAreaOcclusionModifierMP1& from, SLdrAreaOcclusionModifierMP1& to);
  static SLdrAreaOcclusionModifierMP1 MakeCopy(const SLdrAreaOcclusionModifierMP1& from);
};
CHECK_SIZEOF(SLdrAreaOcclusionModifierMP1, 0x8);
