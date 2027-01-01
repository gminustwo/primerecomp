#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionMoveDirection.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionMoveDirection::CCreatureConditionMoveDirection(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionMoveDirection::~CCreatureConditionMoveDirection() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionMoveDirection, 0x8c7db178)
TYPEDEF_CLASS_BUILDS(CreatureConditionMoveDirection, CreatureCondition)

void CCreatureConditionMoveDirection::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionMoveDirection::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                             const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const CCreatureMovementGOC* movement =
      FindComponent< CCreatureMovementGOC >(mgr, evaluator.GetEntityGOC(), 0xa60a6693);
  return movement && movement->GetMovementDirection() == GetData().mMovementDirection;
}
