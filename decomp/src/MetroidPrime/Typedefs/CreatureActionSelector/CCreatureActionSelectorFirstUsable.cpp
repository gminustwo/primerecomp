#include "MetroidPrime/Typedefs/CreatureActionSelector/CCreatureActionSelectorFirstUsable.hpp"

#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "float.h"

CCreatureActionSelectorFirstUsable::CCreatureActionSelectorFirstUsable(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureActionSelector(properties), mTimeSinceUsed(FLT_MAX) {}

CCreatureActionSelectorFirstUsable::~CCreatureActionSelectorFirstUsable() {}

TYPEDEF_CLASS_SOURCE(CreatureActionSelectorFirstUsable, 0xfe6c35fc)
TYPEDEF_CLASS_BUILDS(CreatureActionSelectorFirstUsable, CreatureActionSelector)

ICreatureAction* CCreatureActionSelectorFirstUsable::TrySelectAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  if (mTimeSinceUsed < GetData().mCooldown) {
    return nullptr;
  }
  for (int i = 0; i < actions.size(); ++i) {
    if ((candidates >> i & 1) != 0 && actions[i] && actions[i]->CanUseAction(mgr, evaluator, target)) {
      return actions[i].get();
    }
  }
  return nullptr;
}

ICreatureAction* CCreatureActionSelectorFirstUsable::TrySelectUsableAction(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, uint candidates,
    const IConditionEvaluator& evaluator, const CUseConditionTarget& target) const {
  return TrySelectAction(mgr, actions, candidates, evaluator, target);
}

void CCreatureActionSelectorFirstUsable::Reset() { mTimeSinceUsed = FLT_MAX; }

void CCreatureActionSelectorFirstUsable::Update(float dt) { mTimeSinceUsed += dt; }

void CCreatureActionSelectorFirstUsable::OnStartedAction() {}

void CCreatureActionSelectorFirstUsable::OnEndedUsedAction() { mTimeSinceUsed = 0.f; }
