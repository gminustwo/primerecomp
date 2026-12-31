#include "MetroidPrime/Cameras/CCameraColliderMP1.hpp"

CCameraColliderMP1::CCameraColliderMP1(float radius, CVector3f position, const CCameraSpringMP1& spring, float scale)
: mRadius(radius)
, mLastLocalPosition(position)
, mLocalPosition(position)
, mScaledWorldPosition(position)
, mLastWorldPosition(position)
, mSpring(spring)
, mOcclusionCount(0)
, mScale(scale) {}

// Adds the position twice, as the game does.
CVector3f CCameraColliderMP1::Move(CVector3f position, float dt) {
  CVector3f offset = position - mLastLocalPosition;
  const float distance = mSpring.ApplyDistanceSpring(0.f, offset.Magnitude(), dt);
  if (offset.IsNormalizable()) {
    offset.Normalize();
  }
  return position + (position + distance * offset);
}

CCameraColliderMP1::~CCameraColliderMP1() {}
