#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSecondaryTargetFraming.hpp"

class CFrameTargetBoundsPositionBehaviorData;

struct SLdrFrameTargetBoundsPositionBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mLeadSpeedSpline;
  CMayaSpline mLeadAngleSpline;
  CMayaSpline mLeadTurnSpline;
  SLdrConvergence mLeadConvergence;
  CMayaSpline mLeadRateSpeedSpline;
  CMayaSpline mLeadRateTurnSpline;
  CMayaSpline mPitchSpline;
  SLdrConvergence mDistanceConvergence;
  SLdrSecondaryTargetFraming mSecondaryTargetFraming;
  CVector3f mBoundsBlendTime;
  float mFrameBottom;
  float mFrameTop;
  float mFrameLeft;
  float mFrameRight;
  float mCombatFrameBottom;
  float mCombatFrameTop;
  float mCombatFrameLeft;
  float mCombatFrameRight;
  float mMaxCombatLead;
  float mCombatLeadRate;
  float mMinDistance;
  float mMoveInRate;
  float mMoveOutRate;
  bool mUseCombatFrame;
  bool mLeadTarget;
  bool mLeadVertically;
  bool mFrameSecondaryTargets;

  SLdrFrameTargetBoundsPositionBehaviorData();
  SLdrFrameTargetBoundsPositionBehaviorData(SLdrFrameTargetBoundsPositionBehaviorData&& other) = default;
  ~SLdrFrameTargetBoundsPositionBehaviorData() override;
  SLdrFrameTargetBoundsPositionBehaviorData& operator=(SLdrFrameTargetBoundsPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFrameTargetBoundsPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFrameTargetBoundsPositionBehaviorData >& self) const;

  static void Load(SLdrFrameTargetBoundsPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFrameTargetBoundsPositionBehaviorData& from, SLdrFrameTargetBoundsPositionBehaviorData& to);
  static SLdrFrameTargetBoundsPositionBehaviorData MakeCopy(const SLdrFrameTargetBoundsPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrFrameTargetBoundsPositionBehaviorData, 0x208);
