#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriteriaEvadeCreature.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureEvadeBehaviorGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriteriaEvadeCreature::CTargetPriorityCriteriaEvadeCreature(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriteriaEvadeCreature::~CTargetPriorityCriteriaEvadeCreature() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriteriaEvadeCreature, 0x2b3c7c2a)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriteriaEvadeCreature, TargetPriorityCriterion)

void CTargetPriorityCriteriaEvadeCreature::AdjustTargetPriority(const CStateManager& mgr,
                                                                const CCreatureTargetingGOC& targeting,
                                                                const CEntityGOC& entity,
                                                                NActorTargeting::SPossibleTarget& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  const TUniqueId id = candidate->GetFirstComponentByComponentType(EGOComponentType(0xc062fd1a));
  if (id == kInvalidUniqueId) {
    return;
  }
  const CGameObjectComponent* found = const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id);
  if (found != nullptr && static_cast< const CCreatureEvadeBehaviorGOC* >(found)->CanEvade()) {
    target.mPriority += mWeight;
  }
}
