#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGlobalStateMonitor final : SGOComponentProperties {
  ELdrGlobalStateMonitorType mGlobalStateMonitorType;

  SLdrGlobalStateMonitor();
  SLdrGlobalStateMonitor(SLdrGlobalStateMonitor&& other) = default;
  ~SLdrGlobalStateMonitor() override;
  SLdrGlobalStateMonitor& operator=(SLdrGlobalStateMonitor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGlobalStateMonitor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGlobalStateMonitor& from, SLdrGlobalStateMonitor& to);
  static SLdrGlobalStateMonitor MakeCopy(const SLdrGlobalStateMonitor& from);
};
CHECK_SIZEOF(SLdrGlobalStateMonitor, 0x10);
