#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionArmor.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureArmorGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionArmor::CTargetPriorityCriterionArmor(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionArmor::~CTargetPriorityCriterionArmor() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionArmor, 0xb3020202)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionArmor, TargetPriorityCriterion)

void CTargetPriorityCriterionArmor::AdjustTargetPriority(const CStateManager& mgr,
                                                         const CCreatureTargetingGOC& targeting,
                                                         const CEntityGOC& entity,
                                                         NActorTargeting::SPossibleTarget& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  const TUniqueId id = candidate->GetFirstComponentByComponentType(EGOComponentType(0x1f969d66));
  if (id == kInvalidUniqueId) {
    return;
  }
  const CGameObjectComponent* found = const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id);
  if (found != nullptr && static_cast< const CCreatureArmorGOC* >(found)->GetArmor() > 0.f) {
    target.mPriority += mWeight;
  }
}
