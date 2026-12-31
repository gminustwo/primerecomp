#include "Collision/NCollidableBoxTree.hpp"

#include "Collision/CCollisionTriangle.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CLine.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "rstl/algorithm.hpp"

#include <float.h>

// The names of all static functions are guesses.
namespace NCollidableBoxTree {
static const float kEpsilon = 0.00001f;

typedef rstl::reserved_vector< CVector3f, 9 > TPolygon;

void build_box_clipping_planes(const CAABox& box, TBoxPlanes& planes) {
  planes.push_back(CPlane(CUnitVector3f(-1.f, -0.f, -0.f), -box.GetMinPoint().GetX()));
  planes.push_back(CPlane(CUnitVector3f(1.f, 0.f, 0.f), box.GetMaxPoint().GetX()));
  planes.push_back(CPlane(CUnitVector3f(-0.f, -0.f, -1.f), -box.GetMinPoint().GetZ()));
  planes.push_back(CPlane(CUnitVector3f(0.f, 0.f, 1.f), box.GetMaxPoint().GetZ()));
  planes.push_back(CPlane(CUnitVector3f(-0.f, -1.f, -0.f), -box.GetMinPoint().GetY()));
  planes.push_back(CPlane(CUnitVector3f(0.f, 1.f, 0.f), box.GetMaxPoint().GetY()));
}

void build_box_clipping_planes(const COBBox& box, TBoxPlanes& planes) {
  const CTransform4f& xf = box.GetTransform();
  const CVector3f center = xf.GetColumn(3);
  for (int i = 0; i < 3; ++i) {
    const CVector3f axis = xf.GetColumn(i);
    const CUnitVector3f& normal = static_cast< const CUnitVector3f& >(axis);
    const float height = CVector3f::Dot(center, axis);
    planes.push_back(CPlane(normal, box.GetSize()[i] + height));
    planes.push_back(CPlane(-normal, height - box.GetSize()[i]));
  }
}

static inline CCollisionMaterial MergeMaterials(const CCollisionTriangle& triangle, const CCollidableObject& object) {
  return CCollisionMaterial::MergeSurfaceWithObjectMaterial(triangle.GetMaterial(), object.GetMaterial());
}

static inline void AddImpact(const CCollisionContact& contactA, const CCollisionContact& contactB,
                             CCollisionInfoList& list, CCollisionInfo& info) {
  info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(contactA, contactB)));
}

static inline void DropCollisions(CCollisionInfoList& list, CCollisionInfo& info) {
  list.Clear();
  info.Clear();
}

// How far to go from the point against the normal's direction until it's out of the box.
static inline float GetWayOut(const CAABox& box, const CVector3f& point, const CVector3f& normal,
                              const CVector3f& back) {
  float way = FLT_MAX;
  for (int i = 0; i < 3; ++i) {
    if (normal[i] > FLT_EPSILON) {
      way = CMath::FastMin(way, (box.GetMinPoint()[i] - point[i]) / back[i]);
    } else if (normal[i] < -FLT_EPSILON) {
      way = CMath::FastMin(way, (box.GetMaxPoint()[i] - point[i]) / back[i]);
    }
  }
  return way;
}

namespace {
struct SPlaneDepth {
  CPlane mPlane;
  float mDepth;
  int mPoint; // the deepest one

  inline bool operator<(const SPlaneDepth& other) const { return mDepth < other.mDepth; }
};
} // namespace
} // namespace NCollidableBoxTree

// Named here too because the checker reads no function bodies.
template void rstl::sort(NCollidableBoxTree::SPlaneDepth*, NCollidableBoxTree::SPlaneDepth*);

namespace NCollidableBoxTree {
void build_collision_info(const CAABox& box, const CCollisionTriangle& triangle, const CUnitVector3f& normal,
                          const CCollidableObject& object, const CCollidableObject& treeObject,
                          CCollisionInfoList& list, CCollisionInfo& info) {
  TBoxPlanes planes;
  build_box_clipping_planes(box, planes);
  TBoxPlanes crossed;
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
      if (!inFront && clipped.size() != TPolygon::capacity()) {
        clipped.push_back(point);
      }
      const bool nextInFront = CVector3f::Dot(plane.GetNormal(), next) >= plane.GetConstant();
      if (inFront != nextInFront) {
        crossing = point + plane.ClipLineSegment(point, next) * (next - point);
        if (clipped.size() != TPolygon::capacity()) {
          clipped.push_back(crossing);
        }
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
    // The whole triangle is in the box.
    CVector3f direction = CVector3f::skZeroVector;
    const int axis = normal.GetLargestMagnitudeDim();
    direction[axis] = -CMath::FastFSel(normal[axis], 1.f, -1.f);
    const CVector3f boxPoint = box.ClosestPointAlongVector(direction);
    const float depth = -CVector3f::Dot(boxPoint - triangle.GetPointA(), normal);
    const CCollisionContact boxContact(CCollisionContact::kCT_Face, list.AddCollisionPointToPool(boxPoint),
                                       AsUnitVector(direction), depth, object);
    const int first = list.AddCollisionPointToPool(triangle.GetPointA());
    list.AddCollisionPointToPool(triangle.GetPointB());
    const int last = list.AddCollisionPointToPool(triangle.GetPointC());
    const CCollisionContact triangleContact(CCollisionContact::kCT_Face, first, last, normal, 0.f, 0.f,
                                            MergeMaterials(triangle, treeObject), treeObject);
    AddImpact(boxContact, triangleContact, list, info);
    return;
  }

  const TPolygon& polygon = polygons[current];
  const float boxDepth = CVector3f::Dot(crossing - box.ClosestPointAlongVector(normal), normal);
  const CUnitVector3f back = -normal;
  // The longest way out of the box for the polygon, and to the triangle for the corners.
  float depth = 0.f;
  for (TPolygon::const_iterator it = polygon.begin(); it != polygon.end(); ++it) {
    const CVector3f point = *it;
    depth = CMath::FastMax(GetWayOut(box, point, normal, back), depth);
  }
  for (int i = 0; i < 8; ++i) {
    const CFixedLengthRay ray(box.GetPoint(i), normal, boxDepth + 0.1f);
    CUnitVector3f hitNormal(0.f, 1.f, 0.f);
    float distance = 0.f;
    if (NCollisionRayCast::TriangleNoBackface(ray, triangle.GetPointC(), triangle.GetPointB(), triangle.GetPointA(),
                                              hitNormal, distance) == NCollisionRayCast::kRR_Hit) {
      depth = CMath::FastMax(depth, distance);
    }
  }
  if (__builtin_fabsf(depth) < kEpsilon) {
    // Neither: then the polygon's edges to the box's edges at its deepest corner.
    const CVector3f corner = box.ClosestPointAlongVector(normal);
    const CLine boxEdges[3] = {CLine(corner, CUnitVector3f(0.f, 1.f, 0.f)), CLine(corner, CUnitVector3f(1.f, 0.f, 0.f)),
                               CLine(corner, CUnitVector3f(0.f, 0.f, 1.f))};
    int previous = polygon.size() - 1;
    for (int i = 0; i < polygon.size(); previous = i++) {
      const CVector3f start = polygon[previous];
      const CVector3f end = polygon[i];
      if (close_enough(start, end, 0.0001f)) {
        continue;
      }
      const CLine edge(start, CUnitVector3f(end - start));
      bool found = false;
      float nearest = 0.f;
      for (int j = 0; j < 3; ++j) {
        float distance = 0.f;
        if (NCollisionUtils::SweptLine_Line(edge, back, boxEdges[j], distance)) {
          if (!found || distance < nearest) {
            nearest = distance;
          }
          found = true;
        }
      }
      if (found) {
        depth = CMath::FastMax(depth, nearest);
      }
    }
  }
  if (__builtin_fabsf(depth) < kEpsilon) {
    depth = boxDepth;
  }

  const int crossingIndex = list.AddCollisionPointToPool(crossing);
  const CUnitVector3f boxNormal = crossed.back().GetNormal();
  int first = -1;
  int last = -1;
  for (TPolygon::const_iterator it = polygon.begin(); it != polygon.end(); ++it) {
    last = list.AddCollisionPointToPool(*it);
    if (first == -1) {
      first = last;
    }
  }
  const CCollisionContact boxContact(CCollisionContact::kCT_Face, crossingIndex, boxNormal,
                                     CMath::NeonMax(depth, 0.f), CMath::NeonMax(boxDepth, 0.f), object.GetMaterial(),
                                     object);
  const CCollisionMaterial material = MergeMaterials(triangle, treeObject);

  rstl::optional_object< CVector3f > wayOut;
  if (crossed.size() == 1) {
    wayOut = -crossed[0].GetNormal();
  } else {
    // The box's corners behind the triangle, and how many of them are close to it.
    rstl::reserved_vector< CVector3f, 8 > behind;
    char behindCount = 0;
    char closeCount = 0;
    const CVector3f point = triangle.GetPointA();
    for (int i = 0; i < 8; ++i) {
      const CVector3f corner = box.GetPoint(i);
      const float height = CVector3f::Dot(normal, corner - point);
      if (height < 0.f) {
        behind.push_back(corner);
        ++behindCount;
        if (height > -0.05f) {
          ++closeCount;
        }
      }
    }
    if (behindCount == 1 && closeCount == 1) {
      wayOut = normal;
    } else if (behindCount == 2 && closeCount == 2) {
      const CVector3f edge = behind[0] - behind[1];
      const CVector3f side = CVector3f::Cross(edge, normal);
      if (side.IsNormalizable()) {
        wayOut = CUnitVector3f(CVector3f::Cross(side.AsNormalized(), edge).AsNormalized());
      }
    } else {
      const CVector3f size = box.GetMaxPoint() - box.GetMinPoint();
      rstl::reserved_vector< SPlaneDepth, 6 > depths;
      for (TBoxPlanes::const_iterator plane = planes.begin(); plane != planes.end(); ++plane) {
        float deepest = 0.f;
        int deepestPoint = 0;
        for (int i = 0; i < polygon.size(); ++i) {
          const float pointDepth = -plane->GetHeight(polygon[i]);
          if (deepest < pointDepth) {
            deepest = pointDepth;
            deepestPoint = i;
          }
        }
        if (deepest < __builtin_fabsf(CVector3f::Dot(size, plane->GetNormal())) - FLT_EPSILON) {
          const SPlaneDepth item = {*plane, deepest, deepestPoint};
          depths.push_back(item);
        }
      }
      rstl::sort(depths.begin(), depths.end());
      if (depths.size() > 1 && depths[0].mPoint != depths[1].mPoint) {
        const CPlane& plane0 = depths[0].mPlane;
        const CPlane& plane1 = depths[1].mPlane;
        if (__builtin_fabsf(plane0.GetHeight(polygon[depths[1].mPoint])) < kEpsilon &&
            __builtin_fabsf(plane1.GetHeight(polygon[depths[0].mPoint])) < kEpsilon) {
          const CVector3f sum = plane0.GetNormal() * depths[1].mDepth + plane1.GetNormal() * depths[0].mDepth;
          if (sum.IsNormalizable()) {
            wayOut = CUnitVector3f(-sum);
          }
        } else {
          wayOut = -plane0.GetNormal();
        }
      } else if (depths.size() != 0) {
        wayOut = -depths[0].mPlane.GetNormal();
      }
    }
  }
  const CCollisionContact triangleContact(CCollisionContact::kCT_Face, first, last, normal, 0.f, 0.f, material,
                                          treeObject);
  info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(boxContact, triangleContact, wayOut)));
}

void build_collision_info(const CSphere& sphere, const CCollisionTriangle& triangle, const CUnitVector3f& normal,
                          const CCollidableObject& object, const CCollidableObject& treeObject,
                          CCollisionInfoList& list, CCollisionInfo& info) {
  const float radius = sphere.GetRadius();
  const CVector3f center = sphere.GetCenter();
  const CVector3f edges[3] = {triangle.GetPointB() - triangle.GetPointA(), triangle.GetPointC() - triangle.GetPointB(),
                              triangle.GetPointA() - triangle.GetPointC()};
  const CVector3f toCenter[3] = {center - triangle.GetPointA(), center - triangle.GetPointB(),
                                 center - triangle.GetPointC()};
  const CVector3f crosses[3] = {CVector3f::Cross(toCenter[0], edges[0]), CVector3f::Cross(toCenter[1], edges[1]),
                                CVector3f::Cross(toCenter[2], edges[2])};
  if (CVector3f::Dot(normal, crosses[0]) < 0.f && CVector3f::Dot(normal, crosses[1]) < 0.f &&
      CVector3f::Dot(normal, crosses[2]) < 0.f) {
    const float height = CVector3f::Dot(toCenter[0], normal);
    const CVector3f spherePoint = center - radius * normal;
    const CVector3f trianglePoint = center - normal * height;
    const float depth = radius - height;
    const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                          -normal, depth, object);
    const int point = list.AddCollisionPointToPool(trianglePoint);
    const CCollisionContact triangleContact(CCollisionContact::kCT_Face, point, normal, depth, depth,
                                            MergeMaterials(triangle, treeObject), treeObject);
    AddImpact(sphereContact, triangleContact, list, info);
    return;
  }

  const float radiusSquared = radius * radius;
  for (int i = 0; i < 3; ++i) {
    const int next = (i + 1) % 3;
    const float lengthSquared = edges[i].MagSquared();
    if (crosses[i].MagSquared() < radiusSquared * lengthSquared && CVector3f::Dot(edges[i], toCenter[i]) > 0.f &&
        CVector3f::Dot(edges[i], toCenter[next]) < 0.f) {
      const float inverseLength = FastInvSqrtF(lengthSquared);
      const float distance = crosses[i].Magnitude() * inverseLength;
      const CVector3f direction = edges[i] * inverseLength;
      const CVector3f edgePoint = triangle.GetPoint(i) + direction * CVector3f::Dot(toCenter[i], direction);
      const CVector3f toEdge = edgePoint - sphere.GetCenter();
      if (!toEdge.IsNormalizable()) {
        continue;
      }
      const CUnitVector3f sphereNormal(toEdge);
      const float depth = radius - CVector3f::Dot(toCenter[i], normal);
      const CVector3f spherePoint = sphere.GetRadius() * sphereNormal + sphere.GetCenter();
      const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                            sphereNormal, radius - distance, depth, object.GetMaterial(), object);
      // The part of the edge that's in the sphere.
      CVector3f start = triangle.GetPoint(i);
      CVector3f end = triangle.GetPoint(next);
      const float startSquared = (start - edgePoint).MagSquared();
      const float endSquared = (end - edgePoint).MagSquared();
      const float reachSquared = radiusSquared - distance * distance;
      float reach = 0.f;
      if (reachSquared > 0.f && (startSquared > reachSquared || endSquared > reachSquared)) {
        reach = FastSqrtF(reachSquared);
      }
      if (startSquared > reachSquared) {
        start = edgePoint - direction * reach;
      }
      if (endSquared > reachSquared) {
        end = edgePoint + direction * reach;
      }
      const int first = list.AddCollisionPointToPool(start);
      const int last = list.AddCollisionPointToPool(end);
      const CCollisionContact edgeContact(CCollisionContact::kCT_Edge, first, last, -sphereNormal, 0.f, depth,
                                          MergeMaterials(triangle, treeObject), treeObject);
      AddImpact(sphereContact, edgeContact, list, info);
      return;
    }
  }

  for (int i = 0; i < 3; ++i) {
    if (toCenter[i].MagSquared() < radiusSquared && toCenter[i].IsNormalizable()) {
      CVector3f sphereNormal = -toCenter[i];
      const float depth = radius - sphereNormal.NormalizeWithMagnitude();
      const CVector3f spherePoint = sphere.GetRadius() * sphereNormal + sphere.GetCenter();
      const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(spherePoint),
                                            AsUnitVector(sphereNormal), depth, object);
      const int point = list.AddCollisionPointToPool(triangle.GetPoint(i));
      const CCollisionContact cornerContact(CCollisionContact::kCT_Point, point, -AsUnitVector(sphereNormal), depth,
                                            depth, MergeMaterials(triangle, treeObject), treeObject);
      AddImpact(sphereContact, cornerContact, list, info);
      return;
    }
  }
}

// Of a point in the triangle's plane, or its foot there.
static bool IsInTriangle(CVector3f point, const CCollisionTriangle& triangle, const CUnitVector3f& normal) {
  int previous = 2;
  for (int i = 0; i < 3; previous = i++) {
    const CVector3f& corner = triangle.GetPoint(i);
    if (CVector3f::Dot(CVector3f::Cross(point - corner, triangle.GetPoint(previous) - corner), normal) < 0.f) {
      return false;
    }
  }
  return true;
}

void build_collision_info(const CCapsule& capsule, const CCollisionTriangle& triangle, const CUnitVector3f& normal,
                          const CCollidableObject& object, const CCollidableObject& treeObject,
                          CCollisionInfoList& list, CCollisionInfo& info) {
  const float radius = capsule.GetRadius();
  const CVector3f& pointA = capsule.GetPointA();
  const CVector3f& pointB = capsule.GetPointB();
  if (close_enough(pointA, pointB, 0.0001f)) {
    build_collision_info(CSphere(pointA, radius), triangle, normal, object, treeObject, list, info);
    return;
  }

  const float radiusSquared = radius * radius;
  CVector3f onEdge(0.f, 0.f, 0.f);
  CVector3f onAxis(0.f, 0.f, 0.f);
  int previous = 2;
  for (int i = 0; i < 3; previous = i++) {
    const CVector3f& corner = triangle.GetPoint(i);
    const CVector3f& otherCorner = triangle.GetPoint(previous);
    const float squared =
        NCollisionUtils::squared_distance_between_line_segments(corner, otherCorner, pointA, pointB, onEdge, onAxis);
    if (!(squared < radiusSquared)) {
      continue;
    }
    const CVector3f capsulePoint = capsule.ClampToSurface(onEdge);
    const CUnitVector3f capsuleNormal = capsule.GetSurfaceNormal(onEdge);
    const CVector3f edge = otherCorner - corner;
    CVector3f away;
    if (edge.IsNormalizable()) {
      away = CVector3f::Cross(capsulePoint - corner, edge.AsNormalized());
    } else {
      away = capsulePoint - corner;
    }
    const float depth = away.Magnitude();
    const int capsuleIndex = list.AddCollisionPointToPool(capsulePoint);
    const CCollisionContact capsuleContact(
        CCollisionContact::kCT_Point, capsuleIndex, capsuleNormal, depth,
        CMath::FastMax(radius - CVector3f::Dot(normal, pointA - corner),
                       radius - CVector3f::Dot(normal, pointB - corner)),
        object.GetMaterial(), object);

    // The part of the edge that's in the capsule: first in its endless cylinder, then in the spheres at its ends.
    const CVector3f start = corner;
    const CVector3f end = otherCorner;
    float enter = 0.f;
    float leave = 0.f;
    CVector3f direction = end - start;
    const float length = direction.NormalizeWithMagnitude();
    const CVector3f axis = (pointB - pointA).AsNormalized();
    NCollisionRayCast::InfiniteCylinder(pointA, axis, radius, start, direction, enter, leave);
    enter = CMath::FastMax(enter, 0.f);
    leave = CMath::FastMin(leave, length);
    const CUnitVector3f& unitDirection = static_cast< const CUnitVector3f& >(direction);
    CVector3f first = start + direction * enter;
    CVector3f last = start + direction * leave;
    if (CVector3f::Dot(first - pointA, -axis) > 0.f) {
      float distance = enter;
      if (NCollisionRayCast::Sphere(CFixedLengthRay(start, unitDirection, enter), CSphere(pointA, radius), distance) !=
          NCollisionRayCast::kRR_Miss) {
        first = start + direction * distance;
      }
    } else if (CVector3f::Dot(first - pointB, axis) > 0.f) {
      float distance = enter;
      if (NCollisionRayCast::Sphere(CFixedLengthRay(start, unitDirection, enter), CSphere(pointB, radius), distance) !=
          NCollisionRayCast::kRR_Miss) {
        first = start + direction * distance;
      }
    }
    if (CVector3f::Dot(last - pointA, -axis) > 0.f) {
      float distance = length - leave;
      if (NCollisionRayCast::Sphere(CFixedLengthRay(end, -unitDirection, distance), CSphere(pointA, radius),
                                    distance) != NCollisionRayCast::kRR_Miss) {
        last = end - direction * distance;
      }
    } else if (CVector3f::Dot(last - pointB, axis) > 0.f) {
      float distance = length - leave;
      if (NCollisionRayCast::Sphere(CFixedLengthRay(end, -unitDirection, distance), CSphere(pointB, radius),
                                    distance) != NCollisionRayCast::kRR_Miss) {
        last = end - direction * distance;
      }
    }

    // Where an end of the capsule is over the triangle its foot belongs to the contact too.
    for (int j = 0; j < 2; ++j) {
      const CVector3f point = j == 0 ? pointA : pointB;
      if (!IsInTriangle(point, triangle, normal)) {
        continue;
      }
      const float height = CVector3f::Dot(point - triangle.GetPointA(), normal);
      if (height < radius) {
        const CVector3f foot = point - normal * height;
        const int firstIndex = list.AddCollisionPointToPool(first);
        list.AddCollisionPointToPool(last);
        const int lastIndex = list.AddCollisionPointToPool(foot);
        const float distance = CMath::SqrtF(squared);
        const CCollisionContact triangleContact(CCollisionContact::kCT_Face, firstIndex, lastIndex, normal, distance,
                                                distance, MergeMaterials(triangle, treeObject), treeObject);
        AddImpact(capsuleContact, triangleContact, list, info);
        return;
      }
    }
    const int firstIndex = list.AddCollisionPointToPool(first);
    const int lastIndex = list.AddCollisionPointToPool(last);
    const float distance = CMath::SqrtF(squared);
    const CCollisionContact edgeContact(CCollisionContact::kCT_Edge, firstIndex, lastIndex, normal, distance, distance,
                                        MergeMaterials(triangle, treeObject), treeObject);
    AddImpact(capsuleContact, edgeContact, list, info);
    return;
  }

  // Far from all edges.
  const float heightA = CVector3f::Dot(pointA - triangle.GetPointA(), normal);
  const float heightB = CVector3f::Dot(pointB - triangle.GetPointA(), normal);
  if (heightA > 0.f && heightB > 0.f) {
    if (__builtin_fabsf(heightA - heightB) < kEpsilon) {
      if (heightA < radius) {
        build_collision_info(CSphere(pointA, radius), triangle, normal, object, treeObject, list, info);
        build_collision_info(CSphere(pointB, radius), triangle, normal, object, treeObject, list, info);
      }
    } else if (heightA < heightB) {
      if (heightA < radius) {
        build_collision_info(CSphere(pointA, radius), triangle, normal, object, treeObject, list, info);
      }
    } else if (heightB < radius) {
      build_collision_info(CSphere(pointB, radius), triangle, normal, object, treeObject, list, info);
    }
    return;
  }
  const CVector3f axis = pointB - pointA;
  const float along = __builtin_fabsf(heightA - heightB) < kEpsilon ? 0.5f : heightA / (heightA - heightB);
  const CVector3f crossing = pointA + axis * along;
  if (!IsInTriangle(crossing, triangle, normal)) {
    return;
  }
  const CVector3f under = crossing - radius * normal;
  const float depth = radius - (heightA < 0.f ? heightA : heightB);
  const CUnitVector3f capsuleNormal = capsule.GetSurfaceNormal(under);
  const CVector3f capsulePoint = capsule.ClampToSurface(under);
  const int capsuleIndex = list.AddCollisionPointToPool(capsulePoint);
  const CCollisionContact capsuleContact(
      CCollisionContact::kCT_Point, capsuleIndex, capsuleNormal, depth,
      CMath::FastMax(capsule.GetRadius() - CVector3f::Dot(normal, pointA - crossing),
                     capsule.GetRadius() - CVector3f::Dot(normal, pointB - crossing)),
      object.GetMaterial(), object);
  const int crossingIndex = list.AddCollisionPointToPool(crossing);
  const CCollisionContact triangleContact(CCollisionContact::kCT_Face, crossingIndex, normal, depth, depth,
                                          MergeMaterials(triangle, treeObject), treeObject);
  AddImpact(capsuleContact, triangleContact, list, info);
}

namespace NCollisionHelpers {
NCollisionRayCast::ERayResult do_swept_collide(const CSphere& sphere, const CCollisionTriangle& triangle,
                                               const CUnitVector3f& direction, float& distance) {
  const CVector3f normal = calculate_normal(triangle);
  const float height = CVector3f::Dot(normal, sphere.GetCenter() - triangle.GetPointA());
  if (__builtin_fabsf(height) < sphere.GetRadius() && do_collide(sphere, triangle)) {
    distance = 0.f;
    return NCollisionRayCast::kRR_Inside;
  }

  float hit = distance;
  const CFixedLengthRay ray(sphere.GetCenter(), direction, hit);
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  if (height >= 0.f) {
    const CVector3f offset = normal * sphere.GetRadius();
    result = NCollisionRayCast::TriangleNoBackface(ray, offset + triangle.GetPointA(), offset + triangle.GetPointB(),
                                                   offset + triangle.GetPointC(), hit);
    if (result != NCollisionRayCast::kRR_Miss) {
      if (hit < distance) {
        distance = hit;
      } else {
        result = NCollisionRayCast::kRR_Miss;
      }
    }
  }
  int previous = 2;
  for (int i = 0; i < 3; previous = i++) {
    const CCapsule capsule(triangle.GetPoint(i), triangle.GetPoint(previous), sphere.GetRadius());
    hit = distance;
    const NCollisionRayCast::ERayResult edgeResult = NCollisionRayCast::Capsule(ray, capsule, hit);
    if (edgeResult != NCollisionRayCast::kRR_Miss && hit < distance) {
      distance = hit;
      result = edgeResult;
    }
  }
  return result;
}

NCollisionRayCast::ERayResult do_swept_collide_results(const CSphere& sphere, const CCollisionTriangle& triangle,
                                                       const CCollidableObject& object,
                                                       const CCollidableObject& treeObject,
                                                       const CUnitVector3f& direction, CCollisionInfoList& list,
                                                       CCollisionInfo& info, float& distance) {
  const CVector3f normal = calculate_normal(triangle);
  const float radius = sphere.GetRadius();
  const float height = CVector3f::Dot(sphere.GetCenter() - triangle.GetPointA(), normal);
  if (height > radius + distance) {
    return NCollisionRayCast::kRR_Miss;
  }
  const CUnitVector3f& faceNormal = static_cast< const CUnitVector3f& >(normal);
  if (__builtin_fabsf(height) < radius && do_collide(sphere, triangle)) {
    if (!(__builtin_fabsf(distance) < kEpsilon)) {
      DropCollisions(list, info);
    }
    distance = 0.f;
    build_collision_info(sphere, triangle, faceNormal, object, treeObject, list, info);
    return NCollisionRayCast::kRR_Inside;
  }

  // Whether the way passes the triangle on one of its sides.
  const float reach = radius + FLT_EPSILON;
  const float along = CVector3f::Dot(direction, normal);
  int previous = 2;
  for (int i = 0; i < 3; previous = i++) {
    CVector3f side = CVector3f::Cross(direction, triangle.GetPoint(previous) - triangle.GetPoint(i));
    if (!close_enough(side, CVector3f::skZeroVector, 0.0001f)) {
      side.Normalize();
      const float sideDistance = CVector3f::Dot(sphere.GetCenter() - triangle.GetPoint(i), side);
      if ((along >= 0.f ? sideDistance : -sideDistance) > reach) {
        return NCollisionRayCast::kRR_Miss;
      }
    }
  }

  float hit = distance;
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  const CFixedLengthRay ray(sphere.GetCenter() - triangle.GetPointA(), direction, hit + kEpsilon);
  if (height >= 0.f) {
    const CVector3f offset = radius * normal;
    result = NCollisionRayCast::TriangleNoBackface(ray, offset, offset + (triangle.GetPointB() - triangle.GetPointA()),
                                                   offset + (triangle.GetPointC() - triangle.GetPointA()), hit);
  }
  if (result != NCollisionRayCast::kRR_Miss &&
      (hit < distance || __builtin_fabsf(distance - hit) < kEpsilon)) {
    if (!(__builtin_fabsf(distance - hit) < kEpsilon)) {
      DropCollisions(list, info);
    }
    distance = hit;
    const CVector3f hitNormal = calculate_normal(triangle);
    const CVector3f point = hit * direction + sphere.GetCenter() - radius * hitNormal;
    const int index = list.AddCollisionPointToPool(point);
    const CCollisionContact sphereContact(CCollisionContact::kCT_Point, index, -AsUnitVector(hitNormal), 0.f, object);
    const CCollisionContact triangleContact(CCollisionContact::kCT_Face, index, AsUnitVector(hitNormal), 0.f, 0.f,
                                            MergeMaterials(triangle, treeObject), treeObject);
    AddImpact(sphereContact, triangleContact, list, info);
    return result;
  }

  const CFixedLengthRay edgeRay(sphere.GetCenter(), direction, distance + kEpsilon);
  result = NCollisionRayCast::kRR_Miss;
  previous = 2;
  for (int i = 0; i < 3; previous = i++) {
    const CVector3f& corner = triangle.GetPoint(i);
    const CVector3f& otherCorner = triangle.GetPoint(previous);
    const CCapsule capsule(corner, otherCorner, radius);
    hit = distance;
    const NCollisionRayCast::ERayResult edgeResult = NCollisionRayCast::Capsule(edgeRay, capsule, hit);
    if (edgeResult == NCollisionRayCast::kRR_Miss) {
      continue;
    }
    if (hit < distance || __builtin_fabsf(distance - hit) < kEpsilon) {
      if (!(__builtin_fabsf(distance - hit) < kEpsilon)) {
        DropCollisions(list, info);
      }
      distance = hit;
      result = edgeResult;
      const CVector3f center = direction * hit + sphere.GetCenter();
      const CVector3f point = NCollisionUtils::ClosestPointToLineSegment(center, corner, otherCorner);
      const CVector3f toEdge = point - center;
      if (toEdge.IsNormalizable()) {
        const CUnitVector3f sphereNormal(toEdge);
        const CCollisionContact sphereContact(CCollisionContact::kCT_Point, list.AddCollisionPointToPool(point),
                                              sphereNormal, 0.f, object);
        const int first = list.AddCollisionPointToPool(corner);
        const int last = list.AddCollisionPointToPool(otherCorner);
        const CCollisionContact edgeContact(CCollisionContact::kCT_Edge, first, last, -sphereNormal, 0.f, 0.f,
                                            MergeMaterials(triangle, treeObject), treeObject);
        AddImpact(sphereContact, edgeContact, list, info);
      }
    }
  }
  return result;
}
} // namespace NCollisionHelpers

void regression_test() {}
} // namespace NCollidableBoxTree
