#include "MetroidPrime/Typedefs/CreatureActionSelector/CCreatureActionSelectorRandom.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "float.h"
#include "limits.h"
#include "rstl/reserved_vector.hpp"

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

CCreatureActionSelectorRandom::CCreatureActionSelectorRandom(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureActionSelector(properties), mTimeSinceUsed(FLT_MAX) {
  const TSLdrVector< SLdrCreatureActionSelectorRandomAction >& actions = GetData().mActions;
  mActions.reserve(actions.size());
  // Only the first of the entries for the same action counts.
  for (TSLdrVector< SLdrCreatureActionSelectorRandomAction >::const_iterator it = actions.begin(); it != actions.end();
       ++it) {
    bool known = false;
    for (TSLdrVector< SLdrCreatureActionSelectorRandomAction >::const_iterator other = actions.begin();
         other != it && !known; ++other) {
      known = other->mAction == it->mAction;
    }
    if (!known) {
      mActions.emplace_back(*it);
    }
  }
}

CCreatureActionSelectorRandom::~CCreatureActionSelectorRandom() {}

TYPEDEF_CLASS_SOURCE(CreatureActionSelectorRandom, 0xc027df1e)
TYPEDEF_CLASS_BUILDS(CreatureActionSelectorRandom, CreatureActionSelector)

ICreatureAction* CCreatureActionSelectorRandom::TrySelectAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  return TrySelectAction(mgr, actions, candidates, evaluator, target, kCS_Select);
}

ICreatureAction* CCreatureActionSelectorRandom::TrySelectUsableAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  return TrySelectAction(mgr, actions, candidates, evaluator, target, kCS_Use);
}

void CCreatureActionSelectorRandom::Reset() { mTimeSinceUsed = FLT_MAX; }

void CCreatureActionSelectorRandom::Update(float dt) { mTimeSinceUsed += dt; }

void CCreatureActionSelectorRandom::OnStartedAction() {}

void CCreatureActionSelectorRandom::OnEndedUsedAction() { mTimeSinceUsed = 0.f; }

ICreatureAction* CCreatureActionSelectorRandom::TrySelectAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target, EConditionSet conditions) const {
  if (mTimeSinceUsed < GetData().mCooldown) {
    return nullptr;
  }
  typedef rstl::reserved_vector< rstl::ncrc_ptr< ICreatureAction >, 16 > TUsable;
  TUsable usable;
  int priority = INT_MIN;
  for (int i = 0; i < actions.size(); ++i) {
    const ICreatureAction* action = (candidates >> i & 1) != 0 ? actions[i].get() : nullptr;
    if (!action || (action->GetPriority() < priority && GetData().mByPriority) ||
        !CanTakeAction(*action, mgr, evaluator, target, conditions)) {
      continue;
    }
    if (GetData().mByPriority && action->GetPriority() > priority) {
      usable.clear();
      priority = action->GetPriority();
    }
    usable.push_back(actions[i]);
  }

  // Not one that has been picked too many times in a row.
  const CCreatureDeployActionBehaviorGOC* behavior =
      FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, evaluator.GetEntityGOC(), 0x949e5bbe);
  if (GetData().mLimitTimesInARow && behavior && usable.size() > 1 && !behavior->GetHistory().empty()) {
    const rstl::reserved_circular_buffer< const ICreatureAction*, 6 >& history = behavior->GetHistory();
    int count = 1;
    while (count < history.size() && history[count] == history[0]) {
      ++count;
    }
    if (count >= GetData().mMaxTimesInARow) {
      for (TUsable::iterator it = usable.begin(); it != usable.end(); ++it) {
        if (it->get() == history[0]) {
          usable.erase(it, it + 1);
          break;
        }
      }
    }
  }
  if (usable.empty()) {
    return nullptr;
  }

  CRandom16& random = evaluator.GetEntityGOC().GetArea()->Random();
  if (mActions.size() > 0) {
    // Of each action's chances the first one whose condition passes counts; -1 without any.
    rstl::vector< int > chances;
    chances.assign(ulong(mActions.size()), -1);
    float total = 0.f;
    int count = 0;
    for (const SActionChance& action : mActions) {
      for (const rstl::ncrc_ptr< ICreatureAction >& candidate : usable) {
        if (!(candidate->GetCommonActionData().mAction == action.mData->mAction)) {
          continue;
        }
        int& chance = chances[int(&action - mActions.data())];
        if (chance < 0) {
          for (const rstl::auto_ptr< ICreatureCondition >& condition : action.mConditions) {
            if (!condition.get() ||
                NCreatureConditionUtils::CheckCreatureCondition(
                    mgr, *condition, evaluator.GetEntityGOC(), target.GetEntityGOC(),
                    rstl::optional_object< CTransform4f >(), rstl::optional_object< CTransform4f >())) {
              chance = int(&condition - action.mConditions.data());
              total += action.mData->mChances[chance].mWeight;
              break;
            }
          }
          if (chance < 0) {
            break;
          }
        }
        ++count;
      }
    }
    if (__builtin_fabsf(total) < 0.00001f && count == usable.size()) {
      return nullptr;
    }
    float number = random.Float();
    if (count == usable.size() || total > 1.f) {
      number = total * number;
    }
    for (const SActionChance& action : mActions) {
      const int chance = chances[int(&action - mActions.data())];
      if (chance < 0) {
        continue;
      }
      TUsable::iterator it = usable.begin();
      while (it != usable.end() && !((*it)->GetCommonActionData().mAction == action.mData->mAction)) {
        ++it;
      }
      if (it == usable.end()) {
        continue;
      }
      const float weight = action.mData->mChances[chance].mWeight;
      if (!(__builtin_fabsf(weight) < 0.00001f) && (weight > number || __builtin_fabsf(number - weight) < 0.00001f)) {
        return it->get();
      }
      while (it != usable.end()) {
        if ((*it)->GetCommonActionData().mAction == action.mData->mAction) {
          it = usable.erase(it, it + 1);
        } else {
          ++it;
        }
      }
      number -= weight;
    }
  }
  if (usable.empty()) {
    return nullptr;
  }
  return usable[random.Next() % usable.size()].get();
}

CCreatureActionSelectorRandom::SActionChance::SActionChance(const SLdrCreatureActionSelectorRandomAction& data)
: mData(&data) {
  mConditions.reserve(data.mChances.size());
  for (const SLdrCreatureActionSelectorRandomActionChance& chance : data.mChances) {
    mConditions.push_back(ICreatureCondition::BuildFromScriptData(
        reinterpret_cast< const rstl::rc_ptr< SLdrICreatureCondition >& >(chance.mCondition)));
  }
}
