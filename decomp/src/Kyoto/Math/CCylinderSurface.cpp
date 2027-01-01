#include "Kyoto/Math/CCylinderSurface.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"

CCylinderSurface::CCylinderSurface(const CCylinder& cylinder, float length, const CUnitVector3f& reference)
: mCylinder(cylinder), mLength(length), mReference(reference) {}

CCylinderSurface::~CCylinderSurface() {}

CVector3f CCylinderSurface::GetClosestPoint(const CVector3f& point) const {
  return GetClosestPointWithNormalizedOffset(point, CVector2f::skZeroVector);
}

CVector3f CCylinderSurface::GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const {
  const CVector3f closest = mCylinder.GetClosestPoint(point);
  const CVector3f& center = mCylinder.GetAxis().GetRefPoint();
  const CUnitVector3f& axis = mCylinder.GetAxis().GetNormal();
  const float height = CVector3f::Dot(closest - center, axis);
  const float moved = height + offset.GetY() * mLength;
  const float half = mLength * 0.5f;
  const bool turns = !(__builtin_fabsf(offset.GetX()) < 1e-5f);
  if (!(__builtin_fabsf(moved) > half) && !turns) {
    return closest;
  }
  CVector3f outward = closest - (center + axis * height);
  if (turns) {
    outward =
        CQuaternion::AxisAngle(axis, CRelAngle::FromRadians(offset.GetX() * (2.f * CMath::skPi))).Transform(outward);
  }
  return center + axis * CMath::Clamp(-half, moved, half) + outward;
}

bool CCylinderSurface::IsFacing(const CVector3f& point) const {
  const CVector3f closest = mCylinder.GetClosestPoint(point);
  const CVector3f& center = mCylinder.GetAxis().GetRefPoint();
  const CUnitVector3f& axis = mCylinder.GetAxis().GetNormal();
  const float height = CVector3f::Dot(closest - center, axis);
  if (__builtin_fabsf(height) > mLength * 0.5f) {
    return false;
  }
  return !((point - (center + axis * height)).Magnitude() > mCylinder.GetRadius());
}

CVector3f CCylinderSurface::GetWorldSpacePoint(const CVector2f& at) const {
  const float height = mLength * CMath::Clamp(-1.f, at.GetY(), 1.f) * 0.5f;
  const CMatrix3f turn = CMatrix3f::RotateY(CRelAngle::FromRadians(at.GetX() * CMath::skPi));
  const CVector3f onAxis = mCylinder.GetAxis().GetRefPoint() + mCylinder.GetAxis().GetNormal() * height;
  return onAxis + turn * mReference * mCylinder.GetRadius();
}
