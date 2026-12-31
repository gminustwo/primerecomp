#include "Kyoto/Math/CLineSeg.hpp"

CVector3f CLineSeg::GetClosestPoint(const CVector3f& point) const {
  if (CVector3f::Dot(point - mOrigin, mDir) < 0.f) {
    return mOrigin;
  }
  if (CVector3f::Dot(mDir, point - mEnd) > 0.f) {
    return mEnd;
  }
  return CLine::GetClosestPoint(point);
}
