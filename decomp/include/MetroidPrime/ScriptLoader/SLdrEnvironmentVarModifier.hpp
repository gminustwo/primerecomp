#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvironmentVarModifier final : SGOComponentProperties {
  CGuid x8_;
  int x18_;

  SLdrEnvironmentVarModifier();
  SLdrEnvironmentVarModifier(SLdrEnvironmentVarModifier&& other) = default;
  ~SLdrEnvironmentVarModifier() override;
  SLdrEnvironmentVarModifier& operator=(SLdrEnvironmentVarModifier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnvironmentVarModifier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvironmentVarModifier& from, SLdrEnvironmentVarModifier& to);
  static SLdrEnvironmentVarModifier MakeCopy(const SLdrEnvironmentVarModifier& from);
};
CHECK_SIZEOF(SLdrEnvironmentVarModifier, 0x20);
