#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerDeathFall final : SGOComponentProperties {
  SLdrTriggerDeathFall();
  SLdrTriggerDeathFall(SLdrTriggerDeathFall&& other) = default;
  ~SLdrTriggerDeathFall() override;
  SLdrTriggerDeathFall& operator=(SLdrTriggerDeathFall&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTriggerDeathFall& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerDeathFall& from, SLdrTriggerDeathFall& to);
  static SLdrTriggerDeathFall MakeCopy(const SLdrTriggerDeathFall& from);
};
CHECK_SIZEOF(SLdrTriggerDeathFall, 0x8);
