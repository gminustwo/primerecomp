#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreaturePositionLogic_WaypointScripting final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrCreaturePositionLogic_WaypointScripting();
  SLdrCreaturePositionLogic_WaypointScripting(SLdrCreaturePositionLogic_WaypointScripting&& other) = default;
  ~SLdrCreaturePositionLogic_WaypointScripting() override;
  SLdrCreaturePositionLogic_WaypointScripting& operator=(SLdrCreaturePositionLogic_WaypointScripting&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreaturePositionLogic_WaypointScripting& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositionLogic_WaypointScripting& from, SLdrCreaturePositionLogic_WaypointScripting& to);
  static SLdrCreaturePositionLogic_WaypointScripting MakeCopy(const SLdrCreaturePositionLogic_WaypointScripting& from);
};
CHECK_SIZEOF(SLdrCreaturePositionLogic_WaypointScripting, 0x10);
