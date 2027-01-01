#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPositionSplineControl.hpp"

class CMotionSplineControl;

struct SLdrMotionSplineControl final : SLdrIPositionSplineControl {
  CMayaSpline mSpline;
  CVector3f mPostRotationOffset;
  bool mLocalOffset;
  bool mRelativeToStart;

  SLdrMotionSplineControl();
  SLdrMotionSplineControl(SLdrMotionSplineControl&& other) = default;
  ~SLdrMotionSplineControl() override;
  SLdrMotionSplineControl& operator=(SLdrMotionSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPositionSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPositionSplineControl >& self) const override;
  rstl::auto_ptr< CMotionSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrMotionSplineControl >& self) const;

  static void Load(SLdrMotionSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMotionSplineControl& from, SLdrMotionSplineControl& to);
  static SLdrMotionSplineControl MakeCopy(const SLdrMotionSplineControl& from);
};
CHECK_SIZEOF(SLdrMotionSplineControl, 0x50);
