#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionFactionResponse.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NFaction.hpp"

CTargetPriorityCriterionFactionResponse::CTargetPriorityCriterionFactionResponse(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionFactionResponse::~CTargetPriorityCriterionFactionResponse() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionFactionResponse, 0x7cc0eaa2)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionFactionResponse, TargetPriorityCriterion)

void CTargetPriorityCriterionFactionResponse::AdjustTargetPriority(const CStateManager& mgr,
                                                                   const CCreatureTargetingGOC& targeting,
                                                                   const CEntityGOC& entity,
                                                                   NActorTargeting::SPossibleTarget& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  if (NFaction::HasResponseToAnyFaction(mgr.GetObjectManager(), entity, *candidate,
                                        NFaction::EResponse(GetData().mResponse))) {
    target.mPriority += mWeight;
  }
}
