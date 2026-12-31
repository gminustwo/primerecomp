#include "MetroidPrime/PathFinding/CCollisionAvoidance.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "rstl/algorithm.hpp"

static inline CVector2f operator+(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() + b.GetX(), a.GetY() + b.GetY());
}

static inline CVector2f operator-(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() - b.GetX(), a.GetY() - b.GetY());
}

// What it looks for near the edges. The names are guesses.
struct SStaticObstacleSettings {
  inline SStaticObstacleSettings() : mIgnoreObstructions(true), mUpdateDistanceSquared(25.f) {}

  bool mIgnoreObstructions;
  float mUpdateDistanceSquared;
  SPathFindObstructionEntityIdSet mObstructionEntities;
};
static const SStaticObstacleSettings skStaticObstacles;

static const float kSpeedTolerance = 0.0001f;
static const float kHeightTolerance = 0.001f;

CCollisionAvoidance::CCollisionAvoidance() : mRandomOffset(0.f) {}

CCollisionAvoidance::~CCollisionAvoidance() {}

void CCollisionAvoidance::Reset() {
  mConstraints.clear();
  mStaticObstacleEdges.clear();
  mStaticObstaclePosition.clear();
  mRandomOffset = 0.f;
}

void CCollisionAvoidance::AddConstraint(const CCollisionAvoidanceConstraint& constraint) {
  mConstraints.reserve_by_double_for_push_back_if_overflowed();
  mConstraints.push_back(constraint);
}

namespace {
struct SComesBefore {
  bool operator()(const CCollisionAvoidanceConstraint& a, const CCollisionAvoidanceConstraint& b) const {
    return a.GetType() > b.GetType();
  }
};
} // namespace

void CCollisionAvoidance::SortConstraints(CRandom16& rand) {
  rstl::sort(mConstraints.begin(), mConstraints.end(), SComesBefore());
}

bool CCollisionAvoidance::ShouldUpdateStaticObstacleEdges(const CVector3f& position) const {
  return !mStaticObstaclePosition.valid() ||
         (position - *mStaticObstaclePosition).MagSquared() >= skStaticObstacles.mUpdateDistanceSquared;
}

// The names are guesses.
static inline bool HasRoom(const CPFNode& node) {
  return node.Data() == nullptr ||
         !(CMath::FastMin(node.Data()->GetStaticRadius(), node.Data()->GetDynamicRadius()) <= 1.1920929e-7f);
}

static inline bool IsSameEdge(const CStaticObstacle::SCAEdge& edge, int start, int end) {
  return (edge.mStartNode == start && edge.mEndNode == end) || (edge.mStartNode == end && edge.mEndNode == start);
}

void CCollisionAvoidance::UpdateStaticObstacleEdges(CPathFindSearch& search, const CVector3f& position, float radius,
                                                    float height) {
  mStaticObstacleEdges.clear();
  const CAABox box(CVector3f(position.GetX() - radius, position.GetY() - height, position.GetZ() - radius),
                   CVector3f(position.GetX() + radius, position.GetY() + height, position.GetZ() + radius));
  CPFArea* const area = search.Area();
  if (area == nullptr) {
    return;
  }
  CPFArea::TRegions regions;
  area->FindRegionsWR(regions, box, 0x1ff, 0xff, true,
                      CPFArea::TObstructions(uchar(skStaticObstacles.mIgnoreObstructions ? 0xff : 0)),
                      skStaticObstacles.mObstructionEntities, CPFArea::ENearGroundCheckFilter(0),
                      CPFArea::kDR_Unknown1);
  if (regions.empty()) {
    return;
  }

  mStaticObstaclePosition = position;
  for (const CPFRegion* const region : regions) {
    const bool isKindOfRegion = (region->GetFlags() & 0xffff & search.GetRegionFlags()) != 0;
    const bool isForCreature = ((region->GetFlags() >> 16) & search.GetCreatureMask()) != 0;
    const bool isObstructed =
        region->HasAnyObstruction(search.GetIgnorableObstructions(), search.GetObstructionEntities());
    if (isKindOfRegion && !isObstructed && isForCreature) {
      // Its outer edges
      for (int i = 0; i < region->GetNumNodes(); ++i) {
        const CPFNode& start = region->GetNode(i);
        const CPFNode& end = region->GetNode((i + 1) % region->GetNumNodes());
        if (CloseToEdge(position, radius * radius, start, end) && !HasRoom(start) && !HasRoom(end) &&
            region->GetLinkForNode(i) == nullptr) {
          mStaticObstacleEdges.reserve_by_double_for_push_back_if_overflowed();
          mStaticObstacleEdges.push_back(
              CStaticObstacle::SCAEdge(start.GetPos(), end.GetPos(), start.GetDataIndex(), end.GetDataIndex()));
        }
      }
    } else {
      // All around those it can't enter, without the edges between two of them
      for (int i = 0; i < region->GetNumNodes(); ++i) {
        const CPFNode& start = region->GetNode(i);
        const CPFNode& end = region->GetNode((i + 1) % region->GetNumNodes());
        if (!CloseToEdge(position, radius * radius, start, end)) {
          continue;
        }
        CStaticObstacle::SCAEdge* it = mStaticObstacleEdges.begin().get_pointer();
        CStaticObstacle::SCAEdge* const last = mStaticObstacleEdges.end().get_pointer();
        while (it != last && !IsSameEdge(*it, start.GetDataIndex(), end.GetDataIndex())) {
          ++it;
        }
        if (it == last) {
          mStaticObstacleEdges.reserve_by_double_for_push_back_if_overflowed();
          mStaticObstacleEdges.push_back(
              CStaticObstacle::SCAEdge(start.GetPos(), end.GetPos(), start.GetDataIndex(), end.GetDataIndex()));
        } else {
          typedef rstl::growable_reserved_vector< CStaticObstacle::SCAEdge, 64 >::iterator TIterator;
          mStaticObstacleEdges.erase(TIterator(it), TIterator(it + 1));
        }
      }
    }
  }
}

bool CCollisionAvoidance::CloseToEdge(const CVector3f& position, float distanceSquared, const CPFNode& start,
                                      const CPFNode& end) const {
  const CVector3f edge = end.GetPos() - start.GetPos();
  const CVector3f offset = position - start.GetPos();
  const float lengthSquared = edge.MagSquared();
  CVector3f along(0.f, 0.f, 0.f);
  if (__builtin_fabsf(lengthSquared) != 0.f) {
    along = edge * (CVector3f::Dot(edge, offset) / lengthSquared);
  }
  return (offset - along).MagSquared() <= distanceSquared;
}

void CCollisionAvoidance::ApplyConstraintsForStaticObstacles(const CVector2f& position, float radius, float time) {
  for (const CStaticObstacle::SCAEdge& edge : mStaticObstacleEdges) {
    const CStaticObstacle obstacle(edge, position, radius, time);
    CPlane2D plane(CVector2f::skOneVector, 0.f);
    if (obstacle.CalculateEdgeHalfPlane(plane)) {
      AddConstraint(CCollisionAvoidanceConstraint(plane, CCollisionAvoidanceConstraint::kCT_StaticObstacle));
    }
  }
}

const rstl::optional_object< CVector2f >
CCollisionAvoidance::CalculateOptimalVelocity(const CVector2f& preferred, float maxSpeed, bool allowPenetration) const {
  if (maxSpeed < 0.00001f) {
    return CVector2f(0.f, 0.f);
  }
  CVector2f best = preferred;
  rstl::optional_object< CPlane2D > bestPlane; // it is on this line
  if (best.MagSquared() > maxSpeed * maxSpeed) {
    best = best.AsNormalizedOrZero() * maxSpeed;
  }

  int failed = -1;
  if (mConstraints.size() != 0) {
    TIntersections intersections;
    for (int i = 0; i < mConstraints.size(); ++i) {
      const CCollisionAvoidanceConstraint& constraint = mConstraints[i];
      if (!constraint.IsPenetratedByPoint(best)) {
        continue;
      }
      failed = i;
      if (constraint.InvalidatesVelocitySpace(maxSpeed)) {
        break;
      }
      const CVector2f closest = constraint.GetPlane().GetClosestPoint(preferred);
      if (PointIsWithinMaxVelocity(closest, maxSpeed) && PointIsInFrontOfHalfPlanes(closest, i)) {
        best = closest;
        bestPlane = constraint.GetPlane();
        failed = -1;
        continue;
      }
      UpdateIntersectionInfo(intersections, mConstraints, i, maxSpeed);
      for (const SIntersectionInfo& info : intersections) {
        if (PointIsInFrontOfHalfPlanes(info.mPoint, i) &&
            (failed >= 0 || (preferred - info.mPoint).MagSquared() < (preferred - best).MagSquared())) {
          best = info.mPoint;
          bestPlane = info.mPlane;
          failed = -1;
        }
      }
      if (failed >= 0) {
        break;
      }
    }
  }

  if (failed >= 0) {
    if (!allowPenetration) {
      return rstl::optional_object< CVector2f >();
    }
    return CalculateOptimalVelocityInDenseConditions(best, failed, maxSpeed);
  }
  if (bestPlane.valid()) {
    best = ApplyRandomOffsetToOptimalVelocity(best, *bestPlane, preferred, maxSpeed);
  }
  return best;
}

bool CCollisionAvoidance::PointIsWithinMaxVelocity(const CVector2f& point, float maxSpeed) const {
  return point.MagSquared() < (maxSpeed + kSpeedTolerance) * (maxSpeed + kSpeedTolerance);
}

bool CCollisionAvoidance::PointIsInFrontOfHalfPlanes(const CVector2f& point, int count) const {
  bool result = true;
  for (int i = 0; i < count && result; ++i) {
    result = !mConstraints[i].IsPenetratedByPoint(point);
  }
  return result;
}

void CCollisionAvoidance::UpdateIntersectionInfo(TIntersections& intersections, const TConstraints& constraints,
                                                 int index, float maxSpeed) const {
  intersections.clear();
  const CPlane2D& plane = constraints[index].GetPlane();
  if (AddCircleIntersectionInfo(intersections, plane, maxSpeed)) {
    for (int i = 0; i < index; ++i) {
      AddPlaneIntersectionInfo(intersections, plane, constraints[i].GetPlane(), maxSpeed);
    }
  }
}

void CCollisionAvoidance::UpdateIntersectionInfo(TIntersections& intersections, const TPlanes& planes, int index,
                                                 float maxSpeed) const {
  intersections.clear();
  const CPlane2D& plane = planes[index];
  if (AddCircleIntersectionInfo(intersections, plane, maxSpeed)) {
    for (int i = 0; i < index; ++i) {
      AddPlaneIntersectionInfo(intersections, plane, planes[i], maxSpeed);
    }
  }
}

// Where the line crosses the circle of the fastest velocities.
[[gnu::weak]] bool CCollisionAvoidance::AddCircleIntersectionInfo(TIntersections& intersections, const CPlane2D& plane,
                                                                  float maxSpeed) const {
  CVector2f first(0.f, 0.f);
  CVector2f second(0.f, 0.f);
  switch (CPlane2D::CalculatePlaneToCircleIntersection(plane, CVector2f::skZeroVector, maxSpeed, first, second)) {
  case 1:
    intersections.reserve_by_double_for_push_back_if_overflowed();
    intersections.push_back(SIntersectionInfo(first, plane));
    return true;
  case 2:
    intersections.reserve_by_double_for_push_back_if_overflowed();
    intersections.push_back(SIntersectionInfo(first, plane));
    intersections.reserve_by_double_for_push_back_if_overflowed();
    intersections.push_back(SIntersectionInfo(second, plane));
    return true;
  default:
    return false;
  }
}

bool CCollisionAvoidance::AddPlaneIntersectionInfo(TIntersections& intersections, const CPlane2D& plane,
                                                          const CPlane2D& other, float maxSpeed) const {
  CVector2f point(0.f, 0.f);
  if (CPlane2D::CalculatePlaneToPlaneIntersection(plane, other, point) && PointIsWithinMaxVelocity(point, maxSpeed)) {
    intersections.reserve_by_double_for_push_back_if_overflowed();
    intersections.push_back(SIntersectionInfo(point, plane));
    return true;
  }
  return false;
}

static inline bool IsSamePlane(const CPlane2D& a, const CPlane2D& b) {
  return a.GetConstant() == b.GetConstant() && a.GetNormal() == b.GetNormal();
}

// The one goes to the limit, and the other as far the same way. The name is a guess.
static inline void MoveBoth(CVector2f& point, CVector2f& other, const CVector2f& limit) {
  const CVector2f last = point;
  point = limit;
  other = CVector2f(other.GetX() - (limit.GetX() - last.GetX()), other.GetY() - (limit.GetY() - last.GetY()));
}

CVector2f CCollisionAvoidance::ApplyRandomOffsetToOptimalVelocity(const CVector2f& velocity, const CPlane2D& plane,
                                                                  const CVector2f& preferred, float maxSpeed) const {
  if (__builtin_fabsf(mRandomOffset) < 0.00001f || close_enough(velocity, preferred, 0.0001f)) {
    return velocity;
  }
  if (__builtin_fabsf(velocity.MagSquared() - maxSpeed * maxSpeed) < 0.00001f ||
      !PointIsWithinMaxVelocity(velocity, maxSpeed) || !PointIsInFrontOfHalfPlanes(velocity, mConstraints.size()) ||
      plane.GetHeight(velocity) > kHeightTolerance) {
    return velocity;
  }

  float offset = __builtin_fabsf(mRandomOffset);
  const float distanceSquared = (velocity - preferred).MagSquared();
  if (distanceSquared < mRandomOffset * mRandomOffset) {
    offset = CMath::SqrtF(distanceSquared);
  }
  const CVector2f along = CVector2f(-plane.GetNormal().GetY(), plane.GetNormal().GetX()) * offset;
  CVector2f left = velocity + along; // the names are guesses
  CVector2f right = velocity - along;
  if (!PointIsWithinMaxVelocity(left, maxSpeed) || !PointIsWithinMaxVelocity(right, maxSpeed)) {
    CVector2f first(0.f, 0.f);
    CVector2f second(0.f, 0.f);
    if (CPlane2D::CalculatePlaneToCircleIntersection(plane, CVector2f::skZeroVector, maxSpeed, first, second) != 2) {
      return velocity;
    }
    if ((first - velocity).MagSquared() < (second - velocity).MagSquared()) {
      MoveBoth(left, right, first);
    } else {
      MoveBoth(right, left, second);
    }
  }

  for (const CCollisionAvoidanceConstraint& constraint : mConstraints) {
    if (IsSamePlane(constraint.GetPlane(), plane)) {
      continue;
    }
    if (constraint.GetPlane().GetHeight(velocity) < kHeightTolerance) {
      return velocity;
    }
    const bool isLeft = constraint.IsPenetratedByPoint(left);
    if (!isLeft && !constraint.IsPenetratedByPoint(right)) {
      continue;
    }
    CVector2f limit(0.f, 0.f);
    if (!CPlane2D::CalculatePlaneToPlaneIntersection(plane, constraint.GetPlane(), limit)) {
      return velocity;
    }
    if (isLeft) {
      MoveBoth(left, right, limit);
    } else {
      MoveBoth(right, left, limit);
    }
  }
  return mRandomOffset >= 0.f ? left : right;
}

const rstl::optional_object< CVector2f >
CCollisionAvoidance::CalculateOptimalVelocityInDenseConditions(const CVector2f& velocity, int first,
                                                               float maxSpeed) const {
  if (mConstraints.size() == 0 || mConstraints[first].GetType() == CCollisionAvoidanceConstraint::kCT_StaticObstacle) {
    return rstl::optional_object< CVector2f >();
  }
  CVector2f best = velocity;
  float leastPenetration = 0.f;
  TIntersections intersections;
  TPlanes planes; // where it is as deep in this one as in one of those before
  for (int i = first; i < mConstraints.size(); ++i) {
    const CCollisionAvoidanceConstraint& constraint = mConstraints[i];
    if (constraint.GetType() == CCollisionAvoidanceConstraint::kCT_StaticObstacle) {
      return rstl::optional_object< CVector2f >();
    }
    const CPlane2D& plane = constraint.GetPlane();
    const float penetration = constraint.CalculatePenetrationAtPoint(best);
    if (!(penetration > leastPenetration)) {
      continue;
    }

    planes.clear();
    for (int j = 0; j < i; ++j) {
      const CPlane2D& other = mConstraints[j].GetPlane();
      if (IsSamePlane(plane, other)) {
        continue;
      }
      const bool isObstacle = mConstraints[j].GetType() == CCollisionAvoidanceConstraint::kCT_StaticObstacle;
      CVector2f point(0.f, 0.f);
      if (CPlane2D::CalculatePlaneToPlaneIntersection(plane, other, point)) {
        if (isObstacle) {
          planes.reserve_by_double_for_push_back_if_overflowed();
          planes.push_back(CPlane2D(other));
        } else {
          const CVector2f middle = (plane.GetNormal() + other.GetNormal()).AsNormalized();
          planes.reserve_by_double_for_push_back_if_overflowed();
          planes.push_back(CPlane2D(CVector2f(-middle.GetY(), middle.GetX()), point));
        }
        continue;
      }
      const bool isOpposite =
          !(__builtin_fabsf(CVector2f::Dot(plane.GetNormal(), other.GetNormal()) - 1.f) < 0.00001f);
      if (isObstacle) {
        if ((isOpposite ? -other.GetConstant() : other.GetConstant()) < plane.GetConstant()) {
          planes.reserve_by_double_for_push_back_if_overflowed();
          planes.push_back(CPlane2D(other));
        }
      } else if (isOpposite) {
        const CVector2f start = plane.GetNormal() * plane.GetConstant();
        const CVector2f end = other.GetNormal() * other.GetConstant();
        if (CVector2f::Dot(plane.GetNormal(), end - start) <= 0.f) {
          planes.reserve_by_double_for_push_back_if_overflowed();
          planes.push_back(CPlane2D(plane.GetNormal(), (plane.GetConstant() - other.GetConstant()) * 0.5f));
        }
      }
    }

    leastPenetration = penetration;
    if (constraint.InvalidatesVelocitySpace(maxSpeed)) {
      EvaluatePenetrationAtPointForBestPick(plane.GetNormal() * maxSpeed, i, best, leastPenetration);
    }
    for (int j = 0; j < planes.size(); ++j) {
      UpdateIntersectionInfo(intersections, planes, j, maxSpeed);
      for (int k = 0; k < intersections.size(); ++k) {
        EvaluatePenetrationAtPointForBestPick(CVector2f(intersections[k].mPoint), i, best, leastPenetration);
      }
    }
  }
  return best;
}

void CCollisionAvoidance::EvaluatePenetrationAtPointForBestPick(const CVector2f& point, int last,
                                                                       CVector2f& best,
                                                                       float& leastPenetration) const {
  const float penetration = CalculateMaxPenetrationAtPoint(point, last);
  if (penetration < leastPenetration) {
    best = point;
    leastPenetration = penetration;
  }
}

float CCollisionAvoidance::CalculateMaxPenetrationAtPoint(const CVector2f& point, int last) const {
  float result = 0.f;
  for (int i = 0; i <= last; ++i) {
    result = CMath::FastMax(mConstraints[i].CalculatePenetrationAtPoint(point), result);
  }
  return result;
}

void CCollisionAvoidance::UpdateRandomOffset(CRandom16& rand, float scale) {
  mRandomOffset = mRandom.Next(rand) * scale;
}
