#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCommonDefiniteData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCoordinateSpaceBundle.hpp"

class CScriptedMotionControl_ScaleViaSpline;

struct SLdrScriptedMotionControl_ScaleViaSpline final : SLdrIScriptedMotionControl {
  SLdrScriptedMotionCommonDefiniteData mScriptedMotionCommonDefiniteData;
  CMayaSpline mUniformSpline;
  SLdrScriptedMotionCoordinateSpaceBundle mScriptedMotionCoordinateSpaceBundle;
  CMayaSpline mXSpline;
  CMayaSpline mYSpline;
  CMayaSpline mZSpline;
  bool mUniform;

  SLdrScriptedMotionControl_ScaleViaSpline();
  SLdrScriptedMotionControl_ScaleViaSpline(SLdrScriptedMotionControl_ScaleViaSpline&& other) = default;
  ~SLdrScriptedMotionControl_ScaleViaSpline() override;
  SLdrScriptedMotionControl_ScaleViaSpline& operator=(SLdrScriptedMotionControl_ScaleViaSpline&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptedMotionControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptedMotionControl >& self) const override;
  rstl::auto_ptr< CScriptedMotionControl_ScaleViaSpline > BuildTypedef(const rstl::rc_ptr< SLdrScriptedMotionControl_ScaleViaSpline >& self) const;

  static void Load(SLdrScriptedMotionControl_ScaleViaSpline& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionControl_ScaleViaSpline& from, SLdrScriptedMotionControl_ScaleViaSpline& to);
  static SLdrScriptedMotionControl_ScaleViaSpline MakeCopy(const SLdrScriptedMotionControl_ScaleViaSpline& from);
};
CHECK_SIZEOF(SLdrScriptedMotionControl_ScaleViaSpline, 0x120);
