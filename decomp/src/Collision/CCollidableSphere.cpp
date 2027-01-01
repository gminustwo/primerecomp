#include "Collision/CCollidableSphere.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"

CCollidableSphere::CCollidableSphere(const TUniqueId& scriptObjectId, const CCollisionMaterial& material,
                                     const CSphere& sphere, ETransformationBehavior behavior)
: CCollidableObject(scriptObjectId, material), mSphere(sphere), mBehavior(behavior), x38_(false) {}

CCollidableSphere::CCollidableSphere(CInputStream& in)
: CCollidableObject(in), mSphere(in), x38_(false) {}

CAABox CCollidableSphere::GetTransformedAABox(const CTransform4f& xf) const {
  return GetTransformedSphere(xf).CalculateAABox();
}

CSphere CCollidableSphere::GetTransformedSphere(const CTransform4f& xf) const {
  if (mBehavior == kTB_Unknown0) {
    return CSphere(xf.GetColumn(3) + mSphere.GetCenter(), mSphere.GetRadius());
  }
  return CSphere(xf * mSphere.GetCenter(), mSphere.GetRadius());
}

CAABox CCollidableSphere::GetAABox() const { return mSphere.CalculateAABox(); }

bool CCollidableSphere::CanBoundsRotate() const { return true; }

CCollidableObject::EObjectType CCollidableSphere::GetObjectType() const { return kOT_Sphere; }

NCollisionRayCast::ERayResult CCollidableSphere::RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                                         const ICollisionFilter& filter,
                                                         NCollisionRayCast::EBackfacingTris backfacing,
                                                         float& distance, CUnitVector3f& normal,
                                                         CCollisionMaterial& material) const {
  if (!filter.Passes(*this, mMaterial)) {
    return NCollisionRayCast::kRR_Miss;
  }
  float hitDistance = ray.GetLength();
  CUnitVector3f hitNormal(0.f, 1.f, 0.f);
  CVector3f hitPoint(0.f, 0.f, 0.f);
  const NCollisionRayCast::ERayResult result =
      NCollisionRayCast::Sphere(ray, GetTransformedSphere(xf), hitPoint, hitNormal, hitDistance);
  if (result != NCollisionRayCast::kRR_Miss) {
    distance = hitDistance;
    material = mMaterial;
    normal = hitNormal;
  }
  return result;
}

void CCollidableSphere::SetSphere(const CSphere& sphere) {
  mSphere = sphere;
  x38_ = true;
}

bool CCollidableSphere::Sphere_Sphere(const CCollidableObject& a, const CTransform4f& xfA,
                                      const CCollidableObject& b, const CTransform4f& xfB,
                                      const ICollisionFilter& filter, CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CSphere sphereA = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CSphere sphereB = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  const float radii = sphereA.GetRadius() + sphereB.GetRadius();
  if (!((sphereA.GetCenter() - sphereB.GetCenter()).MagSquared() <= radii * radii)) {
    return false;
  }
  CVector3f normal = sphereB.GetCenter() - sphereA.GetCenter();
  if (!normal.IsNormalizable()) {
    return false;
  }
  const float depth = radii - normal.NormalizeWithMagnitude();
  const CVector3f pointA = sphereA.GetCenter() + sphereA.GetRadius() * normal;
  const CVector3f pointB = sphereB.GetCenter() - sphereB.GetRadius() * normal;
  const CCollisionContact contactA(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(pointA),
                                   AsUnitVector(normal), depth, a);
  const CCollisionContact contactB(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(pointB),
                                   -AsUnitVector(normal), depth, b);
  CCollisionInfo info;
  info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(contactA, contactB)));
  list.AddCollisionInfo(info);
  return true;
}

// The helpers' names are guesses. Boxes here are by their corners.

static inline float DistanceSquared(const CVector3f& min, const CVector3f& max, const CVector3f& point) {
  float result = 0.f;
  for (int i = 0; i < 3; ++i) {
    if (point[i] < min[i]) {
      result += (point[i] - min[i]) * (point[i] - min[i]);
    } else if (point[i] > max[i]) {
      result += (point[i] - max[i]) * (point[i] - max[i]);
    }
  }
  return result;
}

// Where a box is nearest to a point outside of it: on a face when the point is outside along one axis, on an edge for
// two and at a corner for three.
struct SNearestOutside {
  CVector3f mPoint;
  CVector3f mNormal; // the sum of the faces' normals
  CVector3f mStart;  // of the edge; the corner
  CVector3f mEnd;
  int mAxisCount;
};

static inline void FindNearestOutside(const CVector3f& min, const CVector3f& max, const CVector3f& point,
                                      SNearestOutside& out) {
  out.mPoint = point;
  out.mNormal = CVector3f(0.f, 0.f, 0.f);
  out.mStart = min;
  out.mEnd = max;
  out.mAxisCount = 0;
  for (int i = 0; i < 3; ++i) {
    float face;
    float side;
    if (point[i] < min[i]) {
      face = min[i];
      side = -1.f;
    } else if (point[i] > max[i]) {
      face = max[i];
      side = 1.f;
    } else {
      continue;
    }
    CVector3f normal(0.f, 0.f, 0.f);
    normal[i] = side;
    out.mNormal = out.mNormal + normal;
    out.mPoint[i] = face;
    out.mStart[i] = face;
    out.mEnd[i] = face;
    ++out.mAxisCount;
  }
}

// The nearest face to a point inside of a box; gives the way there.
static inline float FindNearestFace(const CVector3f& min, const CVector3f& max, const CVector3f& point,
                                    CVector3f& facePoint, CVector3f& normal) {
  float distance = point.GetX() - min.GetX();
  normal = CVector3f(-1.f, 0.f, 0.f);
  facePoint = CVector3f(min.GetX(), point.GetY(), point.GetZ());
  if (point.GetY() - min.GetY() < distance) {
    distance = point.GetY() - min.GetY();
    normal = CVector3f(0.f, -1.f, 0.f);
    facePoint = CVector3f(point.GetX(), min.GetY(), point.GetZ());
  }
  if (point.GetZ() - min.GetZ() < distance) {
    distance = point.GetZ() - min.GetZ();
    normal = CVector3f(0.f, 0.f, -1.f);
    facePoint = CVector3f(point.GetX(), point.GetY(), min.GetZ());
  }
  if (max.GetX() - point.GetX() < distance) {
    distance = max.GetX() - point.GetX();
    normal = CVector3f(1.f, 0.f, 0.f);
    facePoint = CVector3f(max.GetX(), point.GetY(), point.GetZ());
  }
  if (max.GetY() - point.GetY() < distance) {
    distance = max.GetY() - point.GetY();
    normal = CVector3f(0.f, 1.f, 0.f);
    facePoint = CVector3f(point.GetX(), max.GetY(), point.GetZ());
  }
  if (max.GetZ() - point.GetZ() < distance) {
    distance = max.GetZ() - point.GetZ();
    normal = CVector3f(0.f, 0.f, 1.f);
    facePoint = CVector3f(point.GetX(), point.GetY(), max.GetZ());
  }
  return distance;
}

bool CCollidableSphere::AABox_Sphere(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                     const CTransform4f& xfB, const ICollisionFilter& filter,
                                     CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  return AABox_Sphere(static_cast< const CCollidableAABox& >(a), xfA, static_cast< const CCollidableSphere& >(b), xfB,
                      list);
}

bool CCollidableSphere::AABox_Sphere(const CCollidableAABox& a, const CTransform4f& xfA, const CCollidableSphere& b,
                                     const CTransform4f& xfB, CCollisionInfoList& list) {
  const CAABox box = a.GetTransformedAABox(xfA);
  const CSphere sphere = b.GetTransformedSphere(xfB);
  const CVector3f& center = sphere.GetCenter();
  const float radius = sphere.GetRadius();
  const float distanceSquared = DistanceSquared(box.GetMinPoint(), box.GetMaxPoint(), center);

  if (__builtin_fabsf(distanceSquared) < 0.00001f) {
    // The center is inside.
    CVector3f facePoint;
    CVector3f normal;
    const float depth =
        FindNearestFace(box.GetMinPoint(), box.GetMaxPoint(), center, facePoint, normal) + radius;
    const CVector3f spherePoint = center - radius * normal;
    const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                          -AsUnitVector(normal), depth, b);
    const CCollisionContact boxContact(CCollisionContact::kCT_Face, list.AddCollisionPointToPool(facePoint),
                                       AsUnitVector(normal), depth, a);
    CCollisionInfo info;
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
    list.AddCollisionInfo(info);
    return true;
  }

  if (!(distanceSquared < radius * radius)) {
    return false;
  }

  SNearestOutside nearest;
  FindNearestOutside(box.GetMinPoint(), box.GetMaxPoint(), center, nearest);
  const float distance = FastSqrtF(distanceSquared);
  const float depth = radius - distance;
  const CUnitVector3f toBox(nearest.mPoint - center);
  const int spherePoint = list.AddCollisionPointToPool(center + radius * toBox);
  const CCollisionContact sphereContact(CCollisionContact::kCT_Point, spherePoint, toBox, depth, b);
  CCollisionInfo info;
  if (nearest.mAxisCount == 1) {
    const int point = list.AddCollisionPointToPool(center + distance * toBox);
    const CCollisionContact boxContact(CCollisionContact::kCT_Face, point, AsUnitVector(nearest.mNormal), depth, a);
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
  } else if (nearest.mAxisCount == 2) {
    const int start = list.AddCollisionPointToPool(nearest.mStart);
    const int end = list.AddCollisionPointToPool(nearest.mEnd);
    const CCollisionContact boxContact(CCollisionContact::kCT_Edge, start, end, CUnitVector3f(nearest.mNormal), depth,
                                       a);
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
  } else if (nearest.mAxisCount == 3) {
    const int point = list.AddCollisionPointToPool(nearest.mStart);
    const CCollisionContact boxContact(CCollisionContact::kCT_Point, point, CUnitVector3f(nearest.mNormal), depth, a);
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
  }
  list.AddCollisionInfo(info);
  return true;
}

bool CCollidableSphere::Sphere_AABox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                     const CTransform4f& xfB, const ICollisionFilter& filter,
                                     CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  return AABox_Sphere(static_cast< const CCollidableAABox& >(b), xfB, static_cast< const CCollidableSphere& >(a), xfA,
                      list);
}

bool CCollidableSphere::OBBox_Sphere(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                     const CTransform4f& xfB, const ICollisionFilter& filter,
                                     CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  return OBBox_Sphere(static_cast< const CCollidableOBBox& >(a), xfA, static_cast< const CCollidableSphere& >(b), xfB,
                      list);
}

bool CCollidableSphere::OBBox_Sphere(const CCollidableOBBox& a, const CTransform4f& xfA, const CCollidableSphere& b,
                                     const CTransform4f& xfB, CCollisionInfoList& list) {
  const CTransform4f toWorld = xfA * a.GetOBBox().GetTransform();
  const CVector3f& max = a.GetOBBox().GetSize();
  const CVector3f min = -max;
  const CTransform4f toBox = toWorld.GetInverse();
  const CSphere sphere = b.GetTransformedSphere(xfB);
  const float radius = sphere.GetRadius();
  const CVector3f center = toBox * sphere.GetCenter();
  const float distanceSquared = DistanceSquared(min, max, center);

  if (__builtin_fabsf(distanceSquared) < 0.00001f) {
    // The center is inside.
    CVector3f localFacePoint;
    CVector3f localNormal;
    const float depth = FindNearestFace(min, max, center, localFacePoint, localNormal) + radius;
    const CVector3f facePoint = toWorld * localFacePoint;
    const CUnitVector3f normal(toWorld.Rotate(localNormal));
    // Not on the far side of the sphere as in AABox_Sphere: the game's own.
    const CVector3f spherePoint = toWorld * (center + radius * localNormal);
    const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                          -normal, depth, b);
    const CCollisionContact boxContact(CCollisionContact::kCT_Face, list.AddCollisionPointToPool(facePoint), normal,
                                       depth, a);
    CCollisionInfo info;
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
    list.AddCollisionInfo(info);
    return true;
  }

  if (!(distanceSquared < radius * radius)) {
    return false;
  }

  SNearestOutside nearest;
  FindNearestOutside(min, max, center, nearest);
  const float distance = FastSqrtF(distanceSquared);
  const float depth = radius - distance;
  // Its direction stays the box's own in the sphere's contact: the game's own.
  const CUnitVector3f toNearest(nearest.mPoint - center);
  const int spherePoint = list.AddCollisionPointToPool(toWorld * (center + radius * toNearest));
  const CCollisionContact sphereContact(CCollisionContact::kCT_Point, spherePoint, toNearest, depth, b);
  const CVector3f normal = toWorld.Rotate(nearest.mNormal);
  CCollisionInfo info;
  if (nearest.mAxisCount == 1) {
    const int point = list.AddCollisionPointToPool(toWorld * (center + distance * toNearest));
    const CCollisionContact boxContact(CCollisionContact::kCT_Face, point, AsUnitVector(normal), depth, a);
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
  } else if (nearest.mAxisCount == 2) {
    const int start = list.AddCollisionPointToPool(toWorld * nearest.mStart);
    const int end = list.AddCollisionPointToPool(toWorld * nearest.mEnd);
    const CCollisionContact boxContact(CCollisionContact::kCT_Edge, start, end, CUnitVector3f(normal), depth, a);
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
  } else if (nearest.mAxisCount == 3) {
    const int point = list.AddCollisionPointToPool(toWorld * nearest.mStart);
    const CCollisionContact boxContact(CCollisionContact::kCT_Point, point, CUnitVector3f(normal), depth, a);
    info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(sphereContact, boxContact)));
  }
  list.AddCollisionInfo(info);
  return true;
}

bool CCollidableSphere::Sphere_OBBox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                     const CTransform4f& xfB, const ICollisionFilter& filter,
                                     CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  return OBBox_Sphere(static_cast< const CCollidableOBBox& >(b), xfB, static_cast< const CCollidableSphere& >(a), xfA,
                      list);
}
