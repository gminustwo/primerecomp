#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCommonDefiniteData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCoordinateSpaceBundle.hpp"

class CScriptedMotionControl_RotateViaSpline;

struct SLdrScriptedMotionControl_RotateViaSpline final : SLdrIScriptedMotionControl {
  SLdrScriptedMotionCommonDefiniteData mScriptedMotionCommonDefiniteData;
  SLdrScriptedMotionCoordinateSpaceBundle mScriptedMotionCoordinateSpaceBundle;
  CMayaSpline mSpline;
  ELdrScriptedMotionRelativeAxis mScriptedMotionRelativeAxis;

  SLdrScriptedMotionControl_RotateViaSpline();
  SLdrScriptedMotionControl_RotateViaSpline(SLdrScriptedMotionControl_RotateViaSpline&& other) = default;
  ~SLdrScriptedMotionControl_RotateViaSpline() override;
  SLdrScriptedMotionControl_RotateViaSpline& operator=(SLdrScriptedMotionControl_RotateViaSpline&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptedMotionControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptedMotionControl >& self) const override;
  rstl::auto_ptr< CScriptedMotionControl_RotateViaSpline > BuildTypedef(const rstl::rc_ptr< SLdrScriptedMotionControl_RotateViaSpline >& self) const;

  static void Load(SLdrScriptedMotionControl_RotateViaSpline& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionControl_RotateViaSpline& from, SLdrScriptedMotionControl_RotateViaSpline& to);
  static SLdrScriptedMotionControl_RotateViaSpline MakeCopy(const SLdrScriptedMotionControl_RotateViaSpline& from);
};
CHECK_SIZEOF(SLdrScriptedMotionControl_RotateViaSpline, 0x78);
