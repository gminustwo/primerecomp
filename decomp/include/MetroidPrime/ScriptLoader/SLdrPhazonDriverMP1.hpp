#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhazonDriverMP1 final : SGOComponentProperties {
  SLdrPhazonDriverMP1();
  SLdrPhazonDriverMP1(SLdrPhazonDriverMP1&& other) = default;
  ~SLdrPhazonDriverMP1() override;
  SLdrPhazonDriverMP1& operator=(SLdrPhazonDriverMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhazonDriverMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhazonDriverMP1& from, SLdrPhazonDriverMP1& to);
  static SLdrPhazonDriverMP1 MakeCopy(const SLdrPhazonDriverMP1& from);
};
CHECK_SIZEOF(SLdrPhazonDriverMP1, 0x8);
