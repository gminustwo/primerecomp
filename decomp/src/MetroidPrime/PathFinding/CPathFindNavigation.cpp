#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"

#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathPoint.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"
#include "rstl/reserve_more.hpp"

const CRelAngle CPathFindNavigation::skDefaultTurnThreshold = CRelAngle::FromDegrees(60.f);
const CRelAngle CPathFindNavigation::skDefaultJumpTurnThreshold = CRelAngle::FromDegrees(30.f);
const CRelAngle CPathFindNavigation::skDefaultFaceObstructionTurnThreshold = CRelAngle::FromDegrees(15.f);
const CRelAngle CPathFindNavigation::skDefaultArrivalFacingThreshold = CRelAngle::FromDegrees(10.f);
const CRelAngle CPathFindNavigation::skDefaultTurnSpeed = CRelAngle::FromDegrees(120.f);

// The names are guesses.
static const float skDefaultLookahead = 1.f;
static const float skDefaultJumpLookahead = 6.f;
static const float skNoSpeedLimit = 3.4028235e38f;
static const float skTolerance = 0.0001f;
static const float skAboveGround = 0.3f;
static const uint skReservedRegions = 6; // those with a jump or with something in the way

// Where the object is that has this component, or nothing.
static inline const CEntityGOC* EntityOf(const CStateManager& mgr, TUniqueId id) {
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

// The point it comes from, when that leads to another room.
static inline const CPathPoint* AreaLinkPointOf(const CPathFindSearch& search) {
  if (search.Getxc83()) {
    const int index = search.GetCurrentWayPoint();
    if (index >= 0 && index < search.GetWayPoints().size()) {
      const CPathPoint& point = search.GetWayPoints()[index];
      if (point.GetLinkArea() != -1) {
        return &point;
      }
    }
  }
  return nullptr;
}

static inline const CPFAreaLink* FindAreaLink(const CStateManager& mgr, const CPathPoint& point) {
  const CPFArea* const area = mgr.AreaManager()->PathFindAreaManager().GetAreaById(point.GetArea());
  return area != nullptr ? area->GetAreaLinkById(point.GetLink()) : nullptr;
}

static inline CVector3f FlatDirection(const CVector3f& from, const CVector3f& to) {
  return CVector3f(to.GetX() - from.GetX(), 0.f, to.GetZ() - from.GetZ()).AsNormalizedOrZero();
}

static inline float DistanceSquaredXZ(const CVector3f& a, const CVector3f& b) {
  const float x = a.GetX() - b.GetX();
  const float z = a.GetZ() - b.GetZ();
  return x * x + z * z;
}

CPathFindNavigation::CPathFindNavigation()
: mFindLandTarget()
, mSegmentStart(CVector3f::skZeroVector)
, mPathTarget(CVector3f::skZeroVector)
, mDestination(CVector3f::skZeroVector)
, mLastPosition(CVector3f::skZeroVector)
, mMoveDirection(CVector3f::skZeroVector)
, mFaceDirection(CVector3f::skZeroVector)
, mMovementContext(NActorMovement::EContext(-1))
, mFaceTarget(kInvalidUniqueId)
, mPathTargetId(kInvalidUniqueId)
, mTurnThreshold(skDefaultTurnThreshold)
, mFirstTurnThreshold(skDefaultTurnThreshold)
, mJumpTurnThreshold(skDefaultJumpTurnThreshold)
, mFaceObstructionTurnThreshold(skDefaultFaceObstructionTurnThreshold)
, mTurnSpeed(skDefaultTurnSpeed)
, mMoveSpeedLimit(skNoSpeedLimit)
, mLookaheadSquared(skDefaultLookahead * skDefaultLookahead)
, mLookahead(skDefaultLookahead)
, mJumpLookaheadSquared(skDefaultJumpLookahead * skDefaultJumpLookahead)
, mJumpLookahead(skDefaultJumpLookahead)
, mLocomotionMode(kLM_Forward)
, mInPosition(false)
, mFirstWaypoint(false)
, mIsAtJump(false)
, mIsWaiting(false)
, mPathFound(false) {}

void CPathFindNavigation::PathFind(CStateManager& mgr, EFSMStateMsg msg, float dt, CPathFindGOC& pathFind) {
  switch (int(msg)) {
  case 0:
    SetupPathFind(mgr, pathFind);
    break;
  case 1:
    if (!pathFind.GetSearch()->IsOver()) {
      CVector3f position = pathFind.GetTranslation();
      if (!pathFind.GetSearch()->IsInAir()) {
        position += CVector3f::skUpVector * skAboveGround;
        if (const CEntityGOC* const target = EntityOf(mgr, mPathTargetId)) {
          if (NPathFind::TargetPathFindAreaIsValidForSearch(mgr, pathFind, *target)) {
            const CVector3f targetPosition = target->Placement().mTranslation;
            pathFind.GetSearch()->WayPoints().back().SetPointWR(targetPosition);
            mDestination = targetPosition;
          }
        }
      }
      const CEntityGOC::SPlacement& placement = pathFind.EntityGOC()->Placement();
      CVector3f point = placement.mTransform.GetColumn(2) * placement.mScale.GetZ() + position;
      const float lookahead = (pathFind.GetSearch()->ExecutingJump() ? mJumpLookahead : mLookahead) * 1.1f;
      pathFind.GetSearch()->GetSplinePointWithLookahead(point, position,
                                                        CMath::FastMax(pathFind.GetLookAheadDistance(), lookahead));
      mPathTarget = point;
      ApproachDest(mgr, pathFind, dt);
      mFirstWaypoint = false;
      while (pathFind.GetSearch()->SegmentOver(position) || mInPosition) {
        pathFind.GetSearch()->Advance();
        mInPosition = false;
        mSegmentStart = pathFind.GetTranslation();
      }
      mLastPosition = pathFind.GetTranslation();
    }
    break;
  case 2:
    mPathMeshAvoidance.RemovePathMeshAvoidanceToken(pathFind);
    pathFind.MarkMySpot();
    break;
  }
}

void CPathFindNavigation::SetupPathFind(CStateManager& mgr, CPathFindGOC& pathFind) {
  CPathFindSearch& search = *pathFind.GetSearch();
  if (!mPathFound) {
    PreSearch(mgr, pathFind);
    const CVector3f& position = pathFind.GetTranslation();
    search.Search(position, mPathTarget,
                  rstl::optional_object< CVector3f >(pathFind.EntityGOC()->Placement().mTransform.GetColumn(2)), &mgr);
    PostSearch(pathFind);
  }
  if (search.GetResult() == kPSR_Success) {
    mSegmentStart = pathFind.GetTranslation();
    mLastPosition = pathFind.GetTranslation();
    mPathTarget = search.GetNextPoint().GetPointWR();
    mMoveDirection = CVector3f::skZeroVector;
    mInPosition = false;
    mFirstWaypoint = true;
    SimplifyStartOfPath(mgr, pathFind);
    ApproachDest(mgr, pathFind, 0.f);
  }
}

inline bool CPathFindNavigation::ShouldTurnFirst(const CPathFindGOC& pathFind, float threshold, bool isInAir,
                                                 const CVector3f& move) const {
  return threshold > 0.f && pathFind.CanTurnOnTheSpot() && !pathFind.FacingPoint2D(mPathTarget, threshold) &&
         (!isInAir ||
          !close_enough(CVector3f(move.GetX(), 0.f, move.GetZ()), CVector3f::skZeroVector, skTolerance));
}

void CPathFindNavigation::ApproachDest(CStateManager& mgr, const CPathFindGOC& pathFind, float dt) {
  const bool isInAir = pathFind.GetSearch()->IsInAir();
  const CVector3f face = ApproachDest_GetTargetDir(mgr, pathFind, !isInAir);
  const CVector3f waypoint = pathFind.GetSearch()->GetNextPoint().GetPointWR();
  CVector3f segment = waypoint - mSegmentStart;
  if (!isInAir) {
    segment.SetY(0.f);
  }
  CVector3f remaining = waypoint - pathFind.GetTranslation();
  if (!isInAir) {
    remaining.SetY(0.f);
  }
  mInPosition = ApproachDest_TestDestReached(pathFind, remaining, segment);
  CVector3f move = mPathTarget - pathFind.GetTranslation();
  if (!isInAir) {
    move.SetY(0.f);
  }
  const bool crossing = ApproachDest_CrossingPlane(pathFind, segment, move.MagSquared(), move);

  const CVector3f lastMove = mMoveDirection;
  mMoveDirection = CVector3f::skZeroVector;
  mFaceDirection = CVector3f::skZeroVector;
  mMovementContext = NActorMovement::EContext(-1);
  mIsAtJump = false;
  mIsWaiting = false;
  mMoveSpeedLimit = skNoSpeedLimit;
  if (move.IsNormalizable()) {
    move.Normalize();
  }

  if (mInPosition) {
    if (close_enough(lastMove, CVector3f::skZeroVector, skTolerance)) {
      mMoveDirection = pathFind.EntityGOC()->Placement().mTransform.GetColumn(2).AsNormalizedOrZero();
    } else {
      mMoveDirection = lastMove;
    }
    mFaceDirection = mLocomotionMode == kLM_Directional && !close_enough(face, CVector3f::skZeroVector, skTolerance)
                         ? face
                         : mMoveDirection;
    return;
  }

  if (ApproachDest_WaitingOnReservedRegion(pathFind) || ApproachDest_ObstructedAreaLink(mgr, pathFind)) {
    mIsWaiting = true;
    mMoveDirection = CVector3f::skZeroVector;
    mFaceDirection = mLocomotionMode == kLM_Directional && !close_enough(face, CVector3f::skZeroVector, skTolerance)
                         ? face
                         : move;
    return;
  }

  rstl::optional_object< CPathPoint > obstruction;
  rstl::optional_object< CVector3f > jumpTarget;
  if (ApproachDest_ClearObstuction(pathFind, obstruction, mMoveDirection, mFaceDirection)) {
    if (obstruction.valid()) {
      NotifyNavigationClearObstruction(mgr, *obstruction);
    }
    return;
  }
  if (ApproachDest_Jump(pathFind, jumpTarget, mMoveDirection, mFaceDirection, mIsAtJump)) {
    if (jumpTarget.valid()) {
      NotifyNavigationJump(mgr, *jumpTarget);
    }
    return;
  }
  if (ApproachDest_ChangeMovementContext(mgr, pathFind, mMoveDirection, mMovementContext, mLandTarget)) {
    mFaceDirection = mLocomotionMode == kLM_Directional && !close_enough(face, CVector3f::skZeroVector, skTolerance)
                         ? face
                         : move;
    return;
  }

  if (mLocomotionMode == kLM_Directional) {
    mMoveDirection = move;
    mFaceDirection = close_enough(face, CVector3f::skZeroVector, skTolerance) ? move : face;
    return;
  }
  if (!crossing &&
      ((mFirstWaypoint && ShouldTurnFirst(pathFind, mFirstTurnThreshold.AsRadians(), isInAir, move)) ||
       ShouldTurnFirst(pathFind, mTurnThreshold.AsRadians(), isInAir, move))) {
    mMoveDirection = CVector3f::skZeroVector;
    mFaceDirection = move;
    return;
  }
  if (!ApproachDest_WithAnimTurns(mgr, pathFind, waypoint, remaining, dt, mMoveDirection, mFaceDirection)) {
    mMoveDirection = move;
    if (isInAir) {
      mFaceDirection = CVector3f(move.GetX(), 0.f, move.GetZ()).AsNormalizedOrZero();
    } else {
      mFaceDirection = move;
    }
    mMoveSpeedLimit = ApproachDest_GetMoveSpeedLimit(pathFind, dt);
  }
}

void CPathFindNavigation::SetDestination(const CVector3f& position) {
  mDestination = position;
  mPathTarget = position;
}

void CPathFindNavigation::CleanUpAreaReferences(CPathFindGOC& pathFind) {
  mPathMeshAvoidance.RemovePathMeshAvoidanceToken(pathFind);
  pathFind.ClearMyPath(-1);
}

void CPathFindNavigation::ShutDown(CPathFindGOC& pathFind) {
  mPathMeshAvoidance.RemovePathMeshAvoidanceToken(pathFind);
  pathFind.ClearMyPath(-1);
}

bool CPathFindNavigation::IsChangingAreas(const CStateManager& mgr, const CPathFindGOC& pathFind) const {
  if (const CPathPoint* const point = AreaLinkPointOf(*pathFind.GetSearch())) {
    const CPFAreaLink* const link = FindAreaLink(mgr, *point);
    return link != nullptr && !link->GetX42();
  }
  return false;
}

void CPathFindNavigation::SetLandTargetPosition(const rstl::optional_object< CVector3f >& position) {
  mLandTarget = position;
}

void CPathFindNavigation::PreSearch(CStateManager& mgr, CPathFindGOC& pathFind) {
  CPathFindSearch& search = *pathFind.GetSearch();
  if (search.GetHeight() < 0.f) {
    const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(*pathFind.EntityGOC(), mgr);
    if (bounds.valid()) {
      search.SetHeight(bounds->GetMaxPoint().GetY() - bounds->GetMinPoint().GetY());
    }
  }
  if (search.GetMinimumJumpDistance2D() <= 0.f) {
    search.SetMinimumJumpDistance2D(pathFind.GetMinimumJumpDistance2D());
  }
  mPathMeshAvoidance.RemovePathMeshAvoidanceToken(pathFind);
  search.SetAvoidanceFilter(pathFind.GetAvoidanceFilter());
  pathFind.ClearMyPath(-1);
}

void CPathFindNavigation::PostSearch(CPathFindGOC& pathFind) {
  mPathMeshAvoidance.InsertPathMeshAvoidanceToken(pathFind);
  pathFind.MarkMyPath();
}

EPathSearchResult CPathFindNavigation::TryPathFind(CStateManager& mgr, CPathFindGOC& pathFind) {
  CPathFindSearch& search = *pathFind.GetSearch();
  PreSearch(mgr, pathFind);
  const CVector3f direction = mLocomotionMode == kLM_Directional && mMoveDirection.IsNormalizable()
                                  ? mMoveDirection.AsNormalized()
                                  : pathFind.EntityGOC()->Placement().mTransform.GetColumn(2);
  const EPathSearchResult result = search.Search(pathFind.GetTranslation(), mPathTarget,
                                                 rstl::optional_object< CVector3f >(direction), &mgr);
  PostSearch(pathFind);
  if (search.GetResult() == kPSR_Success) {
    mSegmentStart = pathFind.GetTranslation();
    mLastPosition = pathFind.GetTranslation();
    mPathTarget = search.GetNextPoint().GetPointWR();
    mInPosition = false;
    mMoveDirection = CVector3f::skZeroVector;
    SimplifyStartOfPath(mgr, pathFind);
    ApproachDest(mgr, pathFind, 0.f);
  }
  return result;
}

// Leaves out the first way points when they are close.
void CPathFindNavigation::SimplifyStartOfPath(CStateManager& mgr, CPathFindGOC& pathFind) {
  CPathFindSearch& search = *pathFind.GetSearch();
  if (search.GetWayPoints().size() <= 2) {
    return;
  }
  const float lookahead = pathFind.GetLookAheadDistance();
  const float lookaheadSquared = lookahead * lookahead;
  while (!search.IsOver() && !search.GetNextPoint().IsJump() && search.GetNextPoint().GetLinkArea() == -1 &&
         (mPathTarget - mSegmentStart).MagSquared() < lookaheadSquared) {
    search.Advance();
    mPathTarget = search.GetNextPoint().GetPointWR();
  }
}

CVector3f CPathFindNavigation::ApproachDest_GetTargetDir(const CStateManager& mgr, const CPathFindGOC& pathFind,
                                                         bool onGround) const {
  CVector3f direction = CVector3f::skZeroVector;
  if (const CEntityGOC* const target = EntityOf(mgr, mFaceTarget)) {
    direction = target->Placement().mTranslation - pathFind.GetTranslation();
    if (onGround) {
      direction.SetY(0.f);
    }
  }
  return direction;
}

bool CPathFindNavigation::ApproachDest_TestDestReached(const CPathFindGOC& pathFind, const CVector3f& remaining,
                                                       const CVector3f& segment) const {
  if (CVector3f::Dot(segment, remaining) <= 0.f) {
    return true;
  }
  bool reached = mInPosition;
  const CPathFindSearch& search = *pathFind.GetSearch();
  const CPathFindSearch::TPoints& points = search.GetWayPoints();
  const int current = search.GetCurrentWayPoint();
  if (points.size() - 2 >= 0 && current < points.size() - 2) {
    // It may be nearer to the next part of the way already, when that turns back.
    const CPathPoint& start = points[current];
    const CPathPoint& corner = points[current + 1];
    const CPathPoint& end = points[current + 2];
    CVector3f next = end.GetPointWR() - corner.GetPointWR();
    if (!pathFind.GetSearch()->IsInAir()) {
      next.SetY(0.f);
    }
    if (CVector3f::Dot(segment, next) <= 0.f && (corner.GetPointWR() - start.GetPointWR()).IsNormalizable() &&
        (end.GetPointWR() - corner.GetPointWR()).IsNormalizable()) {
      const CVector3f firstStart = start.GetPointWR();
      const CLineSeg first(firstStart, corner.GetPointWR());
      const CVector3f secondStart = corner.GetPointWR();
      const CLineSeg second(secondStart, end.GetPointWR());
      const float toFirst =
          (pathFind.GetTranslation() - first.GetClosestPoint(pathFind.GetTranslation())).MagSquared();
      const float toSecond =
          (pathFind.GetTranslation() - second.GetClosestPoint(pathFind.GetTranslation())).MagSquared();
      if (toSecond < toFirst) {
        reached = true;
      }
    }
  }
  return reached;
}

bool CPathFindNavigation::ApproachDest_CrossingPlane(const CPathFindGOC& pathFind, const CVector3f& segment,
                                                     float distanceSquared, CVector3f& move) const {
  if (mInPosition) {
    return false;
  }
  if (pathFind.GetSearch()->ExecutingJump()) {
    if (!(mJumpLookaheadSquared > distanceSquared)) {
      return false;
    }
  } else if (!(mLookaheadSquared > distanceSquared) || mLocomotionMode == kLM_Directional) {
    return false;
  }
  move = segment;
  return true;
}

bool CPathFindNavigation::ApproachDest_WaitingOnReservedRegion(const CPathFindGOC& pathFind) const {
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (const CPFRegion* const region = search.GetNextReservedRegion(
          pathFind.GetTranslation(), pathFind.GetNavigationParameters().x2c_, skReservedRegions)) {
    return !search.GetArea()->CanUseReservedRegion(region->GetIndex(), pathFind.GetEntityUniqueId().GetRaw());
  }
  return false;
}

bool CPathFindNavigation::ApproachDest_ObstructedAreaLink(const CStateManager& mgr,
                                                          const CPathFindGOC& pathFind) const {
  if (const CPathPoint* const point = AreaLinkPointOf(*pathFind.GetSearch())) {
    const CPFAreaLink* const link = FindAreaLink(mgr, *point);
    return link == nullptr || link->GetX42();
  }
  return false;
}

bool CPathFindNavigation::ApproachDest_ClearObstuction(const CPathFindGOC& pathFind,
                                                       rstl::optional_object< CPathPoint >& obstruction,
                                                       CVector3f& move, CVector3f& face) const {
  if (!pathFind.GetNavigationParameters().x3c_) {
    return false;
  }
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (!search.ShouldClearObstruction(pathFind.GetTranslation(), pathFind.GetNavigationParameters().x30_,
                                     search.GetObstructions())) {
    return false;
  }
  move = CVector3f::skZeroVector;
  const rstl::optional_object< CPathPoint > point = search.GetNextObstructionPoint(search.GetObstructions());
  if (point.valid()) {
    if (pathFind.FacingPoint2D(point->GetPointWR(), mFaceObstructionTurnThreshold.AsRadians())) {
      obstruction = point;
    } else {
      const CVector3f position = point->GetPointWR();
      face = FlatDirection(pathFind.GetTranslation(), position);
    }
  }
  return true;
}

void CPathFindNavigation::NotifyNavigationClearObstruction(CStateManager& mgr, const CPathPoint& obstruction) {
  for (rstl::vector< TClearObstructionCallback >::iterator it = mClearObstructionCallbacks.begin();
       it != mClearObstructionCallbacks.end(); ++it) {
    (*it)(mgr, obstruction);
  }
}

bool CPathFindNavigation::ApproachDest_Jump(const CPathFindGOC& pathFind, rstl::optional_object< CVector3f >& target,
                                            CVector3f& move, CVector3f& face, bool& isAtJump) const {
  if (!pathFind.GetNavigationParameters().x34_) {
    return false;
  }
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (!search.ShouldJumpToNextPoint(pathFind.GetTranslation(), pathFind.GetJumpLookAhead())) {
    return false;
  }
  isAtJump = true;
  const CVector3f destination = search.GetNextJumpDestination();
  if (!pathFind.FacingPoint2D(destination, mJumpTurnThreshold.AsRadians()) && pathFind.CanTurnOnTheSpot()) {
    move = CVector3f::skZeroVector;
    face = FlatDirection(pathFind.GetTranslation(), destination);
  } else {
    target = search.GetNextJumpDestination();
  }
  return true;
}

void CPathFindNavigation::NotifyNavigationJump(CStateManager& mgr, const CVector3f& target) {
  for (rstl::vector< TJumpCallback >::iterator it = mJumpCallbacks.begin(); it != mJumpCallbacks.end(); ++it) {
    (*it)(mgr, target);
  }
}

// From walking to flying and back. The contexts' meaning is a guess: 0 is on the ground, 2 in the air.
bool CPathFindNavigation::ApproachDest_ChangeMovementContext(CStateManager& mgr, const CPathFindGOC& pathFind,
                                                             CVector3f& move, NActorMovement::EContext& context,
                                                             rstl::optional_object< CVector3f >& landTarget) const {
  if (!mFindLandTarget) {
    return false;
  }
  const CVector3f& position = pathFind.EntityGOC()->Placement().mTranslation;
  if (landTarget.valid()) {
    if (close_enough(position, *landTarget, skTolerance)) {
      context = NActorMovement::kC_Unknown0;
    } else {
      move = (*landTarget - position).AsNormalized();
    }
    return true;
  }

  const CPathFindSearch& search = *pathFind.GetSearch();
  float height = 0.f;
  if (!search.IsInAir() && (search.GetRegionFlags() & 2) != 0 &&
      (search.ShouldJumpToNextPoint(pathFind.GetTranslation(), 2.f) || search.NextPointIsInAirRegionOrAboveGround(1.f))) {
    context = NActorMovement::kC_Unknown2;
    return true;
  }
  if (!pathFind.GetSearch()->IsInAir() || pathFind.GetNavigationParameters().x36_ || search.HasJumps() ||
      search.HasAirRegions() ||
      search.GetHeightOfPointAboveMesh(position, height, 0.f, 0xa, 0) == kPSR_Success) {
    return false;
  }
  landTarget = mFindLandTarget(mgr);
  return landTarget.valid();
}

// For those with animations that turn: stops when its way would miss the point in a circle.
bool CPathFindNavigation::ApproachDest_WithAnimTurns(CStateManager& mgr, const CPathFindGOC& pathFind,
                                                     const CVector3f& waypoint, const CVector3f& remaining, float dt,
                                                     CVector3f& move, CVector3f& face) const {
  if (!(dt > 0.f) || !pathFind.CanTurnOnTheSpot()) {
    return false;
  }
  const CPathFindSearch& search = *pathFind.GetSearch();
  if (search.GetCurrentWayPoint() != search.GetWayPoints().size() - 2 &&
      !(search.GetDistanceSquaredToNextJumpStart(pathFind.GetTranslation()) <= 36.f)) {
    return false;
  }
  if (pathFind.FacingPoint2D(waypoint, skDefaultArrivalFacingThreshold.AsRadians())) {
    return false;
  }
  const CVector3f& position = pathFind.GetTranslation();
  const CVector2f moved(mLastPosition.GetX() - position.GetX(), mLastPosition.GetZ() - position.GetZ());
  const float distanceSquared = remaining.GetX() * remaining.GetX() + remaining.GetZ() * remaining.GetZ();
  if (!moved.IsNormalizable() || close_enough(distanceSquared, 0.f)) {
    return false;
  }
  const float speed = moved.Magnitude() * ReciprocalEstimateF(dt);
  const float radius = speed * ReciprocalEstimateF(mTurnSpeed.AsRadians());
  if (!(distanceSquared < (radius + radius) * (radius + radius))) {
    return false;
  }
  const CVector3f ahead = CVector3f::skUpVector * skAboveGround + pathFind.GetTranslation() +
                          pathFind.EntityGOC()->Placement().mTransform.GetColumn(2) * (speed * 0.125f);
  if (pathFind.GetSearch()->SegmentOver(ahead)) {
    return false;
  }
  const float time = CVector2f(remaining.GetX(), remaining.GetZ()).Magnitude() * ReciprocalEstimateF(speed);
  const float turned = mTurnSpeed.AsRadians() * time;
  const CTransform4f& xf = pathFind.EntityGOC()->Placement().mTransform;
  const float angle = CVector2f::GetAngleDiff(CVector2f(xf.Get(0, 2), xf.Get(2, 2)),
                                              CVector2f(remaining.GetX(), remaining.GetZ()));
  if (!(CMath::FastMax(0.f, angle - turned) > skDefaultArrivalFacingThreshold.AsRadians())) {
    return false;
  }
  move = CVector3f::skZeroVector;
  face = remaining.AsNormalized();
  return true;
}

// Slow enough to turn on the way to the next points.
float CPathFindNavigation::ApproachDest_GetMoveSpeedLimit(const CPathFindGOC& pathFind, float dt) const {
  float limit = mMoveSpeedLimit;
  if (!(dt > 0.f)) {
    return limit;
  }
  const CVector3f& position = pathFind.GetTranslation();
  const CVector2f moved(mLastPosition.GetX() - position.GetX(), mLastPosition.GetZ() - position.GetZ());
  const float speed = moved.Magnitude() * ReciprocalEstimateF(dt);
  if (close_enough(speed, 0.f)) {
    return limit;
  }
  const CTransform4f& xf = pathFind.EntityGOC()->Placement().mTransform;
  const CVector2f forward(xf.Get(0, 2), xf.Get(2, 2));
  const CPathFindSearch::TPoints& points = pathFind.GetSearch()->GetWayPoints();
  CVector3f last = pathFind.GetTranslation();
  const int first = pathFind.GetSearch()->GetNextWayPoint();
  if (first >= points.size()) {
    return limit;
  }
  const float farthest = speed * (135.f / mTurnSpeed.AsDegrees());
  const float farthestSquared = farthest * farthest;
  for (int i = first; i < points.size(); ++i) {
    const CPathPoint& point = points[i];
    if (DistanceSquaredXZ(point.GetPointWR(), pathFind.GetTranslation()) > farthestSquared) {
      break;
    }
    const CVector3f next = point.GetPointWR();
    const float angle =
        CVector2f::GetAngleDiff(forward, CVector2f(next.GetX() - last.GetX(), next.GetZ() - last.GetZ()));
    static const CRelAngle skSmallestAngle = CRelAngle::FromDegrees(10.f);
    if (angle > skSmallestAngle.AsRadians()) {
      const float time = CRelAngle::FromRadians(angle).AsDegrees() / mTurnSpeed.AsDegrees();
      float distanceSquared = DistanceSquaredXZ(point.GetPointWR(), pathFind.GetTranslation());
      if (point.GetEdgePoint1WR().valid() && point.GetEdgePoint2WR().valid()) {
        distanceSquared = CMath::FastMax(
            distanceSquared, DistanceSquaredXZ(*point.GetEdgePoint1WR(), pathFind.GetTranslation()));
        distanceSquared = CMath::FastMax(
            distanceSquared, DistanceSquaredXZ(*point.GetEdgePoint2WR(), pathFind.GetTranslation()));
      }
      limit = CMath::FastMin(mMoveSpeedLimit, FastSqrtF(distanceSquared) / time);
    }
    last = point.GetPointWR();
  }
  return limit;
}

void CPathFindNavigation::ConnectNotifyNavigationJump(const TJumpCallback& callback) {
  rstl::reserve_more(mJumpCallbacks, 1);
  mJumpCallbacks.push_back(callback);
}

void CPathFindNavigation::ConnectNotifyNavigationClearObstruction(const TClearObstructionCallback& callback) {
  rstl::reserve_more(mClearObstructionCallbacks, 1);
  mClearObstructionCallbacks.push_back(callback);
}
