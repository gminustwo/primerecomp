#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionAiming.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureAimingGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionAiming::CCreatureConditionAiming(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionAiming::~CCreatureConditionAiming() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionAiming, 0x6419129d)
TYPEDEF_CLASS_BUILDS(CreatureConditionAiming, CreatureCondition)

void CCreatureConditionAiming::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionAiming::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                      const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const CCreatureAimingGOC* aiming = FindComponent< CCreatureAimingGOC >(mgr, evaluator.GetEntityGOC(), 0x87cf06df);
  return aiming && aiming->GetTimeAimingAtTarget() >= GetData().mMinTime;
}
