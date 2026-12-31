#include "MetroidPrime/Enemies/CPatternedMP1.hpp"

#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorKeyframeMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/reserved_vector.hpp"

static const CIncludeExcludeCollisionFilterMP1
    skStaticSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

void CPatternedMP1::Start(CStateManager&, EStateMsg, float) {}

void CPatternedMP1::Patrol(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    if (mLastPatrolDest == kInvalidUniqueId) {
      mDestObj = GetConnectedObject(mgr, kSS_Patrol, kSM_Follow);
      mBehaviorOrient = kBO_MoveDir;
      mMoveSpeed = 1.f;
      if (mDestObj != kInvalidUniqueId) {
        if (const CScriptWaypointMP1* waypoint = TCastToConstPtr< CScriptWaypointMP1 >(
                GameLogicMP1(mgr).GetObjectById(mDestObj))) {
          mBehaviorOrient = EBehaviorOrient(waypoint->GetBehaviorOrient());
          mMoveSpeed = waypoint->GetSpeed();
        }
      }
    } else {
      mDestObj = mLastPatrolDest;
    }
    mReflectedDestPos = GetTranslation();
    mInPosition = false;
    mPatrolState = kPS_Patrol;
    mWaypointPauseRemTime = 0.f;
    break;
  case kStateMsg_Update:
    switch (mPatrolState) {
    case kPS_Patrol:
      if (mInPosition && mDestObj != kInvalidUniqueId) {
        if (const CScriptWaypointMP1* waypoint = TCastToConstPtr< CScriptWaypointMP1 >(
                GameLogicMP1(mgr).GetObjectById(mDestObj))) {
          if (waypoint->GetPause() > 0.f) {
            mWaypointPauseRemTime = waypoint->GetPause();
            mPatrolState = kPS_Pause;
          }
        }
      }
      if (mDestObj == kInvalidUniqueId) {
        mPatrolState = kPS_Done;
      }
      UpdateDest(mgr);
      ApproachDest(mgr);
      break;
    case kPS_Pause:
      if (mWaypointPauseRemTime <= 0.f) {
        mPatrolState = kPS_Patrol;
      }
      break;
    case kPS_Done:
      if (mDestObj != kInvalidUniqueId) {
        mPatrolState = kPS_Patrol;
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mLastPatrolDest = mDestObj;
    mPatrolState = kPS_Invalid;
    break;
  default:
    break;
  }
}

TUniqueId CPatternedMP1::GetConnectedObject(CStateManager& mgr, EScriptObjectState state,
                                            EScriptObjectMessage msg) {
  rstl::reserved_vector< TUniqueId, 8 > ids;
  for (const SConnection* it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, state, msg, false)) {
      const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->GetTarget());
      const CEntityMP1* entity = GameLogicMP1(mgr).GetObjectById(id);
      if (entity && entity->GetActive()) {
        ids.push_back(id);
        if (ids.capacity() - ids.size() <= 0) {
          break;
        }
      }
    }
  }
  if (!ids.empty()) {
    return ids[Area()->Random().Next() % ids.size()];
  }
  return kInvalidUniqueId;
}

void CPatternedMP1::UpdateDest(CStateManager& mgr) {
  if (mInPosition && mDestObj != kInvalidUniqueId) {
    if (CScriptWaypointMP1* waypoint =
            TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(mDestObj))) {
      UpdateActorKeyframe(mgr);
      mDestObj = waypoint->NextWaypoint(mgr);
      if (mDestObj != kInvalidUniqueId) {
        mReflectedDestPos = GetTranslation();
        mInPosition = false;
        if (CScriptWaypointMP1* next =
                TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(mDestObj))) {
          mMoveSpeed = waypoint->GetSpeed();
          mBehaviorOrient = EBehaviorOrient(waypoint->GetBehaviorOrient());
          if (waypoint->GetBehaviorModifiers() & 2) {
            BodyCtrl()->CommandMgr().DeliverCmd(
                CBCJumpCmdMP1(next->GetTranslation(), pas::kJT_Normal, mJumpInLoop));
          } else if (waypoint->GetBehaviorModifiers() & 4) {
            const TUniqueId nextId = next->NextWaypoint(mgr);
            if (nextId != kInvalidUniqueId) {
              if (const CScriptWaypointMP1* end = TCastToConstPtr< CScriptWaypointMP1 >(
                      GameLogicMP1(mgr).GetObjectById(nextId))) {
                BodyCtrl()->CommandMgr().DeliverCmd(CBCJumpCmdMP1(
                    next->GetTranslation(), end->GetTranslation(), pas::kJT_Normal));
              }
            }
          }
        }
      }
      GameLogicMP1(mgr).DeliverScriptMsg(waypoint, GetUniqueId(), kSM_Arrived);
    }
  }
  if (mDestObj != kInvalidUniqueId) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mDestObj))) {
      SetDestPos(actor->GetTranslation());
    }
  }
}

void CPatternedMP1::ApproachDest(CStateManager& mgr) {
  CVector3f face = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  CVector3f move = mDestPos - GetTranslation();
  if (!mVerticalMovement) {
    move.SetY(0.f);
    face.SetY(0.f);
  }
  const CVector3f path = mDestPos - mReflectedDestPos;
  if (CVector3f::Dot(path, move) <= 0.f) {
    mInPosition = true;
  } else if (move.MagSquared() < skActorApproachDistance * skActorApproachDistance) {
    move = path;
  }
  if (!mInPosition) {
    if (move.IsNormalizable()) {
      move.Normalize();
    }
    switch (mBehaviorOrient) {
    case kBO_MoveDir:
      face = move;
      break;
    case kBO_Destination:
      if (mCurPattern != 0 && mCurPattern < mPatterns.size()) {
        face = mPatterns[mCurPattern].GetForward();
      } else if (mDestObj != kInvalidUniqueId) {
        if (const CScriptWaypointMP1* waypoint = TCastToConstPtr< CScriptWaypointMP1 >(
                GameLogicMP1(mgr).GetObjectById(mDestObj))) {
          face = waypoint->GetTransform().GetColumn(2);
        }
      }
      break;
    default:
      break;
    }
    mFaceVec = face;
    mMoveVec = move * mMoveSpeed;
    if (!ShouldStep()) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(mMoveVec, mFaceVec, 1.f));
    } else if (mBehaviorOrient == kBO_MoveDir || !GetBodyCtrl()->HasBodyState(pas::kAS_Step)) {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(mMoveVec, CVector3f::skZeroVector, 1.f));
    } else {
      const pas::EStepDirection step = FindBestStepDirection(mMoveVec);
      if (step != pas::kSD_Forward) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(step, pas::kStep_Normal));
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(mMoveVec, CVector3f::skZeroVector, 1.f));
      }
      BodyCtrl()->CommandMgr().DeliverTargetVector(mFaceVec);
    }
  } else {
    const float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
    if (maxSpeed > __FLT_EPSILON__) {
      const float speed = GetSpeed(mgr) / maxSpeed;
      const CVector3f forward = GetTransform().GetColumn(2) * speed;
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(forward, CVector3f::skZeroVector, 1.f));
    }
  }
}

void CPatternedMP1::FollowPattern(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    SetupPattern(mgr);
    if (!mNoPatternShagging && IsPatternObstructed(mgr, GetTranslation(), mDestPos)) {
      mCurPattern = mPatterns.size();
      mPatternShagged = true;
    } else {
      ApproachDest(mgr);
    }
    break;
  case kStateMsg_Update:
    if (mInPosition) {
      ++mCurPattern;
      UpdatePatternDestPos(mgr);
      if (!mNoPatternShagging && IsPatternObstructed(mgr, GetTranslation(), mDestPos)) {
        mCurPattern = mPatterns.size();
        mPatternShagged = true;
      } else if (mCurPattern < mPatterns.size()) {
        mReflectedDestPos = GetTranslation();
        mInPosition = false;
        mMoveSpeed = mPatterns[mCurPattern].GetSpeed();
        mBehavior = EBehavior(mPatterns[mCurPattern].GetBehavior());
        mBehaviorOrient = EBehaviorOrient(mPatterns[mCurPattern].GetBehaviorOrient());
        mBehaviorModifiers = EBehaviorModifiers(mPatterns[mCurPattern].GetBehaviorModifiers());
      }
    } else {
      UpdatePatternDestPos(mgr);
    }
    ApproachDest(mgr);
    break;
  case kStateMsg_Deactivate:
    mPatterns.clear();
    mPatternShagged = false;
    break;
  default:
    break;
  }
}

void CPatternedMP1::SetupPattern(CStateManager& mgr) {
  const EScriptObjectState state = GetDesiredAttackState(mgr);
  mDestObj = GetConnectedObject(mgr, state, kSM_Follow);
  if (state != kSS_Attack && mDestObj == kInvalidUniqueId) {
    mDestObj = GetConnectedObject(mgr, kSS_Attack, kSM_Follow);
  }
  mPatterns.clear();
  if (mDestObj != kInvalidUniqueId) {
    mPatternStartPos = GetTranslation();
    mPatternStartPlayerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    const rstl::pair< CScriptWaypointMP1*, CScriptWaypointMP1* > waypoints = GetDestWaypoints(mgr);
    if (waypoints.first) {
      mPatternTranslate = EPatternTranslate(waypoints.first->GetPatternTranslate());
      mPatternOrient = EPatternOrient(waypoints.first->GetPatternOrient());
      mPatternFit = EPatternFit(waypoints.first->GetPatternFit());
      if (waypoints.second) {
        mDestWPDelta = waypoints.second->GetTranslation() - waypoints.first->GetTranslation();
      } else {
        mDestWPDelta = CVector3f::skZeroVector;
      }
      int count = 0;
      CScriptWaypointMP1* current = waypoints.first;
      do {
        ++count;
        current = TCastToPtr< CScriptWaypointMP1 >(
            GameLogicMP1(mgr).ObjectById(current->NextWaypoint(mgr)));
      } while (current && current->GetUniqueId() != waypoints.first->GetUniqueId());
      mPatterns.reserve(count);
      CVector3f origin = CVector3f::skZeroVector;
      switch (mPatternTranslate) {
      case kPT_RelativePlayerStart:
        if (waypoints.second) {
          origin = waypoints.second->GetTranslation();
        }
        break;
      case kPT_Absolute:
        break;
      default:
        origin = waypoints.first->GetTranslation();
        break;
      }
      current = waypoints.first;
      do {
        if (mPatterns.size() >= mPatterns.capacity()) {
          break;
        }
        CVector3f forward = current->GetTransform().GetColumn(2);
        if (mDestWPDelta.GetX() != 0.f || mDestWPDelta.GetY() != 0.f ||
            mDestWPDelta.GetZ() != 0.f) {
          forward = FindPatternRotation(FindPatternDir(mgr)).Transform(forward);
        }
        mPatterns.push_back(
            CPatternNode(current->GetTranslation() - origin, forward, current->GetSpeed(),
                         current->GetBehavior(), current->GetBehaviorOrient(),
                         current->GetBehaviorModifiers(), current->GetAnimation()));
        current = TCastToPtr< CScriptWaypointMP1 >(
            GameLogicMP1(mgr).ObjectById(current->NextWaypoint(mgr)));
      } while (current && current->GetUniqueId() != waypoints.first->GetUniqueId());
    }
  }
  mPatternShagged = false;
  mCurPattern = 0;
  mInPosition = false;
  mReflectedDestPos = GetTranslation();
  if (!mPatterns.empty()) {
    mMoveSpeed = mPatterns[0].GetSpeed();
    mBehavior = EBehavior(mPatterns[0].GetBehavior());
    mBehaviorOrient = EBehaviorOrient(mPatterns[0].GetBehaviorOrient());
    mBehaviorModifiers = EBehaviorModifiers(mPatterns[0].GetBehaviorModifiers());
  }
}

bool CPatternedMP1::IsPatternObstructed(CStateManager& mgr, const CVector3f& from,
                                        const CVector3f& to) const {
  TEntityList nearList;
  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
  const CVector3f delta = to - from;
  if (delta.IsNormalizable()) {
    const CVector3f direction = delta.AsNormalized();
    const float distance = delta.Magnitude();
    GameLogicMP1(mgr).BuildNearList(nearList, from, direction, distance, filter, this);
    TUniqueId id = kInvalidUniqueId;
    return GameLogicMP1(mgr)
        .RayWorldIntersection(id, from, direction, distance, skStaticSolidFilter, nearList)
        .IsValid();
  }
  return false;
}

void CPatternedMP1::UpdatePatternDestPos(CStateManager& mgr) {
  if (mCurPattern < mPatterns.size()) {
    if (mDestWPDelta.GetX() != 0.f || mDestWPDelta.GetY() != 0.f || mDestWPDelta.GetZ() != 0.f) {
      const CVector3f dir = FindPatternDir(mgr);
      SetDestPos(FindPatternRotation(dir).Transform(mPatterns[mCurPattern].GetPos()));
      if (mPatternFit == kPF_Zero) {
        const float ratio = mVerticalMovement
                                ? dir.MagSquared() / mDestWPDelta.MagSquared()
                                : (dir.GetX() * dir.GetX() + dir.GetZ() * dir.GetZ()) /
                                      (mDestWPDelta.GetX() * mDestWPDelta.GetX() +
                                       mDestWPDelta.GetZ() * mDestWPDelta.GetZ());
        SetDestPos(mDestPos * CMath::SqrtF(ratio));
      }
    } else {
      SetDestPos(mPatterns[mCurPattern].GetPos());
    }
  }
  switch (mPatternTranslate) {
  case kPT_RelativeStart:
    SetDestPos(mDestPos + mPatternStartPos);
    break;
  case kPT_RelativePlayerStart:
    SetDestPos(mDestPos + mPatternStartPlayerPos);
    break;
  case kPT_RelativePlayer:
    SetDestPos(GameLogicMP1(mgr).GetPlayer()->GetTranslation() + mDestPos);
    break;
  default:
    break;
  }
}

void CPatternedMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float) {
  if (msg == kStateMsg_Activate) {
    mDestObj = GetConnectedObject(mgr, kSS_Patrol, kSM_Follow);
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mDestObj))) {
      SetDestPos(actor->GetTranslation());
    }
    mReflectedDestPos = GetTranslation();
    mInPosition = false;
  }
}

void CPatternedMP1::TargetPlayer(CStateManager& mgr, EStateMsg msg, float) {
  if (msg == kStateMsg_Activate) {
    mDestObj = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
    SetDestPos(GameLogicMP1(mgr).GetPlayer()->GetTranslation());
    mReflectedDestPos = GetTranslation();
    mInPosition = false;
  }
}

void CPatternedMP1::Dead(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    mFaceVec = CVector3f::skZeroVector;
    break;
  case kStateMsg_Update:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_Die));
    if (!mFadeToDeath && GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->IsDead()) {
      mFadeToDeath = true;
      mAlphaDelta = -1.f / 3.f;
      RemoveMaterial(kMT_Character, kMT_Solid, kMT_Target, kMT_Orbit, mgr);
      AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
    break;
  default:
    break;
  }
}

void CPatternedMP1::PathFind(CStateManager& mgr, EStateMsg msg, float) {
  if (GetSearchPath()) {
    switch (msg) {
    case kStateMsg_Activate:
      if (GetSearchPath()->Search(GetTranslation(), mDestPos) == CPathFindSearchMP1::kR_Success) {
        mReflectedDestPos = GetTranslation();
        SetDestPos(GetSearchPath()->GetPoint());
        mInPosition = false;
        ApproachDest(mgr);
      }
      break;
    case kStateMsg_Update:
      if (!GetSearchPath()->IsOver()) {
        if (mVerticalMovement || mOnGround) {
          mPathOverCount = mPathOverCount + 1;
        }
        const CVector3f position = GetTranslation() + CVector3f::skUpVector * 0.3f;
        mReflectedDestPos = position - (mDestPos - position);
        ApproachDest(mgr);
        CVector3f point =
            GetTransform().GetColumn(2) * GetModelData()->GetScale().GetX() + position;
        GetSearchPath()->GetSplinePointWithLookahead(
            point, position, GetModelData()->GetScale().GetX() * skActorApproachDistance);
        SetDestPos(point);
        if (GetSearchPath()->SegmentOver(position)) {
          GetSearchPath()->Advance();
        }
      }
      break;
    default:
      break;
    }
  }
}

bool CPatternedMP1::OffLine(CStateManager&, float arg) {
  CVector3f curLine = GetTranslation() - mReflectedDestPos;
  CVector3f pathLine = mDestPos - mReflectedDestPos;
  float distance;
  if (CVector3f::Dot(curLine, pathLine) <= 0.f) {
    distance = curLine.MagSquared();
  } else {
    pathLine.Normalize();
    const CVector3f rest = curLine - pathLine * CVector3f::Dot(curLine, pathLine);
    const CVector3f delta = GetTranslation() - mDestPos;
    if (CVector3f::Dot(delta, pathLine) > 0.f) {
      distance = delta.MagSquared();
    } else {
      distance = rest.MagSquared();
    }
  }
  return distance > arg * arg;
}

bool CPatternedMP1::InRange(CStateManager& mgr, float) {
  const float distance =
      (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared();
  const float range = (mMinAttackRange + mMaxAttackRange) * 0.5f;
  return distance < range * range;
}

bool CPatternedMP1::TooClose(CStateManager& mgr, float) {
  return (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
         mMinAttackRange * mMinAttackRange;
}

bool CPatternedMP1::InMaxRange(CStateManager& mgr, float) {
  return (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
         mMaxAttackRange * mMaxAttackRange;
}

bool CPatternedMP1::InDetectionRange(CStateManager& mgr, float) {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  if (delta.MagSquared() < mDetectionRange * mDetectionRange) {
    if (mDetectionHeightRange > 0.f) {
      return delta.GetY() * delta.GetY() < mDetectionHeightRange * mDetectionHeightRange;
    }
    return true;
  }
  return false;
}

bool CPatternedMP1::Leash(CStateManager&, float) {
  if (mCurPlayerLeashTime > mPlayerLeashTime) {
    return (mLatestLeashPosition - GetTranslation()).MagSquared() > mLeashRadius * mLeashRadius;
  }
  return false;
}

bool CPatternedMP1::SpotPlayer(CStateManager& mgr, float) {
  const CVector3f delta =
      GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) - GetGunEyePos();
  const float dot = CVector3f::Dot(GetTransform().GetColumn(2), delta);
  if (dot > 0.f) {
    return dot * dot > delta.MagSquared() * mDetectionAngle;
  }
  return false;
}

bool CPatternedMP1::PlayerSpot(CStateManager& mgr, float) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    const CVector3f aim = logic.GetPlayer()->GetAimPosition(mgr, 0.f);
    const CVector3f center = GetBoundingBox().GetCenterPoint();
    CVector3f delta = center - aim;
    const float distance = delta.Magnitude();
    delta = delta * (1.f / distance);
    if (mgr.DisplayManager()->IsWorldPositionOnScreen(mgr, center) &&
        !logic.RayStaticIntersection(aim, delta, distance, skStaticSolidFilter).IsValid()) {
      return true;
    }
  }
  return false;
}

bool CPatternedMP1::Landed(CStateManager&, float) {
  const bool landed = mOnGround && !mPrevOnGround;
  mPrevOnGround = mOnGround;
  return landed;
}

bool CPatternedMP1::PathOver(CStateManager&, float) {
  if (GetSearchPath() && (mVerticalMovement || mOnGround)) {
    return !GetSearchPath()->IsShagged() && GetSearchPath()->IsOver();
  }
  return false;
}

bool CPatternedMP1::PathFound(CStateManager&, float) {
  return GetSearchPath() && !GetSearchPath()->IsShagged();
}

bool CPatternedMP1::PathShagged(CStateManager&, float) {
  if (GetSearchPath()) {
    if (GetSearchPath()->IsShagged()) {
      return true;
    }
    if (GetSearchPath()->GetCurrentWaypoint() > 0 && mPathOverCount == 0) {
      const CVector3f original = GetTranslation() + CVector3f::skUpVector * 0.3f;
      CVector3f point = original;
      GetSearchPath()->GetSplinePoint(point, GetTranslation());
      if ((point - original).MagSquared() >
          skActorApproachDistance * (skActorApproachDistance * 4.f)) {
        return true;
      }
    }
  }
  return false;
}

bool CPatternedMP1::NoPathNodes(CStateManager&, float) {
  if (GetSearchPath()) {
    return GetSearchPath()->OnPath(GetTranslation()) != CPathFindSearchMP1::kR_Success;
  }
  return true;
}

bool CPatternedMP1::HasAttackPattern(CStateManager& mgr, float) {
  return GetOwnerGOC()->CanTranslateScriptStateToEvent(kSS_Attack) &&
         GetConnectedObject(mgr, kSS_Attack, kSM_Follow) != kInvalidUniqueId;
}

bool CPatternedMP1::HasRetreatPattern(CStateManager& mgr, float) {
  return GetOwnerGOC()->CanTranslateScriptStateToEvent(kSS_Retreat) &&
         GetConnectedObject(mgr, kSS_Retreat, kSM_Follow) != kInvalidUniqueId;
}

bool CPatternedMP1::PatternOver(CStateManager&, float) { return mCurPattern >= mPatterns.size(); }

bool CPatternedMP1::PatternShagged(CStateManager&, float) { return mPatternShagged; }

bool CPatternedMP1::Attacked(CStateManager&, float) { return mHitByPlayerProjectile; }

bool CPatternedMP1::HasPatrolPath(CStateManager& mgr, float) {
  return GetOwnerGOC()->CanTranslateScriptStateToEvent(kSS_Patrol) &&
         GetConnectedObject(mgr, kSS_Patrol, kSM_Follow) != kInvalidUniqueId;
}

bool CPatternedMP1::InPosition(CStateManager&, float) { return mInPosition; }

bool CPatternedMP1::AnimOver(CStateManager&, float) { return mAnimState == kAS_Over; }

bool CPatternedMP1::Stuck(CStateManager&, float) { return mPredictedLeashTime > 0.2f; }

bool CPatternedMP1::PatrolPathOver(CStateManager&, float) { return mDestObj == kInvalidUniqueId; }

bool CPatternedMP1::Delay(CStateManager&, float arg) { return mStateMachineState.GetTime() > arg; }

bool CPatternedMP1::RandomDelay(CStateManager&, float arg) {
  return mStateMachineState.GetTime() > mStateMachineState.GetRandom() * arg;
}

bool CPatternedMP1::FixedDelay(CStateManager&, float) {
  return mStateMachineState.GetTime() > mStateMachineState.GetDelay();
}

bool CPatternedMP1::CodeTrigger(CStateManager&, float) {
  return mStateMachineState.GetCodeTrigger();
}

pas::EStepDirection CPatternedMP1::FindBestStepDirection(const CVector3f& dir) const {
  const CVector3f localDir = GetTransform().TransposeRotate(dir);
  const float angle = CVector3f::GetAngleDiff(localDir, CVector3f::skForwardVector);
  if (angle < 45.f * 0.017453292f) {
    return pas::kSD_Forward;
  }
  if (angle > 135.f * 0.017453292f) {
    return pas::kSD_Backward;
  }
  if (CVector3f::Dot(localDir, CVector3f::skRightVector) > 0.f) {
    return pas::kSD_Right;
  }
  return pas::kSD_Left;
}

void CPatternedMP1::UpdateActorKeyframe(CStateManager& mgr) const {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CScriptWaypointMP1* waypoint =
          TCastToConstPtr< CScriptWaypointMP1 >(logic.GetObjectById(mDestObj))) {
    for (const SConnection* it = waypoint->GetConnectionList().begin();
         it != waypoint->GetConnectionList().end(); ++it) {
      if (waypoint->IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Action, true)) {
        CScriptActorKeyframeMP1* keyframe = TCastToPtr< CScriptActorKeyframeMP1 >(
            logic.ObjectById(logic.GetIdForScript(it->GetTarget())));
        if (keyframe && keyframe->GetActive() && keyframe->IsPassive()) {
          keyframe->UpdateEntity(GetUniqueId(), mgr);
        }
      }
    }
  }
}

CVector3f CPatternedMP1::FindPatternDir(CStateManager& mgr) {
  switch (mPatternOrient) {
  case kPO_StartToPlayer:
    return GameLogicMP1(mgr).GetPlayer()->GetTranslation() - mPatternStartPos;
  case kPO_StartToPlayerStart:
    return mPatternStartPlayerPos - mPatternStartPos;
  case kPO_ReversePlayerForward:
    return -GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2);
  case kPO_Forward:
    return GetTransform().GetColumn(2);
  default:
    return CVector3f::skZeroVector;
  }
}

CQuaternion CPatternedMP1::FindPatternRotation(const CVector3f& dir) const {
  CVector3f flatDir = dir;
  CVector3f flatDelta = mDestWPDelta;
  flatDelta.SetY(0.f);
  flatDir.SetY(0.f);
  flatDelta.Normalize();
  flatDir.Normalize();
  CQuaternion rotation = (flatDelta - flatDir).MagSquared() > 3.99f
                             ? CQuaternion::YawRotation(CRelAngle::FromRadians(3.1415927f))
                             : CQuaternion::ShortestRotationArc(flatDelta, flatDir);
  if (mVerticalMovement) {
    const CVector3f rotated =
        CQuaternion::Multiply(CQuaternion::Multiply(rotation, CQuaternion(0.f, mDestWPDelta)),
                              CQuaternion(rotation.GetScalar(), -rotation.GetVector()))
            .GetVector();
    rotation = CQuaternion::Multiply(
        CQuaternion::ShortestRotationArc(rotated.AsNormalized(), dir.AsNormalized()), rotation);
  }
  return rotation;
}

rstl::pair< CScriptWaypointMP1*, CScriptWaypointMP1* >
CPatternedMP1::GetDestWaypoints(CStateManager& mgr) const {
  CScriptWaypointMP1* first =
      TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(mDestObj));
  CScriptWaypointMP1* second = nullptr;
  if (first) {
    second = TCastToPtr< CScriptWaypointMP1 >(
        GameLogicMP1(mgr).ObjectById(first->FollowWaypoint(mgr)));
  }
  return rstl::pair< CScriptWaypointMP1*, CScriptWaypointMP1* >(first, second);
}

EScriptObjectState CPatternedMP1::GetDesiredAttackState(CStateManager& mgr) const {
  const float distance =
      (GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation()).MagSquared();
  if (distance < mMinAttackRange * mMinAttackRange) {
    return kSS_Retreat;
  }
  if (distance > mMaxAttackRange * mMaxAttackRange) {
    return kSS_CloseIn;
  }
  return kSS_Attack;
}

bool CPatternedMP1::Random(CStateManager&, float arg) {
  return mStateMachineState.GetRandom() < arg;
}

bool CPatternedMP1::FixedRandom(CStateManager&, float) {
  return mStateMachineState.GetRandom() < mStateMachineState.GetFixedRandom();
}
