#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFrontEndManagerMPT final : SGOComponentProperties {
  SLdrFrontEndManagerMPT();
  SLdrFrontEndManagerMPT(SLdrFrontEndManagerMPT&& other) = default;
  ~SLdrFrontEndManagerMPT() override;
  SLdrFrontEndManagerMPT& operator=(SLdrFrontEndManagerMPT&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFrontEndManagerMPT& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFrontEndManagerMPT& from, SLdrFrontEndManagerMPT& to);
  static SLdrFrontEndManagerMPT MakeCopy(const SLdrFrontEndManagerMPT& from);
};
CHECK_SIZEOF(SLdrFrontEndManagerMPT, 0x8);
