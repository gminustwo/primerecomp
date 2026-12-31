#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/reserved_vector.hpp"

CScriptWaypointMP1::CScriptWaypointMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                       float speed, float pause, int patternTranslate,
                                       int patternOrient, int patternFit, int behavior,
                                       int behaviorOrient, int behaviorModifiers, uint animation)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(),
            kInvalidUniqueId)
, mSpeed(speed)
, mAnimation(animation)
, mPause(pause)
, mPatternTranslate(patternTranslate)
, mPatternOrient(patternOrient)
, mPatternFit(patternFit)
, mBehavior(behavior)
, mBehaviorOrient(behaviorOrient)
, mBehaviorModifiers(behaviorModifiers) {
  SetUseInSortedLists(false);
  SetCallTouch(false);
}

void* CScriptWaypointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptWaypointMP1) {
    return const_cast< CScriptWaypointMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

void CScriptWaypointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                         CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_Arrived && GetActive()) {
    SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
  }
}

TUniqueId CScriptWaypointMP1::NextWaypoint(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  rstl::reserved_vector< TUniqueId, 10 > ids;
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, true)) {
      const TUniqueId id = logic.GetIdForScript(it->GetTarget());
      if (id != kInvalidUniqueId) {
        const CScriptWaypointMP1* waypoint =
            TCastToConstPtr< CScriptWaypointMP1 >(logic.GetObjectById(id));
        if (waypoint && waypoint->GetActive()) {
          ids.push_back(id);
        }
      }
    }
  }
  if (ids.empty()) {
    return kInvalidUniqueId;
  }
  return ids[int(Area()->Random().Float() * float(ids.size()) * 0.99f)];
}

TUniqueId CScriptWaypointMP1::FollowWaypoint(CStateManager& mgr) const {
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Follow, true)) {
      return GameLogicMP1(mgr).GetIdForScript(it->GetTarget());
    }
  }
  return kInvalidUniqueId;
}

void CScriptWaypointMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager&) const {}

void CScriptWaypointMP1::Render(const CStateManager&) const {}
