#include "MetroidPrime/Components/CWaypointGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "rstl/algorithm.hpp"

static const EComponentInterfaceType skWaypoint = EComponentInterfaceType(0xd898656d);
// The names are guesses, except where a method gives them out.
static const NScriptMsg::EScriptAction skNotifyArrivedAction = {0x90146a7b};
static const NScriptMsg::EScriptAction skPingAction = {0xa2b8d8fb};
static const NScriptMsg::EScriptEvent skArrivedEvent = {0x83446c43};
static const NScriptMsg::EScriptEvent skPingedEvent = {0xe8400bb9};
static const NScriptMsg::EScriptLink skNextLink = {0x85697b48};
static const NScriptMsg::EScriptLink skPreviousLink = {0x6306dd21};

// The waypoint of an object; the name is a guess.
static TUniqueId GetWaypointOf(const CStateManagerObject& objects, TUniqueId id) {
  const CEntityGOC* entity = CEntityGOC::CastToConstPtr(objects.GetComponentById(id));
  return entity != nullptr ? entity->GetFirstComponentByInterfaceType(objects, skWaypoint) : kInvalidUniqueId;
}

// The waypoints of the objects; the name is a guess.
static void FindWaypointsOf(const CStateManagerObject& objects, const rstl::vector< TUniqueId >& ids,
                            rstl::vector< TUniqueId >& out) {
  rstl::vector< TUniqueId > waypoints;
  waypoints.reserve(ids.size());
  for (rstl::vector< TUniqueId >::const_iterator it = ids.begin(); it != ids.end(); ++it) {
    const TUniqueId waypoint = GetWaypointOf(objects, *it);
    if (waypoint != kInvalidUniqueId) {
      waypoints.push_back(waypoint);
    }
  }
  out = rstl::move(waypoints);
}

// The editor's number only counts while neither has an id. The name is a guess.
static bool IsSameTarget(const SConnectionTarget& a, const SConnectionTarget& b) {
  if (a.mUniqueId == kInvalidUniqueId && b.mUniqueId == kInvalidUniqueId) {
    return a.mEditorId == b.mEditorId;
  }
  return a.mUniqueId == b.mUniqueId;
}

COMPONENT_CASTS_SOURCE(CWaypointGOC, 0xd898656d)

CWaypointGOC::CWaypointGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CWaypointGOC::~CWaypointGOC() {}

COMPONENT_TYPE_SOURCE(CWaypointGOC, 0xd898656d)

COMPONENT_INTERFACE_SOURCE(CWaypointGOC, 0xd898656d)

void CWaypointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x90146a7b:
    OnAction_NotifyArrived(mgr, msg);
    break;
  case 0xa2b8d8fb:
    OnAction_Ping(mgr, msg);
    break;
  }
}

void CWaypointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CWaypointGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CWaypointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

const CTransform4f& CWaypointGOC::GetTransform(const CStateManagerObject& objects) const {
  return EntityGOC()->Placement().mTransform;
}

const CVector3f& CWaypointGOC::GetTranslation(const CStateManagerObject& objects) const {
  return EntityGOC()->Placement().mTranslation;
}

bool CWaypointGOC::CCheckWaypointPredicateActive::IsValid(const CStateManagerObject& objects, TUniqueId id) const {
  const CEntityGOC* entity = CEntityGOC::CastToConstPtr(objects.GetComponentById(id));
  if (entity == nullptr) {
    return false;
  }
  const CGameObjectComponent* waypoint =
      objects.GetComponentById(entity->GetFirstComponentByInterfaceType(objects, skWaypoint));
  return waypoint != nullptr && waypoint->GetComponentType() == EGOComponentType(uint(skWaypoint)) &&
         waypoint->IsReallyActiveButForLayer();
}

void CWaypointGOC::OnAction_NotifyArrived(CStateManager& mgr, const CScriptMsg& msg) {
  NotifyArrived(mgr, msg.GetOriginator().mId);
}

void CWaypointGOC::OnAction_Ping(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skPingedEvent, mgr);
  }
}

void CWaypointGOC::NotifyArrived(CStateManager& mgr, TUniqueId originator) {
  if (!IsReallyActive()) {
    return;
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  QueueScriptMsgs(skArrivedEvent, mgr, NScriptMsg::SOriginator(originator, xf));
  for (rstl::vector< TUniqueId >::iterator it = mPathControls.begin(); it != mPathControls.end(); ++it) {
    CPathControlGOC* path = CPathControlGOC::CastToPtr(mgr.ObjectManager().ComponentById(*it));
    if (path != nullptr) {
      path->WaypointArrived(mgr, GetUniqueId(), xf, originator);
    }
  }
}

void CWaypointGOC::GetNextActiveWaypoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& out) const {
  rstl::vector< TUniqueId > ids;
  FindLinkedObjects_if(objects, skNextLink, CCheckWaypointPredicateActive(), ids);
  FindWaypointsOf(objects, ids, out);
}

void CWaypointGOC::GetNextWaypoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& out) const {
  rstl::vector< TUniqueId > ids;
  FindLinkedObjects(objects, skNextLink, ids);
  FindWaypointsOf(objects, ids, out);
}

TUniqueId CWaypointGOC::GetNextActiveWaypointRandom(CStateManager& mgr, TUniqueId except) const {
  rstl::vector< TUniqueId > waypoints;
  GetNextActiveWaypoints(mgr.GetObjectManager(), waypoints);
  if (except != kInvalidUniqueId) {
    // Only one goes: if the waypoint was there twice, the other place still has it, or what was behind it.
    const rstl::vector< TUniqueId >::iterator left = rstl::remove(waypoints.begin(), waypoints.end(), except);
    if (left != waypoints.end()) {
      waypoints.erase(left);
    }
  }
  return waypoints.size() == 0 ? kInvalidUniqueId
                               : waypoints[EntityGOC()->GetArea()->Random().Next() % int(waypoints.size())];
}

TUniqueId CWaypointGOC::GetNextActiveWaypoint(const CStateManagerObject& objects) const {
  return GetWaypointOf(objects, FindLinkedObject_if(objects, skNextLink, CCheckWaypointPredicateActive()));
}

TUniqueId CWaypointGOC::GetNextWaypoint(const CStateManagerObject& objects) const {
  return GetWaypointOf(objects, FindLinkedObject(objects, skNextLink));
}

void CWaypointGOC::GetPreviousActiveWaypoints(const CStateManagerObject& objects,
                                              rstl::vector< TUniqueId >& out) const {
  rstl::vector< TUniqueId > ids;
  FindLinkedObjects_if(objects, skPreviousLink, CCheckWaypointPredicateActive(), ids);
  FindWaypointsOf(objects, ids, out);
}

TUniqueId CWaypointGOC::GetPreviousActiveWaypointRandom(CStateManager& mgr) const {
  rstl::vector< TUniqueId > waypoints;
  GetPreviousActiveWaypoints(mgr.GetObjectManager(), waypoints);
  return waypoints.size() == 0 ? kInvalidUniqueId
                               : waypoints[EntityGOC()->GetArea()->Random().Next() % int(waypoints.size())];
}

TUniqueId CWaypointGOC::GetPreviousActiveWaypoint(const CStateManagerObject& objects) const {
  return GetWaypointOf(objects, FindLinkedObject_if(objects, skPreviousLink, CCheckWaypointPredicateActive()));
}

TUniqueId CWaypointGOC::GetPreviousWaypoint(const CStateManagerObject& objects) const {
  return GetWaypointOf(objects, FindLinkedObject(objects, skPreviousLink));
}

void CWaypointGOC::AddNextWaypointLink(const CWaypointGOC& next) {
  SScriptLinkList& links = LinkListOwnedCopy();
  const SScriptLink link(
      skNextLink, SConnectionTarget(next.EntityGOC()->GetInstanceData().mEditorId, next.GetEntityUniqueId()), false, true);
  for (SScriptLinkList::iterator it = links.begin(); it != links.end(); ++it) {
    if (it->mLink == link.mLink && IsSameTarget(it->mTarget, link.mTarget)) {
      return;
    }
  }
  links.reserve_back(links.size() + 1);
  links.push_back(link);
}

void CWaypointGOC::RemoveNextWaypointLink(const CStateManagerObject& objects, TUniqueId next) {
  SScriptLinkList& links = LinkListOwnedCopy();
  for (SScriptLinkList::iterator it = links.begin(); it != links.end();) {
    bool found = it->mTarget.mUniqueId == next;
    if (!found) {
      const CGameObjectComponent* component = objects.GetComponentById(next);
      found = it->mTarget.mUniqueId == (component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId);
    }
    if (found) {
      it = links.erase(it);
    } else {
      ++it;
    }
  }
}

NScriptMsg::EScriptEvent CWaypointGOC::GetArrivedEvent() { return skArrivedEvent; }

NScriptMsg::EScriptAction CWaypointGOC::GetPingAction() { return skPingAction; }

NScriptMsg::EScriptAction CWaypointGOC::GetNotifyArrivedAction() { return skNotifyArrivedAction; }

void CWaypointGOC::AddPathControl(TUniqueId id) {
  MakeRoomForOne(mPathControls);
  mPathControls.push_back(id);
}

void CWaypointGOC::RemovePathControl(TUniqueId id) {
  // Of an id that is in it more than once, only one place goes away.
  const auto at = rstl::remove(mPathControls.begin(), mPathControls.end(), id);
  if (at != mPathControls.end()) {
    mPathControls.erase(at);
  }
}

NGeneration::EResetResult CWaypointGOC::ResetForGeneration(CStateManager& mgr,
                                                           const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

COMPONENT_CONSTRUCT(CWaypointGOC)
COMPONENT_SIZE(CWaypointGOC)
