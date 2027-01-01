#pragma once

#include "Kyoto/Math/CPlane2D.hpp"
#include "types.h"

// Velocities behind the line lead to a collision.
class CCollisionAvoidanceConstraint {
public:
  enum EConstraintType { kCT_Creature, kCT_StaticObstacle }; // the names are guesses

  CCollisionAvoidanceConstraint(const CPlane2D& plane, EConstraintType type);
  ~CCollisionAvoidanceConstraint();

  bool InvalidatesVelocitySpace(float maxSpeed) const; // there is none in front of the line
  bool IsPenetratedByPoint(const CVector2f& point) const;
  float CalculatePenetrationAtPoint(const CVector2f& point) const;

  // The names are guesses.
  inline const CPlane2D& GetPlane() const { return mPlane; }
  inline EConstraintType GetType() const { return mType; }

private:
  CPlane2D mPlane;
  EConstraintType mType;
};
CHECK_SIZEOF(CCollisionAvoidanceConstraint, 0x10);
