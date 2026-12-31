#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionActorType.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CAiTargetGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NEntityUtils.hpp"

CCreatureConditionActorType::CCreatureConditionActorType(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties), mTargetTypes(GetData().mAiTargetType.mTypes) {}

CCreatureConditionActorType::~CCreatureConditionActorType() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionActorType, 0xa80fe573)
TYPEDEF_CLASS_BUILDS(CreatureConditionActorType, CreatureCondition)

void CCreatureConditionActorType::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionActorType::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                         const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  if (mTargetTypes.AnyBitsSet()) {
    const CGameObjectComponent* component =
        mgr.GetObjectManager().GetComponentById(target->GetEntityGOC()->GetFirstComponentByInterfaceType(
            mgr.GetObjectManager(), EComponentInterfaceType(0x9e20d0af)));
    if (component && static_cast< const CAiTargetGOC* >(component)->GetTargetTypes().AnyMatchingSetBits(mTargetTypes)) {
      return true;
    }
  }
  if (GetData().mIncludeProjectiles && target->GetEntityGOC()->IsProjectile()) {
    const IProjectileGOC* projectile = NEntityUtils::GetProjectileGOC(mgr, *target->GetEntityGOC());
    if (!projectile || projectile->IsWaitingForEndOfFlightEffect()) {
      return false;
    }
    return GetData().mIncludeProjectilesThatCannotBeEvaded || projectile->CanBeEvaded();
  }
  return false;
}
