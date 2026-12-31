#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameFlowRelay final : SGOComponentProperties {
  SLdrGameFlowRelay();
  SLdrGameFlowRelay(SLdrGameFlowRelay&& other) = default;
  ~SLdrGameFlowRelay() override;
  SLdrGameFlowRelay& operator=(SLdrGameFlowRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGameFlowRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameFlowRelay& from, SLdrGameFlowRelay& to);
  static SLdrGameFlowRelay MakeCopy(const SLdrGameFlowRelay& from);
};
CHECK_SIZEOF(SLdrGameFlowRelay, 0x8);
