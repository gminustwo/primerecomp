#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAiJumpPointMP1 final : SGOComponentProperties {
  float x8_;

  SLdrAiJumpPointMP1();
  SLdrAiJumpPointMP1(SLdrAiJumpPointMP1&& other) = default;
  ~SLdrAiJumpPointMP1() override;
  SLdrAiJumpPointMP1& operator=(SLdrAiJumpPointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAiJumpPointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAiJumpPointMP1& from, SLdrAiJumpPointMP1& to);
  static SLdrAiJumpPointMP1 MakeCopy(const SLdrAiJumpPointMP1& from);
};
CHECK_SIZEOF(SLdrAiJumpPointMP1, 0x10);
