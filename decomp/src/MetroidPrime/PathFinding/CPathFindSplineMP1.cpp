#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "rstl/algorithm.hpp"

bool CPathFindSearchMP1::SegmentOver(const CVector3f& pos) const {
  bool over = true;
  const int count = mWaypoints.size();
  if (count > 1 && mCurWaypoint < count - 1) {
    const int nextIndex = rstl::min_val(mCurWaypoint + 2, count - 1);
    const CVector3f& a = mWaypoints[mCurWaypoint];
    const CVector3f& c = mWaypoints[nextIndex];
    const CVector3f& b = mWaypoints[mCurWaypoint + 1];
    over = CVector3f::Dot(c - a, pos - b) >= 0.f;
  }
  return over;
}

void CPathFindSearchMP1::GetSplineTangent(CVector3f& tangent, const CVector3f& pos) const {
  const int count = mWaypoints.size();
  if (count > 1 && mCurWaypoint < count - 1) {
    const CVector3f a = mCurWaypoint == 0 ? 2.f * mWaypoints[0] - mWaypoints[1] : mWaypoints[mCurWaypoint - 1];
    const CVector3f& b = mWaypoints[mCurWaypoint];
    const CVector3f& c = mWaypoints[mCurWaypoint + 1];
    const CVector3f d = mCurWaypoint + 2 >= count ? 2.f * mWaypoints[count - 1] - mWaypoints[count - 2]
                                                  : mWaypoints[mCurWaypoint + 2];
    const CVector3f delta = c - b;
    if (delta.IsNormalizable()) {
      const float t = CVector3f::Dot(pos - b, delta) / delta.MagSquared();
      tangent = CMath::GetCatmullRomSplineTangent(a, b, c, d, t);
    } else {
      tangent = CVector3f::skZeroVector;
    }
  }
}

void CPathFindSearchMP1::GetSplinePoint(CVector3f& point, const CVector3f& pos, int waypoint) const {
  const int count = mWaypoints.size();
  if (count > 1 && waypoint < count - 1) {
    const CVector3f a = waypoint == 0 ? 2.f * mWaypoints[0] - mWaypoints[1] : mWaypoints[waypoint - 1];
    const CVector3f& b = mWaypoints[waypoint];
    const CVector3f& c = mWaypoints[waypoint + 1];
    const CVector3f d =
        waypoint + 2 >= count ? 2.f * mWaypoints[count - 1] - mWaypoints[count - 2] : mWaypoints[waypoint + 2];
    const CVector3f delta = c - b;
    if (delta.IsNormalizable()) {
      const float t = CVector3f::Dot(pos - b, delta) / delta.MagSquared();
      point = CMath::GetCatmullRomSplinePoint(a, b, c, d, t);
    } else {
      point = mWaypoints[waypoint];
    }
  }
}

void CPathFindSearchMP1::GetSplinePoint(CVector3f& point, const CVector3f& pos) const {
  GetSplinePoint(point, pos, mCurWaypoint);
}

void CPathFindSearchMP1::GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, int waypoint,
                                                     float lookahead) const {
  const int count = mWaypoints.size();
  if (count > 1 && waypoint < count - 1) {
    const CVector3f& a = mWaypoints[waypoint];
    const CVector3f& b = mWaypoints[waypoint + 1];
    CVector3f delta = b - a;
    if (delta.IsNormalizable()) {
      const float distance = delta.Magnitude();
      delta *= 1.f / distance;
      const float projected = CVector3f::Dot(pos - a, delta);
      if (projected + lookahead <= distance) {
        GetSplinePoint(point, pos + delta * lookahead, waypoint);
      } else {
        lookahead -= distance - projected;
        if (waypoint < count - 2) {
          GetSplinePointWithLookahead(point, b, waypoint + 1, lookahead);
        } else {
          point = b + delta * lookahead;
        }
      }
    } else {
      point = b;
    }
  }
}

void CPathFindSearchMP1::GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, float lookahead) const {
  GetSplinePointWithLookahead(point, pos, mCurWaypoint, lookahead);
}

// Back to the path, the more the farther away it is.
void CPathFindSearchMP1::GetPathHeading(CVector3f& heading, const CVector3f& pos) const {
  const int count = mWaypoints.size();
  if (count > 1 && mCurWaypoint < count - 1) {
    const CVector3f direction = (mWaypoints[mCurWaypoint + 1] - mWaypoints[mCurWaypoint]).AsNormalized();
    const CVector3f delta = pos - mWaypoints[mCurWaypoint];
    const CVector3f offset = delta - direction * CVector3f::Dot(direction, delta);
    const float distance = offset.Magnitude();
    heading = direction - offset * (CMath::FastMax(0.f, distance - 1.f) * 0.5f) / distance;
  }
}

float CPathFindSearchMP1::DistanceToGoal(const CVector3f& pos) const {
  float distance = 0.f;
  const int count = mWaypoints.size();
  if (mCurWaypoint < count - 1) {
    distance += (mWaypoints[mCurWaypoint + 1] - pos).Magnitude();
    for (int i = mCurWaypoint + 1; i < count - 1; ++i) {
      distance += (mWaypoints[i + 1] - mWaypoints[i]).Magnitude();
    }
  }
  return distance;
}
