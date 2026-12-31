#include "MetroidPrime/PathFinding/NCollisionAvoidance.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "MetroidPrime/PathFinding/CCollisionAvoidance.hpp"
#include "MetroidPrime/PathFinding/CCollisionAvoidanceConstraint.hpp"
#include "MetroidPrime/PathFinding/CVelocityObstacle.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFind.hpp"

static inline CVector2f Flat(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); } // the name is a guess

namespace NCollisionAvoidance {
float GetCollisionAvoidanceRadiusForEntity(const CStateManager& mgr, const CEntityGOC& entity) {
  if (const CPathFindGOC* const pathFind = FindComponent< CPathFindGOC >(mgr, entity, 0xd0368513)) {
    return pathFind->GetData().mPathFindRegionParameters.x20_;
  }
  if (const CCreatureBaseGOC* const creature = FindComponent< CCreatureBaseGOC >(mgr, entity, 0x986ad9ea)) {
    return creature->GetCollisionRadius();
  }
  return NActorTargeting::GetEntityRadius(mgr, entity);
}

CVector3f CalculateOptimizationVelocityForEntity(const CStateManager& mgr, const CEntityGOC& entity,
                                                 EOptimizationVelocityType type) {
  switch (type) {
  case EOptimizationVelocityType::kOVT_Preferred:
    return CalculatePreferredVelocityForEntity(mgr, entity);
  case EOptimizationVelocityType::kOVT_Current:
    return NProjectile::GetTargetVelocity(mgr, entity);
  default:
    return CVector3f::skZeroVector;
  }
}

CVector3f CalculatePreferredVelocityForEntity(const CStateManager& mgr, const CEntityGOC& entity) {
  if (entity.IsPlayer()) {
    return NPlayerUtils::GetPlayerDesiredVelocity(entity, mgr);
  }
  if (const CSteeringGOC* const steering = FindComponent< CSteeringGOC >(mgr, entity, 0x02c9d30b)) {
    const rstl::optional_object< CVector3f > velocity = steering->GetPreferredVelocity(mgr);
    if (velocity.valid()) {
      return *velocity;
    }
  }
  return NProjectile::GetTargetVelocity(mgr, entity);
}

void ApplyConstraintForDynamicObstacle(SCollisionAvoidanceAgent& agent, SCollisionAvoidanceAgent& other, float time,
                                       EApplyReciprocalConstraint reciprocal) {
  if (agent.mAvoidance == nullptr || (!agent.mAvoids && (reciprocal == kARC_No || !other.mAvoids))) {
    return;
  }
  if (close_enough(Flat(agent.mPosition), Flat(other.mPosition), 0.0001f) ||
      (agent.x30_ < 1e-5f && other.x30_ < 1e-5f)) {
    return;
  }
  const CVector2f toOther(other.mPosition.GetX() - agent.mPosition.GetX(),
                          other.mPosition.GetZ() - agent.mPosition.GetZ());
  const CVector2f velocity(agent.mVelocity.GetX() - other.mVelocity.GetX(),
                           agent.mVelocity.GetZ() - other.mVelocity.GetZ());
  const CVelocityObstacle obstacle(toOther, agent.mRadius + other.mRadius + CMath::FastMax(agent.x14_, other.x14_),
                                   time);
  const rstl::optional_object< CVelocityObstacle::SEdgePoint > edge = obstacle.CalculateClosestEdgePoint(velocity);
  if (!edge.valid()) {
    return;
  }

  // Both do a part of what it takes to get out.
  const CVector2f normal = edge->mNormal;
  const CVector2f change(edge->mPoint.GetX() - velocity.GetX(), edge->mPoint.GetY() - velocity.GetY());
  const float whole = agent.x30_ + other.x30_;
  const float part = agent.x30_ * FastReciprocalF(whole);
  if (agent.mAvoids) {
    const CVector2f current = Flat(agent.mVelocity);
    const CVector2f own = change * part;
    agent.mAvoidance->AddConstraint(CCollisionAvoidanceConstraint(
        CPlane2D(normal, CVector2f(current.GetX() + own.GetX(), current.GetY() + own.GetY())),
        CCollisionAvoidanceConstraint::kCT_Creature));
  }
  if (reciprocal == kARC_Yes && other.mAvoids && other.mAvoidance != nullptr) {
    const CVector2f current = Flat(other.mVelocity);
    const CVector2f rest = CVector2f(-change.GetX(), -change.GetY()) * (whole - part);
    other.mAvoidance->AddConstraint(CCollisionAvoidanceConstraint(
        CPlane2D(CVector2f(-normal.GetX(), -normal.GetY()),
                 CVector2f(current.GetX() + rest.GetX(), current.GetY() + rest.GetY())),
        CCollisionAvoidanceConstraint::kCT_Creature));
  }
}
} // namespace NCollisionAvoidance
