#pragma once

#include "Kyoto/Math/CFilteredRandomGaussian.hpp"
#include "Kyoto/Math/CPlane2D.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/PathFinding/CCollisionAvoidanceConstraint.hpp"
#include "MetroidPrime/PathFinding/CStaticObstacle.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPathFindSearch;
class CPFNode;
class CRandom16;

// Finds the velocity closest to the wanted one with which nothing collides: optimal reciprocal collision avoidance.
class CCollisionAvoidance {
public:
  struct SIntersectionInfo {
    inline SIntersectionInfo(const CVector2f& point, const CPlane2D& plane) : mPoint(point), mPlane(plane) {}

    CVector2f mPoint;
    CPlane2D mPlane;
  };
  typedef rstl::growable_reserved_vector< SIntersectionInfo, 64 > TIntersections; // the names are guesses
  typedef rstl::growable_reserved_vector< CCollisionAvoidanceConstraint, 64 > TConstraints;
  typedef rstl::growable_reserved_vector< CPlane2D, 64 > TPlanes;

  CCollisionAvoidance();
  ~CCollisionAvoidance();

  void Reset();
  void AddConstraint(const CCollisionAvoidanceConstraint& constraint);
  void SortConstraints(CRandom16& rand); // the obstacles come first
  bool ShouldUpdateStaticObstacleEdges(const CVector3f& position) const;
  void UpdateStaticObstacleEdges(CPathFindSearch& search, const CVector3f& position, float radius, float height);
  void ApplyConstraintsForStaticObstacles(const CVector2f& position, float radius, float time);
  // Nothing when there is none.
  const rstl::optional_object< CVector2f > CalculateOptimalVelocity(const CVector2f& preferred, float maxSpeed,
                                                                    bool allowPenetration) const;
  void UpdateRandomOffset(CRandom16& rand, float scale);
  // The game inlines these; the names are guesses.
  inline void ClearConstraints() { mConstraints.clear(); }
  inline bool HasConstraints() const { return !mConstraints.empty(); }

private:
  bool CloseToEdge(const CVector3f& position, float distanceSquared, const CPFNode& start, const CPFNode& end) const;
  bool PointIsWithinMaxVelocity(const CVector2f& point, float maxSpeed) const;
  bool PointIsInFrontOfHalfPlanes(const CVector2f& point, int count) const;
  void UpdateIntersectionInfo(TIntersections& intersections, const TConstraints& constraints, int index,
                              float maxSpeed) const;
  void UpdateIntersectionInfo(TIntersections& intersections, const TPlanes& planes, int index, float maxSpeed) const;
  bool AddCircleIntersectionInfo(TIntersections& intersections, const CPlane2D& plane, float maxSpeed) const;
  bool AddPlaneIntersectionInfo(TIntersections& intersections, const CPlane2D& plane, const CPlane2D& other,
                                float maxSpeed) const;
  CVector2f ApplyRandomOffsetToOptimalVelocity(const CVector2f& velocity, const CPlane2D& plane,
                                               const CVector2f& preferred, float maxSpeed) const;
  // The one with the least penetration, when the constraints from this one on leave none.
  const rstl::optional_object< CVector2f > CalculateOptimalVelocityInDenseConditions(const CVector2f& velocity,
                                                                                     int first, float maxSpeed) const;
  void EvaluatePenetrationAtPointForBestPick(const CVector2f& point, int last, CVector2f& best,
                                             float& leastPenetration) const;
  float CalculateMaxPenetrationAtPoint(const CVector2f& point, int last) const;

  TConstraints mConstraints;
  rstl::growable_reserved_vector< CStaticObstacle::SCAEdge, 64 > mStaticObstacleEdges;
  rstl::optional_object< CVector3f > mStaticObstaclePosition; // of the last update
  CFilteredRandomGaussian mRandom;
  float mRandomOffset;
};
CHECK_SIZEOF(CCollisionAvoidance::SIntersectionInfo, 0x14);
CHECK_SIZEOF(CCollisionAvoidance, 0xc80);
