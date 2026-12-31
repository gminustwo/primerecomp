#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIOrientationSplineControl.hpp"

class CWaypointOrientationSplineControl;

struct SLdrWaypointOrientationSplineControl final : SLdrIOrientationSplineControl {
  SLdrWaypointOrientationSplineControl();
  SLdrWaypointOrientationSplineControl(SLdrWaypointOrientationSplineControl&& other) = default;
  ~SLdrWaypointOrientationSplineControl() override;
  SLdrWaypointOrientationSplineControl& operator=(SLdrWaypointOrientationSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IOrientationSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIOrientationSplineControl >& self) const override;
  rstl::auto_ptr< CWaypointOrientationSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrWaypointOrientationSplineControl >& self) const;

  static void Load(SLdrWaypointOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaypointOrientationSplineControl& from, SLdrWaypointOrientationSplineControl& to);
  static SLdrWaypointOrientationSplineControl MakeCopy(const SLdrWaypointOrientationSplineControl& from);
};
CHECK_SIZEOF(SLdrWaypointOrientationSplineControl, 0x8);
