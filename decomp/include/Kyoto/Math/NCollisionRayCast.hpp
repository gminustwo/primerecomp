#pragma once

#include "Collision/CCollidableObject.hpp"

class CAABox;
class CAABoxCollisionTree;
class CCapsule;
class CCappedCylinder;
class COBBox;
class COBBoxCollisionTree;
class CPlane;
class CRay;
class CSphere;
class CVector3f;

// Where rays hit. Distances are from the ray's start; what isn't hit leaves the results alone.
namespace NCollisionRayCast {
// Inside is for a ray that starts in the shape: its distance is 0 and it has no normal. For a shell it means that the
// ray leaves it.
ERayResult Sphere(const CRay& ray, const CSphere& sphere);
ERayResult Sphere(const CFixedLengthRay& ray, const CSphere& sphere, float& distance);
ERayResult Sphere(const CFixedLengthRay& ray, const CSphere& sphere, CVector3f& point, CUnitVector3f& normal,
                  float& distance);
ERayResult SphereShell(const CFixedLengthRay& ray, const CSphere& sphere, float& distance);
ERayResult SphereShell(const CFixedLengthRay& ray, const CSphere& sphere, CVector3f& point, CUnitVector3f& normal,
                       float& distance);
ERayResult Capsule(const CFixedLengthRay& ray, const CCapsule& capsule, float& distance);
ERayResult Capsule(const CFixedLengthRay& ray, const CCapsule& capsule, CVector3f& point, CUnitVector3f& normal,
                   float& distance);
bool InfiniteCylinder(const CVector3f& origin, const CVector3f& axis, float radius, const CVector3f& start,
                      const CVector3f& direction, float& enter, float& leave);
ERayResult Cylinder(const CFixedLengthRay& ray, const CCappedCylinder& cylinder, float& distance);
ERayResult Cylinder(const CFixedLengthRay& ray, const CCappedCylinder& cylinder, CVector3f& point,
                    CUnitVector3f& normal, float& distance);
ERayResult Plane(const CFixedLengthRay& ray, const CPlane& plane, float& distance);
ERayResult AABox(const CRay& ray, const CAABox& box);
ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box);
ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box, CUnitVector3f& normal, float& distance);
ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box, float& distance);
ERayResult AABox(const CFixedLengthRay& ray, const CAABox& box, CVector3f& point, CUnitVector3f& normal,
                 float& distance);
ERayResult OBBox(const CRay& ray, const COBBox& box);
ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box);
ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box, CUnitVector3f& normal, float& distance);
ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box, float& distance);
ERayResult OBBox(const CFixedLengthRay& ray, const COBBox& box, CVector3f& point, CUnitVector3f& normal,
                 float& distance);
// The barycentric coordinates are the weights of a, b and c.
ERayResult Triangle(const CRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c, float& distance,
                    CVector3f& barycentric);
ERayResult TriangleNoBackface(const CRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c);
ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c);
ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                    float& distance);
ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                    float& distance, CVector3f& barycentric);
// The normal points against the ray.
ERayResult Triangle(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                    CUnitVector3f& normal, float& distance);
ERayResult TriangleNoBackface(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                              float& distance);
ERayResult TriangleNoBackface(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                              CUnitVector3f& normal, float& distance);
ERayResult TriangleNoBackface(const CFixedLengthRay& ray, const CVector3f& a, const CVector3f& b, const CVector3f& c,
                              CVector3f& point, CUnitVector3f& normal, float& distance);
ERayResult AABoxCollisionTree(const CRay& ray, const CAABoxCollisionTree& tree);
ERayResult OBBoxCollisionTree(const CRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf);
ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CAABoxCollisionTree& tree, EBackfacingTris backfacing,
                              float& distance);
ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CAABoxCollisionTree& tree, EBackfacingTris backfacing,
                              CUnitVector3f& normal, float& distance);
ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CAABoxCollisionTree& tree, EBackfacingTris backfacing,
                              CVector3f& point, CUnitVector3f& normal, float& distance);
// Only triangles whose material the filter lets the object collide with.
ERayResult AABoxCollisionTree(const CFixedLengthRay& ray, const CCollidableObject& object,
                              const CAABoxCollisionTree& tree, const CTransform4f& xf, const ICollisionFilter& filter,
                              EBackfacingTris backfacing, CUnitVector3f& normal, float& distance,
                              CCollisionMaterial& material);
ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf,
                              float& distance);
ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf,
                              CUnitVector3f& normal, float& distance);
ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const COBBoxCollisionTree& tree, const CTransform4f& xf,
                              CVector3f& point, CUnitVector3f& normal, float& distance);
ERayResult OBBoxCollisionTree(const CFixedLengthRay& ray, const CCollidableObject& object,
                              const COBBoxCollisionTree& tree, const CTransform4f& xf, const ICollisionFilter& filter,
                              EBackfacingTris backfacing, CUnitVector3f& normal, float& distance,
                              CCollisionMaterial& material);
} // namespace NCollisionRayCast
