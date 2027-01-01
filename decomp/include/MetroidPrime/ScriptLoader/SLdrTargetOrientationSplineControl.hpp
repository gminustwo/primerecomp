#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIOrientationSplineControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrientationAxisFlags.hpp"

class CTargetOrientationSplineControl;

struct SLdrTargetOrientationSplineControl final : SLdrIOrientationSplineControl {
  CVector3f mTargetOffset;
  SLdrConvergence mConvergence;
  SLdrOrientationAxisFlags mOrientationAxisFlags;
  ELdrSplineTargetType mSplineTargetType;
  float mTargetThreshold;
  float mMaxTurnSpeed;
  float mPredictionTime;
  bool mLocalOffset;
  bool mKeepLevel;
  bool mAllowInactiveTargets;
  bool mPredictTarget;
  bool mPredictHorizontalOnly;

  SLdrTargetOrientationSplineControl();
  SLdrTargetOrientationSplineControl(SLdrTargetOrientationSplineControl&& other) = default;
  ~SLdrTargetOrientationSplineControl() override;
  SLdrTargetOrientationSplineControl& operator=(SLdrTargetOrientationSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IOrientationSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIOrientationSplineControl >& self) const override;
  rstl::auto_ptr< CTargetOrientationSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrTargetOrientationSplineControl >& self) const;

  static void Load(SLdrTargetOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetOrientationSplineControl& from, SLdrTargetOrientationSplineControl& to);
  static SLdrTargetOrientationSplineControl MakeCopy(const SLdrTargetOrientationSplineControl& from);
};
CHECK_SIZEOF(SLdrTargetOrientationSplineControl, 0x68);
