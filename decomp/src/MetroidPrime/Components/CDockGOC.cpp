#include "MetroidPrime/Components/CDockGOC.hpp"

#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDockMessageEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDockMessagePayload.hpp"

// The names of the events and of the link are guesses.
static const NScriptMsg::EScriptEvent kEntered = {0x2811c2ab};
static const NScriptMsg::EScriptEvent kExited = {0x949f9016};
static const NScriptMsg::EScriptEvent kPlayerTeleportedAway = {0x1586ced0};
static const NScriptMsg::EScriptEvent kPlayerTeleportedHere = {0xebc4df72};
static const NScriptMsg::EScriptEvent kAttachedAreaLoaded = {0xabdfda0b};
static const NScriptMsg::EScriptEvent kAttachedAreaUnloaded = {0x2814248a};
static const NScriptMsg::EScriptEvent kMessage = {0x9c925f21};
static const NScriptMsg::EScriptLink kDockObject = {0x20b6e6c1};

COMPONENT_CASTS_SOURCE(CDockGOC, 0xa10baa67)

CDockGOC::CDockGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(*this, &CDockGOC::Think), mWaitingForPair(true), x81_(false) {}

CDockGOC::~CDockGOC() {}

COMPONENT_TYPE_SOURCE(CDockGOC, 0xa10baa67)

COMPONENT_INTERFACE_SOURCE(CDockGOC, 0xa10baa67)

void CDockGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x434d7572:
    OnAction_NotifyDockExited(mgr, msg);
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
  case 0x7862f760:
    OnAction_NotifyDockEntered(mgr, msg);
    break;
  case 0x9fdbbbc0:
    OnAction_ForceReloadAttached(mgr, msg);
    break;
  case 0xdb642383:
    OnAction_SendMessageToAttached(mgr, msg, PayloadOf< SLdrDockMessagePayload >(msg));
    break;
  case 0xe9bb7283:
    OnAction_TeleportPlayerToAttached(mgr, msg);
    break;
  }
}

void CDockGOC::OnActivationStateChange(CStateManager&, const CScriptMsg&) { UpdateThink(); }

void CDockGOC::ConnectAreaFunctorsInternal(CStateManager&) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThink();
}

void CDockGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  CDockGOC* const paired = PairedDock(mgr);
  if (paired != nullptr) {
    paired->OnAttachedAreaUnloaded(mgr);
  }
  mThinkSlot.Disconnect();
}

void CDockGOC::OnAction_NotifyDockEntered(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    mgr.AreaManager()->SetCurrentArea(mgr, EntityGOC()->GetArea()->GetId());
    QueueScriptMsgs(kEntered, mgr);
  }
}

void CDockGOC::OnAction_NotifyDockExited(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    QueueScriptMsgs(kExited, mgr);
  }
}

void CDockGOC::OnAction_TeleportPlayerToAttached(CStateManager& mgr, const CScriptMsg&) {
  if (!IsReallyActive()) {
    return;
  }
  CDockGOC* const paired = PairedDock(mgr);
  if (paired != nullptr) {
    paired->QueueScriptMsgs(kPlayerTeleportedHere, mgr,
                            NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->GetTransform()));
    mgr.AreaManager()->SetCurrentArea(mgr, paired->EntityGOC()->GetAreaId());
    QueueScriptMsgs(kPlayerTeleportedAway, mgr);
  }
}

void CDockGOC::OnAction_SendMessageToAttached(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrDockMessagePayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  CDockGOC* const paired = PairedDock(mgr);
  if (paired == nullptr) {
    return;
  }
  // Only the connections for that message.
  const SConnectionRange connections = paired->GetConnectionRange(kMessage, ETypedefInterfaceType(0x8a70d4c9));
  for (const SConnection& connection : connections) {
    const SLdrDockMessageEventCriteria& criteria = static_cast< const SLdrDockMessageEventCriteria& >(*connection.mCriteria);
    if (criteria.x8_ == payload.x8_) {
      paired->QueueScriptMessagesForConnection(mgr, connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                               msg.GetOriginator());
    }
  }
}

void CDockGOC::OnAction_ForceReloadAttached(CStateManager& mgr, const CScriptMsg&) {
  const CDockGOC* const paired = GetPairedDock(mgr);
  if (paired != nullptr) {
    paired->OnForceReloadArea(mgr);
  }
}

void CDockGOC::Think(CStateManager& mgr, float) {
  CDockGOC* const paired = PairedDock(mgr);
  if (paired != nullptr) {
    paired->OnAttachedAreaLoaded(mgr);
    mWaitingForPair = false;
    mThinkSlot.SetActive(false);
  }
}

void CDockGOC::OnAttachedAreaLoaded(CStateManager& mgr) { QueueScriptMsgs(kAttachedAreaLoaded, mgr); }

void CDockGOC::OnAttachedAreaUnloaded(CStateManager& mgr) {
  QueueScriptMsgs(kAttachedAreaUnloaded, mgr);
  mWaitingForPair = true;
  mThinkSlot.SetActive(true);
}

void CDockGOC::OnForceReloadArea(CStateManager& mgr) const {
  CGameAreaManager* const areas = mgr.AreaManager();
  const CGameArea* const area = EntityGOC()->GetArea();
  if (area->IsFullyLoaded()) {
    areas->BeginAreaUnload(TAreaId(area->GetId()));
    areas->BeginAreaLoad(area->GetAssetId(), kALT_Load);
  }
}

CDockGOC* CDockGOC::PairedDock(CStateManager& mgr) const {
  const CEntityGOC* const entity = GetPairedDockEntity(mgr);
  if (entity == nullptr) {
    return nullptr;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  return static_cast< CDockGOC* >(objects.ComponentById(
      entity->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xa10baa67))));
}

const CDockGOC* CDockGOC::GetPairedDock(const CStateManager& mgr) const {
  const CEntityGOC* const entity = GetPairedDockEntity(mgr);
  if (entity == nullptr) {
    return nullptr;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  return static_cast< const CDockGOC* >(objects.GetComponentById(
      entity->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xa10baa67))));
}

const CEntityGOC* CDockGOC::GetPairedDockEntity(const CStateManager& mgr) const {
  const CGameArea* const parent = EntityGOC()->GetArea()->GetParentArea(mgr);
  if (parent == nullptr) {
    return nullptr;
  }
  const CGuid* const paired = parent->GetPairedDock(EntityGOC()->GetInstanceData().mEditorId);
  if (paired == nullptr) {
    return nullptr;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(objects.GetUniqueIdForEditorId(*paired));
  return component != nullptr ? component->EntityGOC() : nullptr;
}

void CDockGOC::GetDockObjects(rstl::vector< TUniqueId >& objects, const CStateManager& mgr) const {
  FindLinkedObjects(mgr.GetObjectManager(), kDockObject, objects);
}

COMPONENT_CONSTRUCT(CDockGOC)
COMPONENT_SIZE(CDockGOC)
