#include "MetroidPrime/CActionCommon.hpp"

#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "float.h"

CActionCommon::CActionCommon(const SLdrCommonActionData& data)
: mData(&data)
, mTimeSinceAttempted(FLT_MAX)
, mTimeSinceStarted(FLT_MAX)
, mTimeSinceEndedUsed(FLT_MAX)
, mUses(0)
, mEnabled(data.mEnabled) {
  mSelectConditions.reserve(data.mSelectConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : data.mSelectConditions) {
    mSelectConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
  mUseConditions.reserve(data.mUseConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : data.mUseConditions) {
    mUseConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
  mCancelConditions.reserve(data.mCancelConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : data.mCancelConditions) {
    mCancelConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
}

CActionCommon::~CActionCommon() {}

// Without conditions of its own the ones to use it count.
bool CActionCommon::CanSelectAction(const CStateManager& mgr, const ICreatureAction& action,
                                    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  if (!mEnabled || mTimeSinceEndedUsed < mData->mCooldown || mUses >= mData->mMaxUses ||
      (mData->mTokenType.IsValid() && !evaluator.IsActionTokenAvailable(mgr, mData->mTokenType))) {
    return false;
  }
  if (mData->mSelectConditions.empty()) {
    return action.CanUseAction(mgr, evaluator, target);
  }
  for (int i = 0; i < mSelectConditions.size(); ++i) {
    if (mSelectConditions[i].get() && !mSelectConditions[i]->Passes(mgr, evaluator, &target)) {
      return false;
    }
  }
  return true;
}

bool CActionCommon::CanUseAction(const CStateManager& mgr, const ICreatureAction& action,
                                 const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  if (!mEnabled || mTimeSinceEndedUsed < mData->mCooldown || mUses >= mData->mMaxUses ||
      (mData->mTokenType.IsValid() && !evaluator.IsActionTokenAvailable(mgr, mData->mTokenType))) {
    return false;
  }
  for (int i = 0; i < mUseConditions.size(); ++i) {
    if (mUseConditions[i].get() && !mUseConditions[i]->Passes(mgr, evaluator, &target)) {
      return false;
    }
  }
  return true;
}

// Any of the conditions will do.
bool CActionCommon::CanCancelAction(const CStateManager& mgr, const ICreatureAction& action,
                                    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  if (mTimeSinceAttempted > mData->mAttemptTimeout && mTimeSinceStarted > mTimeSinceAttempted) {
    return true;
  }
  for (int i = 0; i < mCancelConditions.size(); ++i) {
    if (mCancelConditions[i].get() && mCancelConditions[i]->Passes(mgr, evaluator, &target)) {
      return true;
    }
  }
  return false;
}

void CActionCommon::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  NCreatureConditionUtils::InitializeConditionList(mgr, entity, mSelectConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, entity, mUseConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, entity, mCancelConditions);
}

void CActionCommon::Reset() {
  mTimeSinceAttempted = FLT_MAX;
  mTimeSinceStarted = FLT_MAX;
  mTimeSinceEndedUsed = FLT_MAX;
  mUses = 0;
  mEnabled = mData->mEnabled;
}

void CActionCommon::Update(float dt) {
  mTimeSinceAttempted += dt;
  mTimeSinceStarted += dt;
  mTimeSinceEndedUsed += dt;
}

void CActionCommon::OnAttemptedAction(const CStateManager& mgr) { mTimeSinceAttempted = 0.f; }

void CActionCommon::OnStartedAction(const CStateManager& mgr) { mTimeSinceStarted = 0.f; }

void CActionCommon::OnEndedUsedAction(const CStateManager& mgr) {
  mTimeSinceEndedUsed = 0.f;
  ++mUses;
}
