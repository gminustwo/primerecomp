#include "Kyoto/Math/CSphereSurface.hpp"

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "libm.h"

CSphereSurface::CSphereSurface(const CSphere& sphere) : mSphere(sphere) {}

CSphereSurface::~CSphereSurface() {}

CVector3f CSphereSurface::GetClosestPoint(const CVector3f& point) const { return mSphere.GetClosestPoint(point); }

CVector3f CSphereSurface::GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const {
  CVector3f outward = GetClosestPoint(point) - mSphere.GetCenter();
  if (!(__builtin_fabsf(offset.GetX()) < 1e-5f)) {
    outward = CQuaternion::AxisAngle(static_cast< const CUnitVector3f& >(CVector3f::skUpVector),
                                     CRelAngle::FromRadians(offset.GetX() * (2.f * CMath::skPi)))
                  .Transform(outward);
  }
  if (!(__builtin_fabsf(offset.GetY()) < 1e-5f)) {
    CVector3f axis = CVector3f::Cross(outward.AsNormalizedOrZero(), CVector3f::skUpVector);
    axis = axis.IsNormalizable() ? axis.AsNormalized() : CVector3f::skRightVector;
    outward = CQuaternion::AxisAngle(CUnitVector3f(axis.GetX(), axis.GetY(), axis.GetZ()),
                                     CRelAngle::FromRadians(offset.GetY() * (2.f * CMath::skPi)))
                  .Transform(outward);
  }
  return mSphere.GetCenter() + outward;
}

bool CSphereSurface::IsFacing(const CVector3f& point) const {
  return (point - mSphere.GetCenter()).Magnitude() <= mSphere.GetRadius();
}

CVector3f CSphereSurface::GetWorldSpacePoint(const CVector2f& at) const {
  const float height = sinf(at.GetY() * (CMath::skPi / 2.f));
  const float width = cosf(at.GetY() * (CMath::skPi / 2.f));
  const float x = -(width * cosf(at.GetX() * CMath::skPi));
  const float z = width * sinf(at.GetX() * CMath::skPi);
  return mSphere.GetCenter() + CVector3f(x, height, z) * mSphere.GetRadius();
}
