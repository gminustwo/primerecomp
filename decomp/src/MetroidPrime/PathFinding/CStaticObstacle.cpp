#include "MetroidPrime/PathFinding/CStaticObstacle.hpp"

#include "Kyoto/Math/CMath.hpp"

static inline CVector2f operator+(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() + b.GetX(), a.GetY() + b.GetY());
}

CStaticObstacle::CStaticObstacle(const SCAEdge& edge, const CVector2f& position, float radius, float time)
: mStart(edge.mStart.GetX() - position.GetX(), edge.mStart.GetZ() - position.GetY())
, mEnd(edge.mEnd.GetX() - position.GetX(), edge.mEnd.GetZ() - position.GetY())
, x10_(0.f, 0.f)
, x18_(0.f, 0.f)
, mRadius(radius)
, mTime(CMath::FastMax(0.033f, time)) {}

CStaticObstacle::~CStaticObstacle() {}

// The point of the line through the first one that is the closest to the origin. The name is a guess.
static inline CVector2f ClosestToOrigin(const CVector2f& point, const CVector2f& direction) {
  const CVector2f offset(-point.GetX(), -point.GetY());
  const float lengthSquared = direction.MagSquared();
  if (__builtin_fabsf(lengthSquared) == 0.f) {
    return point + CVector2f(0.f, 0.f);
  }
  return point + direction * (CVector2f::Dot(offset, direction) / lengthSquared);
}

bool CStaticObstacle::CalculateEdgeHalfPlane(CPlane2D& plane) const {
  const CVector2f edge(mStart.GetX() - mEnd.GetX(), mStart.GetY() - mEnd.GetY());
  if (!mStart.IsNormalizable() || !mEnd.IsNormalizable() || !edge.IsNormalizable()) {
    return false;
  }
  const CVector2f direction = edge.AsNormalized();
  const CVector2f fromStart(-mStart.GetX(), -mStart.GetY());
  if (CVector2f::Dot(direction, fromStart) > 0.f) {
    const CVector2f normal = fromStart.AsNormalized();
    plane.Set(normal, CVector2f::Dot((mStart + normal * mRadius) / mTime, normal));
    return true;
  }
  const CVector2f opposite(-direction.GetX(), -direction.GetY());
  const CVector2f fromEnd(-mEnd.GetX(), -mEnd.GetY());
  if (CVector2f::Dot(opposite, fromEnd) > 0.f) {
    const CVector2f normal = fromEnd.AsNormalized();
    plane.Set(normal, CVector2f::Dot((mEnd + normal * mRadius) / mTime, normal));
    return true;
  }
  CVector2f normal(-direction.GetY(), direction.GetX());
  if (CVector2f::Dot(normal, fromStart) <= 0.f) {
    normal = CVector2f(direction.GetY(), -direction.GetX());
  }
  const CVector2f closest = mStart.MagSquared() <= mEnd.MagSquared()
                                ? ClosestToOrigin((mStart + normal * mRadius) / mTime, opposite)
                                : ClosestToOrigin((mEnd + normal * mRadius) / mTime, direction);
  plane.Set(normal, CVector2f::Dot(closest, normal));
  return true;
}
