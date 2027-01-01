#include "MetroidPrime/ScriptObjects/CScriptActorRotateMP1.hpp"

#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpiderBallWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "rstl/growable_reserved_vector.hpp"

CScriptActorRotateMP1::CScriptActorRotateMP1(const CEntityInfoMP1& info, const CVector3f& rotation, float maxTime,
                                             bool updateActors, bool updateOnCreation, bool turnsSlaves)
: CEntityMP1(info)
, mRotation(rotation)
, mMaxTime(maxTime)
, mCurrentTime(0.f)
, mUpdateRotation(false)
, mUpdateSpiderBallWaypoints(false)
, mUpdateActors(updateActors)
, mUpdateOnCreation(updateOnCreation)
, mTurnsSlaves(turnsSlaves) {}

void CScriptActorRotateMP1::RotatePlatformSlaveList(rstl::vector< CScriptPlatformMP1::SRiders >& slaves,
                                                    CScriptPlatformMP1* platform, const CTransform4f& xf,
                                                    CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = slaves.begin(); it != slaves.end(); ++it) {
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->mId))) {
      if (mTurnsSlaves) {
        actor->SetTransform(platform->GetTransform() * it->mTransform);
      } else {
        actor->SetTransform(it->mTransform);
        actor->SetTransform(xf * actor->GetTransform());
        const CVector3f platformPos = platform->GetTranslation();
        actor->SetTranslation(platformPos + actor->GetTranslation());
      }
      if (!mUpdateRotation) {
        CTransform4f local = actor->GetTransform();
        const CVector3f pos = actor->GetTranslation();
        local.SetTranslation(pos - platform->GetTranslation());
        it->mTransform = local;
        if (TCastToPtr< CScriptSpiderBallWaypointMP1 >(actor) != nullptr) {
          mUpdateSpiderBallWaypoints = true;
        }
      }
      if (CScriptPlatformMP1* const other = TCastToPtr< CScriptPlatformMP1 >(logic.ObjectById(it->mId))) {
        RotatePlatformSlaves(other, xf, mgr);
      }
    }
  }
}

void CScriptActorRotateMP1::RotatePlatformSlaves(CScriptPlatformMP1* platform, const CTransform4f& xf,
                                                 CStateManager& mgr) {
  RotatePlatformSlaveList(platform->StaticSlaves(), platform, xf, mgr);
  RotatePlatformSlaveList(platform->DynamicSlaves(), platform, xf, mgr);
}

void CScriptActorRotateMP1::ResetAllSpiderBallWaypoints(CStateManager& mgr) {
  rstl::growable_reserved_vector< TUniqueId, 24 > ids;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TMP1ObjectIterator< TActorMP1List > it(logic.GameObjectSmallList(kGOL_Actor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    if (CScriptSpiderBallWaypointMP1* const waypoint =
            TCastToPtr< CScriptSpiderBallWaypointMP1 >(*object->EntityMP1())) {
      ids.reserve_by_double_for_push_back_if_overflowed();
      ids.push_back(waypoint->GetUniqueId());
      waypoint->Reset();
    }
  }
  for (auto it = ids.begin(); it != ids.end(); ++it) {
    if (CScriptSpiderBallWaypointMP1* const waypoint =
            static_cast< CScriptSpiderBallWaypointMP1* >(logic.ObjectById(*it))) {
      waypoint->BuildWaypointListAndBounds(mgr);
      waypoint->SetNotInSortedLists(true);
    }
  }
  mUpdateSpiderBallWaypoints = false;
}

void CScriptActorRotateMP1::Think(float dt, CStateManager& mgr) {
  if (!mUpdateRotation || !GetActive()) {
    return;
  }
  mCurrentTime += dt;
  if (mCurrentTime >= mMaxTime) {
    mUpdateRotation = false;
    mCurrentTime = mMaxTime;
  }

  const float time = mCurrentTime / mMaxTime;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = mActors.begin(); it != mActors.end(); ++it) {
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->first))) {
      const CTransform4f xf = CTransform4f::RotateX(CRelAngle::FromDegrees(time * mRotation.GetX())) *
                              CTransform4f::RotateZ(CRelAngle::FromDegrees(time * mRotation.GetZ())) *
                              CTransform4f::RotateY(CRelAngle::FromDegrees(time * mRotation.GetY()));
      CTransform4f turned = it->second * xf;
      turned.AddTranslation(actor->GetTranslation());
      actor->SetTransform(turned);
      if (CScriptPlatformMP1* const platform = TCastToPtr< CScriptPlatformMP1 >(actor)) {
        RotatePlatformSlaves(platform, xf, mgr);
      }
    }
  }

  if (!mUpdateRotation) {
    if (mUpdateSpiderBallWaypoints) {
      ResetAllSpiderBallWaypoints(mgr);
    }
    if (mUpdateActors) {
      StartRotation(false, mgr);
    }
  }
}

void CScriptActorRotateMP1::StartRotation(bool atEnd, CStateManager& mgr) {
  if (mUpdateRotation) {
    return;
  }
  mActors.clear();
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Play, true)) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->GetTarget());
    mActors.reserve(mActors.size() + ids.RemainingCount());
    while (ids.HasNext()) {
      if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.ObjectById(ids.GetNext()))) {
        mActors.push_back(
            rstl::pair< TUniqueId, CTransform4f >(actor->GetUniqueId(), actor->GetTransform().GetRotation()));
      }
    }
  }
  SendScriptMsgs(kSS_Play, mgr, kSM_None);
  if (!mActors.empty()) {
    mUpdateRotation = true;
    mCurrentTime = atEnd ? mMaxTime : 0.f;
  }
}

void CScriptActorRotateMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  bool accepted = false;
  switch (msg) {
  case kSM_Activate:
    CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
    accepted = true;
    // fallthrough
  case kSM_Registered:
    if (!mUpdateOnCreation) {
      break;
    }
    // fallthrough
  case kSM_Next:
  case kSM_Action:
    if (GetActive()) {
      StartRotation(msg == kSM_Next, mgr);
    }
    break;
  default:
    break;
  }
  if (!accepted) {
    CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
  }
}

CScriptActorRotateMP1::~CScriptActorRotateMP1() {}
