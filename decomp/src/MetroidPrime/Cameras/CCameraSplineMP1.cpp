#include "MetroidPrime/Cameras/CCameraSplineMP1.hpp"

#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

CCameraSplineMP1::CCameraSplineMP1(bool closed) : mLength(0.f), mClosed(closed) {}

CCameraSplineMP1::~CCameraSplineMP1() {}

void CCameraSplineMP1::Initialise(const CEntityMP1& entity, const TConnections& connections, CStateManager& mgr) {
  CalculateKnots(entity, connections, mgr);
  mLength = CalculateSplineLength();
}

void CCameraSplineMP1::CalculateKnots(const CEntityMP1& entity, const TConnections& connections,
                                      CStateManager& mgr) {
  const SConnection* path = nullptr;
  for (auto it = connections.begin(); it != connections.end(); ++it) {
    if (it->mEvent == entity.TranslateScriptStateToEvent(kSS_CameraPath, true) &&
        it->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *it, kSM_Follow, true)) {
      path = &*it;
    }
  }
  if (path == nullptr) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CScriptCameraWaypointMP1* waypoint =
      TCastToPtr< CScriptCameraWaypointMP1 >(logic.ObjectById(logic.GetIdForScript(path->GetTarget())));
  int count = 0;
  mWaypoints.clear();
  mWaypoints.reserve(4);
  while (waypoint != nullptr) {
    if (rstl::find(mWaypoints.begin(), mWaypoints.end(), waypoint->GetUniqueId()) != mWaypoints.end()) {
      break;
    }
    if (mWaypoints.size() == mWaypoints.capacity()) {
      mWaypoints.reserve(ulong(mWaypoints.size()) * 2);
    }
    mWaypoints.push_back(waypoint->GetUniqueId());
    ++count;
    waypoint = TCastToPtr< CScriptCameraWaypointMP1 >(logic.ObjectById(waypoint->NextWaypoint(mgr)));
  }
  ClearKnots(uint(count));
  mWaypoints = rstl::vector< TUniqueId >();
  waypoint = TCastToPtr< CScriptCameraWaypointMP1 >(logic.ObjectById(logic.GetIdForScript(path->GetTarget())));
  while (waypoint != nullptr) {
    if (rstl::find(mWaypoints.begin(), mWaypoints.end(), waypoint->GetUniqueId()) != mWaypoints.end()) {
      return;
    }
    AddKnot(waypoint->GetTransform().GetTranslation(), waypoint->GetTransform().GetColumn(2));
    waypoint = TCastToPtr< CScriptCameraWaypointMP1 >(logic.ObjectById(waypoint->NextWaypoint(mgr)));
  }
}

float CCameraSplineMP1::CalculateSplineLength() {
  mKnotLengths.clear();
  if (mPositions.size() <= 0) {
    return 0.f;
  }
  float length = 0.f;
  const int segments = mPositions.size() - 1;
  if (segments != 0) {
    const float step = 1.f / float(segments);
    CVector3f last = mPositions[0];
    for (int i = 0; i < mPositions.size() - 1; ++i) {
      mKnotLengths.push_back(length);
      for (float t = 0.f; t <= step;) {
        t += step * 0.03125f;
        const CVector3f point = GetInterpolatedSplinePointByTime(step * float(i) + t, 1.f);
        const CVector3f delta = point - last;
        if (delta.IsNormalizable()) {
          length += delta.Magnitude();
          last = point;
        }
      }
    }
  }
  mKnotLengths.push_back(length);
  if (mClosed) {
    const CVector3f delta = mPositions[0] - mPositions[mPositions.size() - 1];
    if (delta.IsNormalizable()) {
      length += delta.Magnitude();
    }
  }
  return length;
}

void CCameraSplineMP1::ClearKnots(uint capacity) {
  mPositions.clear();
  mKnotLengths.clear();
  mDirections.clear();
  if (capacity != 0) {
    mPositions.reserve(capacity);
    mKnotLengths.reserve(capacity);
    mDirections.reserve(capacity);
  }
}

void CCameraSplineMP1::AddKnot(CVector3f position, CVector3f direction) {
  mPositions.push_back(position);
  mDirections.push_back(direction);
}

float CCameraSplineMP1::GetKnotLength(int index) const { return index < mPositions.size() ? mKnotLengths[index] : 0.f; }

CVector3f CCameraSplineMP1::GetKnotPosition(int index) const {
  return index < mPositions.size() ? mPositions[index] : CVector3f(0.f, 0.f, 0.f);
}

void CCameraSplineMP1::SetKnotPosition(int index, CVector3f position) {
  if (index < mPositions.size()) {
    mPositions[index] = position;
  }
}

bool CCameraSplineMP1::FindSplinePoints(int index, rstl::reserved_vector< CVector3f, 4 >& positions,
                                        rstl::reserved_vector< CVector3f, 4 >& directions) const {
  const int count = mPositions.size();
  if (index >= count || index < 0 || count < 4) {
    return false;
  }
  if (index > 0) {
    positions.push_back(mPositions[index - 1]);
    directions.push_back(mDirections[index - 1]);
  } else if (mClosed) {
    positions.push_back(mPositions[count - 1]);
    directions.push_back(mDirections[count - 1]);
  } else {
    positions.push_back(mPositions[0] - (mPositions[1] - mPositions[0]));
    directions.push_back(mDirections[0]);
  }
  positions.push_back(mPositions[index]);
  directions.push_back(mDirections[index]);
  for (int i = index + 1; i <= index + 2; ++i) {
    if (i < count) {
      positions.push_back(mPositions[i]);
      directions.push_back(mDirections[i]);
    } else if (mClosed) {
      positions.push_back(mPositions[i - count]);
      directions.push_back(mDirections[i - count]);
    } else {
      positions.push_back(mPositions[count - 1] - (mPositions[count - 2] - mPositions[count - 1]));
      directions.push_back(mDirections[count - 1]);
    }
  }
  return true;
}

float CCameraSplineMP1::FindClosestSplineEnd(CVector3f position, bool inSight,
                                             const CIncludeExcludeCollisionFilterMP1& filter, CStateManager& mgr) {
  if (mPositions.empty() || mClosed) {
    return 0.f;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f first = mPositions[0];
  const CVector3f last = mPositions[mPositions.size() - 1];
  const CVector3f fromFirst = position - first;
  const CVector3f fromLast = position - last;
  const float firstDistance = fromFirst.Magnitude();
  const float lastDistance = fromLast.Magnitude();
  if (!fromFirst.IsNormalizable()) {
    return 0.f;
  }
  if (!fromLast.IsNormalizable()) {
    return mLength;
  }
  if (inSight) {
    const CRayCastResultMP1 firstHit =
        logic.RayStaticIntersection(first, fromFirst.AsNormalized(), fromFirst.Magnitude(), filter);
    const CRayCastResultMP1 lastHit =
        logic.RayStaticIntersection(last, fromLast.AsNormalized(), fromLast.Magnitude(), filter);
    if (firstHit.IsValid()) {
      return mLength;
    }
    if (firstDistance < lastDistance || lastHit.IsValid()) {
      return 0.f;
    }
    return mLength;
  }
  return firstDistance < lastDistance ? 0.f : mLength;
}

CVector3f CCameraSplineMP1::GetInterpolatedSplinePointByTime(float time, float maxTime) const {
  const int count = mPositions.size();
  if (count > 0) {
    const float step = maxTime / float(count - 1);
    int index = int(time / step);
    if (index >= count) {
      index = count - 1;
    }
    rstl::reserved_vector< CVector3f, 4 > positions;
    rstl::reserved_vector< CVector3f, 4 > directions;
    if (FindSplinePoints(index, positions, directions)) {
      return CMath::GetCatmullRomSplinePoint(positions[0], positions[1], positions[2], positions[3],
                                             (time - step * float(index)) / step);
    }
  }
  return CVector3f(0.f, 0.f, 0.f);
}

float CCameraSplineMP1::ValidateLength(float length) const {
  if (!mClosed) {
    return CMath::Clamp(0.f, length, mLength);
  }
  while (length >= mLength) {
    length -= mLength;
  }
  while (length < 0.f) {
    length += mLength;
  }
  return length;
}

CTransform4f CCameraSplineMP1::GetInterpolatedSplinePointByLength(float length) const {
  const int count = mPositions.size();
  if (count > 0) {
    int index = 0;
    int next = 1;
    for (; next < count; ++next) {
      if (mKnotLengths[next] > length) {
        index = next - 1;
        break;
      }
    }
    if (next == count) {
      index = next - 1;
    }
    if (length < 0.f) {
      index = 0;
    }
    if (length >= mLength) {
      if (mClosed) {
        length -= mLength;
        index = 0;
      } else {
        index = count - 2;
        length = mLength;
      }
    }
    float range;
    if (index == count - 1) {
      range = mLength - mKnotLengths[mClosed ? index : count - 2];
    } else {
      range = mKnotLengths[index + 1] - mKnotLengths[index];
    }
    const float t = CMath::Clamp(0.f, (length - mKnotLengths[index]) / range, 1.f);
    rstl::reserved_vector< CVector3f, 4 > positions;
    rstl::reserved_vector< CVector3f, 4 > directions;
    if (FindSplinePoints(index, positions, directions)) {
      CTransform4f result;
      const float dot = CMath::Clamp(-1.f, CVector3f::Dot(directions[1], directions[2]), 1.f);
      if (!(dot >= 0.99999f)) {
        const CUnitVector3f from(directions[1]);
        const CUnitVector3f to(directions[2]);
        const CQuaternion rotation = CQuaternion::LookAt(from, to, CRelAngle::FromRadians(t * acosf(dot)));
        result = CTransform4f::LookAt(CVector3f::skZeroVector, rotation.Transform(directions[1]),
                                      CVector3f::skUpVector, 1.9073486e-06f);
      } else {
        result = CTransform4f::LookAt(CVector3f::skZeroVector, directions[2], CVector3f::skUpVector, 1.9073486e-06f);
      }
      result.SetTranslation(
          CMath::GetCatmullRomSplinePoint(positions[0], positions[1], positions[2], positions[3], t));
      return result;
    }
  }
  return CTransform4f::skIdentity;
}

float CCameraSplineMP1::FindClosestLengthOnSpline(float length, CVector3f position) const {
  float result = -1.f;
  float closestDelta = 10000.f;
  float closestDistance = 10000.f;
  const int count = mPositions.size();
  const int segments = mClosed ? count : count - 1;
  for (int i = 0; i < segments; ++i) {
    const CVector3f from = mPositions[i];
    const CVector3f to = mClosed && i == count - 1 ? mPositions[0] : mPositions[i + 1];
    const CVector3f along = to - from;
    const CVector3f back = from - to;
    CVector3f forwardDir;
    if (i != 0) {
      forwardDir = (from - mPositions[i - 1]) + along;
    } else {
      const CVector3f before = mClosed ? mPositions[count - 1] : mPositions[0] - (mPositions[1] - mPositions[0]);
      forwardDir = (from - before) + along;
    }
    forwardDir.Normalize();
    CVector3f backwardDir;
    if (i < count - 2) {
      backwardDir = (to - mPositions[i + 2]) + back;
    } else {
      const CVector3f after = mClosed ? (i == segments - 1 ? mPositions[1] : mPositions[0])
                                      : mPositions[i + 1] + (mPositions[i + 1] - mPositions[i]);
      backwardDir = (to - after) + back;
    }
    backwardDir.Normalize();
    const float a = CVector3f::Dot(position - from, forwardDir) / CVector3f::Dot(forwardDir, along.AsNormalized());
    const float b = CVector3f::Dot(position - to, backwardDir) / CVector3f::Dot(backwardDir, back.AsNormalized());
    float t = a / (a + b);
    if (!mClosed) {
      if (i == 0 && t < 0.f) {
        t = 0.f;
      }
      if (i == count - 2 && t > 1.f) {
        t = 1.f;
      }
    }
    if (t >= 0.f && t <= 1.f) {
      const float range = i == count - 1 ? mLength - mKnotLengths[i] : mKnotLengths[i + 1] - mKnotLengths[i];
      const float here = t * range + mKnotLengths[i];
      const CVector3f offset = position - GetInterpolatedSplinePointByLength(here).GetColumn(3);
      const float distance = offset.IsNormalizable() ? offset.Magnitude() : 0.f;
      float delta = __builtin_fabsf(here - length);
      if (mClosed && delta > mLength - delta) {
        delta = mLength - delta;
      }
      if (close_enough(__builtin_fabsf(distance - closestDistance), 0.f, 0.00001f)) {
        if (delta < closestDelta) {
          result = here;
          closestDelta = delta;
        }
      } else if (distance < closestDistance) {
        result = here;
        closestDelta = delta;
        closestDistance = distance;
      }
    }
  }
  return CMath::NeonMax(result, 0.f);
}

void CCameraSplineMP1::Draw(const CStateManager&, int, CColor4f) const {}
