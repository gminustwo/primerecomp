#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionSelfAction.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionSelfAction::CCreatureConditionSelfAction(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties), mActionsId(kInvalidUniqueId) {}

CCreatureConditionSelfAction::~CCreatureConditionSelfAction() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionSelfAction, 0x75f4c370)
TYPEDEF_CLASS_BUILDS(CreatureConditionSelfAction, CreatureCondition)

bool CCreatureConditionSelfAction::CacheRequiredComponents(const CStateManager& mgr, const CEntityGOC& entity) {
  mActionsId = entity.GetFirstComponentByComponentType(EGOComponentType(0x949e5bbe)); // CCreatureDeployActionBehaviorGOC
  return mActionsId != kInvalidUniqueId;
}

const CCreatureDeployActionBehaviorGOC* CCreatureConditionSelfAction::GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mActionsId));
}

void CCreatureConditionSelfAction::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  CacheRequiredComponents(mgr, entity);
}

bool CCreatureConditionSelfAction::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                          const CUseConditionTarget* target) const {
  const CCreatureDeployActionBehaviorGOC* actions =
      GetCreatureDeployActionBehaviorGOC(mgr);
  return actions->GetCurrentActionSequenceAnimType() == GetData().mActionSequenceAnim;
}
