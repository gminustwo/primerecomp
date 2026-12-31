#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameFlowProxy final : SGOComponentProperties {
  bool x8_;

  SLdrGameFlowProxy();
  SLdrGameFlowProxy(SLdrGameFlowProxy&& other) = default;
  ~SLdrGameFlowProxy() override;
  SLdrGameFlowProxy& operator=(SLdrGameFlowProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGameFlowProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameFlowProxy& from, SLdrGameFlowProxy& to);
  static SLdrGameFlowProxy MakeCopy(const SLdrGameFlowProxy& from);
};
CHECK_SIZEOF(SLdrGameFlowProxy, 0x10);
