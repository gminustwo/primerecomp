#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

bool CPathFindSearch::SegmentOver(const CVector3f& pos) const {
  if (mWayPoints.size() < 2 || mCurWayPoint >= mWayPoints.size() - 1) {
    return false;
  }
  const CVector3f end = mWayPoints[mCurWayPoint + 1].GetPointWR();
  const CVector3f segment = end - mWayPoints[mCurWayPoint].GetPointWR();
  return CVector3f::Dot(segment, pos - mWayPoints[mCurWayPoint + 1].GetPointWR()) >= 0.f;
}

void CPathFindSearch::GetSplineTangent(CVector3f& tangent, const CVector3f& pos) const {
  tangent = (mWayPoints[mCurWayPoint].GetPointWR() - pos).AsNormalizedOrZero();
}

void CPathFindSearch::GetSplinePoint(CVector3f& point, const CVector3f& pos, int waypoint) const {
  if (mWayPoints.size() < 2 || waypoint >= mWayPoints.size() - 1) {
    return;
  }
  const CVector3f start = mWayPoints[waypoint].GetPointWR();
  const CVector3f end = mWayPoints[waypoint + 1].GetPointWR();
  const CVector3f delta = end - start;
  if (delta.IsNormalizable()) {
    const float t = CMath::Clamp(0.f, CVector3f::Dot(pos - start, delta) / delta.MagSquared(), 1.f);
    point = end * t + start * (1.f - t);
  } else {
    point = mWayPoints[waypoint].GetPointWR();
  }
}

void CPathFindSearch::GetSplinePoint(CVector3f& point, const CVector3f& pos) const {
  GetSplinePoint(point, pos, mCurWayPoint);
}

void CPathFindSearch::GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, int waypoint,
                                                  float lookahead) const {
  if (mWayPoints.size() < 2 || waypoint >= mWayPoints.size() - 1) {
    return;
  }
  const CVector3f end = mWayPoints[waypoint + 1].GetPointWR();
  CVector3f delta = end - mWayPoints[waypoint].GetPointWR();
  if (!delta.IsNormalizable()) {
    point = mWayPoints[waypoint + 1].GetPointWR();
    return;
  }
  const float length = delta.Magnitude();
  delta *= 1.f / length;
  const float along = CVector3f::Dot(pos - mWayPoints[waypoint].GetPointWR(), delta);
  if (along + lookahead <= length) {
    GetSplinePoint(point, pos + delta * lookahead, waypoint);
    return;
  }
  lookahead -= length - along;
  if (waypoint < mWayPoints.size() - 2) {
    GetSplinePointWithLookahead(point, mWayPoints[waypoint + 1].GetPointWR(), waypoint + 1, lookahead);
  } else {
    point = mWayPoints[waypoint + 1].GetPointWR() + delta * lookahead;
  }
}

void CPathFindSearch::GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, float lookahead) const {
  GetSplinePointWithLookahead(point, pos, mCurWayPoint, lookahead);
}

// Back to the way, the more the farther away it is.
void CPathFindSearch::GetPathHeading(CVector3f& heading, const CVector3f& pos) const {
  if (mWayPoints.size() < 2 || mCurWayPoint >= mWayPoints.size() - 1) {
    return;
  }
  const CVector3f end = mWayPoints[mCurWayPoint + 1].GetPointWR();
  const CVector3f direction = (end - mWayPoints[mCurWayPoint].GetPointWR()).AsNormalized();
  const CVector3f delta = pos - mWayPoints[mCurWayPoint].GetPointWR();
  const CVector3f offset = delta - direction * CVector3f::Dot(direction, delta);
  const float distance = offset.Magnitude();
  heading = direction - offset * (CMath::FastMax(0.f, distance - 1.f) * 0.5f) / distance;
}

float CPathFindSearch::DistanceToGoal(const CVector3f& pos) const {
  float distance = 0.f;
  if (mCurWayPoint < mWayPoints.size() - 1) {
    distance += (mWayPoints[mCurWayPoint + 1].GetPointWR() - pos).Magnitude();
    for (int i = mCurWayPoint + 1; i < mWayPoints.size() - 1; ++i) {
      const CVector3f next = mWayPoints[i + 1].GetPointWR();
      distance += (next - mWayPoints[i].GetPointWR()).Magnitude();
    }
  }
  return distance;
}
