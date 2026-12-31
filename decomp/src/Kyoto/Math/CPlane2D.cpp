#include "Kyoto/Math/CPlane2D.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"

CPlane2D::CPlane2D(const CVector2f& normal, float constant)
: mNormal(normal.AsNormalizedOrZero()), mConstant(constant) {}

// The constant comes from the normal as it was passed in, before it is normalized.
CPlane2D::CPlane2D(const CVector2f& normal, const CVector2f& point)
: mNormal(normal.AsNormalizedOrZero()), mConstant(CVector2f::Dot(normal, point)) {}

float CPlane2D::GetHeight(const CVector2f& point) const {
  return CVector2f::Dot(mNormal, point) - mConstant;
}

CVector2f CPlane2D::GetClosestPoint(const CVector2f& point) const {
  const CVector2f offset = GetHeight(point) * mNormal;
  return CVector2f(point.GetX() - offset.GetX(), point.GetY() - offset.GetY());
}

bool CPlane2D::CalculatePlaneToPlaneIntersection(const CPlane2D& a, const CPlane2D& b,
                                                 CVector2f& point) {
  const CVector2f& n = a.mNormal;
  const CVector2f& m = b.mNormal;
  if (__builtin_fabsf(n.GetX() * m.GetY() - n.GetY() * m.GetX()) < 1e-5f) {
    return false;
  }
  const float dot = CVector2f::Dot(n, m);
  const float squared = dot * dot;
  const float lengths = n.MagSquared() * m.MagSquared();
  if (__builtin_fabsf(squared - lengths) < 1e-5f) {
    return false;
  }
  const float det = squared - lengths;
  const float scaleA = (dot * b.mConstant - m.MagSquared() * a.mConstant) / det;
  const float scaleB = (dot * a.mConstant - n.MagSquared() * b.mConstant) / det;
  const CVector2f alongA = n * scaleA;
  const CVector2f alongB = m * scaleB;
  point = CVector2f(alongA.GetX() + alongB.GetX(), alongA.GetY() + alongB.GetY());
  return true;
}

int CPlane2D::CalculatePlaneToCircleIntersection(const CPlane2D& plane, const CVector2f& center,
                                                 float radius, CVector2f& first,
                                                 CVector2f& second) {
  const CVector2f closest = plane.GetClosestPoint(center);
  const CVector2f offset(closest.GetX() - center.GetX(), closest.GetY() - center.GetY());
  const float distanceSquared = offset.MagSquared();
  const float radiusSquared = radius * radius;
  if (__builtin_fabsf(distanceSquared - radiusSquared) < 1e-5f) {
    first = closest;
    second = closest;
    return 1;
  }
  if (distanceSquared < radiusSquared) {
    const float half = CMath::SqrtF(radiusSquared - distanceSquared);
    const CVector2f dir(-plane.mNormal.GetY(), plane.mNormal.GetX());
    const CVector2f forward = dir * half;
    first = CVector2f(closest.GetX() + forward.GetX(), closest.GetY() + forward.GetY());
    const CVector2f back = dir * half;
    second = CVector2f(closest.GetX() - back.GetX(), closest.GetY() - back.GetY());
    return 2;
  }
  return 0;
}

bool close_enough(const CPlane2D& a, const CPlane2D& b, float epsilon) {
  return close_enough(a.GetNormal(), b.GetNormal(), epsilon) &&
         __builtin_fabsf(a.GetConstant() - b.GetConstant()) < epsilon;
}
