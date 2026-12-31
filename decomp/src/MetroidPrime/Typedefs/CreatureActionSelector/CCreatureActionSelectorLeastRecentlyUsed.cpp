#include "MetroidPrime/Typedefs/CreatureActionSelector/CCreatureActionSelectorLeastRecentlyUsed.hpp"

#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "float.h"
#include "limits.h"

// The name is a guess.
static inline bool CanTakeAction(const ICreatureAction& action, const CStateManager& mgr,
                                 const IConditionEvaluator& evaluator, const CUseConditionTarget& target,
                                 ICreatureActionSelector::EConditionSet conditions) {
  switch (conditions) {
  case ICreatureActionSelector::kCS_Select:
    return action.CanSelectAction(mgr, evaluator, target);
  case ICreatureActionSelector::kCS_Use:
    return action.CanUseAction(mgr, evaluator, target);
  default:
    return false;
  }
}

CCreatureActionSelectorLeastRecentlyUsed::CCreatureActionSelectorLeastRecentlyUsed(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureActionSelector(properties), mTimeSinceUsed(FLT_MAX) {}

CCreatureActionSelectorLeastRecentlyUsed::~CCreatureActionSelectorLeastRecentlyUsed() {}

TYPEDEF_CLASS_SOURCE(CreatureActionSelectorLeastRecentlyUsed, 0x0b4564bb)
TYPEDEF_CLASS_BUILDS(CreatureActionSelectorLeastRecentlyUsed, CreatureActionSelector)

ICreatureAction* CCreatureActionSelectorLeastRecentlyUsed::TrySelectAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  return TrySelectAction(mgr, actions, candidates, evaluator, target, kCS_Select);
}

ICreatureAction* CCreatureActionSelectorLeastRecentlyUsed::TrySelectUsableAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  return TrySelectAction(mgr, actions, candidates, evaluator, target, kCS_Use);
}

void CCreatureActionSelectorLeastRecentlyUsed::Reset() { mTimeSinceUsed = FLT_MAX; }

void CCreatureActionSelectorLeastRecentlyUsed::Update(float dt) { mTimeSinceUsed += dt; }

void CCreatureActionSelectorLeastRecentlyUsed::OnStartedAction() {}

void CCreatureActionSelectorLeastRecentlyUsed::OnEndedUsedAction() { mTimeSinceUsed = 0.f; }

ICreatureAction* CCreatureActionSelectorLeastRecentlyUsed::TrySelectAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target, EConditionSet conditions) const {
  if (mTimeSinceUsed < GetData().mCooldown) {
    return nullptr;
  }
  ICreatureAction* best = nullptr;
  float longest = -FLT_MAX;
  int priority = INT_MIN;
  for (int i = 0; i < actions.size(); ++i) {
    ICreatureAction* action = (candidates >> i & 1) != 0 ? actions[i].get() : nullptr;
    if (!action) {
      continue;
    }
    const float time = action->GetTimeSinceAttemptedAction();
    if (GetData().mByPriority) {
      if ((action->GetPriority() > priority || (action->GetPriority() == priority && time > longest)) &&
          CanTakeAction(*action, mgr, evaluator, target, conditions)) {
        priority = action->GetPriority();
        longest = time;
        best = action;
      }
    } else if (time > longest && CanTakeAction(*action, mgr, evaluator, target, conditions)) {
      longest = time;
      best = action;
    }
  }
  return best;
}
