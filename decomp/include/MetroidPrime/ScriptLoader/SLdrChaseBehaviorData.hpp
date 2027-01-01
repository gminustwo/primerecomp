#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CChaseBehaviorData;

struct SLdrChaseBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mDistanceSpline;
  SLdrConvergence mHeightConvergence;
  SLdrConvergence mDesiredDistanceConvergence;
  SLdrConvergence mDistanceConvergence;
  SLdrConvergence mHeadingConvergence;
  CMayaSpline mHeadingSpeedSpline;
  CMayaSpline mHeadingAngleSpline;
  CMayaSpline mHeadingTurnSpline;
  float mHeight;
  float mCombatHeight;
  float mDistance;
  float mCombatDistance;
  float mExtraCombatDistance;
  float mMaxDistance;
  float mRunAngle;
  float mRunRate;
  float mRunDelay;
  float mMinHeadingAngle;

  SLdrChaseBehaviorData();
  SLdrChaseBehaviorData(SLdrChaseBehaviorData&& other) = default;
  ~SLdrChaseBehaviorData() override;
  SLdrChaseBehaviorData& operator=(SLdrChaseBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CChaseBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrChaseBehaviorData >& self) const;

  static void Load(SLdrChaseBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChaseBehaviorData& from, SLdrChaseBehaviorData& to);
  static SLdrChaseBehaviorData MakeCopy(const SLdrChaseBehaviorData& from);
};
CHECK_SIZEOF(SLdrChaseBehaviorData, 0x1d0);
