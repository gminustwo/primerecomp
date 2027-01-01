#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CPredictiveYawOrientationBehaviorData;

struct SLdrPredictiveYawOrientationBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mYawConvergence;
  CMayaSpline mSpeedSpline;
  CMayaSpline mAngleSpline;
  CMayaSpline mTurnSpline;
  CMayaSpline mCombatSameSideSpline;
  CMayaSpline mCombatOtherSideSpline;
  SLdrConvergence mRateConvergence;
  float mWhiskerTime;
  float mMaxWhiskerLength;
  float mWhiskerRate;
  float mMinAngle;
  bool mUseHeading;

  SLdrPredictiveYawOrientationBehaviorData();
  SLdrPredictiveYawOrientationBehaviorData(SLdrPredictiveYawOrientationBehaviorData&& other) = default;
  ~SLdrPredictiveYawOrientationBehaviorData() override;
  SLdrPredictiveYawOrientationBehaviorData& operator=(SLdrPredictiveYawOrientationBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CPredictiveYawOrientationBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrPredictiveYawOrientationBehaviorData >& self) const;

  static void Load(SLdrPredictiveYawOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPredictiveYawOrientationBehaviorData& from, SLdrPredictiveYawOrientationBehaviorData& to);
  static SLdrPredictiveYawOrientationBehaviorData MakeCopy(const SLdrPredictiveYawOrientationBehaviorData& from);
};
CHECK_SIZEOF(SLdrPredictiveYawOrientationBehaviorData, 0x198);
