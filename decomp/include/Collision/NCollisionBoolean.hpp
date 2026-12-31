#pragma once

class CAABox;
class CAABoxCollisionTree;
class CCapsule;
class CCappedCylinder;
class CFrustumPlanes;
class COBBox;
class COBBoxCollisionTree;
class CSphere;
class CTransform4f;
class CVector3f;

// Whether two shapes touch. The trees that take a transform are turned, moved and scaled by it.
namespace NCollisionBoolean {
bool Sphere_AABox(const CSphere& sphere, const CAABox& box);
bool Sphere_Sphere(const CSphere& a, const CSphere& b);
bool Sphere_OBBox(const CSphere& sphere, const COBBox& box);
bool Point_OBBox(const CVector3f& point, const COBBox& box);
bool Sphere_Triangle(const CSphere& sphere, const CVector3f& a, const CVector3f& b, const CVector3f& c);
bool AABox_Triangle(const CAABox& box, const CVector3f& a, const CVector3f& b, const CVector3f& c);
bool OBBox_Triangle(const COBBox& box, const CVector3f& a, const CVector3f& b, const CVector3f& c);
bool FrustumPlanes_Triangle(const CFrustumPlanes& frustum, const CVector3f& a, const CVector3f& b, const CVector3f& c);
bool FrustumPlanes_OBBox(const CFrustumPlanes& frustum, const COBBox& box);
bool Capsule_AABox(const CCapsule& capsule, const CAABox& box);
bool Capsule_Sphere(const CCapsule& capsule, const CSphere& sphere);
bool Capsule_OBBox(const CCapsule& capsule, const COBBox& box);
bool Capsule_Triangle(const CCapsule& capsule, const CVector3f& a, const CVector3f& b, const CVector3f& c);
bool Capsule_Capsule(const CCapsule& a, const CCapsule& b);
bool Cylinder_AABox(const CCappedCylinder& cylinder, const CAABox& box);
bool Cylinder_Sphere(const CCappedCylinder& cylinder, const CSphere& sphere);
bool Cylinder_OBBox(const CCappedCylinder& cylinder, const COBBox& box);
bool Cylinder_Capsule(const CCappedCylinder& cylinder, const CCapsule& capsule);
bool Cylinder_Cylinder(const CCappedCylinder& a, const CCappedCylinder& b);
bool AABoxTree_Sphere(const CAABoxCollisionTree& tree, const CSphere& sphere);
bool AABoxTree_AABox(const CAABoxCollisionTree& tree, const CAABox& box);
bool AABoxTree_OBBox(const CAABoxCollisionTree& tree, const COBBox& box);
bool AABoxTree_Capsule(const CAABoxCollisionTree& tree, const CCapsule& capsule);
bool AABoxTree_FrustumPlanes(const CAABoxCollisionTree& tree, const CFrustumPlanes& frustum);
bool OBBoxTree_Sphere(const COBBoxCollisionTree& tree, const CTransform4f& xf, const CSphere& sphere);
bool OBBoxTree_AABox(const COBBoxCollisionTree& tree, const CTransform4f& xf, const CAABox& box);
bool OBBoxTree_OBBox(const COBBoxCollisionTree& tree, const CTransform4f& xf, const COBBox& box);
bool OBBoxTree_Capsule(const COBBoxCollisionTree& tree, const CTransform4f& xf, const CCapsule& capsule);
bool OBBoxTree_FrustumPlanes(const COBBoxCollisionTree& tree, const CTransform4f& xf, const CFrustumPlanes& frustum);
} // namespace NCollisionBoolean
