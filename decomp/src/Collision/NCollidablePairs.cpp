#include "Collision/NCollidablePairs.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableAABoxTree.hpp"
#include "Collision/CCollidableCapsule.hpp"
#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollidableOBBoxTree.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/NCollidableBoxTree.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CQuad.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"

// The names of all static functions are guesses.
namespace NCollidablePairs {
static const float kEpsilon = 0.00001f;

// The two corners of each edge of a box.
static const int kBoxEdges[12][2] = {
    {0, 1}, {0, 2}, {3, 1}, {3, 2}, {4, 5}, {4, 6}, {7, 5}, {7, 6}, {0, 4}, {1, 5}, {2, 6}, {3, 7},
};

typedef rstl::reserved_vector< CPlane, 6 > TPlanes;
typedef rstl::reserved_vector< CVector3f, 8 > TCorners;
typedef rstl::reserved_vector< CVector3f, 9 > TPolygon;

static bool CollideCapsuleWithBox(const CCollidableCapsule& a, const CCollidableObject& b, const COBBox& box,
                                  const CTransform4f& xfA, CCollisionInfoList& list);
static bool CollideCapsuleWithSphere(const CCollidableCapsule& a, const CCollidableSphere& b, const CTransform4f& xfA,
                                     const CTransform4f& xfB, CCollisionInfoList& list);

static inline void AddCollision(const CCollisionContact& contactA, const CCollisionContact& contactB,
                                CCollisionInfoList& list) {
  CCollisionInfo info;
  info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(contactA, contactB)));
  list.AddCollisionInfo(info);
}

// An impact between a box, by its planes and corners, and one triangle of the other object: the triangle's part in
// the box, and how deep it's in there.
static void AddTriangleImpact(const TPlanes& planes, const TCorners& corners, const CCollisionTriangle& triangle,
                              const CUnitVector3f& normal, const CCollidableObject& a, const CCollidableObject& b,
                              CCollisionInfoList& list, CCollisionInfo& info) {
  TPlanes crossed;
  TPolygon polygons[2];
  polygons[0].push_back(triangle.GetPointA());
  polygons[0].push_back(triangle.GetPointB());
  polygons[0].push_back(triangle.GetPointC());
  int current = 0;
  CVector3f crossing(0.f, 0.f, 0.f);
  for (int i = 0; i < planes.size(); ++i) {
    TPolygon& clipped = polygons[current ^ 1];
    const TPolygon& polygon = polygons[current];
    clipped.clear();
    if (polygon.size() <= 0) {
      return;
    }
    const CPlane& plane = planes[i];
    bool crosses = false;
    bool inFront = CVector3f::Dot(plane.GetNormal(), polygon[0]) >= plane.GetConstant();
    for (int j = 0; j < polygon.size(); ++j) {
      const CVector3f point = polygon[j];
      const CVector3f next = polygon[j == polygon.size() - 1 ? 0 : j + 1];
      if (!inFront) {
        clipped.push_back(point);
      }
      const bool nextInFront = CVector3f::Dot(plane.GetNormal(), next) >= plane.GetConstant();
      if (inFront != nextInFront) {
        crossing = plane.ClipLineSegmentVector(point, next);
        clipped.push_back(crossing);
        crosses = true;
      }
      inFront = nextInFront;
    }
    if (crosses) {
      crossed.push_back(plane);
    }
    if (clipped.size() == 0) {
      return;
    }
    current ^= 1;
  }
  if (crossed.size() == 0) {
    return;
  }

  // The deepest corner behind the triangle's plane.
  float cornerDepth = 0.f;
  for (TCorners::const_iterator it = corners.begin(); it != corners.end(); ++it) {
    cornerDepth = CMath::FastMax(cornerDepth, CVector3f::Dot(crossing - *it, normal));
  }
  // The longest way out of the box for the polygon and to the triangle for the corners.
  const TPolygon& polygon = polygons[current];
  float depth = 0.f;
  for (TPolygon::const_iterator it = polygon.begin(); it != polygon.end(); ++it) {
    const CVector3f point = *it;
    const CVector3f back = -normal;
    const CFixedLengthRay ray(point, static_cast< const CUnitVector3f& >(back), 100000000000.f);
    for (TPlanes::const_iterator plane = planes.begin(); plane != planes.end(); ++plane) {
      float distance = 0.f;
      if (NCollisionRayCast::Plane(ray, *plane, distance) == NCollisionRayCast::kRR_Hit) {
        depth = CMath::FastMax(distance, depth);
      }
    }
  }
  for (TCorners::const_iterator it = corners.begin(); it != corners.end(); ++it) {
    const CFixedLengthRay ray(*it, normal, cornerDepth + 0.1f);
    CUnitVector3f hitNormal(0.f, 1.f, 0.f);
    float distance = 0.f;
    if (NCollisionRayCast::TriangleNoBackface(ray, triangle.GetPointC(), triangle.GetPointB(), triangle.GetPointA(),
                                              hitNormal, distance) == NCollisionRayCast::kRR_Hit) {
      depth = CMath::FastMax(depth, distance);
    }
  }
  if (__builtin_fabsf(depth) < kEpsilon) {
    depth = cornerDepth;
  }
  if (depth <= 0.f) {
    depth = 0.f;
  }

  const CCollisionContact boxContact(CCollisionContact::kCT_Face, list.AddCollisionPointToPool(crossing),
                                     crossed.back().GetNormal(), depth, 0.f, a.GetMaterial(), a);
  int first = -1;
  int last = -1;
  for (TPolygon::const_iterator it = polygon.begin(); it != polygon.end(); ++it) {
    last = list.AddCollisionPointToPool(*it);
    if (first == -1) {
      first = last;
    }
  }
  const CCollisionContact triangleContact(CCollisionContact::kCT_Face, first, last, normal, 0.f, 0.f,
                                          triangle.GetMaterial(), b);
  info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(boxContact, triangleContact)));
}

bool AABox_OBBox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                 const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  CCollisionInfo info;
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox aabox = a.GetAABox().GetTranslatedAABox(xfA.GetColumn(3));
  const COBBox obbox = static_cast< const CCollidableOBBox& >(b).GetTransformedOBBox(xfB);
  if (obbox.IntersectsAABox(aabox)) {
    const CVector3f& min = aabox.GetMinPoint();
    const CVector3f& max = aabox.GetMaxPoint();
    TPlanes planes;
    planes.push_back(CPlane(CUnitVector3f(-1.f, -0.f, -0.f), -min.GetX()));
    planes.push_back(CPlane(CUnitVector3f(1.f, 0.f, 0.f), max.GetX()));
    planes.push_back(CPlane(CUnitVector3f(-0.f, -0.f, -1.f), -min.GetZ()));
    planes.push_back(CPlane(CUnitVector3f(0.f, 0.f, 1.f), max.GetZ()));
    planes.push_back(CPlane(CUnitVector3f(-0.f, -1.f, -0.f), -min.GetY()));
    planes.push_back(CPlane(CUnitVector3f(0.f, 1.f, 0.f), max.GetY()));
    TCorners corners;
    corners.push_back(CVector3f(min.GetX(), max.GetY(), min.GetZ()));
    corners.push_back(CVector3f(min.GetX(), min.GetY(), min.GetZ()));
    corners.push_back(CVector3f(max.GetX(), min.GetY(), min.GetZ()));
    corners.push_back(CVector3f(max.GetX(), max.GetY(), min.GetZ()));
    corners.push_back(CVector3f(max.GetX(), max.GetY(), max.GetZ()));
    corners.push_back(CVector3f(max.GetX(), min.GetY(), max.GetZ()));
    corners.push_back(CVector3f(min.GetX(), min.GetY(), max.GetZ()));
    corners.push_back(CVector3f(min.GetX(), max.GetY(), max.GetZ()));
    for (int i = 0; i < 6; ++i) {
      const CQuad face = obbox.GetFace(COBBox::EBoxFaceId(i));
      const CCollisionTriangle triangle0(face.GetPoint(0), face.GetPoint(1), face.GetPoint(2), b.GetMaterial());
      const CCollisionTriangle triangle1(face.GetPoint(0), face.GetPoint(2), face.GetPoint(3), b.GetMaterial());
      const CVector3f normal = NCollidableBoxTree::NCollisionHelpers::calculate_normal(triangle0);
      const CUnitVector3f& faceNormal = static_cast< const CUnitVector3f& >(normal);
      if (filter.SurfaceCollisionPasses(b, b.GetMaterial(), faceNormal)) {
        AddTriangleImpact(planes, corners, triangle0, faceNormal, a, b, list, info);
        AddTriangleImpact(planes, corners, triangle1, faceNormal, a, b, list, info);
      }
    }
  }
  if (info.GetImpactCount() <= 0) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}

bool Capsule_AABoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                       const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const CAABoxCollisionTree& tree = static_cast< const CCollidableAABoxTree& >(b).GetAABoxCollisionTree();
  CCollisionInfo info;
  const CAABox bounds = capsule.CalculateAABox();
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CCapsule, CAABoxCollisionTree > data = {
      capsule, bounds, filter, tree, xfB, a, b, list, info};
  if (!NCollidableBoxTree::iterative_collide_boxtree(data)) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}

bool Capsule_OBBoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                       const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetOBBoxCollisionTree();
  CCollisionInfo info;
  const CAABox bounds = capsule.CalculateAABox();
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CCapsule, COBBoxCollisionTree > data = {
      capsule, bounds, filter, tree, xfB, a, b, list, info};
  if (!NCollidableBoxTree::iterative_collide_boxtree(data)) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}

bool Capsule_AABox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                   const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox box = b.GetAABox().GetTranslatedAABox(xfB.GetColumn(3));
  return CollideCapsuleWithBox(static_cast< const CCollidableCapsule& >(a), b, COBBox::FromAABox(box), xfA, list);
}

// Numbered as CAABox::GetPoint does.
static inline CVector3f GetCorner(const COBBox& box, int corner) {
  const CVector3f ends[2] = {-box.GetSize(), box.GetSize()};
  return box.GetTransform() *
         CVector3f(ends[corner & 1].GetX(), ends[(corner >> 1) & 1].GetY(), ends[(corner >> 2) & 1].GetZ());
}

// Of a capsule and a box that is at its place already.
static bool CollideCapsuleWithBox(const CCollidableCapsule& a, const CCollidableObject& b, const COBBox& box,
                                  const CTransform4f& xfA, CCollisionInfoList& list) {
  const CCapsule capsule = a.GetTransformedCapsule(xfA);
  if (!NCollisionBoolean::Capsule_OBBox(capsule, box)) {
    return false;
  }
  const CTransform4f& xf = box.GetTransform();
  const CVector3f center = xf.GetColumn(3);
  const CVector3f right = xf.GetColumn(0);
  const CVector3f up = xf.GetColumn(1);
  const CVector3f forward = xf.GetColumn(2);
  const float centerX = CVector3f::Dot(center, right);
  const float centerY = CVector3f::Dot(center, up);
  const float centerZ = CVector3f::Dot(center, forward);
  const CVector3f normals[6] = {-right, right, -up, up, -forward, forward};
  const float constants[6] = {box.GetSize().GetX() - centerX, centerX + box.GetSize().GetX(),
                              box.GetSize().GetY() - centerY, centerY + box.GetSize().GetY(),
                              box.GetSize().GetZ() - centerZ, centerZ + box.GetSize().GetZ()};
  const float radius = capsule.GetRadius();

  // First whether the capsule goes through a face, or lies just under it.
  for (int i = 0; i < 6; ++i) {
    const CVector3f& normal = normals[i];
    const float heightA = CVector3f::Dot(normal, capsule.GetPointA()) - (radius + constants[i]);
    const float heightB = CVector3f::Dot(normal, capsule.GetPointB()) - (radius + constants[i]);
    CVector3f point;
    if (CMath::FastFSel(heightA, 1.f, -1.f) == CMath::FastFSel(heightB, 1.f, -1.f)) {
      if (!(heightA > -2.f * radius && heightA < 0.f && heightB > -2.f * radius && heightB < 0.f)) {
        continue;
      }
      point = (capsule.GetPointA() + capsule.GetPointB()) * 0.5f;
    } else {
      point = capsule.GetPointA() + (capsule.GetPointB() - capsule.GetPointA()) * (heightA / (heightA - heightB));
    }
    bool inside = true;
    for (int j = 0; j < 6; ++j) {
      if (j != i && CVector3f::Dot(point, normals[j]) - constants[j] > 0.f) {
        inside = false;
        break;
      }
    }
    if (!inside) {
      continue;
    }
    const CVector3f boxPoint = point - radius * normal;
    const float depth = radius + CMath::FastFSel(heightB, heightA, heightB);
    const CVector3f capsulePoint = capsule.ClampToSurface(boxPoint);
    const CUnitVector3f capsuleNormal = capsule.GetSurfaceNormal(capsulePoint);
    const CCollisionContact capsuleContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(capsulePoint),
                                           capsuleNormal, depth, a);
    const CCollisionContact boxContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(boxPoint),
                                       AsUnitVector(normal), depth, b);
    AddCollision(capsuleContact, boxContact, list);
    return true;
  }

  for (int i = 0; i < 12; ++i) {
    const CVector3f start = GetCorner(box, kBoxEdges[i][0]);
    const CVector3f end = GetCorner(box, kBoxEdges[i][1]);
    CVector3f axisPoint;
    CVector3f edgePoint;
    const float squared = NCollisionUtils::squared_distance_between_line_segments(
        capsule.GetPointA(), capsule.GetPointB(), start, end, axisPoint, edgePoint);
    if (squared < radius * radius) {
      const float depth = radius - CMath::SqrtF(squared);
      const CVector3f capsulePoint = capsule.ClampToSurface(edgePoint);
      const CUnitVector3f normal = capsule.GetSurfaceNormal(capsulePoint);
      const CCollisionContact capsuleContact(CCollisionContact::kCT_Point,
                                             list.AddCollisionPointToPool(capsulePoint), normal, depth, a);
      const CCollisionContact boxContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(edgePoint),
                                         -normal, depth, b);
      AddCollision(capsuleContact, boxContact, list);
      return true;
    }
  }
  return false;
}

bool AABox_Capsule(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                   const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox box = a.GetAABox().GetTranslatedAABox(xfA.GetColumn(3));
  return CollideCapsuleWithBox(static_cast< const CCollidableCapsule& >(b), a, COBBox::FromAABox(box), xfB, list);
}

bool Capsule_OBBox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                   const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const COBBox box = static_cast< const CCollidableOBBox& >(b).GetTransformedOBBox(xfB);
  return CollideCapsuleWithBox(static_cast< const CCollidableCapsule& >(a), b, box, xfA, list);
}

bool Capsule_Sphere(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                    const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  return CollideCapsuleWithSphere(static_cast< const CCollidableCapsule& >(a),
                                  static_cast< const CCollidableSphere& >(b), xfA, xfB, list);
}

static bool CollideCapsuleWithSphere(const CCollidableCapsule& a, const CCollidableSphere& b, const CTransform4f& xfA,
                                     const CTransform4f& xfB, CCollisionInfoList& list) {
  const CCapsule capsule = a.GetTransformedCapsule(xfA);
  const CSphere sphere = b.GetTransformedSphere(xfB);
  if (!NCollisionBoolean::Capsule_Sphere(capsule, sphere)) {
    return false;
  }
  const CVector3f capsulePoint = capsule.ClampToSurface(sphere.GetCenter());
  CVector3f toCapsule = capsulePoint - sphere.GetCenter();
  if (!toCapsule.IsNormalizable()) {
    return false;
  }
  const float depth = sphere.GetRadius() - toCapsule.NormalizeWithMagnitude();
  const CUnitVector3f capsuleNormal = capsule.GetSurfaceNormal(capsulePoint);
  const CVector3f spherePoint = sphere.GetRadius() * toCapsule + sphere.GetCenter();
  const CCollisionContact capsuleContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(capsulePoint),
                                         capsuleNormal, depth, a);
  const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                        AsUnitVector(toCapsule), depth, b);
  AddCollision(capsuleContact, sphereContact, list);
  return true;
}

bool Sphere_Capsule(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                    const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  return CollideCapsuleWithSphere(static_cast< const CCollidableCapsule& >(b),
                                  static_cast< const CCollidableSphere& >(a), xfB, xfA, list);
}

bool Capsule_Capsule(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                     const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CCapsule capsuleA = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const CCapsule capsuleB = static_cast< const CCollidableCapsule& >(b).GetTransformedCapsule(xfB);
  if (!NCollisionBoolean::Capsule_Capsule(capsuleA, capsuleB)) {
    return false;
  }
  CVector3f axisPointA;
  CVector3f axisPointB;
  NCollisionUtils::squared_distance_between_line_segments(capsuleA.GetPointA(), capsuleA.GetPointB(),
                                                          capsuleB.GetPointA(), capsuleB.GetPointB(), axisPointA,
                                                          axisPointB);
  CVector3f normal = axisPointB - axisPointA;
  if (!normal.IsNormalizable()) {
    return false;
  }
  const float depth = (capsuleA.GetRadius() + capsuleB.GetRadius()) - normal.NormalizeWithMagnitude();
  const CVector3f pointA = capsuleA.GetRadius() * normal + axisPointA;
  const CVector3f pointB = axisPointB - capsuleB.GetRadius() * normal;
  const CCollisionContact contactA(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(pointA),
                                   AsUnitVector(normal), depth, a);
  const CCollisionContact contactB(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(pointB),
                                   -AsUnitVector(normal), depth, b);
  AddCollision(contactA, contactB, list);
  return true;
}

bool AABox_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox boxA = a.GetTransformedAABox(xfA);
  const CAABox boxB = b.GetTransformedAABox(xfB);
  return boxA.DoBoundsOverlap(boxB);
}

bool AABox_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox box = a.GetTransformedAABox(xfA);
  const CSphere sphere = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  return NCollisionBoolean::Sphere_AABox(sphere, box);
}

bool AABox_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox aabox = a.GetTransformedAABox(xfA);
  const COBBox obbox = static_cast< const CCollidableOBBox& >(b).GetTransformedOBBox(xfB);
  return obbox.IntersectsAABox(aabox);
}

bool AABox_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter) {
  const CAABox box = a.GetTransformedAABox(xfA);
  const CAABoxCollisionTree& tree = static_cast< const CCollidableAABoxTree& >(b).GetAABoxCollisionTree();
  const NCollidableBoxTree::STreeData< CAABox, CAABoxCollisionTree > data = {box, filter, tree, xfB, b};
  return NCollidableBoxTree::iterative_collide_boxtree(data);
}

bool AABox_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter) {
  const CAABox box = a.GetTransformedAABox(xfA);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< CAABox, COBBoxCollisionTree > data = {box, filter, tree, xfB, b};
  return NCollidableBoxTree::iterative_collide_boxtree(data);
}

bool Sphere_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABox box = b.GetTransformedAABox(xfB);
  return NCollisionBoolean::Sphere_AABox(sphere, box);
}

bool Sphere_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CSphere sphereA = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CSphere sphereB = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  return NCollisionBoolean::Sphere_Sphere(sphereA, sphereB);
}

bool Sphere_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const COBBox box = static_cast< const CCollidableOBBox& >(b).GetTransformedOBBox(xfB);
  return NCollisionBoolean::Sphere_OBBox(sphere, box);
}

bool Sphere_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABoxCollisionTree& tree = static_cast< const CCollidableAABoxTree& >(b).GetAABoxCollisionTree();
  const NCollidableBoxTree::STreeData< CSphere, CAABoxCollisionTree > data = {sphere, filter, tree, xfB, b};
  return NCollidableBoxTree::iterative_collide_boxtree(data);
}

bool OBBox_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const COBBox obbox = static_cast< const CCollidableOBBox& >(a).GetTransformedOBBox(xfA);
  const CAABox aabox = b.GetTransformedAABox(xfB);
  return obbox.IntersectsAABox(aabox);
}

bool OBBox_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const COBBox boxA = static_cast< const CCollidableOBBox& >(a).GetTransformedOBBox(xfA);
  const COBBox boxB = static_cast< const CCollidableOBBox& >(b).GetTransformedOBBox(xfB);
  return boxA.OBBIntersectsBox(boxB);
}

bool OBBox_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const COBBox box = static_cast< const CCollidableOBBox& >(a).GetTransformedOBBox(xfA);
  const CSphere sphere = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  return NCollisionBoolean::Sphere_OBBox(sphere, box);
}

bool OBBox_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter) {
  const COBBox box = static_cast< const CCollidableOBBox& >(a).GetTransformedOBBox(xfA);
  const CAABoxCollisionTree& tree = static_cast< const CCollidableAABoxTree& >(b).GetAABoxCollisionTree();
  const NCollidableBoxTree::STreeData< COBBox, CAABoxCollisionTree > data = {box, filter, tree, xfB, b};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

bool OBBox_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter) {
  const COBBox box = static_cast< const CCollidableOBBox& >(a).GetTransformedOBBox(xfA);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< COBBox, COBBoxCollisionTree > data = {box, filter, tree, xfB, b};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

bool OBBox_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const COBBox box = static_cast< const CCollidableOBBox& >(a).GetTransformedOBBox(xfA);
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(b).GetTransformedCapsule(xfB);
  return NCollisionBoolean::Capsule_OBBox(capsule, box);
}

bool Sphere_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< CSphere, COBBoxCollisionTree > data = {sphere, filter, tree, xfB, b};
  return NCollidableBoxTree::iterative_collide_boxtree(data);
}

bool Sphere_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                            const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(b).GetTransformedCapsule(xfB);
  return NCollisionBoolean::Capsule_Sphere(capsule, sphere);
}

bool Capsule_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const CAABox box = b.GetTransformedAABox(xfB);
  return NCollisionBoolean::Capsule_AABox(capsule, box);
}

bool Capsule_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const COBBox box = static_cast< const CCollidableOBBox& >(b).GetTransformedOBBox(xfB);
  return NCollisionBoolean::Capsule_OBBox(capsule, box);
}

bool Capsule_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                            const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const CSphere sphere = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  return NCollisionBoolean::Capsule_Sphere(capsule, sphere);
}

bool Capsule_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CCapsule capsuleA = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const CCapsule capsuleB = static_cast< const CCollidableCapsule& >(b).GetTransformedCapsule(xfB);
  return NCollisionBoolean::Capsule_Capsule(capsuleA, capsuleB);
}

bool Capsule_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter) {
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const CAABoxCollisionTree& tree = static_cast< const CCollidableAABoxTree& >(b).GetAABoxCollisionTree();
  const NCollidableBoxTree::STreeData< CCapsule, CAABoxCollisionTree > data = {capsule, filter, tree, xfB, b};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

bool Capsule_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter) {
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(a).GetTransformedCapsule(xfA);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< CCapsule, COBBoxCollisionTree > data = {capsule, filter, tree, xfB, b};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

bool OBBoxTree_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox box = b.GetTransformedAABox(xfB);
  const CPassAllCollisionFilter passAll;
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(a).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< CAABox, COBBoxCollisionTree > data = {box, passAll, tree, xfA, a};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

bool OBBoxTree_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  const CPassAllCollisionFilter passAll;
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(a).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< CSphere, COBBoxCollisionTree > data = {sphere, passAll, tree, xfA, a};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

bool OBBoxTree_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const COBBox box = static_cast< const CCollidableOBBox& >(b).GetTransformedOBBox(xfB);
  const CPassAllCollisionFilter passAll;
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(a).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< COBBox, COBBoxCollisionTree > data = {box, passAll, tree, xfA, a};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

bool OBBoxTree_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(b).GetTransformedCapsule(xfB);
  const CPassAllCollisionFilter passAll;
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(a).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< CCapsule, COBBoxCollisionTree > data = {capsule, passAll, tree, xfA, a};
  return NCollidableBoxTree::recursive_collide_boxtree(data, tree.GetNode(0));
}

// Around the sphere on its whole way.
static inline CAABox GetPathBounds(const CSphere& sphere, const CUnitVector3f& direction, float distance) {
  CAABox bounds = sphere.CalculateAABox();
  const CAABox endBounds = sphere.CalculateAABox(CTransform4f::Translate(direction * distance));
  bounds.AccumulateBounds(endBounds.GetMinPoint());
  bounds.AccumulateBounds(endBounds.GetMaxPoint());
  return bounds;
}

NCollisionRayCast::ERayResult Sphere_AABoxTree_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                            const CCollidableObject& b, const CTransform4f& xfB,
                                                            const ICollisionFilter& filter,
                                                            const CUnitVector3f& direction, float& distance) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABox bounds = GetPathBounds(sphere, direction, distance);
  const CAABoxCollisionTree& tree = static_cast< const CCollidableAABoxTree& >(b).GetAABoxCollisionTree();
  const NCollidableBoxTree::STreeData< CSphere, CAABoxCollisionTree > data = {sphere, filter, tree, xfB, b};
  return NCollidableBoxTree::recursive_swept_boolean_collide_boxtree(data, tree.GetNode(0), bounds, direction,
                                                                     distance);
}

NCollisionRayCast::ERayResult Sphere_OBBoxTree_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                            const CCollidableObject& b, const CTransform4f& xfB,
                                                            const ICollisionFilter& filter,
                                                            const CUnitVector3f& direction, float& distance) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABox bounds = GetPathBounds(sphere, direction, distance);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetOBBoxCollisionTree();
  const NCollidableBoxTree::STreeData< CSphere, COBBoxCollisionTree > data = {sphere, filter, tree, xfB, b};
  return NCollidableBoxTree::recursive_swept_boolean_collide_boxtree(data, tree.GetNode(0), bounds, direction,
                                                                     distance);
}

// Shortens the way from enter to leave to the part between two sides of a box; false when nothing can be left.
static inline bool ClipToExtent(float start, float direction, float extent, float& enter, float& leave) {
  if (__builtin_fabsf(direction) < kEpsilon) {
    return !(__builtin_fabsf(start) > extent);
  }
  const float inverse = -FastReciprocalF(direction);
  const float side = CMath::FastFSel(direction, extent, -extent);
  enter = CMath::FastMax(enter, (start + side) * inverse);
  leave = CMath::FastMin(leave, (start - side) * inverse);
  return true;
}

// Where the sphere's center enters the box when that is larger by the radius on all sides.
static inline bool SweepToLargerBox(const CSphere& sphere, const CAABox& box, const CUnitVector3f& direction,
                                    float distance, float& enter) {
  const CVector3f size = box.GetMaxPoint() - box.GetMinPoint();
  const CVector3f start = sphere.GetCenter() - box.GetCenterPoint();
  const float radius = sphere.GetRadius();
  enter = 0.f;
  float leave = distance;
  return ClipToExtent(start.GetX(), direction.GetX(), radius + size.GetX() * 0.5f, enter, leave) &&
         ClipToExtent(start.GetY(), direction.GetY(), radius + size.GetY() * 0.5f, enter, leave) &&
         ClipToExtent(start.GetZ(), direction.GetZ(), radius + size.GetZ() * 0.5f, enter, leave) && !(leave <= enter);
}

static inline CVector3f ClampToBox(const CAABox& box, const CVector3f& point) {
  return CVector3f::ByElementMin(CVector3f::ByElementMax(box.GetMinPoint(), point), box.GetMaxPoint());
}

NCollisionRayCast::ERayResult Sphere_AABox_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                        const CCollidableObject& b, const CTransform4f& xfB,
                                                        const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                        float& distance) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABox box = b.GetTransformedAABox(xfB);
  if (NCollisionBoolean::Sphere_AABox(sphere, box)) {
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }
  float enter;
  if (!SweepToLargerBox(sphere, box, direction, distance, enter)) {
    return NCollisionRayCast::kRR_Miss;
  }
  const float radius = sphere.GetRadius();
  const CVector3f center = sphere.GetCenter() + enter * direction;
  const float reach = radius * radius + (radius + 3.f) * kEpsilon;
  const CVector3f boxPoint(CMath::Clamp< float >(box.GetMinPoint().GetX(), center.GetX(), box.GetMaxPoint().GetX()),
                           CMath::Clamp< float >(box.GetMinPoint().GetY(), center.GetY(), box.GetMaxPoint().GetY()),
                           CMath::Clamp< float >(box.GetMinPoint().GetZ(), center.GetZ(), box.GetMaxPoint().GetZ()));
  if (!((center - boxPoint).MagSquared() > reach)) {
    if (enter < distance) {
      distance = enter;
      return NCollisionRayCast::kRR_Hit;
    }
    return NCollisionRayCast::kRR_Miss;
  }

  // Beside a face: its edges are left.
  const CVector3f start = sphere.GetCenter();
  const CVector3f end = distance * direction + sphere.GetCenter();
  float nearest = distance * distance;
  for (int i = 0; i < 12; ++i) {
    const CVector3f edgeStart = box.GetPoint(kBoxEdges[i][0]);
    const CVector3f edgeEnd = box.GetPoint(kBoxEdges[i][1]);
    CVector3f pathPoint;
    CVector3f edgePoint;
    if (NCollisionUtils::squared_distance_between_line_segments(start, end, edgeStart, edgeEnd, pathPoint,
                                                                edgePoint) <= reach) {
      nearest = CMath::FastMin((pathPoint - start).MagSquared(), nearest);
    }
  }
  if (nearest < distance * distance) {
    distance = CMath::SqrtF(nearest);
    return NCollisionRayCast::kRR_Hit;
  }
  return NCollisionRayCast::kRR_Miss;
}

NCollisionRayCast::ERayResult Sphere_Sphere_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                         const CCollidableObject& b, const CTransform4f& xfB,
                                                         const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                         float& distance) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CSphere sphereA = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CSphere sphereB = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  if (NCollisionBoolean::Sphere_Sphere(sphereB, sphereA)) {
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }
  const CFixedLengthRay ray(sphereA.GetCenter(), direction, distance);
  const CSphere target(sphereB.GetCenter(), sphereA.GetRadius() + sphereB.GetRadius());
  float hitDistance = distance;
  if (NCollisionRayCast::Sphere(ray, target, hitDistance) == NCollisionRayCast::kRR_Miss) {
    return NCollisionRayCast::kRR_Miss;
  }
  if (hitDistance < distance) {
    distance = hitDistance;
    return NCollisionRayCast::kRR_Hit;
  }
  return NCollisionRayCast::kRR_Miss;
}

NCollisionRayCast::ERayResult Sphere_Capsule_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                          const CCollidableObject& b, const CTransform4f& xfB,
                                                          const ICollisionFilter& filter,
                                                          const CUnitVector3f& direction, float& distance) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(b).GetTransformedCapsule(xfB);
  if (NCollisionBoolean::Capsule_Sphere(capsule, sphere)) {
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }
  const CFixedLengthRay ray(sphere.GetCenter(), direction, distance);
  const CCapsule target(capsule.GetPointA(), capsule.GetPointB(), sphere.GetRadius() + capsule.GetRadius());
  float hitDistance = distance;
  if (NCollisionRayCast::Capsule(ray, target, hitDistance) == NCollisionRayCast::kRR_Miss) {
    return NCollisionRayCast::kRR_Miss;
  }
  if (hitDistance < distance) {
    distance = hitDistance;
    return NCollisionRayCast::kRR_Hit;
  }
  return NCollisionRayCast::kRR_Miss;
}

NCollisionRayCast::ERayResult Sphere_AABoxTree_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                     const CCollidableObject& b, const CTransform4f& xfB,
                                                     const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                     CCollisionInfoList& list, float& distance) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABox pathBounds = GetPathBounds(sphere, direction, distance);
  const CAABoxCollisionTree& tree = static_cast< const CCollidableAABoxTree& >(b).GetAABoxCollisionTree();
  CCollisionInfo info;
  const CAABox bounds = sphere.CalculateAABox();
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CSphere, CAABoxCollisionTree > data = {
      sphere, bounds, filter, tree, xfB, a, b, list, info};
  const NCollisionRayCast::ERayResult result =
      NCollidableBoxTree::iterative_swept_collide_boxtree(data, pathBounds, direction, distance);
  if (result != NCollisionRayCast::kRR_Miss) {
    list.AddCollisionInfo(info);
  }
  return result;
}

NCollisionRayCast::ERayResult Sphere_OBBoxTree_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                     const CCollidableObject& b, const CTransform4f& xfB,
                                                     const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                     CCollisionInfoList& list, float& distance) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABox pathBounds = GetPathBounds(sphere, direction, distance);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetOBBoxCollisionTree();
  CCollisionInfo info;
  const CAABox bounds = sphere.CalculateAABox();
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CSphere, COBBoxCollisionTree > data = {
      sphere, bounds, filter, tree, xfB, a, b, list, info};
  const NCollisionRayCast::ERayResult result =
      NCollidableBoxTree::iterative_swept_collide_boxtree(data, pathBounds, direction, distance);
  if (result != NCollisionRayCast::kRR_Miss) {
    list.AddCollisionInfo(info);
  }
  return result;
}

NCollisionRayCast::ERayResult Sphere_AABox_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                 const CCollidableObject& b, const CTransform4f& xfB,
                                                 const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                 CCollisionInfoList& list, float& distance) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABox box = b.GetTransformedAABox(xfB);
  if (NCollisionBoolean::Sphere_AABox(sphere, box)) {
    list.Clear();
    CCollidableSphere::AABox_Sphere(static_cast< const CCollidableAABox& >(b), xfB,
                                    static_cast< const CCollidableSphere& >(a), xfA, list);
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }
  float enter;
  if (!SweepToLargerBox(sphere, box, direction, distance, enter)) {
    return NCollisionRayCast::kRR_Miss;
  }
  const float radius = sphere.GetRadius();
  const CVector3f center = sphere.GetCenter() + enter * direction;
  const CVector3f boxPoint = ClampToBox(box, center);
  const float reach = radius * radius + (radius + 3.f) * kEpsilon;
  if (!((center - boxPoint).MagSquared() > reach)) {
    if (enter < distance) {
      list.Clear();
      const CVector3f toBox = boxPoint - center;
      if (toBox.IsNormalizable()) {
        const CUnitVector3f normal(toBox);
        const int point = list.AddCollisionPointToPool(boxPoint);
        const CCollisionContact sphereContact(CCollisionContact::kCT_Point, point, normal, 0.f, a);
        const CCollisionContact boxContact(CCollisionContact::kCT_Face, point, -normal, 0.f, b);
        AddCollision(sphereContact, boxContact, list);
      }
      distance = enter;
      return NCollisionRayCast::kRR_Hit;
    }
    return NCollisionRayCast::kRR_Miss;
  }

  // Beside a face: its edges are left.
  float nearest = distance;
  const CVector3f start = sphere.GetCenter();
  const CVector3f end = nearest * direction + sphere.GetCenter();
  CVector3f hitStart(0.f, 0.f, 0.f);
  CVector3f hitEnd(0.f, 0.f, 0.f);
  CVector3f hitPoint(0.f, 0.f, 0.f);
  for (int i = 0; i < 12; ++i) {
    const CVector3f edgeStart = box.GetPoint(kBoxEdges[i][0]);
    const CVector3f edgeEnd = box.GetPoint(kBoxEdges[i][1]);
    CVector3f pathPoint;
    CVector3f edgePoint;
    if (NCollisionUtils::squared_distance_between_line_segments(start, end, edgeStart, edgeEnd, pathPoint,
                                                                edgePoint) <= reach) {
      float hitDistance = distance;
      NCollisionRayCast::Capsule(CFixedLengthRay(start, direction, hitDistance), CCapsule(edgeStart, edgeEnd, radius),
                                 hitDistance);
      if (hitDistance < nearest) {
        nearest = hitDistance;
        hitStart = edgeStart;
        hitEnd = edgeEnd;
        hitPoint = edgePoint;
      }
    }
  }
  if (nearest < distance) {
    list.Clear();
    // From the end of the way, not from where the sphere hits.
    const CVector3f toEdge = hitPoint - (distance * direction + sphere.GetCenter());
    if (toEdge.IsNormalizable()) {
      const CUnitVector3f normal(toEdge);
      const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(hitPoint),
                                            normal, 0.f, a);
      const int edgeStart = list.AddCollisionPointToPool(hitStart);
      const int edgeEnd = list.AddCollisionPointToPool(hitEnd);
      const CCollisionContact boxContact(CCollisionContact::kCT_Edge, edgeStart, edgeEnd, -normal, 0.f, b);
      AddCollision(sphereContact, boxContact, list);
    }
    distance = nearest;
    return NCollisionRayCast::kRR_Hit;
  }
  return NCollisionRayCast::kRR_Miss;
}

NCollisionRayCast::ERayResult Sphere_Sphere_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                  const CCollidableObject& b, const CTransform4f& xfB,
                                                  const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                  CCollisionInfoList& list, float& distance) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CSphere sphereA = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CSphere sphereB = static_cast< const CCollidableSphere& >(b).GetTransformedSphere(xfB);
  if (NCollisionBoolean::Sphere_Sphere(sphereA, sphereB)) {
    list.Clear();
    CCollidableSphere::Sphere_Sphere(a, xfA, b, xfB, filter, list);
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }
  const CFixedLengthRay ray(sphereA.GetCenter(), direction, distance);
  const CSphere target(sphereB.GetCenter(), sphereA.GetRadius() + sphereB.GetRadius());
  float hitDistance = distance;
  if (NCollisionRayCast::Sphere(ray, target, hitDistance) == NCollisionRayCast::kRR_Miss) {
    return NCollisionRayCast::kRR_Miss;
  }
  if (!(hitDistance < distance)) {
    return NCollisionRayCast::kRR_Miss;
  }
  // From where the sphere starts, not from where it hits.
  CVector3f normal = sphereB.GetCenter() - sphereA.GetCenter();
  if (!normal.IsNormalizable()) {
    return NCollisionRayCast::kRR_Miss;
  }
  list.Clear();
  distance = hitDistance;
  const float depth = (sphereA.GetRadius() + sphereB.GetRadius()) - normal.NormalizeWithMagnitude();
  const CVector3f pointA = hitDistance * ray.GetDirection() + ray.GetStart() + sphereA.GetRadius() * normal;
  const CVector3f pointB = sphereB.GetCenter() - sphereB.GetRadius() * normal;
  const CCollisionContact contactA(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(pointA),
                                   AsUnitVector(normal), depth, a);
  const CCollisionContact contactB(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(pointB),
                                   -AsUnitVector(normal), depth, b);
  AddCollision(contactA, contactB, list);
  return NCollisionRayCast::kRR_Hit;
}

static inline void CollideSphereWithBox(const CCollidableSphere& a, const CTransform4f& xfA,
                                        const CCollidableOBBox& b, const CTransform4f& xfB,
                                        CCollisionInfoList& list) {
  const COBBox box = b.GetTransformedOBBox(xfB);
  const CSphere sphere = a.GetTransformedSphere(xfA);
  const CVector3f toCenter = sphere.GetCenter() - box.GetTransform().GetColumn(3);
  CVector3f inBox = toCenter;
  for (int i = 0; i < 3; ++i) {
    const CVector3f axis = box.GetTransform().GetColumn(i);
    const float along = CVector3f::Dot(toCenter, axis);
    const float outside = __builtin_fabsf(along) - box.GetSize()[i];
    if (outside > 0.f) {
      inBox = inBox - (along >= 0.f ? axis : -axis) * outside;
    }
  }
  const CVector3f boxPoint = box.GetTransform().GetColumn(3) + inBox;
  CVector3f normal = boxPoint - sphere.GetCenter();
  const float distance = normal.NormalizeOrZeroWithMagnitude();
  const float depth = sphere.GetRadius() - distance;
  if (__builtin_fabsf(distance) < kEpsilon) {
    if (toCenter.IsNormalizable()) {
      normal = -toCenter.AsNormalized();
    } else {
      normal = CVector3f(0.f, 1.f, 0.f);
    }
  }
  const CVector3f spherePoint = sphere.GetCenter() + sphere.GetRadius() * normal;
  const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                        AsUnitVector(normal), depth, a);
  const CCollisionContact boxContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(boxPoint),
                                     -AsUnitVector(normal), depth, b);
  AddCollision(sphereContact, boxContact, list);
}

NCollisionRayCast::ERayResult Sphere_OBBox_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                 const CCollidableObject& b, const CTransform4f& xfB,
                                                 const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                 CCollisionInfoList& list, float& distance) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CCollidableSphere& sphereObject = static_cast< const CCollidableSphere& >(a);
  const CCollidableOBBox& boxObject = static_cast< const CCollidableOBBox& >(b);
  if (NCollisionBoolean::Sphere_OBBox(sphereObject.GetTransformedSphere(xfA), boxObject.GetTransformedOBBox(xfB))) {
    list.Clear();
    CollideSphereWithBox(sphereObject, xfA, boxObject, xfB, list);
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }

  // The same as for a box that isn't turned, in the object's space; the box's own transform is left out.
  const CSphere sphere = sphereObject.GetTransformedSphere(xfB.GetInverse() * xfA);
  const CVector3f& extents = boxObject.GetOBBox().GetSize();
  const CAABox box(-extents, extents);
  const CUnitVector3f localDirection(xfB.TransposeRotate(direction));
  float enter;
  if (!SweepToLargerBox(sphere, box, localDirection, distance, enter)) {
    return NCollisionRayCast::kRR_Miss;
  }
  const float radius = sphere.GetRadius();
  const CVector3f center = sphere.GetCenter() + enter * localDirection;
  const CVector3f boxPoint = ClampToBox(box, center);
  const float reach = radius * radius + (radius + 2.f) * kEpsilon;
  if (!((center - boxPoint).MagSquared() > reach)) {
    if (enter < distance) {
      list.Clear();
      // A point in the world and a center in the object's space: the game's own.
      const CVector3f point = xfB * boxPoint;
      const CVector3f toBox = point - sphere.GetCenter();
      if (toBox.IsNormalizable()) {
        const CUnitVector3f normal(toBox);
        const int index = list.AddCollisionPointToPool(point);
        const CCollisionContact sphereContact(CCollisionContact::kCT_Point, index, normal, 0.f, a);
        const CCollisionContact boxContact(CCollisionContact::kCT_Face, index, -normal, 0.f, b);
        AddCollision(sphereContact, boxContact, list);
      }
      distance = enter;
      return NCollisionRayCast::kRR_Hit;
    }
    return NCollisionRayCast::kRR_Miss;
  }

  // Beside a face: its edges are left.
  const CVector3f start = sphere.GetCenter();
  const CVector3f end = sphere.GetCenter() + distance * localDirection;
  float nearest = distance * distance;
  CVector3f hitStart(0.f, 0.f, 0.f);
  CVector3f hitEnd(0.f, 0.f, 0.f);
  CVector3f hitPoint(0.f, 0.f, 0.f);
  for (int i = 0; i < 12; ++i) {
    const CVector3f edgeStart = box.GetPoint(kBoxEdges[i][0]);
    const CVector3f edgeEnd = box.GetPoint(kBoxEdges[i][1]);
    CVector3f pathPoint;
    CVector3f edgePoint;
    if (NCollisionUtils::squared_distance_between_line_segments(start, end, edgeStart, edgeEnd, pathPoint,
                                                                edgePoint) <= reach) {
      // The last edge in reach, not the nearest one: the game's own.
      hitStart = edgeStart;
      hitEnd = edgeEnd;
      hitPoint = edgePoint;
      nearest = CMath::FastMin((pathPoint - start).MagSquared(), nearest);
    }
  }
  if (nearest < distance * distance) {
    list.Clear();
    const CVector3f point = xfB * hitPoint;
    const CVector3f toEdge = point - sphere.GetCenter();
    if (toEdge.IsNormalizable()) {
      const CUnitVector3f normal(toEdge);
      const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(point), normal,
                                            0.f, a);
      const int edgeStart = list.AddCollisionPointToPool(xfB * hitStart);
      const int edgeEnd = list.AddCollisionPointToPool(xfB * hitEnd);
      const CCollisionContact boxContact(CCollisionContact::kCT_Edge, edgeStart, edgeEnd, -normal, 0.f, b);
      AddCollision(sphereContact, boxContact, list);
    }
    distance = CMath::SqrtF(nearest);
    return NCollisionRayCast::kRR_Hit;
  }
  return NCollisionRayCast::kRR_Miss;
}

NCollisionRayCast::ERayResult Sphere_Capsule_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                   const CCollidableObject& b, const CTransform4f& xfB,
                                                   const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                   CCollisionInfoList& list, float& distance) {
  if (!filter.Passes(b, b.GetMaterial())) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CCapsule capsule = static_cast< const CCollidableCapsule& >(b).GetTransformedCapsule(xfB);
  if (NCollisionBoolean::Capsule_Sphere(capsule, sphere)) {
    list.Clear();
    CollideCapsuleWithSphere(static_cast< const CCollidableCapsule& >(b), static_cast< const CCollidableSphere& >(a),
                             xfB, xfA, list);
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }
  const CFixedLengthRay ray(sphere.GetCenter(), direction, distance);
  const CCapsule target(capsule.GetPointA(), capsule.GetPointB(), sphere.GetRadius() + capsule.GetRadius());
  float hitDistance = distance;
  if (NCollisionRayCast::Capsule(ray, target, hitDistance) == NCollisionRayCast::kRR_Miss) {
    return NCollisionRayCast::kRR_Miss;
  }
  if (!(hitDistance < distance)) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CSphere hitSphere(hitDistance * ray.GetDirection() + ray.GetStart(), sphere.GetRadius());
  const CVector3f capsulePoint = capsule.ClampToSurface(hitSphere.GetCenter());
  CVector3f toCapsule = capsulePoint - hitSphere.GetCenter();
  if (!toCapsule.IsNormalizable()) {
    return NCollisionRayCast::kRR_Miss;
  }
  list.Clear();
  distance = hitDistance;
  const float depth = hitSphere.GetRadius() - toCapsule.NormalizeWithMagnitude();
  const CUnitVector3f capsuleNormal = capsule.GetSurfaceNormal(capsulePoint);
  const CVector3f spherePoint = hitSphere.GetRadius() * toCapsule + hitSphere.GetCenter();
  const CCollisionContact capsuleContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(capsulePoint),
                                         capsuleNormal, depth, b);
  const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                        AsUnitVector(toCapsule), depth, a);
  AddCollision(capsuleContact, sphereContact, list);
  return NCollisionRayCast::kRR_Hit;
}
} // namespace NCollidablePairs

// Named here too because the checker reads no function bodies.
namespace NCollidableBoxTree {
template bool iterative_collide_boxtree(const STreeDataWithCollisionInfo< CCapsule, CAABoxCollisionTree >&);
template bool iterative_collide_boxtree(const STreeDataWithCollisionInfo< CCapsule, COBBoxCollisionTree >&);
template bool iterative_collide_boxtree(const STreeData< CAABox, CAABoxCollisionTree >&);
template bool iterative_collide_boxtree(const STreeData< CAABox, COBBoxCollisionTree >&);
template bool iterative_collide_boxtree(const STreeData< CSphere, CAABoxCollisionTree >&);
template bool iterative_collide_boxtree(const STreeData< CSphere, COBBoxCollisionTree >&);
template bool recursive_collide_boxtree(const STreeData< COBBox, CAABoxCollisionTree >&,
                                        const CAABoxCollisionTree::CTreeNode&);
template bool recursive_collide_boxtree(const STreeData< COBBox, COBBoxCollisionTree >&,
                                        const COBBoxCollisionTree::CTreeNode&);
template bool recursive_collide_boxtree(const STreeData< CCapsule, CAABoxCollisionTree >&,
                                        const CAABoxCollisionTree::CTreeNode&);
template bool recursive_collide_boxtree(const STreeData< CCapsule, COBBoxCollisionTree >&,
                                        const COBBoxCollisionTree::CTreeNode&);
template bool recursive_collide_boxtree(const STreeData< CAABox, COBBoxCollisionTree >&,
                                        const COBBoxCollisionTree::CTreeNode&);
template bool recursive_collide_boxtree(const STreeData< CSphere, COBBoxCollisionTree >&,
                                        const COBBoxCollisionTree::CTreeNode&);
template const NCollisionRayCast::ERayResult
recursive_swept_boolean_collide_boxtree(const STreeData< CSphere, CAABoxCollisionTree >&,
                                        const CAABoxCollisionTree::CTreeNode&, const CAABox&, const CUnitVector3f&,
                                        float&);
template const NCollisionRayCast::ERayResult
recursive_swept_boolean_collide_boxtree(const STreeData< CSphere, COBBoxCollisionTree >&,
                                        const COBBoxCollisionTree::CTreeNode&, const CAABox&, const CUnitVector3f&,
                                        float&);
template const NCollisionRayCast::ERayResult
iterative_swept_collide_boxtree(const STreeDataWithCollisionInfo< CSphere, CAABoxCollisionTree >&, const CAABox&,
                                const CUnitVector3f&, float&);
template const NCollisionRayCast::ERayResult
iterative_swept_collide_boxtree(const STreeDataWithCollisionInfo< CSphere, COBBoxCollisionTree >&, const CAABox&,
                                const CUnitVector3f&, float&);
} // namespace NCollidableBoxTree
