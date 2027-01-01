#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPositionSplineControl.hpp"

class CTargetPositionSplineControl;

struct SLdrTargetPositionSplineControl final : SLdrIPositionSplineControl {
  CVector3f mTargetOffset;
  SLdrConvergence mConvergence;
  ELdrSplineTargetType mSplineTargetType;
  float mTargetThreshold;
  float mMaxSpeed;
  float mPredictionTime;
  bool mLocalOffset;
  bool mKeepHeight;
  bool mAllowInactiveTargets;
  bool mPredictTarget;
  bool mPredictHorizontalOnly;

  SLdrTargetPositionSplineControl();
  SLdrTargetPositionSplineControl(SLdrTargetPositionSplineControl&& other) = default;
  ~SLdrTargetPositionSplineControl() override;
  SLdrTargetPositionSplineControl& operator=(SLdrTargetPositionSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPositionSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPositionSplineControl >& self) const override;
  rstl::auto_ptr< CTargetPositionSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrTargetPositionSplineControl >& self) const;

  static void Load(SLdrTargetPositionSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPositionSplineControl& from, SLdrTargetPositionSplineControl& to);
  static SLdrTargetPositionSplineControl MakeCopy(const SLdrTargetPositionSplineControl& from);
};
CHECK_SIZEOF(SLdrTargetPositionSplineControl, 0x60);
