#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCommonDefiniteData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCoordinateSpaceBundle.hpp"

class CScriptedMotionControl_TranslateViaSpline;

struct SLdrScriptedMotionControl_TranslateViaSpline final : SLdrIScriptedMotionControl {
  SLdrScriptedMotionCommonDefiniteData mScriptedMotionCommonDefiniteData;
  SLdrScriptedMotionCoordinateSpaceBundle mScriptedMotionCoordinateSpaceBundle;
  CMayaSpline mXSpline;
  CMayaSpline mYSpline;
  CMayaSpline mZSpline;

  SLdrScriptedMotionControl_TranslateViaSpline();
  SLdrScriptedMotionControl_TranslateViaSpline(SLdrScriptedMotionControl_TranslateViaSpline&& other) = default;
  ~SLdrScriptedMotionControl_TranslateViaSpline() override;
  SLdrScriptedMotionControl_TranslateViaSpline& operator=(SLdrScriptedMotionControl_TranslateViaSpline&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptedMotionControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptedMotionControl >& self) const override;
  rstl::auto_ptr< CScriptedMotionControl_TranslateViaSpline > BuildTypedef(const rstl::rc_ptr< SLdrScriptedMotionControl_TranslateViaSpline >& self) const;

  static void Load(SLdrScriptedMotionControl_TranslateViaSpline& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionControl_TranslateViaSpline& from, SLdrScriptedMotionControl_TranslateViaSpline& to);
  static SLdrScriptedMotionControl_TranslateViaSpline MakeCopy(const SLdrScriptedMotionControl_TranslateViaSpline& from);
};
CHECK_SIZEOF(SLdrScriptedMotionControl_TranslateViaSpline, 0xe0);
