#include "Kyoto/Math/CCapsule.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CCapsule::CCapsule(const CVector3f& a, const CVector3f& b, float radius)
: mPointA(a), mPointB(b), mRadius(radius) {}

CCapsule::CCapsule(CInputStream& in) : mPointA(in), mPointB(in), mRadius(in.ReadReal32()) {}

void CCapsule::PutTo(COutputStream& out) const {
  mPointA.PutTo(out);
  mPointB.PutTo(out);
  out.WriteReal32(mRadius);
}

CCapsule CCapsule::GetTransformedCapsule(const CTransform4f& xf) const {
  const CVector3f a = xf * mPointA;
  const CVector3f b = xf * mPointB;
  return CCapsule(a, b, mRadius);
}

CCapsule CCapsule::GetTranslatedCapsule(const CVector3f& offset) const {
  return CCapsule(mPointA + offset, mPointB + offset, mRadius);
}

static inline CAABox GetBounds(const CVector3f& a, const CVector3f& b, float radius) {
  const CVector3f reach(radius, radius, radius);
  CAABox box(a - reach, a + reach);
  box.AccumulateBounds(b - reach);
  box.AccumulateBounds(b + reach);
  return box;
}

CAABox CCapsule::CalculateAABox() const { return GetBounds(mPointA, mPointB, mRadius); }

CAABox CCapsule::CalculateAABox(const CTransform4f& xf) const {
  const float radius = mRadius;
  const CVector3f a = xf * mPointA;
  const CVector3f b = xf * mPointB;
  return GetBounds(a, b, radius);
}

COBBox CCapsule::CalculateOBBox() const {
  CVector3f axis = mPointB - mPointA;
  const float length = axis.NormalizeWithMagnitude() + mRadius * 2.f;
  CTransform4f xf = CTransform4f::MakeRotationsBasedOnDir(
      CUnitVector3f(axis.GetX(), axis.GetY(), axis.GetZ()));
  xf.AddTranslation((mPointB + mPointA) * 0.5f);
  return COBBox(xf, CVector3f(mRadius, mRadius, length * 0.5f));
}

// Name is a guess: some direction that isn't dir, for a point right on the axis.
static inline CVector3f GetOtherDirection(const CVector3f& dir) {
  CVector3f other(dir.GetX(), dir.GetZ(), -dir.GetY());
  if (close_enough(other, dir, 1e-4f)) {
    other = CVector3f(dir.GetY(), -dir.GetX(), dir.GetZ());
  }
  return other;
}

CVector3f CCapsule::ClampToSurface(const CVector3f& point) const {
  const CVector3f axis = mPointB - mPointA;
  if (!axis.IsNormalizable()) {
    const CVector3f offset = point - mPointA;
    if (offset.IsNormalizable()) {
      return mPointA + offset.AsNormalized() * mRadius;
    }
    return mPointA + CVector3f::skUpVector * mRadius;
  }

  const CVector3f fromA = point - mPointA;
  if (CVector3f::Dot(fromA, axis) < 0.f) {
    // At the end itself the game goes along the axis into the capsule, not out of it.
    return mPointA + (fromA.IsNormalizable() ? fromA : axis).AsNormalized() * mRadius;
  }
  const CVector3f fromB = point - mPointB;
  if (CVector3f::Dot(axis, fromB) > 0.f) {
    if (fromB.IsNormalizable()) {
      return mPointB + fromB.AsNormalized() * mRadius;
    }
    return mPointA - axis.AsNormalized() * mRadius;
  }

  const CVector3f dir = axis.AsNormalized();
  CVector3f side = CVector3f::Cross(fromA, dir);
  if (side.IsNormalizable()) {
    const float distance = side.NormalizeWithMagnitude();
    return point + CVector3f::Cross(dir, side) * (mRadius - distance);
  }
  return point + GetOtherDirection(dir) * mRadius;
}

CUnitVector3f CCapsule::GetSurfaceNormal(const CVector3f& point) const {
  const CVector3f axis = mPointB - mPointA;
  if (!axis.IsNormalizable()) {
    const CVector3f offset = point - mPointA;
    if (offset.IsNormalizable()) {
      return CUnitVector3f(offset);
    }
    const CVector3f& up = CVector3f::skUpVector;
    return CUnitVector3f(up.GetX(), up.GetY(), up.GetZ());
  }

  const CVector3f fromA = point - mPointA;
  if (CVector3f::Dot(fromA, axis) < 0.f) {
    if (fromA.IsNormalizable()) {
      return CUnitVector3f(fromA.AsNormalized());
    }
    return CUnitVector3f(axis);
  }
  const CVector3f fromB = point - mPointB;
  if (CVector3f::Dot(axis, fromB) > 0.f) {
    if (fromB.IsNormalizable()) {
      return CUnitVector3f(fromB.AsNormalized());
    }
    return CUnitVector3f(axis);
  }

  const CVector3f dir = axis.AsNormalized();
  CVector3f side = CVector3f::Cross(fromA, dir);
  CVector3f normal;
  if (side.IsNormalizable()) {
    side.Normalize();
    normal = CVector3f::Cross(dir, side);
  } else {
    normal = GetOtherDirection(dir);
  }
  return CUnitVector3f(normal.GetX(), normal.GetY(), normal.GetZ());
}

bool CCapsule::PointInside(const CVector3f& point) const {
  const CVector3f axis = mPointB - mPointA;
  const CVector3f fromA = point - mPointA;
  const float radiusSquared = mRadius * mRadius;
  const float distanceSquared = fromA.MagSquared();
  if (!axis.IsNormalizable() || CVector3f::Dot(-axis, fromA) > 0.f) {
    return distanceSquared < radiusSquared;
  }
  const CVector3f fromB = point - mPointB;
  if (CVector3f::Dot(axis, fromB) > 0.f) {
    return fromB.MagSquared() < radiusSquared;
  }
  return radiusSquared * axis.MagSquared() > CVector3f::Cross(fromA, axis).MagSquared();
}

CVector3f CCapsule::GetCenter() const { return (mPointA + mPointB) * 0.5f; }

static inline float GetSign(float v) { return CMath::FastFSel(v, 1.f, -1.f); }

float CCapsule::ClosestDistanceToPlane(const CPlane& plane) const {
  const float heightA = plane.GetHeight(mPointA);
  const float heightB = plane.GetHeight(mPointB);
  if (__builtin_fabsf(heightB) < mRadius || __builtin_fabsf(heightA) < mRadius ||
      GetSign(heightB) != GetSign(heightA)) {
    return 0.f;
  }
  if (heightA < 0.f) {
    return CMath::FastMax(heightA + mRadius, heightB + mRadius);
  }
  return CMath::FastMin(heightA - mRadius, heightB - mRadius);
}

// Name is a guess: where the circle around an end of the capsule meets the plane, along side.
static inline CVector3f GetPointOnPlane(const CVector3f& end, const CPlane& plane, float height,
                                        const CVector3f& side, float radius) {
  const CVector3f onPlane = end - plane.GetNormal() * height;
  if (__builtin_fabsf(height - radius) < 1e-5f) {
    return onPlane;
  }
  return onPlane + side * FastSqrtF(radius * radius - height * height);
}

CVector3f CCapsule::ClosestPointToPlane(const CPlane& plane) const {
  const CVector3f& normal = plane.GetNormal();
  if (!(ClosestDistanceToPlane(plane) == 0.f)) {
    const float heightA = plane.GetHeight(mPointA);
    const float heightB = plane.GetHeight(mPointB);
    if (!(__builtin_fabsf(heightA) > __builtin_fabsf(heightB))) {
      return mPointA - normal * GetSign(heightA) * mRadius;
    }
    return mPointB - normal * GetSign(heightB) * mRadius;
  }

  const CVector3f axis = mPointB - mPointA;
  if (!axis.IsNormalizable()) {
    CVector3f side(normal.GetY(), -normal.GetX(), normal.GetZ());
    if (close_enough(side, normal, 1e-4f)) {
      side = CVector3f(normal.GetZ(), normal.GetY(), -normal.GetX());
    }
    return GetPointOnPlane(mPointA, plane, plane.GetHeight(mPointA), side, mRadius);
  }

  const CVector3f dir = axis.AsNormalized();
  CVector3f side = CVector3f::Cross(dir, normal);
  if (!side.IsNormalizable()) {
    return mPointB + dir * mRadius;
  }
  side.Normalize();
  const float heightA = plane.GetHeight(mPointA);
  if (__builtin_fabsf(heightA) < mRadius ||
      __builtin_fabsf(__builtin_fabsf(heightA) - mRadius) < 1e-5f) {
    const CVector3f onPlane = GetPointOnPlane(mPointA, plane, heightA, side, mRadius);
    if (CVector3f::Dot(dir, onPlane - mPointA) <= 0.f) {
      return onPlane;
    }
  }
  const float heightB = plane.GetHeight(mPointB);
  if (__builtin_fabsf(heightB) < mRadius ||
      __builtin_fabsf(__builtin_fabsf(heightB) - mRadius) < 1e-5f) {
    const CVector3f onPlane = GetPointOnPlane(mPointB, plane, heightB, side, mRadius);
    if (CVector3f::Dot(-dir, onPlane - mPointB) <= 0.f) {
      return onPlane;
    }
  }
  return mPointA + axis * (heightA / (heightA - heightB)) + side * mRadius;
}
