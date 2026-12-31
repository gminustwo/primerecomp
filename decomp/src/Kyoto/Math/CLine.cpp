#include "Kyoto/Math/CLine.hpp"

CVector3f CLine::GetClosestPoint(const CVector3f& point) const {
  return mOrigin + mDir * CVector3f::Dot(point - mOrigin, mDir);
}

void CLine::TwoClosestPoints(const CLine& other, CVector3f& point, CVector3f& otherPoint) const {
  const CVector3f offset = mOrigin - other.mOrigin;
  const float a = mDir.MagSquared();
  const float b = CVector3f::Dot(mDir, other.mDir);
  const float c = other.mDir.MagSquared();
  const float e = CVector3f::Dot(offset, other.mDir);
  const float det = a * c - b * b;
  float t;
  if (__builtin_fabsf(det) < 1e-5f) {
    point = mOrigin;
    t = e / c;
  } else {
    const float d = CVector3f::Dot(offset, mDir);
    const float invDet = 1.f / det;
    point = mOrigin + mDir * ((b * e - d * c) * invDet);
    t = (a * e - d * b) * invDet;
  }
  otherPoint = other.mDir * t + other.mOrigin;
}
