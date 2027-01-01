#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"

class CPhysicsWorld;
class CTransform4f;
class ICollisionFilter;
namespace NPhysicsTypes {
class CPhysicsNearList;
}

// One point of a ring around the camera, and whether it can see what the camera looks at.
class CCameraCollider {
public:
  CCameraCollider(CVector3f position, float scale);

private:
  friend class CCameraColliderGroup;

  CVector3f mPosition; // in the camera's space, where the walls let it be
  CVector3f mDesiredPosition;
  CVector3f mLookAtPosition; // in the world
  CVector3f mWorldPosition;
  int mObscuredFrames;
  float mScale;
};
CHECK_SIZEOF(CCameraCollider, 0x38);

class CCameraColliderGroup {
public:
  enum ECentroidCalculation { // the values' names are guesses
    kCC_Desired,
    kCC_Unobscured,
  };

  CCameraColliderGroup();

  void SetupColliders(float distance, float lowerHeightFactor, float upperHeightFactor, int count,
                      float startAngle, float angleRange);
  void UpdateDistances(float distance, float heightFactor, float startAngle, float angleRange);
  void Update(const CTransform4f& xf, const CVector3f& lookPosition, int count, float ringScale,
              const NPhysicsTypes::CPhysicsNearList& nearList, const CPhysicsWorld& world,
              const ICollisionFilter& filter);
  void TeleportColliders(const CVector3f& position);
  CVector3f CalculateCentroid(ECentroidCalculation calculation) const;
  CAABox CalculateCollidersBoundingBox() const;
  int CountObscuredColliders() const;

  inline const CVector3f& GetDesiredCentroid() const { return mDesiredCentroid; }
  inline const CVector3f& GetCentroid() const { return mCentroid; }

private:
  rstl::vector< CCameraCollider > mColliders;
  CVector3f mDesiredCentroid;
  CVector3f mCentroid;
  CVector3f mLookPosition;
  int mNextCollider;
  float mLowerHeightFactor;
  float mUpperHeightFactor;
};
CHECK_SIZEOF(CCameraColliderGroup, 0x40);
