#include "MetroidPrime/CGameSplineTimeData.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "rstl/algorithm.hpp"

static const float skNearlyZero = 1.1920929e-07f;
static const float skLongest = 3.4028235e+38f;

CSplineWaypointTimeData::CSplineWaypointTimeData(TUniqueId waypoint,
                                                 const rstl::reserved_vector< float, 8 >& forwardTimes,
                                                 const rstl::reserved_vector< float, 8 >& backwardTimes)
: mWaypoint(waypoint), mForwardTimes(forwardTimes), mBackwardTimes(backwardTimes) {}

CSplineWaypointTimeData::~CSplineWaypointTimeData() {}

bool CSplineWaypointTimeData::CheckTime(float from, float to, bool reachedEnd, bool wrappedForward,
                                        bool wrappedBackward, bool forward, float duration) const {
  const float low = CMath::FastMin(from, to);
  const float high = CMath::FastMax(from, to);
  const rstl::reserved_vector< float, 8 >& times = forward ? mForwardTimes : mBackwardTimes;
  if (wrappedForward) {
    for (int i = 0; i < times.size(); ++i) {
      const float time = times[i];
      if (time > high || time <= low) {
        return true;
      }
    }
  } else if (wrappedBackward) {
    for (int i = 0; i < times.size(); ++i) {
      const float time = times[i];
      if (time < high || time >= duration - low) {
        return true;
      }
    }
  } else if (!reachedEnd) {
    for (int i = 0; i < times.size(); ++i) {
      const float time = times[i];
      if (forward ? time <= to && time > from : time >= to && time < from) {
        return true;
      }
    }
  } else if (to > 0.f && to < duration) {
    // It turned around on the way.
    for (int i = 0; i < times.size(); ++i) {
      const float time = times[i];
      if ((time <= to && time < from && forward) || (time >= to && time > from && !forward)) {
        return true;
      }
    }
  } else {
    for (int i = 0; i < times.size(); ++i) {
      const float time = times[i];
      if ((time <= to && time > from && forward) || (time >= to && time < from && !forward)) {
        return true;
      }
    }
  }
  return false;
}

float CSplineWaypointTimeData::FindNextTime(float time, bool forward) const {
  const rstl::reserved_vector< float, 8 >& times = forward ? mForwardTimes : mBackwardTimes;
  for (int i = 0; i < times.size(); ++i) {
    if (forward ? times[i] >= time : times[i] < time) {
      return times[i];
    }
  }
  return -1.f;
}

float CSplineWaypointTimeData::FindLowestTime() const {
  const float forward = mForwardTimes.empty() ? -1.f : mForwardTimes[0];
  if (mBackwardTimes.empty()) {
    return forward;
  }
  return forward > mBackwardTimes[0] ? mBackwardTimes[0] : forward;
}

CGameSplineTimeData::CGameSplineTimeData(TUniqueId owner)
: mTime(0.f)
, mDuration(0.f)
, mLooping(false)
, mReversesAtEnd(false)
, mOwner(owner)
, mOnArrived(TFunctorR< void, CStateManager&, TUniqueId >()) {}

CGameSplineTimeData::~CGameSplineTimeData() {}

float CGameSplineTimeData::FindNextWaypointTime(float time, TUniqueId& waypoint, bool forward) const {
  waypoint = kInvalidUniqueId;
  float best = forward ? skLongest : -1.f;
  bool found = false;
  for (int i = 0; i < mWaypoints.size(); ++i) {
    const float next = mWaypoints[i].FindNextTime(time, forward);
    if (next >= 0.f && ((forward && next < best) || (!forward && next > best))) {
      waypoint = mWaypoints[i].GetWaypoint();
      best = next;
      found = true;
    }
  }
  return found ? best : time;
}

float CGameSplineTimeData::FindWaypointTime(TUniqueId waypoint) const {
  for (int i = 0; i < mWaypoints.size(); ++i) {
    if (mWaypoints[i].GetWaypoint() == waypoint) {
      return mWaypoints[i].FindLowestTime();
    }
  }
  return -1.f;
}

void CGameSplineTimeData::Reset(float time) { mTime = time; }

void CGameSplineTimeData::ResetAtWaypoint(CStateManager& mgr, float time, TUniqueId waypoint) {
  mTime = time;
  if (CWaypointGOC* const component = CWaypointGOC::CastToPtr(mgr.ObjectManager().ComponentById(waypoint))) {
    component->NotifyArrived(mgr, mOwner);
  }
}

void CGameSplineTimeData::Update(float time, bool reachedEnd, bool movingForward, const CMayaSpline& control,
                                 CStateManager& mgr) {
  const float now = CMath::FastMin(time, mDuration);
  bool wrappedForward = false;
  bool wrappedBackward = false;
  bool forward = movingForward;
  if (reachedEnd) {
    if (mLooping && !mReversesAtEnd) {
      if (movingForward) {
        wrappedForward = now < mTime;
      } else {
        wrappedBackward = mTime < now;
      }
    }
    forward = mReversesAtEnd != movingForward;
  }
  const bool wrapped = wrappedForward || wrappedBackward;
  // When it loops, the last one is the first again.
  const int count = mWaypoints.size() - (wrapped && mLooping ? 1 : 0);
  for (int i = 0; i < count; ++i) {
    if (!mWaypoints[i].CheckTime(mTime, now, reachedEnd, wrappedForward, wrappedBackward, forward, mDuration)) {
      continue;
    }
    if (wrapped) {
      // It doesn't come by when it stands still there.
      const bool flat = movingForward ? control.IsSegmentFlat(control.GetKnots().size() - 2) : control.IsSegmentFlat(0);
      if (flat && __builtin_fabsf(control.EvaluateAt(mTime, nullptr) - control.EvaluateAt(now, nullptr)) < 0.00001f) {
        continue;
      }
    }
    if (CWaypointGOC* const waypoint = CWaypointGOC::CastToPtr(mgr.ObjectManager().ComponentById(mWaypoints[i].GetWaypoint()))) {
      waypoint->NotifyArrived(mgr, mOwner);
      if (mOnArrived) {
        mOnArrived(mgr, mWaypoints[i].GetWaypoint());
      }
    }
  }
  mTime = now;
}

void CGameSplineTimeData::CalculateWaypointData(const rstl::vector< TUniqueId >& waypoints, const CMotionSpline& path,
                                                const CMayaSpline& control, bool looping, bool reversesAtEnd,
                                                CStateManager& mgr) {
  if (waypoints.empty()) {
    return;
  }
  mWaypoints.clear();
  mWaypoints.reserve(path.GetKnotCount() + 1);
  rstl::vector< TUniqueId > done;
  done.reserve(path.GetKnotCount() + 1);
  mLooping = looping;
  mReversesAtEnd = reversesAtEnd;
  mDuration = control.GetDuration();
  TUniqueId id = waypoints[0];
  const CWaypointGOC* waypoint = CWaypointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
  const float end = looping ? 0.f : 1.f;
  int index = 0;
  int count = 0;
  while (waypoint != nullptr) {
    float where = end;
    if (count < int(path.GetKnotCount())) {
      where = path.GetKnotLength(count) / path.GetLength();
    }
    rstl::reserved_vector< float, 8 > times;
    control.FindSolutions(where, times);
    if (index == 0) {
      times.push_back(0.f);
    }
    if (looping && times.size() > 1 && __builtin_fabsf(times[0]) < 0.02f &&
        __builtin_fabsf(times[times.size() - 1] -
                        mDuration * (path.GetKnotLength(path.GetKnotCount() - 1) / path.GetLength())) < 0.02f) {
      times.pop_back(); // the end is the beginning
    }
    const rstl::reserved_vector< float, 8 > forward = control.FindForwardSolutions(times);
    const rstl::reserved_vector< float, 8 > backward = control.FindBackwardSolutions(times);
    mWaypoints.push_back(CSplineWaypointTimeData(id, forward, backward));
    done.push_back(id);
    ++count;
    if (count == mWaypoints.capacity()) {
      break;
    }
    ++index;
    if (index < waypoints.size()) {
      id = waypoints[index];
      waypoint = CWaypointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
      if (rstl::find(done.begin(), done.end(), id) != done.end()) {
        break;
      }
    } else {
      if (!looping) {
        break;
      }
      id = waypoints[0];
      waypoint = CWaypointGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
      index = 0;
    }
  }
}

CMatrix3f CGameSplineTimeData::GetOrientationBetweenWaypoints(const CStateManager& mgr) const {
  return GetOrientationBetweenWaypointsAtTime(mgr, mTime);
}

CMatrix3f CGameSplineTimeData::GetOrientationBetweenWaypointsAtTime(const CStateManager& mgr, float time) const {
  TUniqueId previousId;
  TUniqueId nextId;
  const float previousTime = FindNextWaypointTime(time + skNearlyZero, previousId, false);
  float nextTime = FindNextWaypointTime(time, nextId, true);
  if (nextId == kInvalidUniqueId && mLooping) {
    FindNextWaypointTime(skNearlyZero, nextId, false);
    nextTime = mDuration;
  }
  const CWaypointGOC* waypoint = CWaypointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(previousId));
  const CWaypointGOC* const next = CWaypointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(nextId));
  CMatrix3f result(1.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 1.f);
  if (waypoint != nullptr) {
    result = waypoint->GetTransform(mgr.GetObjectManager()).BuildMatrix3f();
    const float span = nextTime - previousTime;
    if ((span < 0.f || span > 0.f) && next != nullptr) {
      const CQuaternion from = CQuaternion::FromMatrix(waypoint->GetTransform(mgr.GetObjectManager()));
      const CQuaternion to = CQuaternion::FromMatrix(next->GetTransform(mgr.GetObjectManager()));
      const float t = __builtin_fabsf(time - previousTime) * FastReciprocalF(__builtin_fabsf(span));
      result = CQuaternion::LerpLocal(from, to, t).BuildTransform();
      return result;
    }
  } else if (next != nullptr) {
    waypoint = next;
  } else {
    return result;
  }
  result = waypoint->GetTransform(mgr.GetObjectManager()).BuildMatrix3f();
  return result;
}
