#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"

class CCreaturePositionLogic_Waypoint;

struct SLdrCreaturePositionLogic_Waypoint final : SLdrICreaturePositionLogic {
  SLdrCommonPositioningData mCommonPositioningData;
  float mArrivalDistance;
  bool mIgnoreHeight;

  SLdrCreaturePositionLogic_Waypoint();
  SLdrCreaturePositionLogic_Waypoint(SLdrCreaturePositionLogic_Waypoint&& other) = default;
  ~SLdrCreaturePositionLogic_Waypoint() override;
  SLdrCreaturePositionLogic_Waypoint& operator=(SLdrCreaturePositionLogic_Waypoint&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreaturePositionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreaturePositionLogic >& self) const override;
  rstl::auto_ptr< CCreaturePositionLogic_Waypoint > BuildTypedef(const rstl::rc_ptr< SLdrCreaturePositionLogic_Waypoint >& self) const;

  static void Load(SLdrCreaturePositionLogic_Waypoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositionLogic_Waypoint& from, SLdrCreaturePositionLogic_Waypoint& to);
  static SLdrCreaturePositionLogic_Waypoint MakeCopy(const SLdrCreaturePositionLogic_Waypoint& from);
};
CHECK_SIZEOF(SLdrCreaturePositionLogic_Waypoint, 0x18);
