#include "MetroidPrime/PathFinding/CCollisionAvoidanceConstraint.hpp"

#include <float.h>

static const float kTolerance = 0.001f;

CCollisionAvoidanceConstraint::CCollisionAvoidanceConstraint(const CPlane2D& plane, EConstraintType type)
: mPlane(plane), mType(type) {}

CCollisionAvoidanceConstraint::~CCollisionAvoidanceConstraint() {}

bool CCollisionAvoidanceConstraint::InvalidatesVelocitySpace(float maxSpeed) const {
  return mPlane.GetConstant() > maxSpeed;
}

bool CCollisionAvoidanceConstraint::IsPenetratedByPoint(const CVector2f& point) const {
  return mPlane.GetHeight(point) < -kTolerance;
}

float CCollisionAvoidanceConstraint::CalculatePenetrationAtPoint(const CVector2f& point) const {
  switch (mType) {
  case kCT_StaticObstacle:
    return IsPenetratedByPoint(point) ? FLT_MAX : 0.f;
  case kCT_Creature: {
    const float height = mPlane.GetHeight(point);
    return height <= 0.f ? -height : 0.f;
  }
  default:
    return 0.f;
  }
}
