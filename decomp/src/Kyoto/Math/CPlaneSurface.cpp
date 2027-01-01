#include "Kyoto/Math/CPlaneSurface.hpp"

CPlaneSurface::CPlaneSurface(const CPlane& plane, const CVector3f& right, const CVector3f& up, const CVector3f& center,
                             float width, float height)
: mPlane(plane), mRight(right), mUp(up), mCenter(center), mWidth(width), mHeight(height) {}

CPlaneSurface::~CPlaneSurface() {}

CVector3f CPlaneSurface::GetClosestPoint(const CVector3f& point) const {
  const CVector3f offset = mPlane.GetClosestPoint(point) - mCenter;
  const float x = CMath::Clamp(mWidth * -0.5f, CVector3f::Dot(offset, mRight), mWidth * 0.5f);
  const float y = CMath::Clamp(mHeight * -0.5f, CVector3f::Dot(offset, mUp), mHeight * 0.5f);
  return mCenter + mRight * x + mUp * y;
}

CVector3f CPlaneSurface::GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const {
  return GetClosestPoint(point + mRight * (mWidth * offset.GetX()) + mUp * (mHeight * offset.GetY()));
}

bool CPlaneSurface::IsFacing(const CVector3f& point) const {
  if (!(CVector3f::Dot(mPlane.GetNormal(), point) >= mPlane.GetConstant())) {
    return false;
  }
  const CVector3f offset = mPlane.GetClosestPoint(point) - mCenter;
  if (__builtin_fabsf(CVector3f::Dot(offset, mRight)) > mWidth * 0.5f) {
    return false;
  }
  if (__builtin_fabsf(CVector3f::Dot(offset, mUp)) > mHeight * 0.5f) {
    return false;
  }
  return true;
}

CVector3f CPlaneSurface::GetWorldSpacePoint(const CVector2f& at) const {
  const float x = mWidth * CMath::Clamp(-1.f, at.GetX(), 1.f) * 0.5f;
  const float y = mHeight * CMath::Clamp(-1.f, at.GetY(), 1.f) * 0.5f;
  return mCenter + mRight * x + mUp * y;
}
