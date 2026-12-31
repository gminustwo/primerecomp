#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCappedCylinder.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"

// Gilbert, Johnson and Keerthi's way to find out whether two convex shapes touch.
namespace NGJK {
// The points from the first shape to the second that the search has found, the newest last. The name is a guess.
typedef rstl::reserved_vector< CVector3f, 4 > TSimplex;

// Keeps the part of the simplex that is closest to the origin and gives the direction from there: true if the origin
// is in it.
bool NearestSimplex(TSimplex& simplex, CVector3f& direction);

// A shape's furthest point along a direction. Only the one for capsules isn't inlined: the others' names are guesses.
inline CVector3f GetSupportPoint(const CAABox& box, const CVector3f& direction) {
  return box.FurthestPointAlongVector(direction);
}

inline CVector3f GetSupportPoint(const COBBox& box, const CVector3f& direction) {
  const CTransform4f& xf = box.GetTransform();
  const CVector3f& extents = box.GetSize();
  const CVector3f local = xf.TransposeRotate(direction);
  return xf.GetColumn(3) + xf.GetColumn(0) * CMath::FastFSel(local.GetX(), extents.GetX(), -extents.GetX()) +
         xf.GetColumn(1) * CMath::FastFSel(local.GetY(), extents.GetY(), -extents.GetY()) +
         xf.GetColumn(2) * CMath::FastFSel(local.GetZ(), extents.GetZ(), -extents.GetZ());
}

inline CVector3f GetSupportPoint(const CCapsule& capsule, const CVector3f& direction) {
  if (close_enough(capsule.GetPointA(), capsule.GetPointB(), 0.0001f)) {
    return capsule.GetPointA() + direction * capsule.GetRadius();
  }
  CVector3f axis = capsule.GetPointB() - capsule.GetPointA();
  const float halfLength = axis.NormalizeWithMagnitude() * 0.5f;
  const float sign = CMath::FastFSel(CVector3f::Dot(axis, direction), 1.f, -1.f);
  return (capsule.GetPointA() + capsule.GetPointB()) * 0.5f + axis * halfLength * sign +
         direction * capsule.GetRadius();
}

inline CVector3f GetSupportPoint(const CCappedCylinder& cylinder, const CVector3f& direction) {
  const CVector3f& axis = cylinder.GetAxis();
  const float along = CVector3f::Dot(axis, direction);
  const float sign = CMath::FastFSel(along, 1.f, -1.f);
  const CVector3f away = (direction - axis * along).AsNormalizedOrZero();
  return cylinder.GetCenter() + axis * cylinder.GetHalfLength() * sign + away * cylinder.GetRadius();
}

// The direction to start with is any of length one.
template < typename A, typename B >
bool DoShapesIntersect(const A& a, const B& b, const CVector3f& start) {
  TSimplex simplex;
  const CVector3f first = GetSupportPoint(a, start) - GetSupportPoint(b, -start);
  simplex.push_back(first);
  CVector3f direction = -first;
  while (simplex.size() != TSimplex::capacity()) {
    if (!direction.IsNormalizable()) {
      return true;
    }
    direction.Normalize();
    const CVector3f point = GetSupportPoint(a, direction) - GetSupportPoint(b, -direction);
    if (CVector3f::Dot(direction, point) < 0.f) {
      return false;
    }
    simplex.push_back(point);
    if (NearestSimplex(simplex, direction)) {
      return true;
    }
  }
  return true;
}
} // namespace NGJK
