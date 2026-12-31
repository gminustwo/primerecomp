#include "Kyoto/Math/CCappedCylinder.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CCappedCylinder::CCappedCylinder(const CVector3f& center, const CUnitVector3f& axis, float length,
                                 float radius)
: mCenter(center), mAxis(axis), mHalfLength(length * 0.5f), mRadius(radius) {}

CCappedCylinder CCappedCylinder::FromEndPoints(const CVector3f& a, const CVector3f& b,
                                               float radius) {
  const CVector3f center = (a + b) * 0.5f;
  CVector3f axis = b - a;
  float length = 0.f;
  if (axis.IsNormalizable()) {
    length = axis.NormalizeWithMagnitude();
  } else {
    axis = CVector3f::skUpVector;
  }
  return CCappedCylinder(center, CUnitVector3f(axis.GetX(), axis.GetY(), axis.GetZ()), length,
                         radius);
}

CCappedCylinder::CCappedCylinder(CInputStream& in)
: mCenter(in), mAxis(in), mHalfLength(in.ReadReal32()), mRadius(in.ReadReal32()) {}

void CCappedCylinder::PutTo(COutputStream& out) const {
  mCenter.PutTo(out);
  mAxis.PutTo(out);
  out.WriteReal32(mHalfLength);
  out.WriteReal32(mRadius);
}

CCappedCylinder CCappedCylinder::GetTransformedCylinder(const CTransform4f& xf) const {
  const CVector3f center = xf * mCenter;
  return CCappedCylinder(center, CUnitVector3f(xf.Rotate(mAxis)), GetLength(), mRadius);
}

bool CCappedCylinder::PointInside(const CVector3f& point) const {
  const float distance = CVector3f::Dot(point - mCenter, mAxis);
  if (!(__builtin_fabsf(distance) <= mHalfLength)) {
    return false;
  }
  return (point - (mCenter + mAxis * distance)).MagSquared() <= mRadius * mRadius;
}

CAABox CCappedCylinder::CalculateAABox() const {
  const float y = mRadius * CMath::SqrtF(1.f - mAxis.GetY() * mAxis.GetY());
  const float z = mRadius * CMath::SqrtF(1.f - mAxis.GetZ() * mAxis.GetZ());
  const float x = mRadius * CMath::SqrtF(1.f - mAxis.GetX() * mAxis.GetX());
  const CVector3f reach(x, y, z);
  const CVector3f toEnd = mAxis * mHalfLength;
  const CVector3f start = mCenter - toEnd;
  const CVector3f end = mCenter + toEnd;
  CAABox box(start - reach, start + reach);
  box.AccumulateBounds(end - reach);
  box.AccumulateBounds(end + reach);
  return box;
}

COBBox CCappedCylinder::CalculateOBBox() const {
  CTransform4f xf = CTransform4f::MakeRotationsBasedOnDir(mAxis);
  xf.AddTranslation(mCenter);
  return COBBox(xf, CVector3f(mRadius, mRadius, mHalfLength));
}

CVector3f CCappedCylinder::ClampToSurface(const CVector3f& point) const {
  CVector3f clamped = point;
  const float distance = CVector3f::Dot(point - mCenter, mAxis);
  if (distance > mHalfLength) {
    clamped = clamped - mAxis * (distance - mHalfLength);
  }
  if (distance < -mHalfLength) {
    clamped = clamped - mAxis * (mHalfLength + distance);
  }
  const CVector3f onAxis = mCenter + mAxis * CVector3f::Dot(clamped - mCenter, mAxis);
  const CVector3f offset = clamped - onAxis;
  if (__builtin_fabsf(mRadius) < 1e-5f || !(offset.MagSquared() > mRadius * mRadius)) {
    return clamped;
  }
  return onAxis + offset.AsNormalized() * mRadius;
}
