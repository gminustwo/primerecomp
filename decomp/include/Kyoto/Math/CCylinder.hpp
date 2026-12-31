#pragma once

#include "Kyoto/Math/CLine.hpp"

// Endless along its axis.
class CCylinder {
public:
  inline CCylinder(const CVector3f& point, const CUnitVector3f& axis, float radius)
  : mAxis(point, axis), mRadius(radius) {}

  // On the surface, also for a point inside.
  CVector3f GetClosestPoint(CVector3f point) const;
  CVector3f GetClosestPointOnAxis(CVector3f point) const;
  bool PointInside(const CVector3f& point) const;

  const CLine& GetAxis() const { return mAxis; }
  float GetRadius() const { return mRadius; }

private:
  CLine mAxis;
  float mRadius;
};
CHECK_SIZEOF(CCylinder, 0x1c);
