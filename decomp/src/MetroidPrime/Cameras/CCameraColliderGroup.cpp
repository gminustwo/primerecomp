#include "MetroidPrime/Cameras/CCameraColliderGroup.hpp"

#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "libm.h"

// How far the colliders stay away from walls.
static const float kWallDistance = 0.1f;

static inline float Square(float v) { return v * v; }

CCameraCollider::CCameraCollider(CVector3f position, float scale)
: mPosition(position)
, mDesiredPosition(position)
, mLookAtPosition(position)
, mWorldPosition(position)
, mObscuredFrames(0)
, mScale(scale) {}

CCameraColliderGroup::CCameraColliderGroup()
: mDesiredCentroid(CVector3f::skZeroVector)
, mCentroid(CVector3f::skZeroVector)
, mLookPosition(CVector3f::skZeroVector)
, mNextCollider(0)
, mLowerHeightFactor(1.f)
, mUpperHeightFactor(1.f) {}

// An arc or a full circle of colliders; the start and the end of a circle are the same place.
void CCameraColliderGroup::UpdateDistances(float distance, float heightFactor, float startAngle,
                                           float angleRange) {
  const int steps =
      mColliders.size() - (__builtin_fabsf(angleRange - 6.2831855f) < 0.00001f ? 0 : 1);
  float angle = startAngle;
  const float step = angleRange / float(steps);
  for (int i = 0; i < mColliders.size(); ++i) {
    const float height = angle > 1.5707964f ? mLowerHeightFactor : mUpperHeightFactor;
    const float y = cosf(angle) * distance * (height * heightFactor);
    const float x = CMath::Clamp(-1.f, sinf(angle), 1.f) * distance;
    mColliders[i].mDesiredPosition = CVector3f(x, y, 0.f);
    angle += step;
  }
  mDesiredCentroid = CalculateCentroid(kCC_Desired);
}

// Z tells whether there is one: 1 with too few colliders, 2 when they enclose nothing.
CVector3f CCameraColliderGroup::CalculateCentroid(ECentroidCalculation calculation) const {
  CVector3f result = CVector3f::skZeroVector;
  const int count = mColliders.size();
  if (count < 3) {
    result.SetZ(1.f);
    return result;
  }

  float area = 0.f;
  float sumX = 0.f;
  float sumY = 0.f;
  int previous = count - 1;
  for (int i = 0; i < count; ++i) {
    const CCameraCollider& a = mColliders[previous];
    const CCameraCollider& b = mColliders[i];
    if (calculation == kCC_Desired) {
      const float ax = a.mScale * a.mDesiredPosition.GetX();
      const float ay = a.mScale * a.mDesiredPosition.GetY();
      const float bx = b.mScale * b.mDesiredPosition.GetX();
      const float by = b.mScale * b.mDesiredPosition.GetY();
      const float cross = ax * by - ay * bx;
      area += cross;
      sumX += (ax + bx) * cross;
      sumY += (ay + by) * cross;
    } else if (calculation == kCC_Unobscured) {
      if (a.mObscuredFrames <= 1 && b.mObscuredFrames <= 1) {
        const float ax = a.mScale * a.mPosition.GetX();
        const float ay = a.mScale * a.mPosition.GetY();
        const float bx = b.mScale * b.mPosition.GetX();
        const float by = b.mScale * b.mPosition.GetY();
        const float cross = ax * by - ay * bx;
        area += cross;
        sumX += (ax + bx) * cross;
        sumY += (ay + by) * cross;
      }
    }
    previous = i;
  }

  if (area != 0.f) {
    const float scale = FastReciprocalF(area * 3.f);
    result.SetX(sumX * scale);
    result.SetY(sumY * scale);
  } else {
    result.SetZ(2.f);
  }
  return result;
}

// Moves some of the colliders, the others when it is called again.
void CCameraColliderGroup::Update(const CTransform4f& xf, const CVector3f& lookPosition, int count,
                                  float ringScale, const NPhysicsTypes::CPhysicsNearList& nearList,
                                  const CPhysicsWorld& world, const ICollisionFilter& filter) {
  if (mNextCollider >= mColliders.size()) {
    return;
  }
  mLookPosition = lookPosition;
  const CTransform4f toLocal = xf.GetRotation().GetInverse();
  const CVector3f center = xf.GetTranslation();
  for (int i = 0; i < count; ++i) {
    CCameraCollider& collider = mColliders[mNextCollider];
    CVector3f position = collider.mDesiredPosition;
    CVector3f worldPosition = center + xf.Rotate(position);
    static const float kSameSquared = Square(kWallDistance);
    if ((collider.mWorldPosition - worldPosition).MagSquared() < kSameSquared) {
      position = collider.mPosition;
      worldPosition = collider.mWorldPosition;
    }

    CVector3f direction = worldPosition - center;
    float distance = 0.f;
    if (direction.IsNormalizable()) {
      distance = direction.NormalizeWithMagnitude();
      const CFixedLengthRay ray(center, CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()),
                                distance + kWallDistance);
      NPhysicsCollision::SRayResult hit;
      NPhysicsCollision::RayIntersection(world, nearList, ray, filter, hit);
      if (hit.x0_ != 0) {
        distance = hit.mDistance - kWallDistance;
        worldPosition = direction * distance + center;
        position = toLocal * (worldPosition - center);
      }
    }
    collider.mWorldPosition = worldPosition;
    collider.mPosition = position;
    const CVector3f lookAt = direction * (distance * ringScale) + mLookPosition;
    collider.mLookAtPosition = lookAt;
    if (NPhysicsCollision::RayIntersection_Boolean(world, nearList, CFixedLengthRay(worldPosition, lookAt), filter)) {
      ++collider.mObscuredFrames;
    } else {
      collider.mObscuredFrames = 0;
    }
    ++mNextCollider;
    if (mNextCollider == mColliders.size()) {
      mNextCollider = 0;
    }
  }

  const CVector3f centroid = CalculateCentroid(kCC_Unobscured);
  if (centroid.GetZ() == 0.f) {
    mCentroid = centroid;
  }
}

int CCameraColliderGroup::CountObscuredColliders() const {
  int count = 0;
  for (int i = 0; i < mColliders.size(); ++i) {
    if (mColliders[i].mObscuredFrames > 1) {
      ++count;
    }
  }
  return count;
}

void CCameraColliderGroup::SetupColliders(float distance, float lowerHeightFactor,
                                          float upperHeightFactor, int count, float startAngle,
                                          float angleRange) {
  mLowerHeightFactor = lowerHeightFactor;
  mUpperHeightFactor = upperHeightFactor;
  mColliders.assign(count, CCameraCollider(CVector3f::skZeroVector, 2.f));
  UpdateDistances(distance, 1.f, startAngle, angleRange);
}

CAABox CCameraColliderGroup::CalculateCollidersBoundingBox() const {
  CAABox bounds = CAABox::skInvertedBox;
  for (int i = 0; i < mColliders.size(); ++i) {
    bounds.AccumulateBounds(mColliders[i].mDesiredPosition);
  }
  bounds.AccumulateBounds(mLookPosition);
  return bounds;
}

void CCameraColliderGroup::TeleportColliders(const CVector3f& position) {
  for (CCameraCollider& collider : mColliders) {
    collider.mWorldPosition = position;
    collider.mLookAtPosition = position;
  }
  mNextCollider = 0;
}
