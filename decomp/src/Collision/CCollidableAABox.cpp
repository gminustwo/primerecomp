#include "Collision/CCollidableAABox.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"

CCollidableAABox::CCollidableAABox(const TUniqueId& scriptObjectId,
                                   const CCollisionMaterial& material, const CAABox& box)
: CCollidableObject(scriptObjectId, material), mBox(box) {}

CCollidableAABox::CCollidableAABox(CInputStream& in) : CCollidableObject(in), mBox(in) {}

CAABox CCollidableAABox::GetTransformedAABox(const CTransform4f& xf) const {
  return mBox.GetTranslatedAABox(xf.GetColumn(3));
}

CAABox CCollidableAABox::GetAABox() const { return mBox; }

bool CCollidableAABox::CanBoundsRotate() const { return false; }

CCollidableObject::EObjectType CCollidableAABox::GetObjectType() const { return kOT_AABox; }

NCollisionRayCast::ERayResult CCollidableAABox::RayCast(
    const CTransform4f& xf, const CFixedLengthRay& ray, const ICollisionFilter& filter,
    NCollisionRayCast::EBackfacingTris backfacing, float& distance, CUnitVector3f& normal,
    CCollisionMaterial& material) const {
  if (!filter.Passes(*this, mMaterial)) {
    return NCollisionRayCast::kRR_Miss;
  }

  float hitDistance = ray.GetLength();
  CUnitVector3f hitNormal(static_cast< const CUnitVector3f& >(CVector3f::skUpVector));
  const NCollisionRayCast::ERayResult result =
      NCollisionRayCast::AABox(ray, GetTransformedAABox(xf), hitNormal, hitDistance);
  if (result != NCollisionRayCast::kRR_Miss) {
    distance = hitDistance;
    material = mMaterial;
    normal = hitNormal;
  }
  return result;
}

// One impact where the two overlap: across the axis from A's face to B's, each through the middle of the common part.
// The names are guesses.
enum EAxis { kA_X, kA_Y, kA_Z };

static void AddFaceImpact(float depth, float side, const ICollisionFilter& filter, CCollisionInfoList& list,
                          CCollisionInfo& info, EAxis axis, const CAABox& common, const CVector3f& faceA,
                          const CVector3f& faceB, const CCollidableObject& a, const CCollidableObject& b) {
  static const int skNextAxis[3] = {1, 2, 0};
  if (!(depth > 0.f)) {
    return;
  }
  CVector3f normal(0.f, 0.f, 0.f);
  normal[axis] = side;
  const CVector3f otherNormal = -normal;
  if (!filter.SurfaceCollisionPasses(b, b.GetMaterial(), static_cast< const CUnitVector3f& >(otherNormal))) {
    return;
  }
  const int second = skNextAxis[axis];
  const int third = skNextAxis[second];
  CVector3f corner0(0.f, 0.f, 0.f);
  corner0[axis] = faceA[axis];
  corner0[second] = common.GetMinPoint()[second];
  corner0[third] = common.GetMinPoint()[third];
  CVector3f corner1 = corner0;
  corner1[second] = common.GetMinPoint()[second];
  corner1[third] = common.GetMaxPoint()[third];
  CVector3f corner2 = corner0;
  corner2[second] = common.GetMaxPoint()[second];
  corner2[third] = common.GetMinPoint()[third];
  CVector3f corner3 = corner0;
  corner3[second] = common.GetMaxPoint()[second];
  corner3[third] = common.GetMaxPoint()[third];
  const CVector3f pointA = (corner0 + corner1 + corner2 + corner3) * 0.25f;
  CVector3f pointB = pointA;
  pointB[axis] = faceB[axis];
  const CCollisionContact contactA(CCollisionContact::kCT_Face, list.AddCollisionPointToPool(pointA),
                                   AsUnitVector(normal), depth, a);
  const CCollisionContact contactB(CCollisionContact::kCT_Face, list.AddCollisionPointToPool(pointB),
                                   AsUnitVector(otherNormal), depth, b);
  info.AddImpact(list.AddCollisionImpactToPool(CCollisionImpact(contactA, contactB)));
}

bool CCollidableAABox::AABox_AABox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                   const CTransform4f& xfB, const ICollisionFilter& filter,
                                   CCollisionInfoList& list) {
  CCollisionInfo info;
  if (!filter.Passes(b, b.GetMaterial())) {
    return false;
  }
  const CAABox boxA = static_cast< const CCollidableAABox& >(a).mBox.GetTranslatedAABox(xfA.GetColumn(3));
  const CAABox boxB = static_cast< const CCollidableAABox& >(b).mBox.GetTranslatedAABox(xfB.GetColumn(3));
  if (!boxA.DoBoundsOverlap(boxB)) {
    return false;
  }
  const CAABox common = boxA.GetBooleanIntersection(boxB);
  const CVector3f& minA = boxA.GetMinPoint();
  const CVector3f& maxA = boxA.GetMaxPoint();
  const CVector3f& minB = boxB.GetMinPoint();
  const CVector3f& maxB = boxB.GetMaxPoint();
  for (int i = 0; i < 3; ++i) {
    const float sizeA = maxA[i] - minA[i];
    const float sizeB = maxB[i] - minB[i];
    const float up = maxA[i] - minB[i];
    const float down = maxB[i] - minA[i];
    if (up < sizeB && up < sizeA) {
      AddFaceImpact(up, 1.f, filter, list, info, EAxis(i), common, common.GetMaxPoint(), common.GetMinPoint(), a, b);
    }
    if (down < sizeA && down < sizeB) {
      AddFaceImpact(down, -1.f, filter, list, info, EAxis(i), common, common.GetMinPoint(), common.GetMaxPoint(), a, b);
    }
  }
  if (info.GetImpactCount() == 0) {
    // One is inside the other along each axis: out the shortest way.
    float least = 3.4028235e+38f;
    EAxis axis = kA_X;
    for (int i = 0; i < 3; ++i) {
      const float up = maxA[i] - minB[i];
      if (up < least && up >= 0.f) {
        least = up;
        axis = EAxis(i);
      }
      const float down = maxB[i] - minA[i];
      if (down < least && down >= 0.f) {
        least = down;
        axis = EAxis(i);
      }
    }
    const float up = maxA[axis] - minB[axis];
    const float down = maxB[axis] - minA[axis];
    if (up < down) {
      AddFaceImpact(up, 1.f, filter, list, info, axis, common, common.GetMaxPoint(), common.GetMinPoint(), a, b);
    } else {
      AddFaceImpact(down, -1.f, filter, list, info, axis, common, common.GetMinPoint(), common.GetMaxPoint(), a, b);
    }
  }
  if (info.GetImpactCount() == 0) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}
