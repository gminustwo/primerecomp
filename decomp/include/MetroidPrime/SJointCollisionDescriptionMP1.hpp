#pragma once

#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/string.hpp"
#include "types.h"

// The shape CCollisionActorManagerMP1 puts on a joint. The names are the GameCube game's.
struct SJointCollisionDescriptionMP1 {
  enum ECollisionType { kCT_Sphere, kCT_SphereSubdivide, kCT_AABox, kCT_OBBAutoSize, kCT_OBB };
  enum EOrientationType { kOT_Zero, kOT_One };

  inline SJointCollisionDescriptionMP1(ECollisionType colType, CSegId pivotId, CSegId nextId, const CVector3f& bounds,
                                       const CVector3f& pivotPoint, float radius, float maxSeparation,
                                       EOrientationType orientType, const rstl::string& name, float mass)
  : mType(colType)
  , mOrientationType(orientType)
  , mPivotId(pivotId)
  , mNextId(nextId)
  , mBounds(bounds)
  , mPivotPoint(pivotPoint)
  , mRadius(radius)
  , mMaxSeparation(maxSeparation)
  , mName(name)
  , mActorId(kInvalidUniqueId)
  , mMass(mass) {}

  inline void ScaleAllBounds(const CVector3f& scale) {
    mBounds = CVector3f(scale.GetX() * mBounds.GetX(), scale.GetY() * mBounds.GetY(), scale.GetZ() * mBounds.GetZ());
    mRadius *= scale.GetX();
    mMaxSeparation *= scale.GetX();
    mPivotPoint = CVector3f(scale.GetX() * mPivotPoint.GetX(), scale.GetY() * mPivotPoint.GetY(),
                            scale.GetZ() * mPivotPoint.GetZ());
  }

  static SJointCollisionDescriptionMP1 SphereCollision(CSegId pivotId, float radius, const rstl::string& name,
                                                       float mass);
  static SJointCollisionDescriptionMP1 SphereSubdivideCollision(CSegId pivotId, CSegId nextId, float radius,
                                                                float maxSeparation, EOrientationType orientType,
                                                                const rstl::string& name, float mass);
  static SJointCollisionDescriptionMP1 AABoxCollision(CSegId pivotId, const CVector3f& bounds,
                                                      const rstl::string& name, float mass);
  static SJointCollisionDescriptionMP1 OBBAutoSizeCollision(CSegId pivotId, CSegId nextId, const CVector3f& bounds,
                                                            EOrientationType orientType, const rstl::string& name,
                                                            float mass);
  static SJointCollisionDescriptionMP1 OBBCollision(CSegId pivotId, const CVector3f& bounds,
                                                    const CVector3f& pivotPoint, const rstl::string& name, float mass);

  ECollisionType mType;
  EOrientationType mOrientationType;
  CSegId mPivotId;
  CSegId mNextId;
  CVector3f mBounds;
  CVector3f mPivotPoint;
  float mRadius;
  float mMaxSeparation;
  rstl::string mName;
  TUniqueId mActorId;
  float mMass;
};
CHECK_SIZEOF(SJointCollisionDescriptionMP1, 0x50);
