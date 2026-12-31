#include "MetroidPrime/Components/CDockDoorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDockGOC.hpp"

// The names of the events and links are guesses.
static const NScriptMsg::EScriptEvent kOpen = {0x8c5cfb22};
static const NScriptMsg::EScriptEvent kClose = {0x95af6ff3};
static const NScriptMsg::EScriptEvent kReady = {0xf0b4c9c8};
static const NScriptMsg::EScriptEvent kLock = {0x7e984c81};
static const NScriptMsg::EScriptEvent kUnlock = {0x38c7c7e4};
static const NScriptMsg::EScriptLink kDock = {0x61b8ac88};

COMPONENT_CASTS_SOURCE(CDockDoorGOC, 0xae371a20)

template < typename T >
static inline T* FindComponent(CStateManager& mgr, const CEntityGOC* entity, EGOComponentType type) {
  if (entity == nullptr) {
    return nullptr;
  }
  const TUniqueId id = entity->GetFirstComponentByComponentType(type);
  return id != kInvalidUniqueId ? static_cast< T* >(mgr.ObjectManager().ComponentById(id)) : nullptr;
}

CDockDoorGOC::CDockDoorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mDock(kInvalidUniqueId), mAttachedDoorOpen(false) {}

CDockDoorGOC::~CDockDoorGOC() {}

COMPONENT_TYPE_SOURCE(CDockDoorGOC, 0xae371a20)

COMPONENT_INTERFACE_SOURCE(CDockDoorGOC, 0xae371a20)

void CDockDoorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
      TFunctorR< void, CStateManager& >(static_cast< CGameObjectComponent* >(this),
                                        &CGameObjectComponent::AreaLoadedCallback));
}

void CDockDoorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  rstl::growable_reserved_vector< TUniqueId, 32 > docks;
  FindLinkedObjects(mgr.ObjectManager(), kDock, docks);
  if (docks.size() == 1) {
    mDock = docks[0];
  }
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_DockDoors)->AddObject(mgr.ObjectManager(), *this, false);
  }
}

void CDockDoorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1d55db9e:
    OnAction_OpenAttachedDoor(mgr, msg);
    break;
  case 0x20caa525:
    OnAction_CloseAttachedDoor(mgr, msg);
    break;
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xbf21fd60:
    OnAction_LockAttachedDoor(mgr, msg);
    break;
  case 0xded785fc:
    OnAction_UnlockAttachedDoor(mgr, msg);
    break;
  case 0xfec0e24e:
    OnAction_ReadyAttachedDoor(mgr, msg);
    break;
  }
}

void CDockDoorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* const doors = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_DockDoors);
  if (active) {
    doors->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    doors->RemoveObject(*this);
  }
}

void CDockDoorGOC::OnAction_Delete(CStateManager&, const CScriptMsg&) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_DockDoors)->RemoveObject(*this);
}

void CDockDoorGOC::OnAction_OpenAttachedDoor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mAttachedDoorOpen = true;
    SendScriptEventFromAllAttachedDoors(mgr, kOpen, msg.GetOriginator());
  }
}

void CDockDoorGOC::OnAction_CloseAttachedDoor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mAttachedDoorOpen = false;
    SendScriptEventFromAllAttachedDoors(mgr, kClose, msg.GetOriginator());
  }
}

void CDockDoorGOC::OnAction_ReadyAttachedDoor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendScriptEventFromAllAttachedDoors(mgr, kReady, msg.GetOriginator());
  }
}

void CDockDoorGOC::OnAction_LockAttachedDoor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendScriptEventFromAllAttachedDoors(mgr, kLock, msg.GetOriginator());
  }
}

void CDockDoorGOC::OnAction_UnlockAttachedDoor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendScriptEventFromAllAttachedDoors(mgr, kUnlock, msg.GetOriginator());
  }
}

// The doors on the other side of the dock.
void CDockDoorGOC::SendScriptEventFromAllAttachedDoors(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                                       const NScriptMsg::SOriginator& originator) {
  const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(mgr.ObjectManager().GetComponentById(mDock));
  const CDockGOC* dock = FindComponent< CDockGOC >(mgr, entity, EGOComponentType(0xa10baa67));
  if (dock == nullptr) {
    return;
  }
  dock = dock->GetPairedDock(mgr);
  if (dock == nullptr) {
    return;
  }
  rstl::vector< TUniqueId > objects;
  dock->GetDockObjects(objects, mgr);
  for (const TUniqueId& id : objects) {
    const CEntityGOC* const object = CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
    CDockDoorGOC* const door = FindComponent< CDockDoorGOC >(mgr, object, EGOComponentType(0xae371a20));
    if (door != nullptr) {
      door->QueueScriptMsgs(event, mgr, originator);
    }
  }
}

COMPONENT_CONSTRUCT(CDockDoorGOC)
COMPONENT_SIZE(CDockDoorGOC)
