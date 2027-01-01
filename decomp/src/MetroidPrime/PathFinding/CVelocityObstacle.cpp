#include "MetroidPrime/PathFinding/CVelocityObstacle.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "libm.h"

// The names of these two are guesses. The point of the line through the origin that is closest to v.
static inline CVector2f ProjectOnto(const CVector2f& v, const CVector2f& axis) {
  const float magSquared = axis.MagSquared();
  if (__builtin_fabsf(magSquared) == 0.f) {
    return CVector2f(0.f, 0.f);
  }
  return axis * (CVector2f::Dot(axis, v) / magSquared);
}

static inline CVector2f Perpendicular(const CVector2f& v) { return CVector2f(-v.GetY(), v.GetX()); }

CVelocityObstacle::CVelocityObstacle(const CVector2f& position, float radius, float time)
: mPosition(position), mRadius(CMath::FastMax(0.001f, radius)), mTime(CMath::FastMax(0.033f, time)) {}

CVelocityObstacle::~CVelocityObstacle() {}

rstl::optional_object< CVelocityObstacle::SEdgePoint >
CVelocityObstacle::CalculateClosestEdgePoint(const CVector2f& velocity) const {
  CVector2f first(0.f, 0.f);
  CVector2f second(0.f, 0.f);
  switch (CalculateTangentPoints(first, second)) {
  case 1:
    return CalculateClosestEdgePointWithSingleTangent(velocity, first);
  case 2:
    return CalculateClosestEdgePointWithDoubleTangent(velocity, first, second);
  default:
    return rstl::optional_object< SEdgePoint >();
  }
}

int CVelocityObstacle::CalculateTangentPoints(CVector2f& first, CVector2f& second) const {
  if (IsOverlapping()) {
    if (!mPosition.IsNormalizable()) {
      second = CVector2f(0.f, 0.f);
      first = CVector2f(0.f, 0.f);
      return 0;
    }
    const float distance = mPosition.Magnitude();
    const CVector2f away = CVector2f(-mPosition.GetX(), -mPosition.GetY()) * FastReciprocalF(distance);
    second = away * (mRadius - distance);
    first = second;
    return 1;
  }
  const CVector2f center = GetDiscPosition();
  const float radius = GetDiscRadius();
  if (__builtin_fabsf(radius) < 1e-5f) {
    second = center;
    first = center;
    return 1;
  }
  const float angle = float(asin(double(radius * FastReciprocalF(center.Magnitude()))));
  {
    const float c = cosf(angle);
    const float s = sinf(angle);
    first = ProjectOnto(center, CVector2f(c * center.GetX() + s * center.GetY(), c * center.GetY() - s * center.GetX()));
  }
  {
    const float c = cosf(angle);
    const float s = sinf(angle);
    second = ProjectOnto(center, CVector2f(c * center.GetX() - s * center.GetY(), s * center.GetX() + c * center.GetY()));
  }
  return 2;
}

CVelocityObstacle::SEdgePoint
CVelocityObstacle::CalculateClosestEdgePointWithSingleTangent(const CVector2f& velocity,
                                                              const CVector2f& tangentPoint) const {
  const CVector2f along = ProjectOnto(velocity, Perpendicular(mPosition));
  const CVector2f point(along.GetX() + tangentPoint.GetX(), along.GetY() + tangentPoint.GetY());
  const CVector2f direction = mPosition.AsNormalized();
  return {point, CVector2f(-direction.GetX(), -direction.GetY())};
}

CVelocityObstacle::SEdgePoint
CVelocityObstacle::CalculateClosestEdgePointWithDoubleTangent(const CVector2f& velocity, const CVector2f& first,
                                                              const CVector2f& second) const {
  const CVector2f center = GetDiscPosition();
  const float side = mPosition.GetX() * velocity.GetY() - mPosition.GetY() * velocity.GetX();
  const CVector2f& tangent = side < 0.f ? first : second;
  if (CVector2f::Dot(tangent, CVector2f(velocity.GetX() - tangent.GetX(), velocity.GetY() - tangent.GetY())) >= 0.f) {
    const CVector2f point = ProjectOnto(velocity, tangent);
    return {point, CVector2f(tangent.GetX() - center.GetX(), tangent.GetY() - center.GetY()).AsNormalized()};
  }
  const CVector2f offset(velocity.GetX() - center.GetX(), velocity.GetY() - center.GetY());
  CVector2f normal;
  if (offset.IsNormalizable()) {
    normal = offset.AsNormalized();
  } else {
    const CVector2f direction = mPosition.AsNormalized();
    normal = CVector2f(-direction.GetX(), -direction.GetY());
  }
  const CVector2f out = normal * GetDiscRadius();
  return {CVector2f(out.GetX() + center.GetX(), out.GetY() + center.GetY()), normal};
}

CVector2f CVelocityObstacle::GetDiscPosition() const { return mPosition * FastReciprocalF(mTime); }

float CVelocityObstacle::GetDiscRadius() const { return mRadius * FastReciprocalF(mTime); }

bool CVelocityObstacle::IsOverlapping() const {
  const float radius = mRadius + 1e-5f;
  return mPosition.MagSquared() < radius * radius;
}
