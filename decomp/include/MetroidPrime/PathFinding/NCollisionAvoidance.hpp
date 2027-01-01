#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CCollisionAvoidance;
class CEntityGOC;
class CPathFindSearch;
class CStateManager;

namespace NCollisionAvoidance {
// The names of the values are guesses.
enum class EOptimizationVelocityType : int { kOVT_None, kOVT_Preferred, kOVT_Current };
enum EApplyReciprocalConstraint { kARC_No, kARC_Yes };

// Someone who stays out of the others' way, or whom the others avoid. The names of the fields are guesses.
struct SCollisionAvoidanceAgent {
  inline SCollisionAvoidanceAgent(CCollisionAvoidance* avoidance, CPathFindSearch* search, float radius, float x14,
                                  const CVector3f& position, const CVector3f& velocity, float x30, bool avoids)
  : mAvoidance(avoidance)
  , mSearch(search)
  , mRadius(radius)
  , x14_(x14)
  , mPosition(position)
  , mVelocity(velocity)
  , x30_(x30)
  , mAvoids(avoids) {}

  CCollisionAvoidance* mAvoidance;
  CPathFindSearch* mSearch;
  float mRadius;
  float x14_;
  CVector3f mPosition;
  CVector3f mVelocity;
  float x30_;
  bool mAvoids;
};
CHECK_SIZEOF(SCollisionAvoidanceAgent, 0x38);

float GetCollisionAvoidanceRadiusForEntity(const CStateManager& mgr, const CEntityGOC& entity);
CVector3f CalculateOptimizationVelocityForEntity(const CStateManager& mgr, const CEntityGOC& entity,
                                                 EOptimizationVelocityType type);
CVector3f CalculatePreferredVelocityForEntity(const CStateManager& mgr, const CEntityGOC& entity);
void ApplyConstraintForDynamicObstacle(SCollisionAvoidanceAgent& agent, SCollisionAvoidanceAgent& other, float time,
                                       EApplyReciprocalConstraint reciprocal);
} // namespace NCollisionAvoidance
