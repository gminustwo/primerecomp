#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrISplineAdvancementControl.hpp"

class CWaypointSpeedControl;

struct SLdrWaypointSpeedControl final : SLdrISplineAdvancementControl {
  float mInitialPercentage;
  ELdrWaypointSpeedInterpolationMode mWaypointSpeedInterpolationMode;
  ELdrSplineAdvancementDirection mSplineAdvancementDirection;

  SLdrWaypointSpeedControl();
  SLdrWaypointSpeedControl(SLdrWaypointSpeedControl&& other) = default;
  ~SLdrWaypointSpeedControl() override;
  SLdrWaypointSpeedControl& operator=(SLdrWaypointSpeedControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ISplineAdvancementControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrISplineAdvancementControl >& self) const override;
  rstl::auto_ptr< CWaypointSpeedControl > BuildTypedef(const rstl::rc_ptr< SLdrWaypointSpeedControl >& self) const;

  static void Load(SLdrWaypointSpeedControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaypointSpeedControl& from, SLdrWaypointSpeedControl& to);
  static SLdrWaypointSpeedControl MakeCopy(const SLdrWaypointSpeedControl& from);
};
CHECK_SIZEOF(SLdrWaypointSpeedControl, 0x18);
