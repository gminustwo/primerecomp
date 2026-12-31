#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaveBusterMP1 final : SGOComponentProperties {
  SLdrWaveBusterMP1();
  SLdrWaveBusterMP1(SLdrWaveBusterMP1&& other) = default;
  ~SLdrWaveBusterMP1() override;
  SLdrWaveBusterMP1& operator=(SLdrWaveBusterMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWaveBusterMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaveBusterMP1& from, SLdrWaveBusterMP1& to);
  static SLdrWaveBusterMP1 MakeCopy(const SLdrWaveBusterMP1& from);
};
CHECK_SIZEOF(SLdrWaveBusterMP1, 0x8);
