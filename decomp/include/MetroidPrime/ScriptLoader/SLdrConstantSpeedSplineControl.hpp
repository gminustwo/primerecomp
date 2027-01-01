#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPositionSplineControl.hpp"

class CConstantSpeedSplineControl;

struct SLdrConstantSpeedSplineControl final : SLdrIPositionSplineControl {
  float mSpeed;

  SLdrConstantSpeedSplineControl();
  SLdrConstantSpeedSplineControl(SLdrConstantSpeedSplineControl&& other) = default;
  ~SLdrConstantSpeedSplineControl() override;
  SLdrConstantSpeedSplineControl& operator=(SLdrConstantSpeedSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPositionSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPositionSplineControl >& self) const override;
  rstl::auto_ptr< CConstantSpeedSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrConstantSpeedSplineControl >& self) const;

  static void Load(SLdrConstantSpeedSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrConstantSpeedSplineControl& from, SLdrConstantSpeedSplineControl& to);
  static SLdrConstantSpeedSplineControl MakeCopy(const SLdrConstantSpeedSplineControl& from);
};
CHECK_SIZEOF(SLdrConstantSpeedSplineControl, 0x10);
