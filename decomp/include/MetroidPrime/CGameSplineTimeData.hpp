#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMayaSpline;
class CMotionSpline;
class CStateManager;
class ISplineMotionContext;

// When a motion along a path gets to one of the waypoints: it can come by several times. The names of the parameters and
// fields are guesses.
class CSplineWaypointTimeData {
public:
  CSplineWaypointTimeData(TUniqueId waypoint, const rstl::reserved_vector< float, 8 >& forwardTimes,
                          const rstl::reserved_vector< float, 8 >& backwardTimes);
  ~CSplineWaypointTimeData();

  // Whether it comes by between the two times. Wrapped: it went on at the other end meanwhile.
  bool CheckTime(float from, float to, bool reachedEnd, bool wrappedForward, bool wrappedBackward, bool forward,
                 float duration) const;
  float FindNextTime(float time, bool forward) const; // -1 for none, as here:
  float FindLowestTime() const;

  inline TUniqueId GetWaypoint() const { return mWaypoint; }

private:
  TUniqueId mWaypoint;
  rstl::reserved_vector< float, 8 > mForwardTimes;
  rstl::reserved_vector< float, 8 > mBackwardTimes; // the latest first
};
CHECK_SIZEOF(CSplineWaypointTimeData, 0x4c);

// When a motion along a path gets to each of the waypoints.
class CGameSplineTimeData {
public:
  CGameSplineTimeData(TUniqueId owner);
  ~CGameSplineTimeData();

  void CalculateWaypointData(const rstl::vector< TUniqueId >& waypoints, const CMotionSpline& path,
                             const CMayaSpline& control, bool looping, bool reversesAtEnd, CStateManager& mgr);
  void Update(float time, bool reachedEnd, bool movingForward, const CMayaSpline& control, CStateManager& mgr);
  void Reset(float time);
  void ResetAtWaypoint(CStateManager& mgr, float time, TUniqueId waypoint);
  float FindNextWaypointTime(float time, TUniqueId& waypoint, bool forward) const;
  float FindWaypointTime(TUniqueId waypoint) const;
  CMatrix3f GetOrientationBetweenWaypoints(const CStateManager& mgr) const;
  CMatrix3f GetOrientationBetweenWaypointsAtTime(const CStateManager& mgr, float time) const;

private:
  rstl::vector< CSplineWaypointTimeData > mWaypoints;
  float mTime;
  float mDuration;
  bool mLooping;
  bool mReversesAtEnd;
  TUniqueId mOwner;
  TFunctorR< void, CStateManager&, TUniqueId > mOnArrived; // nothing here sets it
};
CHECK_SIZEOF(CGameSplineTimeData, 0x40);

// Makes one once there is a path that takes time.
class CGameSplineTimeDataManager {
public:
  CGameSplineTimeDataManager();
  ~CGameSplineTimeDataManager();

  void Rebuild(CStateManager& mgr, const ISplineMotionContext& context, const CMayaSpline& control);
  void OnUpdate(CStateManager& mgr, const ISplineMotionContext& context, const CMayaSpline& control);
  CGameSplineTimeData* GameSplineTimeData();

private:
  rstl::single_ptr< CGameSplineTimeData > mTimeData;
};
CHECK_SIZEOF(CGameSplineTimeDataManager, 0x8);
