#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/PathFinding/CPathMeshAvoidance.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPathFindGOC;
class CPathPoint;
class CStateManager;
enum EFSMStateMsg : int;

// Moves a creature along the way that a CPathFindSearch found: works out where it should go and look, for others to do.
class CPathFindNavigation {
public:
  enum ELocomotionMode { kLM_Forward, kLM_Directional }; // the values' names are guesses: ahead, or facing something else
  typedef TFunctorR< void, CStateManager&, const CVector3f& > TJumpCallback; // the names are guesses
  typedef TFunctorR< void, CStateManager&, const CPathPoint& > TClearObstructionCallback;
  typedef TFunctorR< rstl::optional_object< CVector3f >, CStateManager& > TFindLandTarget;

  static const CRelAngle skDefaultTurnThreshold;
  static const CRelAngle skDefaultJumpTurnThreshold;
  static const CRelAngle skDefaultFaceObstructionTurnThreshold;
  static const CRelAngle skDefaultArrivalFacingThreshold;
  static const CRelAngle skDefaultTurnSpeed; // in a second

  CPathFindNavigation();

  void PathFind(CStateManager& mgr, EFSMStateMsg msg, float dt, CPathFindGOC& pathFind);
  void SetDestination(const CVector3f& position);
  void CleanUpAreaReferences(CPathFindGOC& pathFind);
  void ShutDown(CPathFindGOC& pathFind);
  bool IsChangingAreas(const CStateManager& mgr, const CPathFindGOC& pathFind) const;
  void SetLandTargetPosition(const rstl::optional_object< CVector3f >& position);
  EPathSearchResult TryPathFind(CStateManager& mgr, CPathFindGOC& pathFind);
  void ConnectNotifyNavigationJump(const TJumpCallback& callback);
  void ConnectNotifyNavigationClearObstruction(const TClearObstructionCallback& callback);

  // The game inlines these; the names are guesses.
  inline const CVector3f& GetPathTarget() const { return mPathTarget; }
  inline const CVector3f& GetDestination() const { return mDestination; }
  inline const CVector3f& GetMoveDirection() const { return mMoveDirection; }
  inline const CVector3f& GetFaceDirection() const { return mFaceDirection; }
  inline int GetMovementContext() const { return mMovementContext; }
  inline float GetMoveSpeedLimit() const { return mMoveSpeedLimit; }
  inline bool IsWaiting() const { return mIsWaiting; }
  inline bool IsAtJump() const { return mIsAtJump; }
  inline void SetIsAtFirstWaypoint() { mFirstWaypoint = true; }
  inline void SetTurnThresholds(const CRelAngle& first, const CRelAngle& others, const CRelAngle& jump) {
    mFirstTurnThreshold = first;
    mTurnThreshold = others;
    mJumpTurnThreshold = jump;
  }
  inline void SetTurnSpeed(const CRelAngle& speed) { mTurnSpeed = speed; }
  inline TUniqueId GetFaceTarget() const { return mFaceTarget; }
  inline const rstl::optional_object< CVector3f >& GetLandTarget() const { return mLandTarget; }
  inline void SetFaceTarget(TUniqueId id) { mFaceTarget = id; }
  inline void SetPathTargetId(TUniqueId id) { mPathTargetId = id; }
  inline void SetPathFound(bool found) { mPathFound = found; }
  inline void SetLocomotionMode(ELocomotionMode mode) { mLocomotionMode = mode; }
  inline ELocomotionMode GetLocomotionMode() const { return mLocomotionMode; }
  inline void SetFindLandTarget(const TFindLandTarget& find) { mFindLandTarget = find; }

private:
  void SetupPathFind(CStateManager& mgr, CPathFindGOC& pathFind);
  void PreSearch(CStateManager& mgr, CPathFindGOC& pathFind);
  void PostSearch(CPathFindGOC& pathFind);
  void SimplifyStartOfPath(CStateManager& mgr, CPathFindGOC& pathFind);
  void ApproachDest(CStateManager& mgr, const CPathFindGOC& pathFind, float dt);
  CVector3f ApproachDest_GetTargetDir(const CStateManager& mgr, const CPathFindGOC& pathFind, bool onGround) const;
  bool ApproachDest_TestDestReached(const CPathFindGOC& pathFind, const CVector3f& remaining,
                                    const CVector3f& segment) const;
  // Close to the way point it goes along the way and not to the point itself.
  bool ApproachDest_CrossingPlane(const CPathFindGOC& pathFind, const CVector3f& segment, float distanceSquared,
                                  CVector3f& move) const;
  bool ApproachDest_WaitingOnReservedRegion(const CPathFindGOC& pathFind) const;
  bool ApproachDest_ObstructedAreaLink(const CStateManager& mgr, const CPathFindGOC& pathFind) const;
  bool ApproachDest_ClearObstuction(const CPathFindGOC& pathFind, rstl::optional_object< CPathPoint >& obstruction,
                                    CVector3f& move, CVector3f& face) const;
  bool ApproachDest_Jump(const CPathFindGOC& pathFind, rstl::optional_object< CVector3f >& target, CVector3f& move,
                         CVector3f& face, bool& isAtJump) const;
  bool ApproachDest_ChangeMovementContext(CStateManager& mgr, const CPathFindGOC& pathFind, CVector3f& move,
                                          NActorMovement::EContext& context,
                                          rstl::optional_object< CVector3f >& landTarget) const;
  bool ApproachDest_WithAnimTurns(CStateManager& mgr, const CPathFindGOC& pathFind, const CVector3f& waypoint,
                                  const CVector3f& remaining, float dt, CVector3f& move, CVector3f& face) const;
  float ApproachDest_GetMoveSpeedLimit(const CPathFindGOC& pathFind, float dt) const;
  void NotifyNavigationJump(CStateManager& mgr, const CVector3f& target);
  void NotifyNavigationClearObstruction(CStateManager& mgr, const CPathPoint& obstruction);

  // The game inlines this; the name is a guess.
  inline bool ShouldTurnFirst(const CPathFindGOC& pathFind, float threshold, bool isInAir, const CVector3f& move) const;

  // The names of the fields are guesses where Prime 3 doesn't have them.
  rstl::vector< TJumpCallback > mJumpCallbacks;
  rstl::vector< TClearObstructionCallback > mClearObstructionCallbacks;
  TFindLandTarget mFindLandTarget; // for those that fly and could walk
  CVector3f mSegmentStart;
  CVector3f mPathTarget;
  CVector3f mDestination;
  CVector3f mLastPosition;
  CVector3f mMoveDirection;
  CVector3f mFaceDirection;
  NActorMovement::EContext mMovementContext; // -1 for none
  TUniqueId mFaceTarget;
  TUniqueId mPathTargetId; // whom it follows
  CPathMeshAvoidance mPathMeshAvoidance;
  CRelAngle mTurnThreshold; // turns on the spot when what it goes to is further aside
  CRelAngle mFirstTurnThreshold; // the same for the first way point
  CRelAngle mJumpTurnThreshold;
  CRelAngle mFaceObstructionTurnThreshold;
  CRelAngle mTurnSpeed;
  float mMoveSpeedLimit;
  rstl::optional_object< CVector3f > mLandTarget;
  float mLookaheadSquared;
  float mLookahead;
  float mJumpLookaheadSquared;
  float mJumpLookahead;
  ELocomotionMode mLocomotionMode;
  bool mInPosition;
  bool mFirstWaypoint;
  bool mIsAtJump;
  bool mIsWaiting; // for a region that somebody else has, or a link between rooms that is closed
  bool mPathFound; // starts without a search, TryPathFind did it

  friend struct SPathFindNavigationLayout;
};
CHECK_SIZEOF(CPathFindNavigation, 0x168);

struct SPathFindNavigationLayout {
  CHECK_OFFSETOF(CPathFindNavigation, mSegmentStart, 0x40);
  CHECK_OFFSETOF(CPathFindNavigation, mMovementContext, 0x88);
  CHECK_OFFSETOF(CPathFindNavigation, mPathMeshAvoidance, 0x98);
  CHECK_OFFSETOF(CPathFindNavigation, mTurnThreshold, 0x120);
  CHECK_OFFSETOF(CPathFindNavigation, mLandTarget, 0x138);
  CHECK_OFFSETOF(CPathFindNavigation, mLookaheadSquared, 0x148);
  CHECK_OFFSETOF(CPathFindNavigation, mLocomotionMode, 0x158);
  CHECK_OFFSETOF(CPathFindNavigation, mPathFound, 0x160);
};
