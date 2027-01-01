#include "Collision/NCollisionBoolean.hpp"

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/COBBox.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Collision/NGJK.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCappedCylinder.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CloseEnough.hpp"

namespace NGJK {
// Named here too because the checker reads no function bodies.
template bool DoShapesIntersect(const CCappedCylinder&, const CAABox&, const CVector3f&);
template bool DoShapesIntersect(const CCappedCylinder&, const COBBox&, const CVector3f&);
template bool DoShapesIntersect(const CCappedCylinder&, const CCapsule&, const CVector3f&);
template bool DoShapesIntersect(const CCappedCylinder&, const CCappedCylinder&, const CVector3f&);
} // namespace NGJK

// What isn't in the header is static or inlined: those names are guesses.
namespace NCollisionBoolean {
static const float kParallelEpsilon = 1e-5f;

static inline float Square(float v) { return v * v; }

static inline float SquaredDistance(const CVector3f& point, const CAABox& box) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  float distance = 0.f;
  if (point.GetX() < min.GetX()) {
    distance += Square(point.GetX() - min.GetX());
  } else if (point.GetX() > max.GetX()) {
    distance += Square(point.GetX() - max.GetX());
  }
  if (point.GetY() < min.GetY()) {
    distance += Square(point.GetY() - min.GetY());
  } else if (point.GetY() > max.GetY()) {
    distance += Square(point.GetY() - max.GetY());
  }
  if (point.GetZ() < min.GetZ()) {
    distance += Square(point.GetZ() - min.GetZ());
  } else if (point.GetZ() > max.GetZ()) {
    distance += Square(point.GetZ() - max.GetZ());
  }
  return distance;
}

static inline CVector3f IntoBox(const CVector3f& point, const COBBox& box) {
  const CTransform4f& xf = box.GetTransform();
  const CVector3f fromCenter = point - xf.GetColumn(3);
  return CVector3f(CVector3f::Dot(fromCenter, xf.GetColumn(0)), CVector3f::Dot(fromCenter, xf.GetColumn(1)),
                   CVector3f::Dot(fromCenter, xf.GetColumn(2)));
}

// From a point in the box's own space.
static inline float SquaredDistanceToExtents(const CVector3f& point, const CVector3f& extents) {
  const float x = __builtin_fabsf(point.GetX()) - extents.GetX();
  const float y = __builtin_fabsf(point.GetY()) - extents.GetY();
  const float z = __builtin_fabsf(point.GetZ()) - extents.GetZ();
  float distance = 0.f;
  distance += CMath::FastFSel(x, x * x, 0.f);
  distance += CMath::FastFSel(y, y * y, 0.f);
  distance += CMath::FastFSel(z, z * z, 0.f);
  return distance;
}

bool Sphere_AABox(const CSphere& sphere, const CAABox& box) {
  const float distance = SquaredDistance(sphere.GetCenter(), box);
  return distance == 0.f || distance < Square(sphere.GetRadius());
}

bool Sphere_Sphere(const CSphere& a, const CSphere& b) {
  return (a.GetCenter() - b.GetCenter()).MagSquared() < Square(a.GetRadius() + b.GetRadius());
}

bool Sphere_OBBox(const CSphere& sphere, const COBBox& box) {
  return SquaredDistanceToExtents(IntoBox(sphere.GetCenter(), box), box.GetSize()) < Square(sphere.GetRadius());
}

bool Point_OBBox(const CVector3f& point, const COBBox& box) { return box.PointInside(point); }

// Whether the sphere around the origin is past the edge from a to b, on the other side than c.
static inline bool IsPastEdge(const CVector3f& a, const CVector3f& c, const CVector3f& edge, float along,
                              float radiusSquared) {
  const float lengthSquared = edge.MagSquared();
  const CVector3f closest = a * lengthSquared - edge * along;
  return closest.MagSquared() > radiusSquared * lengthSquared * lengthSquared &&
         CVector3f::Dot(closest, c * lengthSquared - closest) > 0.f;
}

bool Sphere_Triangle(const CSphere& sphere, const CVector3f& pointA, const CVector3f& pointB,
                     const CVector3f& pointC) {
  const CVector3f a = pointA - sphere.GetCenter();
  const CVector3f b = pointB - sphere.GetCenter();
  const CVector3f c = pointC - sphere.GetCenter();
  const float radiusSquared = Square(sphere.GetRadius());
  const CVector3f edgeAB = b - a;
  const CVector3f normal = CVector3f::Cross(edgeAB, c - a);
  if (Square(CVector3f::Dot(a, normal)) > radiusSquared * normal.MagSquared()) {
    return false;
  }
  const float aa = a.MagSquared();
  const float ab = CVector3f::Dot(a, b);
  const float ac = CVector3f::Dot(a, c);
  if (aa > radiusSquared && ab > aa && ac > aa) {
    return false;
  }
  const float bb = b.MagSquared();
  const float bc = CVector3f::Dot(b, c);
  if (bb > radiusSquared && ab > bb && bc > bb) {
    return false;
  }
  const float cc = c.MagSquared();
  if (cc > radiusSquared && ac > cc && bc > cc) {
    return false;
  }
  return !IsPastEdge(a, c, edgeAB, ab - aa, radiusSquared) && !IsPastEdge(b, a, c - b, bc - bb, radiusSquared) &&
         !IsPastEdge(c, b, a - c, ac - cc, radiusSquared);
}

static inline bool IsOutsideSlab(float a, float b, float c, float half) {
  const float least = CMath::FastMin(CMath::FastMin(a, b), c);
  const float most = CMath::FastMax(CMath::FastMax(a, b), c);
  return least > half || most < -half;
}

// The heights of two points over a plane that may part them from a box around the origin.
static inline bool AreApart(float a, float b, float reach) {
  return CMath::FastMax(-CMath::FastMax(a, b), CMath::FastMin(a, b)) > reach;
}

static inline bool IsApartAcrossX(const CVector3f& a, const CVector3f& b, const CVector3f& edge,
                                  const CVector3f& half) {
  return AreApart(a.GetY() * edge.GetZ() - a.GetZ() * edge.GetY(), b.GetY() * edge.GetZ() - b.GetZ() * edge.GetY(),
                  half.GetY() * __builtin_fabsf(edge.GetZ()) + half.GetZ() * __builtin_fabsf(edge.GetY()));
}

static inline bool IsApartAcrossY(const CVector3f& a, const CVector3f& b, const CVector3f& edge,
                                  const CVector3f& half) {
  return AreApart(a.GetZ() * edge.GetX() - a.GetX() * edge.GetZ(), b.GetZ() * edge.GetX() - b.GetX() * edge.GetZ(),
                  half.GetX() * __builtin_fabsf(edge.GetZ()) + half.GetZ() * __builtin_fabsf(edge.GetX()));
}

static inline bool IsApartAcrossZ(const CVector3f& a, const CVector3f& b, const CVector3f& edge,
                                  const CVector3f& half) {
  return AreApart(a.GetX() * edge.GetY() - a.GetY() * edge.GetX(), b.GetX() * edge.GetY() - b.GetY() * edge.GetX(),
                  half.GetX() * __builtin_fabsf(edge.GetY()) + half.GetY() * __builtin_fabsf(edge.GetX()));
}

bool AABox_Triangle(const CAABox& box, const CVector3f& pointA, const CVector3f& pointB, const CVector3f& pointC) {
  const CVector3f center = box.GetCenterPoint();
  const CVector3f half = (box.GetMaxPoint() - box.GetMinPoint()) * 0.5f;
  const CVector3f a = pointA - center;
  const CVector3f b = pointB - center;
  const CVector3f c = pointC - center;
  if (IsOutsideSlab(a.GetX(), b.GetX(), c.GetX(), half.GetX()) ||
      IsOutsideSlab(a.GetY(), b.GetY(), c.GetY(), half.GetY()) ||
      IsOutsideSlab(a.GetZ(), b.GetZ(), c.GetZ(), half.GetZ())) {
    return false;
  }
  const CVector3f edgeAB = b - a;
  const CVector3f edgeBC = c - b;
  const CVector3f normal = CVector3f::Cross(edgeAB, edgeBC);
  const float reach = half.GetX() * __builtin_fabsf(normal.GetX()) + half.GetY() * __builtin_fabsf(normal.GetY()) +
                      half.GetZ() * __builtin_fabsf(normal.GetZ());
  if (!(reach >= __builtin_fabsf(CVector3f::Dot(a, normal)))) {
    return false;
  }
  if (IsApartAcrossX(a, c, edgeAB, half) || IsApartAcrossY(a, c, edgeAB, half) ||
      IsApartAcrossZ(b, c, edgeAB, half) || IsApartAcrossX(a, c, edgeBC, half) ||
      IsApartAcrossY(a, c, edgeBC, half) || IsApartAcrossZ(a, b, edgeBC, half)) {
    return false;
  }
  const CVector3f edgeCA = a - c;
  return !IsApartAcrossX(a, b, edgeCA, half) && !IsApartAcrossY(a, b, edgeCA, half) &&
         !IsApartAcrossZ(b, c, edgeCA, half);
}

// The triangle is only turned into the box's space, but the box stays around its own center: the game's mistake.
bool OBBox_Triangle(const COBBox& box, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  const CTransform4f& xf = box.GetTransform();
  const CVector3f center = xf.GetColumn(3);
  const CAABox local(center - box.GetSize(), center + box.GetSize());
  return AABox_Triangle(local, xf.TransposeRotate(a), xf.TransposeRotate(b), xf.TransposeRotate(c));
}

static inline bool IsOutside(const CPlane& plane, const CVector3f& point) {
  return CVector3f::Dot(plane.GetNormal(), point) >= plane.GetConstant();
}

bool FrustumPlanes_Triangle(const CFrustumPlanes& frustum, const CVector3f& a, const CVector3f& b,
                            const CVector3f& c) {
  const CFrustumPlanes::TPlanes& planes = frustum.GetPlanes();
  bool allInside = true;
  for (int i = 0; i < planes.size(); ++i) {
    const bool aInside = !IsOutside(planes[i], a);
    const bool bInside = !IsOutside(planes[i], b);
    const bool cInside = !IsOutside(planes[i], c);
    if (!aInside && !bInside && !cInside) {
      return false;
    }
    allInside &= aInside && bInside && cInside;
  }
  if (allInside) {
    return true;
  }
  // Cut off what is over each plane.
  rstl::reserved_vector< CVector3f, 8 > polygons[2];
  polygons[0].push_back(a);
  polygons[0].push_back(b);
  polygons[0].push_back(c);
  int from = 0;
  int to = 1;
  for (int i = 0; i < planes.size(); ++i) {
    const CPlane& plane = planes[i];
    const rstl::reserved_vector< CVector3f, 8 >& in = polygons[from];
    rstl::reserved_vector< CVector3f, 8 >& out = polygons[to];
    out.clear();
    if (in.size() < 1) {
      return false;
    }
    bool outside = IsOutside(plane, in[0]);
    for (int j = 0; j < in.size(); ++j) {
      const CVector3f point = in[j];
      const CVector3f next = in[j == in.size() - 1 ? 0 : j + 1];
      if (!outside) {
        out.push_back(point);
      }
      const bool nextOutside = IsOutside(plane, next);
      if (outside != nextOutside) {
        out.push_back(plane.ClipLineSegmentVector(point, next));
      }
      outside = nextOutside;
    }
    if (out.size() == 0) {
      return false;
    }
    to ^= 1;
    from ^= 1;
  }
  return true;
}

bool FrustumPlanes_OBBox(const CFrustumPlanes& frustum, const COBBox& box) {
  const CFrustumPlanes::TPlanes& planes = frustum.GetPlanes();
  const CTransform4f& xf = box.GetTransform();
  const CVector3f& extents = box.GetSize();
  for (int i = 0; i < planes.size(); ++i) {
    if (!frustum.GetPlaneMask().Has(static_cast< CFrustumPlanes::EPlane >(i))) {
      continue;
    }
    const CVector3f& normal = planes[i].GetNormal();
    const float reach = __builtin_fabsf(extents.GetX() * CVector3f::Dot(normal, xf.GetColumn(0))) +
                        __builtin_fabsf(extents.GetY() * CVector3f::Dot(normal, xf.GetColumn(1))) +
                        __builtin_fabsf(extents.GetZ() * CVector3f::Dot(normal, xf.GetColumn(2)));
    if (CVector3f::Dot(xf.GetColumn(3), normal) - planes[i].GetConstant() - reach > 0.f) {
      return false;
    }
  }
  return true;
}

// The part of a capsule's axis that is between the faces of a box grown by its radius.
struct SClippedAxis {
  inline explicit SClippedAxis(float length) : mEnter(0.f), mLeave(length), mLeaveFromEnd(length) {}

  // The start, end and direction are along one of the box's axes, from its center.
  inline bool Clip(float start, float end, float direction, float half) {
    if (__builtin_fabsf(direction) < kParallelEpsilon) {
      return !(__builtin_fabsf(start) > half);
    }
    const float inverse = 1.f / direction;
    if (direction > 0.f) {
      mEnter = CMath::FastMax(mEnter, (start + half) * -inverse);
      mLeave = CMath::FastMin(mLeave, (start - half) * -inverse);
      mLeaveFromEnd = CMath::FastMin(mLeaveFromEnd, inverse * (end + half));
    } else {
      mEnter = CMath::FastMax(mEnter, (start - half) * -inverse);
      mLeave = CMath::FastMin(mLeave, (start + half) * -inverse);
      mLeaveFromEnd = CMath::FastMin(mLeaveFromEnd, inverse * (end - half));
    }
    return true;
  }

  float mEnter;
  float mLeave;
  float mLeaveFromEnd; // guess
};

bool Capsule_AABox(const CCapsule& capsule, const CAABox& box) {
  const CVector3f& a = capsule.GetPointA();
  const CVector3f& b = capsule.GetPointB();
  const float radius = capsule.GetRadius();
  if (box.PointInside(b) || box.PointInside(a)) {
    return true;
  }
  CVector3f direction = b - a;
  if (close_enough(direction, CVector3f::skZeroVector, 0.0001f)) {
    return Sphere_AABox(CSphere(a, radius), box);
  }
  SClippedAxis axis(direction.NormalizeWithMagnitude());
  const CVector3f center = box.GetCenterPoint();
  const CVector3f start = a - center;
  const CVector3f end = b - center;
  const CVector3f half = (box.GetMaxPoint() - box.GetMinPoint()) * 0.5f;
  if (!axis.Clip(start.GetX(), end.GetX(), direction.GetX(), radius + half.GetX()) ||
      !axis.Clip(start.GetY(), end.GetY(), direction.GetY(), radius + half.GetY()) ||
      !axis.Clip(start.GetZ(), end.GetZ(), direction.GetZ(), radius + half.GetZ())) {
    return false;
  }
  if (axis.mLeave < radius) {
    return Sphere_AABox(CSphere(a, radius), box);
  }
  if (axis.mLeaveFromEnd < radius) {
    return Sphere_AABox(CSphere(b, radius), box);
  }
  if (axis.mLeave - axis.mEnter < radius) {
    return Sphere_AABox(CSphere(a + direction * ((axis.mLeave + axis.mEnter) * 0.5f), radius), box);
  }
  return true;
}

bool Capsule_Sphere(const CCapsule& capsule, const CSphere& sphere) {
  const CVector3f& a = capsule.GetPointA();
  const CVector3f& b = capsule.GetPointB();
  const CVector3f axis = b - a;
  if (close_enough(axis, CVector3f::skZeroVector, 0.0001f)) {
    return Sphere_Sphere(CSphere(a, capsule.GetRadius()), sphere);
  }
  const CVector3f fromA = sphere.GetCenter() - a;
  if (CVector3f::Dot(fromA, axis) < 0.f) {
    return Sphere_Sphere(CSphere(a, capsule.GetRadius()), sphere);
  }
  if (CVector3f::Dot(sphere.GetCenter() - b, axis) > 0.f) {
    return Sphere_Sphere(CSphere(b, capsule.GetRadius()), sphere);
  }
  return CVector3f::Cross(fromA, axis.AsNormalized()).MagSquared() < Square(sphere.GetRadius() + capsule.GetRadius());
}

bool Capsule_OBBox(const CCapsule& capsule, const COBBox& box) {
  const CVector3f& a = capsule.GetPointA();
  const CVector3f& b = capsule.GetPointB();
  const float radius = capsule.GetRadius();
  CVector3f direction = b - a;
  if (close_enough(direction, CVector3f::skZeroVector, 0.0001f)) {
    return Sphere_OBBox(CSphere(a, radius), box);
  }
  SClippedAxis axis(direction.NormalizeWithMagnitude());
  const CTransform4f& xf = box.GetTransform();
  const CVector3f& extents = box.GetSize();
  const CVector3f start = IntoBox(a, box);
  const CVector3f end = IntoBox(b, box);
  if (!axis.Clip(start.GetX(), end.GetX(), CVector3f::Dot(xf.GetColumn(0), direction), radius + extents.GetX()) ||
      !axis.Clip(start.GetY(), end.GetY(), CVector3f::Dot(xf.GetColumn(1), direction), radius + extents.GetY()) ||
      !axis.Clip(start.GetZ(), end.GetZ(), CVector3f::Dot(xf.GetColumn(2), direction), radius + extents.GetZ())) {
    return false;
  }
  if (axis.mLeave < radius) {
    return Sphere_OBBox(CSphere(a, radius), box);
  }
  if (axis.mLeaveFromEnd < radius) {
    return Sphere_OBBox(CSphere(b, radius), box);
  }
  if (axis.mLeave - axis.mEnter < radius) {
    return Sphere_OBBox(CSphere(a + direction * ((axis.mLeave + axis.mEnter) * 0.5f), radius), box);
  }
  return true;
}

static inline bool IsInsideEdge(const CVector3f& point, const CVector3f& from, const CVector3f& to,
                                const CVector3f& normal) {
  return CVector3f::Dot(normal, CVector3f::Cross(point - from, to - from)) > 0.f;
}

bool Capsule_Triangle(const CCapsule& capsule, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  CVector3f normal = CVector3f::Cross(c - a, b - a);
  if (!normal.IsNormalizable()) {
    return false;
  }
  normal.Normalize();
  const CVector3f& start = capsule.GetPointA();
  const CVector3f& end = capsule.GetPointB();
  const float radius = capsule.GetRadius();
  const float startHeight = CVector3f::Dot(start - a, normal);
  const float endHeight = CVector3f::Dot(normal, end - a);
  CVector3f point = start;
  if (CMath::FastFSel(startHeight, 1.f, -1.f) == CMath::FastFSel(endHeight, 1.f, -1.f)) {
    if (__builtin_fabsf(startHeight) > radius && __builtin_fabsf(endHeight) > radius) {
      return false;
    }
    if (__builtin_fabsf(endHeight) < __builtin_fabsf(startHeight)) {
      point = end;
    }
  } else {
    point = start + (end - start) * (startHeight / (startHeight - endHeight));
  }
  if (IsInsideEdge(point, a, b, normal) && IsInsideEdge(point, b, c, normal) && IsInsideEdge(point, c, a, normal)) {
    return true;
  }
  const float radiusSquared = Square(radius);
  return NCollisionUtils::squared_distance_between_line_segments(start, end, a, b) < radiusSquared ||
         NCollisionUtils::squared_distance_between_line_segments(start, end, b, c) < radiusSquared ||
         NCollisionUtils::squared_distance_between_line_segments(start, end, c, a) < radiusSquared;
}

bool Capsule_Capsule(const CCapsule& a, const CCapsule& b) {
  const float radius = a.GetRadius() + b.GetRadius();
  return NCollisionUtils::squared_distance_between_line_segments(a.GetPointA(), a.GetPointB(), b.GetPointA(),
                                                                 b.GetPointB()) < Square(radius);
}

template < typename Shape >
static inline bool TouchesCylinder(const CCappedCylinder& cylinder, const Shape& shape, const CVector3f& center) {
  const CVector3f direction = center - cylinder.GetCenter();
  if (!direction.IsNormalizable()) {
    return true;
  }
  return NGJK::DoShapesIntersect(cylinder, shape, direction.AsNormalized());
}

bool Cylinder_AABox(const CCappedCylinder& cylinder, const CAABox& box) {
  return TouchesCylinder(cylinder, box, box.GetCenterPoint());
}

// The same as CCappedCylinder's, which isn't inlined.
static inline CVector3f ClampToSurface(const CCappedCylinder& cylinder, const CVector3f& point) {
  const CVector3f& center = cylinder.GetCenter();
  const CVector3f& axis = cylinder.GetAxis();
  const float halfLength = cylinder.GetHalfLength();
  const float radius = cylinder.GetRadius();
  CVector3f clamped = point;
  const float along = CVector3f::Dot(axis, point - center);
  if (along > halfLength) {
    clamped = clamped - axis * (along - halfLength);
  }
  if (along < -halfLength) {
    clamped = clamped - axis * (halfLength + along);
  }
  const CVector3f onAxis = center + axis * CVector3f::Dot(axis, clamped - center);
  const CVector3f away = clamped - onAxis;
  if (__builtin_fabsf(radius) < kParallelEpsilon || !(away.MagSquared() > radius * radius)) {
    return clamped;
  }
  return onAxis + away.AsNormalized() * radius;
}

bool Cylinder_Sphere(const CCappedCylinder& cylinder, const CSphere& sphere) {
  return (ClampToSurface(cylinder, sphere.GetCenter()) - sphere.GetCenter()).MagSquared() <
         Square(sphere.GetRadius());
}

bool Cylinder_OBBox(const CCappedCylinder& cylinder, const COBBox& box) {
  return TouchesCylinder(cylinder, box, box.GetTransform().GetColumn(3));
}

bool Cylinder_Capsule(const CCappedCylinder& cylinder, const CCapsule& capsule) {
  return TouchesCylinder(cylinder, capsule, capsule.GetCenter());
}

bool Cylinder_Cylinder(const CCappedCylinder& a, const CCappedCylinder& b) {
  return TouchesCylinder(a, b, b.GetCenter());
}

static inline bool Touches(const CSphere& sphere, const CAABox& box) { return Sphere_AABox(sphere, box); }
static inline bool Touches(const CSphere& sphere, const COBBox& box) { return Sphere_OBBox(sphere, box); }
static inline bool Touches(const CAABox& shape, const CAABox& box) { return shape.DoBoundsOverlap(box); }
static inline bool Touches(const CAABox& shape, const COBBox& box) { return box.IntersectsAABox(shape); }
static inline bool Touches(const COBBox& shape, const CAABox& box) { return shape.IntersectsAABox(box); }
static inline bool Touches(const COBBox& shape, const COBBox& box) { return shape.OBBIntersectsBox(box); }
static inline bool Touches(const CCapsule& capsule, const CAABox& box) { return Capsule_AABox(capsule, box); }
static inline bool Touches(const CCapsule& capsule, const COBBox& box) { return Capsule_OBBox(capsule, box); }
static inline bool Touches(const CFrustumPlanes& frustum, const CAABox& box) {
  return frustum.BoxInFrustumPlanes(box);
}
static inline bool Touches(const CFrustumPlanes& frustum, const COBBox& box) {
  return FrustumPlanes_OBBox(frustum, box);
}

static inline bool Touches(const CSphere& sphere, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  return Sphere_Triangle(sphere, a, b, c);
}
static inline bool Touches(const CAABox& box, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  return AABox_Triangle(box, a, b, c);
}
static inline bool Touches(const COBBox& box, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  return OBBox_Triangle(box, a, b, c);
}
static inline bool Touches(const CCapsule& capsule, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  return Capsule_Triangle(capsule, a, b, c);
}
static inline bool Touches(const CFrustumPlanes& frustum, const CVector3f& a, const CVector3f& b,
                           const CVector3f& c) {
  return FrustumPlanes_Triangle(frustum, a, b, c);
}

template < typename Shape, typename Tree >
static bool TouchesNode(const Shape& shape, const Tree& tree, const typename Tree::CTreeNode& node) {
  if (node.GetType() == Tree::kTNT_Leaf) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CCollisionTriangle triangle = tree.GetTriangle(i);
      if (Touches(shape, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC())) {
        return true;
      }
    }
  } else if (node.GetType() == Tree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const typename Tree::CTreeNode& child = tree.GetNode(i);
      if (Touches(shape, child.GetBox()) && TouchesNode(shape, tree, child)) {
        return true;
      }
    }
  }
  return false;
}

template < typename Shape >
static bool TouchesTransformedNode(const Shape& shape, const COBBoxCollisionTree& tree,
                                   const COBBoxCollisionTree::CTreeNode& node, const CTransform4f& xf) {
  if (node.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CCollisionTriangle triangle = tree.GetTriangle(i);
      if (Touches(shape, xf * triangle.GetPointA(), xf * triangle.GetPointB(), xf * triangle.GetPointC())) {
        return true;
      }
    }
  } else if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const COBBoxCollisionTree::CTreeNode& child = tree.GetNode(i);
      if (Touches(shape, COBBox(child.GetBox(), xf)) && TouchesTransformedNode(shape, tree, child, xf)) {
        return true;
      }
    }
  }
  return false;
}

// Named here too because the checker reads no function bodies.
template bool TouchesNode(const CSphere&, const CAABoxCollisionTree&, const CAABoxCollisionTree::CTreeNode&);
template bool TouchesNode(const CAABox&, const CAABoxCollisionTree&, const CAABoxCollisionTree::CTreeNode&);
template bool TouchesNode(const COBBox&, const CAABoxCollisionTree&, const CAABoxCollisionTree::CTreeNode&);
template bool TouchesNode(const CCapsule&, const CAABoxCollisionTree&, const CAABoxCollisionTree::CTreeNode&);
template bool TouchesNode(const CFrustumPlanes&, const CAABoxCollisionTree&, const CAABoxCollisionTree::CTreeNode&);
template bool TouchesNode(const CSphere&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&);
template bool TouchesNode(const COBBox&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&);
template bool TouchesNode(const CCapsule&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&);
template bool TouchesTransformedNode(const CSphere&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&,
                                     const CTransform4f&);
template bool TouchesTransformedNode(const CAABox&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&,
                                     const CTransform4f&);
template bool TouchesTransformedNode(const COBBox&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&,
                                     const CTransform4f&);
template bool TouchesTransformedNode(const CCapsule&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&,
                                     const CTransform4f&);
template bool TouchesTransformedNode(const CFrustumPlanes&, const COBBoxCollisionTree&, const COBBoxCollisionTree::CTreeNode&,
                                     const CTransform4f&);

bool AABoxTree_Sphere(const CAABoxCollisionTree& tree, const CSphere& sphere) {
  return TouchesNode(sphere, tree, tree.GetNode(0));
}

bool AABoxTree_AABox(const CAABoxCollisionTree& tree, const CAABox& box) {
  return TouchesNode(box, tree, tree.GetNode(0));
}

bool AABoxTree_OBBox(const CAABoxCollisionTree& tree, const COBBox& box) {
  return TouchesNode(box, tree, tree.GetNode(0));
}

bool AABoxTree_Capsule(const CAABoxCollisionTree& tree, const CCapsule& capsule) {
  return TouchesNode(capsule, tree, tree.GetNode(0));
}

bool AABoxTree_FrustumPlanes(const CAABoxCollisionTree& tree, const CFrustumPlanes& frustum) {
  return TouchesNode(frustum, tree, tree.GetNode(0));
}

bool OBBoxTree_Sphere(const COBBoxCollisionTree& tree, const CTransform4f& xf, const CSphere& sphere) {
  if (xf.HasScale()) {
    return TouchesTransformedNode(sphere, tree, tree.GetNode(0), xf);
  }
  const CSphere local(xf.TransposeRotate(sphere.GetCenter() - xf.GetColumn(3)), sphere.GetRadius());
  return TouchesNode(local, tree, tree.GetNode(0));
}

// The inverse should come first: the game's mistake.
bool OBBoxTree_AABox(const COBBoxCollisionTree& tree, const CTransform4f& xf, const CAABox& box) {
  if (xf.HasScale()) {
    return TouchesTransformedNode(box, tree, tree.GetNode(0), xf);
  }
  const CTransform4f inverse = xf.GetQuickInverse();
  const CVector3f center = (box.GetMaxPoint() + box.GetMinPoint()) * 0.5f;
  const CVector3f extents = (box.GetMaxPoint() - box.GetMinPoint()) * 0.5f;
  const COBBox local(CTransform4f::Translate(center) * inverse, extents);
  return TouchesNode(local, tree, tree.GetNode(0));
}

bool OBBoxTree_OBBox(const COBBoxCollisionTree& tree, const CTransform4f& xf, const COBBox& box) {
  if (xf.HasScale()) {
    return TouchesTransformedNode(box, tree, tree.GetNode(0), xf);
  }
  const COBBox local(box, xf.GetQuickInverse());
  return TouchesNode(local, tree, tree.GetNode(0));
}

bool OBBoxTree_Capsule(const COBBoxCollisionTree& tree, const CTransform4f& xf, const CCapsule& capsule) {
  if (xf.HasScale()) {
    return TouchesTransformedNode(capsule, tree, tree.GetNode(0), xf);
  }
  const CCapsule local = capsule.GetTransformedCapsule(xf.GetQuickInverse());
  return TouchesNode(local, tree, tree.GetNode(0));
}

bool OBBoxTree_FrustumPlanes(const COBBoxCollisionTree& tree, const CTransform4f& xf,
                             const CFrustumPlanes& frustum) {
  return TouchesTransformedNode(frustum, tree, tree.GetNode(0), xf);
}
} // namespace NCollisionBoolean
