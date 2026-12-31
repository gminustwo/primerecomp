#include "Kyoto/Math/CCylinder.hpp"

CVector3f CCylinder::GetClosestPoint(CVector3f point) const {
  const CVector3f onAxis = mAxis.GetClosestPoint(point);
  return onAxis + (point - onAxis).AsNormalizedOrZero() * mRadius;
}

CVector3f CCylinder::GetClosestPointOnAxis(CVector3f point) const { return mAxis.GetClosestPoint(point); }

bool CCylinder::PointInside(const CVector3f& point) const {
  const CVector3f onAxis = GetClosestPointOnAxis(point);
  return (onAxis - point).MagSquared() <= mRadius * mRadius;
}
