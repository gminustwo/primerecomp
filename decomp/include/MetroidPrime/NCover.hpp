#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/optional_object.hpp"

class CCoverPointGOC;
class CEntityGOC;
class CStateManager;

// Creatures behind cover.
namespace NCover {
struct SScoredCoverPoint { // the names of the fields are guesses
  inline explicit SScoredCoverPoint(CCoverPointGOC& point)
  : mPoint(&point)
  , mScore(0.f) {}
  inline bool operator<(const SScoredCoverPoint& other) const { return mScore > other.mScore; } // the best one first

  CCoverPointGOC* mPoint;
  float mScore;
};
CHECK_SIZEOF(SScoredCoverPoint, 0x10);

const CCoverPointGOC* GetCoverPointReservedByEntity(const CStateManager& mgr, const CEntityGOC& entity);
rstl::optional_object< CTransform4f > GetFiringFromCoverTransformForEntity(const CStateManager& mgr,
                                                                           const CEntityGOC& entity);
bool IsOnCoverPoint(const CStateManager& mgr, const CEntityGOC& entity);
void ForceEntityToSelectCoverPoint(CStateManager& mgr, CEntityGOC& entity, CCoverPointGOC& point);

// These add to a point's score.
void PrioritizeCoverPoint_Distance(SScoredCoverPoint& point, const CEntityGOC& entity, float radius);
void PrioritizeCoverPoint_ScoringEntityFacing(SScoredCoverPoint& point, const CEntityGOC& entity);
void PrioritizeCoverPoint_FacingCombatTarget(SScoredCoverPoint& point, const CEntityGOC& target,
                                             const CTransform4f& firingTransform);
} // namespace NCover
