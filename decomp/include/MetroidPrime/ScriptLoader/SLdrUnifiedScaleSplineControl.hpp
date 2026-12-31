#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScaleSplineControl.hpp"

class CUnifiedScaleSplineControl;

struct SLdrUnifiedScaleSplineControl final : SLdrIScaleSplineControl {
  CMayaSpline mSpline;

  SLdrUnifiedScaleSplineControl();
  SLdrUnifiedScaleSplineControl(SLdrUnifiedScaleSplineControl&& other) = default;
  ~SLdrUnifiedScaleSplineControl() override;
  SLdrUnifiedScaleSplineControl& operator=(SLdrUnifiedScaleSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScaleSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScaleSplineControl >& self) const override;
  rstl::auto_ptr< CUnifiedScaleSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrUnifiedScaleSplineControl >& self) const;

  static void Load(SLdrUnifiedScaleSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUnifiedScaleSplineControl& from, SLdrUnifiedScaleSplineControl& to);
  static SLdrUnifiedScaleSplineControl MakeCopy(const SLdrUnifiedScaleSplineControl& from);
};
CHECK_SIZEOF(SLdrUnifiedScaleSplineControl, 0x40);
