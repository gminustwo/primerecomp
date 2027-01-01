#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectTypeFilter.hpp"

struct SLdrRelayOriginatorFilter final : SGOComponentProperties {
  SLdrObjectTypeFilter mObjectTypeFilter;

  SLdrRelayOriginatorFilter();
  SLdrRelayOriginatorFilter(SLdrRelayOriginatorFilter&& other) = default;
  ~SLdrRelayOriginatorFilter() override;
  SLdrRelayOriginatorFilter& operator=(SLdrRelayOriginatorFilter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayOriginatorFilter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayOriginatorFilter& from, SLdrRelayOriginatorFilter& to);
  static SLdrRelayOriginatorFilter MakeCopy(const SLdrRelayOriginatorFilter& from);
};
CHECK_SIZEOF(SLdrRelayOriginatorFilter, 0x10);
