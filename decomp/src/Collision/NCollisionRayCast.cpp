#include "Kyoto/Math/NCollisionRayCast.hpp"

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/COBBox.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCappedCylinder.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CRay.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/reserved_vector.hpp"

// What isn't in the header is inlined everywhere: those names are guesses.
namespace NCollisionRayCast {

static const float kParallelEpsilon = 1e-5f;
static const float kPlaneEpsilon = 1.1920929e-6f;
static const float kFarthest = 3.4028235e+38f;

template < typename Ray >
static inline CVector3f PointOnRay(const Ray& ray, float distance) {
  return ray.GetDirection() * distance + ray.GetStart();
}

static inline CVector3f TriangleCross(const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  return CVector3f::Cross(b - a, c - a);
}

ERayResult Sphere(const CRay& ray, const CSphere& sphere) {
  const CVector3f toCenter = sphere.GetCenter() - ray.GetStart();
  const float radiusSquared = sphere.GetRadius() * sphere.GetRadius();
  if (toCenter.MagSquared() < radiusSquared) {
    return kRR_Inside;
  }
  if (CVector3f::Dot(toCenter, ray.GetDirection()) < 0.f) {
    return kRR_Miss;
  }
  return CVector3f::Cross(toCenter, ray.GetDirection()).MagSquared() < radiusSquared ? kRR_Hit : kRR_Miss;
}

ERayResult Sphere(const CFixedLengthRay& ray, const CSphere& sphere, float& distance) {
  const CVector3f toCenter = sphere.GetCenter() - ray.GetStart();
  const float radiusSquared = sphere.GetRadius() * sphere.GetRadius();
  const float centerSquared = toCenter.MagSquared();
  if (centerSquared < radiusSquared) {
    distance = 0.f;
    return kRR_Inside;
  }
  const float along = CVector3f::Dot(toCenter, ray.GetDirection());
  if (along < 0.f) {
    return kRR_Miss;
  }
  const float halfChordSquared = radiusSquared - (centerSquared - along * along);
  if (halfChordSquared > 0.f) {
    const float hit = along - CMath::SqrtF(halfChordSquared);
    if (hit < ray.GetLength()) {
      distance = hit;
      return kRR_Hit;
    }
  }
  return kRR_Miss;
}

ERayResult Sphere(const CFixedLengthRay& ray, const CSphere& sphere, CVector3f& point, CUnitVector3f& normal,
                  float& distance) {
  const ERayResult result = Sphere(ray, sphere, distance);
  if (result == kRR_Inside) {
    point = ray.GetStart();
  } else if (result == kRR_Hit) {
    point = PointOnRay(ray, distance);
    normal = CUnitVector3f(point - sphere.GetCenter());
  }
  return result;
}

ERayResult SphereShell(const CFixedLengthRay& ray, const CSphere& sphere, float& distance) {
  const CVector3f toCenter = sphere.GetCenter() - ray.GetStart();
  const float radiusSquared = sphere.GetRadius() * sphere.GetRadius();
  const float centerSquared = toCenter.MagSquared();
  const float along = CVector3f::Dot(toCenter, ray.GetDirection());
  if (centerSquared > radiusSquared && along < 0.f) {
    return kRR_Miss;
  }
  const float halfChordSquared = radiusSquared - (centerSquared - along * along);
  if (halfChordSquared > 0.f) {
    const float halfChord = CMath::SqrtF(halfChordSquared);
    if (centerSquared < radiusSquared) {
      if (along + halfChord < ray.GetLength()) {
        distance = along + halfChord;
        return kRR_Inside;
      }
    } else if (along - halfChord < ray.GetLength()) {
      distance = along - halfChord;
      return kRR_Hit;
    }
  }
  return kRR_Miss;
}

ERayResult SphereShell(const CFixedLengthRay& ray, const CSphere& sphere, CVector3f& point, CUnitVector3f& normal,
                       float& distance) {
  const ERayResult result = SphereShell(ray, sphere, distance);
  if (result == kRR_Hit) {
    point = PointOnRay(ray, distance);
    normal = CUnitVector3f(point - sphere.GetCenter());
  } else if (result == kRR_Inside) {
    point = PointOnRay(ray, distance);
    normal = CUnitVector3f(sphere.GetCenter() - point);
  }
  return result;
}

// The part of a ray between two planes across an axis, given how far along it they and the ray's start are.
static inline void ClipToEnds(float start, float slope, float low, float high, float length, float& enter,
                              float& leave) {
  const float inverse = FastReciprocalF(slope);
  const float toLow = -(start - low) * inverse;
  const float toHigh = -(start - high) * inverse;
  if (toHigh < toLow) {
    enter = CMath::FastMax(0.f, toHigh);
    leave = CMath::FastMin(length, toLow);
  } else {
    enter = CMath::FastMax(0.f, toLow);
    leave = CMath::FastMin(length, toHigh);
  }
}

ERayResult Capsule(const CFixedLengthRay& ray, const CCapsule& capsule, float& distance) {
  CVector3f axis = capsule.GetPointB() - capsule.GetPointA();
  if (!axis.IsNormalizable()) {
    return Sphere(ray, CSphere(capsule.GetPointA(), capsule.GetRadius()), distance);
  }
  axis.Normalize();
  const float slope = CVector3f::Dot(axis, ray.GetDirection());
  const float low = CVector3f::Dot(axis, capsule.GetPointA());
  const float high = CVector3f::Dot(axis, capsule.GetPointB());
  const float start = CVector3f::Dot(axis, ray.GetStart());
  float nearest = ray.GetLength();
  ERayResult result = kRR_Miss;
  if (__builtin_fabsf(slope) < kParallelEpsilon) {
    if (start - low > 0.f && start - high < 0.f) {
      float enter = 0.f;
      float leave = 0.f;
      if (InfiniteCylinder(capsule.GetPointA(), axis, capsule.GetRadius(), ray.GetStart(), ray.GetDirection(), enter,
                           leave) &&
          leave >= 0.f) {
        distance = CMath::NeonMax(enter, 0.f);
        return enter < 0.f ? kRR_Inside : kRR_Hit;
      }
    }
  } else {
    float first;
    float last;
    ClipToEnds(start, slope, low, high, ray.GetLength(), first, last);
    float enter = 0.f;
    float leave = 0.f;
    if (last > 0.f &&
        InfiniteCylinder(capsule.GetPointA(), axis, capsule.GetRadius(), ray.GetStart(), ray.GetDirection(), enter,
                         leave) &&
        first < leave && enter < last) {
      const float hit = CMath::FastMin(last, CMath::FastMax(first, enter));
      if (__builtin_fabsf(hit) < kParallelEpsilon) {
        return kRR_Inside;
      }
      if (hit < ray.GetLength()) {
        nearest = hit;
        result = kRR_Hit;
      }
    }
  }
  float hit;
  ERayResult end = Sphere(ray, CSphere(capsule.GetPointA(), capsule.GetRadius()), hit);
  if (end != kRR_Miss && hit < nearest) {
    nearest = hit;
    result = end;
  }
  end = Sphere(ray, CSphere(capsule.GetPointB(), capsule.GetRadius()), hit);
  if (end != kRR_Miss && hit < nearest) {
    nearest = hit;
    result = end;
  }
  if (result != kRR_Miss) {
    distance = nearest;
  }
  return result;
}

bool InfiniteCylinder(const CVector3f& origin, const CVector3f& axis, float radius, const CVector3f& start,
                      const CVector3f& direction, float& enter, float& leave) {
  const CVector3f fromAxis = CVector3f::Cross(start - origin, axis);
  const CVector3f away = CVector3f::Cross(direction, axis);
  float roots[4] = {};
  const float b = CVector3f::Dot(fromAxis, away);
  switch (CMath::SolveQuadratic(away.MagSquared(), b + b, fromAxis.MagSquared() - radius * radius, roots)) {
  case 1:
    enter = roots[0];
    leave = roots[0];
    return true;
  case 2:
    enter = roots[0];
    leave = roots[1];
    return true;
  default:
    return false;
  }
}

ERayResult Capsule(const CFixedLengthRay& ray, const CCapsule& capsule, CVector3f& point, CUnitVector3f& normal,
                   float& distance) {
  const ERayResult result = Capsule(ray, capsule, distance);
  if (result != kRR_Miss) {
    point = PointOnRay(ray, distance);
    normal = capsule.GetSurfaceNormal(point);
  }
  return result;
}

ERayResult Cylinder(const CFixedLengthRay& ray, const CCappedCylinder& cylinder, float& distance) {
  const CVector3f axis = cylinder.GetAxis();
  const CVector3f bottom = cylinder.GetCenter() - axis * cylinder.GetHalfLength();
  const CVector3f top = axis * cylinder.GetHalfLength() + cylinder.GetCenter();
  const float slope = CVector3f::Dot(axis, ray.GetDirection());
  const float low = CVector3f::Dot(axis, bottom);
  const float high = CVector3f::Dot(axis, top);
  const float start = CVector3f::Dot(axis, ray.GetStart());
  if (__builtin_fabsf(slope) < kParallelEpsilon) {
    if (start - low > 0.f && start - high < 0.f) {
      float enter = 0.f;
      float leave = 0.f;
      if (InfiniteCylinder(bottom, axis, cylinder.GetRadius(), ray.GetStart(), ray.GetDirection(), enter, leave) &&
          leave >= 0.f) {
        distance = CMath::NeonMax(enter, 0.f);
        return enter < 0.f ? kRR_Inside : kRR_Hit;
      }
    }
  } else {
    float first;
    float last;
    ClipToEnds(start, slope, low, high, ray.GetLength(), first, last);
    float enter = 0.f;
    float leave = 0.f;
    if (last > 0.f &&
        InfiniteCylinder(bottom, axis, cylinder.GetRadius(), ray.GetStart(), ray.GetDirection(), enter, leave) &&
        first < leave && enter < last) {
      const float hit = CMath::FastMin(last, CMath::FastMax(first, enter));
      if (__builtin_fabsf(hit) < kParallelEpsilon) {
        return kRR_Inside;
      }
      if (hit < ray.GetLength()) {
        distance = hit;
        return kRR_Hit;
      }
    }
  }
  return kRR_Miss;
}

ERayResult Cylinder(const CFixedLengthRay& ray, const CCappedCylinder& cylinder, CVector3f& point,
                    CUnitVector3f& normal, float& distance) {
  const ERayResult result = Cylinder(ray, cylinder, distance);
  if (result != kRR_Miss) {
    point = PointOnRay(ray, distance);
    const CVector3f fromCenter = point - cylinder.GetCenter();
    const float along = CVector3f::Dot(fromCenter, cylinder.GetAxis());
    const CVector3f fromAxis = fromCenter - cylinder.GetAxis() * along;
    if (fromAxis.MagSquared() < cylinder.GetRadius() * cylinder.GetRadius()) {
      const float sign = along >= 0.f ? 1.f : -1.f;
      normal = CUnitVector3f(cylinder.GetAxis().GetX() * sign, cylinder.GetAxis().GetY() * sign,
                             cylinder.GetAxis().GetZ() * sign);
    } else {
      normal = CUnitVector3f(fromAxis);
    }
  }
  return result;
}

ERayResult Plane(const CFixedLengthRay& ray, const CPlane& plane, float& distance) {
  const float slope = CVector3f::Dot(ray.GetDirection(), plane.GetNormal());
  const float height = CVector3f::Dot(plane.GetNormal(), ray.GetStart()) - plane.GetConstant();
  if (slope > -kPlaneEpsilon && slope < kPlaneEpsilon) {
    if (height == 0.f) {
      distance = 0.f;
      return kRR_Inside;
    }
    return kRR_Miss;
  }
  const float hit = -height / slope;
  if (!(hit >= 0.f)) {
    return kRR_Miss;
  }
  if (hit <= ray.GetLength()) {
    distance = hit;
    return kRR_Hit;
  }
  return kRR_Miss;
}

// Shortens the part of the ray that may be in the box to what is between two of its faces: false without any.
static inline bool ClipToFaces(float start, float direction, float min, float max, float& enter, float& leave) {
  if (__builtin_fabsf(direction) < kParallelEpsilon) {
    return !(start < min || start > max);
  }
  const float inverse = 1.f / direction;
  if (direction < 0.f) {
    enter = CMath::FastMax(enter, (max - start) * inverse);
    leave = CMath::FastMin(leave, (min - start) * inverse);
  } else {
    enter = CMath::FastMax(enter, (min - start) * inverse);
    leave = CMath::FastMin(leave, (max - start) * inverse);
  }
  return true;
}

template < typename Ray >
static inline bool ClipToBox(const Ray& ray, const CAABox& box, float& enter, float& leave) {
  const CVector3f& start = ray.GetStart();
  const CVector3f& direction = ray.GetDirection();
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  return ClipToFaces(start.GetX(), direction.GetX(), min.GetX(), max.GetX(), enter, leave) &&
         ClipToFaces(start.GetY(), direction.GetY(), min.GetY(), max.GetY(), enter, leave) &&
         ClipToFaces(start.GetZ(), direction.GetZ(), min.GetZ(), max.GetZ(), enter, leave) && !(leave <= 0.f) &&
         !(leave < enter);
}

ERayResult AABox(const CRay& ray, const CAABox& box) {
  float enter = 0.f;
  float leave = kFarthest;
  if (!ClipToBox(ray, box, enter, leave)) {
    return kRR_Miss;
  }
  return enter == 0.f ? kRR_Inside : kRR_Hit;
}

ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box) {
  float enter = 0.f;
  float leave = kFarthest;
  if (!ClipToBox(ray, box, enter, leave) || enter > ray.GetLength()) {
    return kRR_Miss;
  }
  return enter == 0.f ? kRR_Inside : kRR_Hit;
}

static inline bool ClipToFaces(float start, float direction, float min, float max, const CUnitVector3f& minNormal,
                               const CUnitVector3f& maxNormal, float& enter, float& leave, CUnitVector3f& normal) {
  if (__builtin_fabsf(direction) < kParallelEpsilon) {
    return !(start < min || start > max);
  }
  const float inverse = 1.f / direction;
  if (direction < 0.f) {
    const float hit = (max - start) * inverse;
    if (hit >= enter) {
      normal = maxNormal;
      enter = hit;
    }
    leave = CMath::FastMin(leave, (min - start) * inverse);
  } else {
    const float hit = (min - start) * inverse;
    if (hit >= enter) {
      normal = minNormal;
      enter = hit;
    }
    leave = CMath::FastMin(leave, (max - start) * inverse);
  }
  return true;
}

ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box, CUnitVector3f& normal, float& distance) {
  const CVector3f& start = ray.GetStart();
  const CVector3f& direction = ray.GetDirection();
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  float enter = 0.f;
  float leave = kFarthest;
  CUnitVector3f hitNormal(0.f, 1.f, 0.f);
  if (!ClipToFaces(start.GetX(), direction.GetX(), min.GetX(), max.GetX(), CUnitVector3f(-1.f, 0.f, 0.f),
                   CUnitVector3f(1.f, 0.f, 0.f), enter, leave, hitNormal) ||
      !ClipToFaces(start.GetY(), direction.GetY(), min.GetY(), max.GetY(), CUnitVector3f(0.f, -1.f, 0.f),
                   CUnitVector3f(0.f, 1.f, 0.f), enter, leave, hitNormal) ||
      !ClipToFaces(start.GetZ(), direction.GetZ(), min.GetZ(), max.GetZ(), CUnitVector3f(0.f, 0.f, -1.f),
                   CUnitVector3f(0.f, 0.f, 1.f), enter, leave, hitNormal) ||
      leave <= 0.f || leave < enter || enter > ray.GetLength()) {
    return kRR_Miss;
  }
  if (enter == 0.f) {
    distance = 0.f;
    return kRR_Inside;
  }
  distance = enter;
  normal = hitNormal;
  return kRR_Hit;
}

ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box, float& distance) {
  CUnitVector3f normal(0.f, 1.f, 0.f);
  return AABox(ray, box, normal, distance);
}

ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box, CVector3f& point, CUnitVector3f& normal,
                 float& distance) {
  const ERayResult result = AABox(ray, box, normal, distance);
  if (result == kRR_Inside || result == kRR_Hit) {
    point = PointOnRay(ray, distance);
  }
  return result;
}

// The same for a turned box: start and direction are along one of its axes, from its center.
static inline bool ClipToExtent(float start, float direction, float extent, float& enter, float& leave) {
  const float slope = __builtin_fabsf(direction);
  const float away = __builtin_fabsf(start);
  if (slope < kParallelEpsilon) {
    return !(away > extent);
  }
  const float inverse = 1.f / slope;
  float toNear;
  float toFar;
  if (start * direction < 0.f) {
    toNear = away - extent;
    toFar = away + extent;
  } else {
    toNear = -extent - away;
    toFar = extent - away;
  }
  enter = CMath::FastMax(enter, inverse * toNear);
  leave = CMath::FastMin(leave, inverse * toFar);
  return true;
}

template < typename Ray >
static inline bool ClipToBox(const Ray& ray, const COBBox& box, float& enter, float& leave) {
  const CTransform4f& xf = box.GetTransform();
  const CVector3f start = ray.GetStart() - xf.GetColumn(3);
  const CVector3f& direction = ray.GetDirection();
  const CVector3f& extents = box.GetSize();
  return ClipToExtent(CVector3f::Dot(start, xf.GetColumn(0)), CVector3f::Dot(xf.GetColumn(0), direction),
                      extents.GetX(), enter, leave) &&
         ClipToExtent(CVector3f::Dot(start, xf.GetColumn(1)), CVector3f::Dot(xf.GetColumn(1), direction),
                      extents.GetY(), enter, leave) &&
         ClipToExtent(CVector3f::Dot(start, xf.GetColumn(2)), CVector3f::Dot(xf.GetColumn(2), direction),
                      extents.GetZ(), enter, leave) &&
         !(leave <= 0.f) && !(leave < enter);
}

ERayResult OBBox(const CRay& ray, const COBBox& box) {
  float enter = 0.f;
  float leave = kFarthest;
  if (!ClipToBox(ray, box, enter, leave)) {
    return kRR_Miss;
  }
  return enter == 0.f ? kRR_Inside : kRR_Hit;
}

ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box) {
  float enter = 0.f;
  float leave = kFarthest;
  if (!ClipToBox(ray, box, enter, leave) || enter > ray.GetLength()) {
    return kRR_Miss;
  }
  return enter == 0.f ? kRR_Inside : kRR_Hit;
}

static inline bool ClipToExtent(float start, float direction, float extent, const CVector3f& axis, float& enter,
                                float& leave, CVector3f& normal) {
  const float slope = __builtin_fabsf(direction);
  const float away = __builtin_fabsf(start);
  if (slope < kParallelEpsilon) {
    return !(away > extent);
  }
  const float inverse = 1.f / slope;
  float toNear;
  float toFar;
  if (start * direction < 0.f) {
    toNear = away - extent;
    toFar = away + extent;
  } else {
    toNear = -extent - away;
    toFar = extent - away;
  }
  if (inverse * toNear > enter) {
    normal = axis * (start >= 0.f ? 1.f : -1.f);
    enter = inverse * toNear;
  }
  leave = CMath::FastMin(leave, inverse * toFar);
  return true;
}

ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box, CUnitVector3f& normal, float& distance) {
  const CTransform4f& xf = box.GetTransform();
  const CVector3f start = ray.GetStart() - xf.GetColumn(3);
  const CVector3f& direction = ray.GetDirection();
  const CVector3f& extents = box.GetSize();
  float enter = 0.f;
  float leave = kFarthest;
  CUnitVector3f hitNormal(0.f, 1.f, 0.f);
  if (!ClipToExtent(CVector3f::Dot(start, xf.GetColumn(0)), CVector3f::Dot(xf.GetColumn(0), direction), extents.GetX(),
                    xf.GetColumn(0), enter, leave, hitNormal) ||
      !ClipToExtent(CVector3f::Dot(start, xf.GetColumn(1)), CVector3f::Dot(xf.GetColumn(1), direction), extents.GetY(),
                    xf.GetColumn(1), enter, leave, hitNormal) ||
      !ClipToExtent(CVector3f::Dot(start, xf.GetColumn(2)), CVector3f::Dot(xf.GetColumn(2), direction), extents.GetZ(),
                    xf.GetColumn(2), enter, leave, hitNormal) ||
      leave <= 0.f || leave < enter || enter > ray.GetLength()) {
    return kRR_Miss;
  }
  if (enter == 0.f) {
    distance = 0.f;
    return kRR_Inside;
  }
  distance = enter;
  normal = hitNormal;
  return kRR_Hit;
}

ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box, float& distance) {
  CUnitVector3f normal(0.f, 1.f, 0.f);
  return OBBox(ray, box, normal, distance);
}

ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box, CVector3f& point, CUnitVector3f& normal,
                 float& distance) {
  const ERayResult result = OBBox(ray, box, normal, distance);
  if (result == kRR_Inside || result == kRR_Hit) {
    point = PointOnRay(ray, distance);
  }
  return result;
}

// How far along the ray the triangle is, and the weights of b and c. Its length doesn't matter here.
template < typename Ray >
static inline bool HitTriangle(const Ray& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                               float& distance, float& u, float& v) {
  const CVector3f edge1 = b - a;
  const CVector3f edge2 = c - a;
  const CVector3f p = CVector3f::Cross(ray.GetDirection(), edge2);
  const float determinant = CVector3f::Dot(edge1, p);
  if (determinant > -kPlaneEpsilon && determinant < kPlaneEpsilon) {
    return false;
  }
  const float inverse = 1.f / determinant;
  const CVector3f fromA = ray.GetStart() - a;
  u = inverse * CVector3f::Dot(p, fromA);
  if (u < 0.f || u > 1.f) {
    return false;
  }
  const CVector3f q = CVector3f::Cross(fromA, edge1);
  v = inverse * CVector3f::Dot(ray.GetDirection(), q);
  if (v < 0.f || u + v > 1.f) {
    return false;
  }
  distance = inverse * CVector3f::Dot(edge2, q);
  return !(distance < 0.f);
}

ERayResult Triangle(const CRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c, float& distance,
                    CVector3f& barycentric) {
  float hit;
  float u;
  float v;
  if (HitTriangle(ray, a, b, c, hit, u, v)) {
    distance = hit;
    barycentric = CVector3f(1.f - u - v, u, v);
    return kRR_Hit;
  }
  return kRR_Miss;
}

// Only from the side where a, b and c go around counterclockwise.
template < typename Ray >
static inline bool HitTriangleFront(const Ray& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                    float& distance) {
  const CVector3f edge1 = b - a;
  const CVector3f edge2 = c - a;
  const CVector3f p = CVector3f::Cross(ray.GetDirection(), edge2);
  const float determinant = CVector3f::Dot(edge1, p);
  if (determinant < kPlaneEpsilon) {
    return false;
  }
  const CVector3f fromA = ray.GetStart() - a;
  const float u = CVector3f::Dot(p, fromA);
  if (u < 0.f || u > determinant) {
    return false;
  }
  const CVector3f q = CVector3f::Cross(fromA, edge1);
  const float v = CVector3f::Dot(ray.GetDirection(), q);
  if (v < 0.f || u + v > determinant) {
    return false;
  }
  distance = (1.f / determinant) * CVector3f::Dot(edge2, q);
  return true;
}

ERayResult TriangleNoBackface(const CRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  float hit;
  return !HitTriangleFront(ray, a, b, c, hit) || hit < 0.f ? kRR_Miss : kRR_Hit;
}

ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  float hit;
  float u;
  float v;
  return !HitTriangle(ray, a, b, c, hit, u, v) || hit > ray.GetLength() ? kRR_Miss : kRR_Hit;
}

ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                    float& distance) {
  float hit;
  float u;
  float v;
  if (!HitTriangle(ray, a, b, c, hit, u, v) || hit > ray.GetLength()) {
    return kRR_Miss;
  }
  distance = hit;
  return kRR_Hit;
}

ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                    float& distance, CVector3f& barycentric) {
  float hit;
  float u;
  float v;
  if (!HitTriangle(ray, a, b, c, hit, u, v) || hit > ray.GetLength()) {
    return kRR_Miss;
  }
  distance = hit;
  barycentric = CVector3f(1.f - u - v, u, v);
  return kRR_Hit;
}

ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                    CUnitVector3f& normal, float& distance) {
  const ERayResult result = Triangle(ray, a, b, c, distance);
  if (result == kRR_Hit) {
    normal = CUnitVector3f(TriangleCross(a, b, c));
    normal = CVector3f::Dot(ray.GetDirection(), normal) > 0.f ? -normal : normal;
  }
  return result;
}

ERayResult TriangleNoBackface(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                              float& distance) {
  float hit;
  if (!HitTriangleFront(ray, a, b, c, hit) || hit < 0.f || hit > ray.GetLength()) {
    return kRR_Miss;
  }
  distance = hit;
  return kRR_Hit;
}

ERayResult TriangleNoBackface(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                              CUnitVector3f& normal, float& distance) {
  const ERayResult result = TriangleNoBackface(ray, a, b, c, distance);
  if (result == kRR_Hit) {
    normal = CUnitVector3f(TriangleCross(a, b, c));
  }
  return result;
}

ERayResult TriangleNoBackface(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                              CVector3f& point, CUnitVector3f& normal, float& distance) {
  const ERayResult result = TriangleNoBackface(ray, a, b, c, normal, distance);
  if (result == kRR_Hit) {
    point = PointOnRay(ray, distance);
  }
  return result;
}

// The names of the static functions are guesses.
static ERayResult CastIntoNode(const CRay& ray, const CAABoxCollisionTree& tree,
                               const CAABoxCollisionTree::CTreeNode& node) {
  if (node.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CCollisionTriangle triangle = tree.GetTriangle(i);
      if (TriangleNoBackface(ray, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC()) == kRR_Hit) {
        return kRR_Hit;
      }
    }
  } else if (node.GetType() == CAABoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CAABoxCollisionTree::CTreeNode& child = tree.GetNode(i);
      if (AABox(ray, child.GetBox()) != kRR_Miss && CastIntoNode(ray, tree, child) == kRR_Hit) {
        return kRR_Hit;
      }
    }
  }
  return kRR_Miss;
}

ERayResult AABoxCollisionTree(const CRay& ray, const CAABoxCollisionTree& tree) {
  return CastIntoNode(ray, tree, tree.GetNode(0));
}

static ERayResult CastIntoNode(const CRay& ray, const COBBoxCollisionTree& tree,
                               const COBBoxCollisionTree::CTreeNode& node) {
  if (node.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CCollisionTriangle triangle = tree.GetTriangle(i);
      if (TriangleNoBackface(ray, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC()) == kRR_Hit) {
        return kRR_Hit;
      }
    }
  } else if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const COBBoxCollisionTree::CTreeNode& child = tree.GetNode(i);
      if (OBBox(ray, child.GetBox()) != kRR_Miss && CastIntoNode(ray, tree, child) == kRR_Hit) {
        return kRR_Hit;
      }
    }
  }
  return kRR_Miss;
}

ERayResult OBBoxCollisionTree(const CRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf) {
  const CVector3f direction = xf.TransposeRotate(ray.GetDirection());
  const CRay local(xf.TransposeRotate(ray.GetStart() - xf.GetColumn(3)),
                   CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()));
  return CastIntoNode(local, tree, tree.GetNode(0));
}

// The ray gets shorter with every hit.
static ERayResult CastIntoTree(CFixedLengthRay ray, const CAABoxCollisionTree& tree, EBackfacingTris backfacing,
                               CUnitVector3f& normal, float& distance) {
  rstl::reserved_vector< int, 512 > nodes;
  ERayResult result = kRR_Miss;
  nodes.push_back(0);
  while (!nodes.empty()) {
    const CAABoxCollisionTree::CTreeNode& node = tree.GetNode(nodes.back());
    nodes.pop_back();
    if (node.GetType() == CAABoxCollisionTree::kTNT_Branch) {
      for (int i = node.GetFirst(), end = node.GetEnd(); i < end; ++i) {
        if (AABox(ray, tree.GetNode(i).GetBox()) != kRR_Miss) {
          nodes.push_back(i);
        }
      }
    } else if (node.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CCollisionTriangle triangle = tree.GetTriangle(i);
        const ERayResult hit = backfacing == kBT_Unknown0
                                   ? Triangle(ray, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC(),
                                              normal, distance)
                                   : TriangleNoBackface(ray, triangle.GetPointA(), triangle.GetPointB(),
                                                        triangle.GetPointC(), normal, distance);
        if (hit == kRR_Hit) {
          ray = CFixedLengthRay(ray.GetStart(), ray.GetDirection(), distance);
          result = kRR_Hit;
        }
      }
    }
  }
  return result;
}

ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CAABoxCollisionTree& tree, EBackfacingTris backfacing,
                              float& distance) {
  CUnitVector3f normal(0.f, 1.f, 0.f);
  return CastIntoTree(ray, tree, backfacing, normal, distance);
}

ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CAABoxCollisionTree& tree, EBackfacingTris backfacing,
                              CUnitVector3f& normal, float& distance) {
  return CastIntoTree(ray, tree, backfacing, normal, distance);
}

ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CAABoxCollisionTree& tree, EBackfacingTris backfacing,
                              CVector3f& point, CUnitVector3f& normal, float& distance) {
  if (tree.GetTriangleCount() == 0) {
    return kRR_Miss;
  }
  const ERayResult result = CastIntoTree(ray, tree, backfacing, normal, distance);
  if (result == kRR_Hit) {
    point = PointOnRay(ray, distance);
  }
  return result;
}

static inline CAABox GetBounds(const CFixedLengthRay& ray) {
  CAABox bounds(ray.GetStart(), ray.GetStart());
  bounds.AccumulateBounds(ray.GetEnd());
  return bounds;
}

static inline void TransformHit(const CTransform4f& xf, CUnitVector3f& normal, float& distance) {
  CVector3f turned = xf.Rotate(normal);
  if (xf.HasScale()) {
    distance = turned.NormalizeWithMagnitude() * distance;
  }
  normal = CUnitVector3f(turned.GetX(), turned.GetY(), turned.GetZ());
}

ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CCollidableObject& object,
                              const CAABoxCollisionTree& tree, const CTransform4f& xf, const ICollisionFilter& filter,
                              EBackfacingTris backfacing, CUnitVector3f& normal, float& distance,
                              CCollisionMaterial& material) {
  if (tree.GetTriangleCount() == 0) {
    return kRR_Miss;
  }
  CFixedLengthRay local = ray.GetInvTransformRay(xf);
  rstl::reserved_vector< int, 512 > nodes;
  ERayResult result = kRR_Miss;
  nodes.push_back(0);
  while (!nodes.empty()) {
    const CAABoxCollisionTree::CTreeNode& node = tree.GetNode(nodes.back());
    nodes.pop_back();
    if (node.GetType() == CAABoxCollisionTree::kTNT_Branch) {
      const CAABox bounds = GetBounds(local);
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CAABox& box = tree.GetNode(i).GetBox();
        if (bounds.DoBoundsOverlap(box) && AABox(local, box) != kRR_Miss) {
          nodes.push_back(i);
        }
      }
    } else if (node.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CCollisionMaterial merged =
            CCollisionMaterial::MergeSurfaceWithObjectMaterial(tree.GetMaterial(i), object.GetMaterial());
        if (!filter.Passes(object, merged)) {
          continue;
        }
        const CCollisionTriangle triangle = tree.GetTriangle(i);
        const ERayResult hit = backfacing == kBT_Unknown0
                                   ? Triangle(local, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC(),
                                              normal, distance)
                                   : TriangleNoBackface(local, triangle.GetPointA(), triangle.GetPointB(),
                                                        triangle.GetPointC(), normal, distance);
        if (hit == kRR_Hit) {
          material = merged;
          local = CFixedLengthRay(local.GetStart(), local.GetDirection(), distance);
          result = kRR_Hit;
        }
      }
    }
  }
  if (result == kRR_Hit) {
    TransformHit(xf, normal, distance);
  }
  return result;
}

static ERayResult CastIntoTree(CFixedLengthRay ray, const COBBoxCollisionTree& tree, CUnitVector3f& normal,
                               float& distance) {
  rstl::reserved_vector< int, 512 > nodes;
  ERayResult result = kRR_Miss;
  nodes.push_back(0);
  while (!nodes.empty()) {
    const COBBoxCollisionTree::CTreeNode& node = tree.GetNode(nodes.back());
    nodes.pop_back();
    if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
      for (int i = node.GetFirst(), end = node.GetEnd(); i < end; ++i) {
        if (OBBox(ray, tree.GetNode(i).GetBox()) != kRR_Miss) {
          nodes.push_back(i);
        }
      }
    } else if (node.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CCollisionTriangle triangle = tree.GetTriangle(i);
        if (TriangleNoBackface(ray, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC(), normal,
                               distance) == kRR_Hit) {
          ray = CFixedLengthRay(ray.GetStart(), ray.GetDirection(), distance);
          result = kRR_Hit;
        }
      }
    }
  }
  return result;
}

ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf,
                              float& distance) {
  CUnitVector3f normal(0.f, 1.f, 0.f);
  return CastIntoTree(xf.HasScale() ? ray.GetInvTransformRay(xf) : ray.GetInvUnscaledTransformRay(xf), tree, normal,
                      distance);
}

ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf,
                              CUnitVector3f& normal, float& distance) {
  if (xf.HasScale()) {
    const ERayResult result = CastIntoTree(ray.GetInvTransformRay(xf), tree, normal, distance);
    if (result == kRR_Hit) {
      normal = CUnitVector3f(xf.Rotate(normal));
    }
    return result;
  }
  const ERayResult result = CastIntoTree(ray.GetInvUnscaledTransformRay(xf), tree, normal, distance);
  if (result == kRR_Hit) {
    const CVector3f turned = xf.Rotate(normal);
    normal = CUnitVector3f(turned.GetX(), turned.GetY(), turned.GetZ());
  }
  return result;
}

ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf,
                              CVector3f& point, CUnitVector3f& normal, float& distance) {
  const ERayResult result = OBBoxCollisionTree(ray, tree, xf, normal, distance);
  if (result == kRR_Hit) {
    point = PointOnRay(ray, distance);
  }
  return result;
}

ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const CCollidableObject& object,
                              const COBBoxCollisionTree& tree, const CTransform4f& xf, const ICollisionFilter& filter,
                              EBackfacingTris backfacing, CUnitVector3f& normal, float& distance,
                              CCollisionMaterial& material) {
  CFixedLengthRay local = ray.GetInvTransformRay(xf);
  rstl::reserved_vector< int, 512 > nodes;
  ERayResult result = kRR_Miss;
  nodes.push_back(0);
  while (!nodes.empty()) {
    const COBBoxCollisionTree::CTreeNode& node = tree.GetNode(nodes.back());
    nodes.pop_back();
    if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
      const CAABox bounds = GetBounds(local);
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const COBBox& box = tree.GetNode(i).GetBox();
        if (box.IntersectsAABox(bounds) && OBBox(local, box) != kRR_Miss) {
          nodes.push_back(i);
        }
      }
    } else if (node.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CCollisionMaterial merged =
            CCollisionMaterial::MergeSurfaceWithObjectMaterial(tree.GetMaterial(i), object.GetMaterial());
        if (!filter.Passes(object, merged)) {
          continue;
        }
        const CCollisionTriangle triangle = tree.GetTriangle(i);
        const ERayResult hit = backfacing == kBT_Unknown0
                                   ? Triangle(local, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC(),
                                              normal, distance)
                                   : TriangleNoBackface(local, triangle.GetPointA(), triangle.GetPointB(),
                                                        triangle.GetPointC(), normal, distance);
        if (hit == kRR_Hit) {
          material = merged;
          local = CFixedLengthRay(local.GetStart(), local.GetDirection(), distance);
          result = kRR_Hit;
        }
      }
    }
  }
  if (result == kRR_Hit) {
    TransformHit(xf, normal, distance);
  }
  return result;
}

} // namespace NCollisionRayCast
