#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPositionSplineControl.hpp"

class CXYZPositionSplineControl;

struct SLdrXYZPositionSplineControl final : SLdrIPositionSplineControl {
  CMayaSpline mX;
  CMayaSpline mY;
  CMayaSpline mZ;
  bool mLocalSpace;
  bool mSplinesAreVelocity;

  SLdrXYZPositionSplineControl();
  SLdrXYZPositionSplineControl(SLdrXYZPositionSplineControl&& other) = default;
  ~SLdrXYZPositionSplineControl() override;
  SLdrXYZPositionSplineControl& operator=(SLdrXYZPositionSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPositionSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPositionSplineControl >& self) const override;
  rstl::auto_ptr< CXYZPositionSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrXYZPositionSplineControl >& self) const;

  static void Load(SLdrXYZPositionSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrXYZPositionSplineControl& from, SLdrXYZPositionSplineControl& to);
  static SLdrXYZPositionSplineControl MakeCopy(const SLdrXYZPositionSplineControl& from);
};
CHECK_SIZEOF(SLdrXYZPositionSplineControl, 0xb8);
