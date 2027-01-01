#include "Kyoto/Math/CSphere.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

CUnitVector3f CSphere::GetSurfaceNormal(const CVector3f& point) const {
  return CUnitVector3f(point - mCenter);
}

CVector3f CSphere::GetClosestPoint(const CVector3f& point) const {
  const CVector3f offset = point - mCenter;
  if (offset.IsNormalizable()) {
    return mCenter + offset.AsNormalized() * mRadius;
  }
  return mCenter;
}

CVector3f CSphere::ClampToSurface(const CVector3f& point) const {
  const CVector3f offset = point - mCenter;
  if (offset.IsNormalizable()) {
    const float distance = offset.Magnitude();
    if (distance > mRadius) {
      return offset * (mRadius / distance) + mCenter;
    }
  }
  return point;
}

CAABox CSphere::CalculateAABox() const {
  const CVector3f half = CVector3f::skOneVector * mRadius;
  return CAABox(mCenter - half, half + mCenter);
}

CAABox CSphere::CalculateAABox(const CTransform4f& xf) const {
  const CVector3f half = CVector3f::skOneVector * mRadius;
  const CVector3f center = xf * mCenter;
  return CAABox(center - half, half + center);
}
