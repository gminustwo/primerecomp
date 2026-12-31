#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionUnobstructedPath.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionUnobstructedPath::CTargetPriorityCriterionUnobstructedPath(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionUnobstructedPath::~CTargetPriorityCriterionUnobstructedPath() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionUnobstructedPath, 0x8751ff7c)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionUnobstructedPath, TargetPriorityCriterion)

void CTargetPriorityCriterionUnobstructedPath::AdjustTargetPriority(const CStateManager& mgr,
                                                                    const CCreatureTargetingGOC& targeting,
                                                                    const CEntityGOC& entity,
                                                                    NActorTargeting::SPossibleTarget& target) const {
  if (!targeting.IsPathObstructed(target.mId)) {
    return;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  const float distanceSquared = (candidate->Placement().mTranslation - entity.Placement().mTranslation).MagSquared();
  const float candidateRadius = NActorTargeting::GetEntityRadius(mgr, *candidate);
  const float reach = candidateRadius + NActorTargeting::GetEntityRadius(mgr, entity) + 0.01f;
  if (distanceSquared > reach * reach) {
    target.mPriority -= mWeight;
  }
}
