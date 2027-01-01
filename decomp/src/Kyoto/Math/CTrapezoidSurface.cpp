#include "Kyoto/Math/CTrapezoidSurface.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"

CTrapezoidSurface::CTrapezoidSurface(const CPlane& plane, const CVector3f& right, const CVector3f& up,
                                     const CVector3f& center, float topWidth, float bottomWidth, float height)
: mPlane(plane)
, mRight(right)
, mUp(up)
, mCenter(center)
, mTopWidth(topWidth)
, mBottomWidth(bottomWidth)
, mHeight(height) {}

CTrapezoidSurface::~CTrapezoidSurface() {}

CVector3f CTrapezoidSurface::GetClosestPoint(const CVector3f& point) const {
  const CVector3f offset = mPlane.GetClosestPoint(point) - mCenter;
  const float y = CMath::Clamp(mHeight * -0.5f, CVector3f::Dot(offset, mUp), mHeight * 0.5f);
  const float width = mBottomWidth + (mTopWidth - mBottomWidth) * ((mHeight * 0.5f + y) * FastReciprocalF(mHeight));
  const float x = CMath::Clamp(width * -0.5f, CVector3f::Dot(offset, mRight), width * 0.5f);
  return mCenter + mRight * x + mUp * y;
}

CVector3f CTrapezoidSurface::GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& move) const {
  const CVector3f offset = mPlane.GetClosestPoint(point) - mCenter;
  const float y =
      CMath::Clamp(mHeight * -0.5f, CVector3f::Dot(offset, mUp) + mHeight * move.GetY(), mHeight * 0.5f);
  const float width = mBottomWidth + (mTopWidth - mBottomWidth) * ((mHeight * 0.5f + y) * FastReciprocalF(mHeight));
  const float x = CMath::Clamp(width * -0.5f, CVector3f::Dot(offset, mRight) + move.GetX() * width, width * 0.5f);
  return mCenter + mRight * x + mUp * y;
}

bool CTrapezoidSurface::IsFacing(const CVector3f& point) const {
  if (!(CVector3f::Dot(mPlane.GetNormal(), point) >= mPlane.GetConstant())) {
    return false;
  }
  const CVector3f offset = mPlane.GetClosestPoint(point) - mCenter;
  const float x = __builtin_fabsf(CVector3f::Dot(offset, mRight));
  const float y = __builtin_fabsf(CVector3f::Dot(offset, mUp));
  const float half = mHeight * 0.5f;
  // Beware: y has lost its sign, so the lower half counts as wide as the upper one.
  const float width = mBottomWidth + (mTopWidth - mBottomWidth) * ((half + y) * FastReciprocalF(mHeight));
  return !(x > width * 0.5f) && !(y > half);
}

CVector3f CTrapezoidSurface::GetWorldSpacePoint(const CVector2f& at) const {
  const float up = CMath::Clamp(-1.f, at.GetY(), 1.f);
  const float y = mHeight * up;
  const float width = mBottomWidth + (mTopWidth - mBottomWidth) * ((up + 1.f) * 0.5f);
  const float x = CMath::Clamp(-1.f, at.GetX(), 1.f) * width * 0.5f;
  return mCenter + mRight * x + mUp * (y * 0.5f);
}
