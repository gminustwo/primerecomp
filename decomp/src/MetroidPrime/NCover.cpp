#include "MetroidPrime/NCover.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/Components/CCoverPointGOC.hpp"
#include "MetroidPrime/Components/CCreatureCoverCombatBehaviorGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"

static inline float Square(float value) { return value * value; }

const CCoverPointGOC* NCover::GetCoverPointReservedByEntity(const CStateManager& mgr, const CEntityGOC& entity) {
  if (const CAIPostOwnerGOC* const owner = FindComponent< CAIPostOwnerGOC >(mgr, entity, kGOC_AIPostOwner)) {
    return CCoverPointGOC::CastToConstPtr(owner->GetOwnedAIPost(mgr));
  }
  return nullptr;
}

rstl::optional_object< CTransform4f > NCover::GetFiringFromCoverTransformForEntity(const CStateManager& mgr,
                                                                                   const CEntityGOC& entity) {
  const CCreatureCoverCombatBehaviorGOC* const cover =
      FindComponent< CCreatureCoverCombatBehaviorGOC >(mgr, entity, kGOC_CreatureCoverCombatBehavior);
  if (cover != nullptr && cover->IsOnCoverPoint(mgr)) {
    return cover->GetFiringTransform(mgr);
  }
  return rstl::optional_object< CTransform4f >();
}

bool NCover::IsOnCoverPoint(const CStateManager& mgr, const CEntityGOC& entity) {
  static const float skMaxDistanceSquared = Square(1.f);
  if (const CCoverPointGOC* const point = GetCoverPointReservedByEntity(mgr, entity)) {
    return (point->EntityGOC()->Placement().mTranslation - entity.Placement().mTranslation).MagSquared() <=
           skMaxDistanceSquared;
  }
  return false;
}

void NCover::ForceEntityToSelectCoverPoint(CStateManager& mgr, CEntityGOC& entity, CCoverPointGOC& point) {
  if (CCreatureCoverCombatBehaviorGOC* const cover =
          FindComponent< CCreatureCoverCombatBehaviorGOC >(mgr, entity, kGOC_CreatureCoverCombatBehavior)) {
    cover->ForceSelectCoverPoint(mgr, point);
  }
}

void NCover::PrioritizeCoverPoint_Distance(SScoredCoverPoint& point, const CEntityGOC& entity, float radius) {
  const float distanceSquared =
      (point.mPoint->EntityGOC()->Placement().mTranslation - entity.Placement().mTranslation).MagSquared();
  point.mScore += CMath::Clamp(0.f, 1.f - distanceSquared / (radius * radius), 1.f) * 100.f;
}

void NCover::PrioritizeCoverPoint_ScoringEntityFacing(SScoredCoverPoint& point, const CEntityGOC& entity) {
  static const CRelAngle skMaxAngle = CRelAngle::FromDegrees(30.f);
  const CVector3f& position = point.mPoint->EntityGOC()->Placement().mTranslation;
  const CEntityGOC::SPlacement& placement = entity.Placement();
  const CVector2f delta(position.GetX() - placement.mTranslation.GetX(),
                        position.GetZ() - placement.mTranslation.GetZ());
  if (CVector2f::IsAngleBetweenLessThan(delta, CVector2f(placement.mTransform.Get(0, 2), placement.mTransform.Get(2, 2)),
                                        skMaxAngle)) {
    point.mScore += 3.f;
  }
}

void NCover::PrioritizeCoverPoint_FacingCombatTarget(SScoredCoverPoint& point, const CEntityGOC& target,
                                                     const CTransform4f& firingTransform) {
  const CVector3f& position = target.Placement().mTranslation;
  const CVector2f delta(position.GetX() - firingTransform.Get(0, 3), position.GetZ() - firingTransform.Get(2, 3));
  const float angle =
      CVector2f::GetAngleDiff(delta, CVector2f(firingTransform.Get(0, 2), firingTransform.Get(2, 2))) * 57.295776f;
  point.mScore += (1.f - CMath::Clamp(0.f, (angle - 20.f) / 60.f, 1.f)) * 10.f;
}
