#include "Kyoto/Math/CPlane.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static const float kParallel = 1e-20f;

CPlane::CPlane(const CVector3f& a, const CVector3f& b, const CVector3f& c)
: mNormal(CVector3f::Cross(b - a, c - a)), mConstant(CVector3f::Dot(mNormal, a)) {}

CPlane::CPlane(CInputStream& in) : mNormal(in), mConstant(in.ReadReal32()) {}

void CPlane::PutTo(COutputStream& out) const {
  mNormal.PutTo(out);
  out.WriteReal32(mConstant);
}

CPlane CPlane::CreateXYPlane() { return CPlane(CUnitVector3f(0.f, 0.f, 1.f), 0.f); }

CPlane CPlane::CreateXZPlane() { return CPlane(CUnitVector3f(0.f, 1.f, 0.f), 0.f); }

CPlane CPlane::CreateYZPlane() { return CPlane(CUnitVector3f(1.f, 0.f, 0.f), 0.f); }

CPlane CPlane::AsTranslatedAlongNormal(float distance) const {
  return CPlane(mNormal, mConstant + distance);
}

CPlane CPlane::AsNegated() const { return CPlane(-mNormal, -mConstant); }

float CPlane::ClipLine(const CVector3f& origin, const CUnitVector3f& dir) const {
  const float slope = CVector3f::Dot(dir, mNormal);
  if (__builtin_fabsf(slope) < kParallel) {
    return 0.f;
  }
  return -GetHeight(origin) / slope;
}

float CPlane::ClipLineSegment(const CVector3f& start, const CVector3f& end) const {
  const float slope = CVector3f::Dot(end - start, mNormal);
  if (__builtin_fabsf(slope) < kParallel) {
    return 1.f;
  }
  return CMath::FastMin(CMath::FastMax(0.f, -GetHeight(start) / slope), 1.f);
}

CVector3f CPlane::ClipLineSegmentVector(const CVector3f& start, const CVector3f& end) const {
  const float t = ClipLineSegment(start, end);
  return start * (1.f - t) + end * t;
}

CVector3f CPlane::GetClosestPoint(const CVector3f& point) const {
  return point - mNormal * GetHeight(point);
}

CVector3f CPlane::ProjectVectorOntoPlane(const CVector3f& v) const {
  return v - mNormal * CVector3f::Dot(v, mNormal);
}

bool close_enough(const CPlane& a, const CPlane& b, float epsilon) {
  return close_enough(a.GetNormal(), b.GetNormal(), epsilon) &&
         __builtin_fabsf(a.GetConstant() - b.GetConstant()) < epsilon;
}
