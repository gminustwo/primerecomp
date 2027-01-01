#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

struct SLdrCreatureCoverCombatBehavior final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mActions;
  rstl::rc_ptr< STypedefInterfaceProperties > mActionSelector;
  CVector3f mFiringOffset;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mCoverPointConditions;
  float mSearchRadius;
  float mMinTargetDistance;
  float mTurnThreshold;
  float mDirectionalTurnThreshold;
  float mMaxTargetAngle;
  float mMaxTargetDistance;
  float mDirectionalDistance;
  float mPathObstructionRadius;
  bool mStartsEnabled;
  bool mAbandonWhenExposed;
  bool mIgnoreCoverLimits;

  SLdrCreatureCoverCombatBehavior();
  SLdrCreatureCoverCombatBehavior(SLdrCreatureCoverCombatBehavior&& other) = default;
  ~SLdrCreatureCoverCombatBehavior() override;
  SLdrCreatureCoverCombatBehavior& operator=(SLdrCreatureCoverCombatBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureCoverCombatBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureCoverCombatBehavior& from, SLdrCreatureCoverCombatBehavior& to);
  static SLdrCreatureCoverCombatBehavior MakeCopy(const SLdrCreatureCoverCombatBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureCoverCombatBehavior, 0xa0);
