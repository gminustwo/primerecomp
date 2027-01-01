#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLookAtOffset.hpp"

class CMotionPredictiveOrientationBehaviorData;

struct SLdrMotionPredictiveOrientationBehaviorData final : SLdrICameraBehaviorData {
  SLdrLookAtOffset mLookAtOffset;
  CMayaSpline mTurnSpline;
  SLdrConvergence mConvergence;
  CMayaSpline mConvergenceSpeedSpline;
  ELdrLookAtType mLookAtType;
  bool mUseMotionDirection;

  SLdrMotionPredictiveOrientationBehaviorData();
  SLdrMotionPredictiveOrientationBehaviorData(SLdrMotionPredictiveOrientationBehaviorData&& other) = default;
  ~SLdrMotionPredictiveOrientationBehaviorData() override;
  SLdrMotionPredictiveOrientationBehaviorData& operator=(SLdrMotionPredictiveOrientationBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CMotionPredictiveOrientationBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrMotionPredictiveOrientationBehaviorData >& self) const;

  static void Load(SLdrMotionPredictiveOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMotionPredictiveOrientationBehaviorData& from, SLdrMotionPredictiveOrientationBehaviorData& to);
  static SLdrMotionPredictiveOrientationBehaviorData MakeCopy(const SLdrMotionPredictiveOrientationBehaviorData& from);
};
CHECK_SIZEOF(SLdrMotionPredictiveOrientationBehaviorData, 0x158);
