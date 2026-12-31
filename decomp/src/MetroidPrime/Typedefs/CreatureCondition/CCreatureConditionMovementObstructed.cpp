#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionMovementObstructed.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionMovementObstructed::CCreatureConditionMovementObstructed(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionMovementObstructed::~CCreatureConditionMovementObstructed() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionMovementObstructed, 0x626ce52b)
TYPEDEF_CLASS_BUILDS(CreatureConditionMovementObstructed, CreatureCondition)

void CCreatureConditionMovementObstructed::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionMovementObstructed::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                  const CUseConditionTarget* target) const {
  const CCollisionLogicGOC* collision = FindComponent< CCollisionLogicGOC >(mgr, evaluator.GetEntityGOC(), 0x4368e960);
  return collision && collision->DesiredMovementIsObstructed();
}
