#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrISplineAdvancementControl.hpp"

class CPositionAtTimeSplineControl;

struct SLdrPositionAtTimeSplineControl final : SLdrISplineAdvancementControl {
  CMayaSpline mSpline;
  float mDuration;
  float mInitialTime;
  ELdrSplineAdvancementDirection mSplineAdvancementDirection;

  SLdrPositionAtTimeSplineControl();
  SLdrPositionAtTimeSplineControl(SLdrPositionAtTimeSplineControl&& other) = default;
  ~SLdrPositionAtTimeSplineControl() override;
  SLdrPositionAtTimeSplineControl& operator=(SLdrPositionAtTimeSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ISplineAdvancementControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrISplineAdvancementControl >& self) const override;
  rstl::auto_ptr< CPositionAtTimeSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrPositionAtTimeSplineControl >& self) const;

  static void Load(SLdrPositionAtTimeSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPositionAtTimeSplineControl& from, SLdrPositionAtTimeSplineControl& to);
  static SLdrPositionAtTimeSplineControl MakeCopy(const SLdrPositionAtTimeSplineControl& from);
};
CHECK_SIZEOF(SLdrPositionAtTimeSplineControl, 0x50);
