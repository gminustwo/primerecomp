#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionPredictiveOrientationBehaviorData.hpp"

class CCombatPredictiveOrientationBehaviorData;

struct SLdrCombatPredictiveOrientationBehaviorData final : SLdrICameraBehaviorData {
  rstl::rc_ptr< SLdrMotionPredictiveOrientationBehaviorData > mMotionPredictiveData;
  TSLdrVector< CDataEnumValue > mTargetTypes;
  float x40_;
  float mMaxOffset;
  float mMinTargetDistance;
  float mMaxTargetDistance;
  float mSigma;
  int mTargetCount;

  SLdrCombatPredictiveOrientationBehaviorData();
  SLdrCombatPredictiveOrientationBehaviorData(SLdrCombatPredictiveOrientationBehaviorData&& other) = default;
  ~SLdrCombatPredictiveOrientationBehaviorData() override;
  SLdrCombatPredictiveOrientationBehaviorData& operator=(SLdrCombatPredictiveOrientationBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CCombatPredictiveOrientationBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrCombatPredictiveOrientationBehaviorData >& self) const;

  static void Load(SLdrCombatPredictiveOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatPredictiveOrientationBehaviorData& from, SLdrCombatPredictiveOrientationBehaviorData& to);
  static SLdrCombatPredictiveOrientationBehaviorData MakeCopy(const SLdrCombatPredictiveOrientationBehaviorData& from);
};
CHECK_SIZEOF(SLdrCombatPredictiveOrientationBehaviorData, 0x58);
