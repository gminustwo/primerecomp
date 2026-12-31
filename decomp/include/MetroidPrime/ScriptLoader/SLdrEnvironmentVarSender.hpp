#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvironmentVarSender final : SGOComponentProperties {
  CGuid x8_;

  SLdrEnvironmentVarSender();
  SLdrEnvironmentVarSender(SLdrEnvironmentVarSender&& other) = default;
  ~SLdrEnvironmentVarSender() override;
  SLdrEnvironmentVarSender& operator=(SLdrEnvironmentVarSender&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnvironmentVarSender& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvironmentVarSender& from, SLdrEnvironmentVarSender& to);
  static SLdrEnvironmentVarSender MakeCopy(const SLdrEnvironmentVarSender& from);
};
CHECK_SIZEOF(SLdrEnvironmentVarSender, 0x18);
