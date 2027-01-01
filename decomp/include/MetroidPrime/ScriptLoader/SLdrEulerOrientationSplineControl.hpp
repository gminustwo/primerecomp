#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIOrientationSplineControl.hpp"

class CEulerOrientationSplineControl;

struct SLdrEulerOrientationSplineControl final : SLdrIOrientationSplineControl {
  CMayaSpline mX;
  CMayaSpline mY;
  CMayaSpline mZ;
  ELdrRotationOrder mRotationOrder;

  SLdrEulerOrientationSplineControl();
  SLdrEulerOrientationSplineControl(SLdrEulerOrientationSplineControl&& other) = default;
  ~SLdrEulerOrientationSplineControl() override;
  SLdrEulerOrientationSplineControl& operator=(SLdrEulerOrientationSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IOrientationSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIOrientationSplineControl >& self) const override;
  rstl::auto_ptr< CEulerOrientationSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrEulerOrientationSplineControl >& self) const;

  static void Load(SLdrEulerOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEulerOrientationSplineControl& from, SLdrEulerOrientationSplineControl& to);
  static SLdrEulerOrientationSplineControl MakeCopy(const SLdrEulerOrientationSplineControl& from);
};
CHECK_SIZEOF(SLdrEulerOrientationSplineControl, 0xb8);
