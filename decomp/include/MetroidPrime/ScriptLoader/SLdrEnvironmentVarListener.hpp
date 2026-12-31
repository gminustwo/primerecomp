#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvironmentVarListener final : SGOComponentProperties {
  CGuid x8_;

  SLdrEnvironmentVarListener();
  SLdrEnvironmentVarListener(SLdrEnvironmentVarListener&& other) = default;
  ~SLdrEnvironmentVarListener() override;
  SLdrEnvironmentVarListener& operator=(SLdrEnvironmentVarListener&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnvironmentVarListener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvironmentVarListener& from, SLdrEnvironmentVarListener& to);
  static SLdrEnvironmentVarListener MakeCopy(const SLdrEnvironmentVarListener& from);
};
CHECK_SIZEOF(SLdrEnvironmentVarListener, 0x18);
