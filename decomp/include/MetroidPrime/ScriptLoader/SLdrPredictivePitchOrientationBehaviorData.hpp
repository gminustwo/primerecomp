#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CPredictivePitchOrientationBehaviorData;

struct SLdrPredictivePitchOrientationBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mSurfaceSpline;
  CMayaSpline mHeadingSpline;
  CMayaSpline mMotionSpline;
  SLdrConvergence mPitchConvergence;
  CMayaSpline mSpeedSpline;
  CMayaSpline mTurnSpline;
  SLdrConvergence mRateConvergence;
  float mCombatPitch;
  float mSecondaryTargetPitch;
  float mMaxSecondaryTargetDistance;
  bool mKeepOrientation;

  SLdrPredictivePitchOrientationBehaviorData();
  SLdrPredictivePitchOrientationBehaviorData(SLdrPredictivePitchOrientationBehaviorData&& other) = default;
  ~SLdrPredictivePitchOrientationBehaviorData() override;
  SLdrPredictivePitchOrientationBehaviorData& operator=(SLdrPredictivePitchOrientationBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CPredictivePitchOrientationBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrPredictivePitchOrientationBehaviorData >& self) const;

  static void Load(SLdrPredictivePitchOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPredictivePitchOrientationBehaviorData& from, SLdrPredictivePitchOrientationBehaviorData& to);
  static SLdrPredictivePitchOrientationBehaviorData MakeCopy(const SLdrPredictivePitchOrientationBehaviorData& from);
};
CHECK_SIZEOF(SLdrPredictivePitchOrientationBehaviorData, 0x190);
