#pragma once

#include "Kyoto/Math/CLine.hpp"

class CLineSeg : public CLine {
public:
  inline CLineSeg(const CVector3f& start, const CVector3f& end)
  : CLine(start, CUnitVector3f((end - start).AsNormalized())), mEnd(end) {}
  inline CLineSeg(const CVector3f& start, const CUnitVector3f& dir, float length)
  : CLine(start, dir), mEnd(start + dir * length) {}

  CVector3f GetClosestPoint(const CVector3f& point) const;

  const CVector3f& GetStartPoint() const { return mOrigin; }
  const CVector3f& GetEndPoint() const { return mEnd; }

private:
  CVector3f mEnd;
};
CHECK_SIZEOF(CLineSeg, 0x24);
