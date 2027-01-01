#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CStateManager;
class CTransform4f;

// Goes from waypoint to waypoint. The names of the values and fields are guesses.
class CWaypointTargeting {
public:
  enum EEndOfPathBehavior { kEP_Stop, kEP_Restart, kEP_Reverse };
  enum ENotifyWaypointOnArrival { kNW_No, kNW_Yes };
  enum EIgnoreHeightOffsetForArrival { kIH_No, kIH_Yes };

  CWaypointTargeting(float arrivalDistance, EEndOfPathBehavior endOfPath, ENotifyWaypointOnArrival notify);

  void Configure(TUniqueId owner, TUniqueId initialTarget, EIgnoreHeightOffsetForArrival ignoreHeight);
  void Reset();
  void SetTargetToInitialTarget();
  void SetTarget(const TUniqueId& id);
  void ClearTarget();
  CVector3f GetWaypointPosition(const CStateManager& mgr, TUniqueId id) const;
  void UpdateTargetPoint(CStateManager& mgr);
  void CheckForTargetArrival(CStateManager& mgr, const CTransform4f& xf);
  bool PathOver(const CStateManager& mgr) const;
  bool ReverseDirection(CStateManager& mgr); // false when there is no way back

  // The game inlines these; the names are guesses.
  inline const CVector3f& GetTargetPoint() const { return mTargetPoint; }
  inline const TUniqueId& GetTargetId() const { return mTargetId; }
  inline const TUniqueId& GetPreviousTargetId() const { return mPreviousTargetId; }
  inline const TUniqueId& GetInitialTarget() const { return mInitialTargetId; }
  inline bool HasArrived() const { return mHasArrived; }
  inline void ClearArrived() { mHasArrived = false; }
  inline void SetInitialTarget(const TUniqueId& id) { mInitialTargetId = id; }

private:
  enum EDirection { kD_Over = -1, kD_Forward, kD_Backward };

  void SelectNextTarget(CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline void ChangeTarget(TUniqueId id) {
    mPreviousTargetId = mTargetId;
    mTargetId = id;
  }
  inline bool IsPathOver(const CStateManager& mgr) const;
  inline CVector3f FindWaypointPosition(const CStateManager& mgr, TUniqueId id) const;

  CVector3f mTargetPoint;
  TUniqueId mTargetId;
  TUniqueId mPreviousTargetId;
  TUniqueId mInitialTargetId;
  TUniqueId mOwnerId;
  float mArrivalDistanceSquared;
  EDirection mDirection;
  EEndOfPathBehavior mEndOfPathBehavior;
  bool mNotifyOnArrival;
  bool mHasArrived;
  bool mIgnoreHeight;
};
CHECK_SIZEOF(CWaypointTargeting, 0x2c);
