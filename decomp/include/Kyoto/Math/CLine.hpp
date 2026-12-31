#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"

class CLine {
public:
  inline CLine(const CVector3f& origin, const CUnitVector3f& dir) : mOrigin(origin), mDir(dir) {}

  CVector3f GetClosestPoint(const CVector3f& point) const;
  // The points where the two lines come closest: the first on this one, the second on other.
  void TwoClosestPoints(const CLine& other, CVector3f& point, CVector3f& otherPoint) const;

  const CVector3f& GetRefPoint() const { return mOrigin; }
  const CUnitVector3f& GetNormal() const { return mDir; }

protected:
  CVector3f mOrigin;
  CUnitVector3f mDir;
};
CHECK_SIZEOF(CLine, 0x18);
