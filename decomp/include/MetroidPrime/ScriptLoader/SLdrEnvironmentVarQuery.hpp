#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvironmentVarQuery final : SGOComponentProperties {
  CGuid x8_;
  TSLdrVector< int > x18_;
  bool x40_;
  bool x41_;
  bool x42_;
  bool x43_;

  SLdrEnvironmentVarQuery();
  SLdrEnvironmentVarQuery(SLdrEnvironmentVarQuery&& other) = default;
  ~SLdrEnvironmentVarQuery() override;
  SLdrEnvironmentVarQuery& operator=(SLdrEnvironmentVarQuery&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnvironmentVarQuery& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvironmentVarQuery& from, SLdrEnvironmentVarQuery& to);
  static SLdrEnvironmentVarQuery MakeCopy(const SLdrEnvironmentVarQuery& from);
};
CHECK_SIZEOF(SLdrEnvironmentVarQuery, 0x48);
