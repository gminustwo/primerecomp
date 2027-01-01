#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScaleSplineControl.hpp"

class CScaleSplineControl;

struct SLdrScaleSplineControl final : SLdrIScaleSplineControl {
  CMayaSpline mX;
  CMayaSpline mY;
  CMayaSpline mZ;

  SLdrScaleSplineControl();
  SLdrScaleSplineControl(SLdrScaleSplineControl&& other) = default;
  ~SLdrScaleSplineControl() override;
  SLdrScaleSplineControl& operator=(SLdrScaleSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScaleSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScaleSplineControl >& self) const override;
  rstl::auto_ptr< CScaleSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrScaleSplineControl >& self) const;

  static void Load(SLdrScaleSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScaleSplineControl& from, SLdrScaleSplineControl& to);
  static SLdrScaleSplineControl MakeCopy(const SLdrScaleSplineControl& from);
};
CHECK_SIZEOF(SLdrScaleSplineControl, 0xb0);
