#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionDistance.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionDistance::CTargetPriorityCriterionDistance(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionDistance::~CTargetPriorityCriterionDistance() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionDistance, 0x2fb4702c)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionDistance, TargetPriorityCriterion)

void CTargetPriorityCriterionDistance::AdjustTargetPriority(const CStateManager& mgr,
                                                            const CCreatureTargetingGOC& targeting,
                                                            const CEntityGOC& entity,
                                                            NActorTargeting::SPossibleTarget& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  const CEntityGOC* from = &entity;
  if (GetData().mFromPlayer) {
    from = mgr.GameData()->GetPlayer();
    if (from == nullptr) {
      return;
    }
  }
  const float distanceSquared = (candidate->Placement().mTranslation - from->Placement().mTranslation).MagSquared();
  float nearness = CMath::Clamp(0.f, 1.f - distanceSquared / (GetData().mMaxDistance * GetData().mMaxDistance), 1.f);
  if (GetData().mPreferFar) {
    nearness = CMath::Clamp(0.f, 1.f - nearness, 1.f);
  }
  target.mPriority += nearness * mWeight;
}
