#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameFlowHub final : SGOComponentProperties {
  SLdrGameFlowHub();
  SLdrGameFlowHub(SLdrGameFlowHub&& other) = default;
  ~SLdrGameFlowHub() override;
  SLdrGameFlowHub& operator=(SLdrGameFlowHub&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGameFlowHub& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameFlowHub& from, SLdrGameFlowHub& to);
  static SLdrGameFlowHub MakeCopy(const SLdrGameFlowHub& from);
};
CHECK_SIZEOF(SLdrGameFlowHub, 0x8);
