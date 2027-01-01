#include "Kyoto/Math/CAAPlane.hpp"

#include "Kyoto/Math/CMath.hpp"

CAAPlane::CAAPlane(int axis, float constant, ENormalDirection direction)
: mAxis(axis), mConstant(constant), mSign(direction == kND_Negative ? -1.f : 1.f) {}

float CAAPlane::ClipLineSegment(const CVector3f& start, const CVector3f& end) const {
  const float slope = (end.GetPtr()[mAxis] - start.GetPtr()[mAxis]) * mSign;
  if (__builtin_fabsf(slope) < 1e-20f) {
    return 1.f;
  }
  return CMath::FastMin(CMath::FastMax(0.f, -GetHeight(start) / slope), 1.f);
}

CVector3f CAAPlane::ClipLineSegmentVector(const CVector3f& start, const CVector3f& end) const {
  const float t = ClipLineSegment(start, end);
  return start * (1.f - t) + end * t;
}
