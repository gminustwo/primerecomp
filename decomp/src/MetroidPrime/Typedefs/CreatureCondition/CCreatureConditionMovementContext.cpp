#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionMovementContext.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionMovementContext::CCreatureConditionMovementContext(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionMovementContext::~CCreatureConditionMovementContext() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionMovementContext, 0xd988ff87)
TYPEDEF_CLASS_BUILDS(CreatureConditionMovementContext, CreatureCondition)

void CCreatureConditionMovementContext::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionMovementContext::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                               const CUseConditionTarget* target) const {
  const CCreatureMovementGOC* movement =
      FindComponent< CCreatureMovementGOC >(mgr, evaluator.GetEntityGOC(), 0xa60a6693);
  return movement && movement->GetMovementContext() == GetData().mMovementContext;
}
