#include "MetroidPrime/Components/CLoadUnitControllerGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CDynamicLoadManagerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoadUnitController.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skLoadFinished = {0x75c76c5f};
static const NScriptMsg::EScriptEvent skUnloadFinished = {0xf3257ff8};

COMPONENT_CASTS_SOURCE(CLoadUnitControllerGOC, 0x4c53a836)

CLoadUnitControllerGOC::CLoadUnitControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, x40_(kInvalidUniqueId) {}

CLoadUnitControllerGOC::~CLoadUnitControllerGOC() {}

COMPONENT_TYPE_SOURCE(CLoadUnitControllerGOC, 0x4c53a836)

COMPONENT_INTERFACE_SOURCE(CLoadUnitControllerGOC, 0x4c53a836)

void CLoadUnitControllerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CLoadUnitControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7da57413:
    OnAction_Unload(mgr, msg);
    break;
  case 0xd11e563b:
    OnAction_Load(mgr, msg);
    break;
  }
}

void CLoadUnitControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CLoadUnitControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CLoadUnitControllerGOC::OnAction_Load(CStateManager& mgr, const CScriptMsg& msg) { StartLoad(); }

void CLoadUnitControllerGOC::OnAction_Unload(CStateManager& mgr, const CScriptMsg& msg) { StartUnload(); }

void CLoadUnitControllerGOC::StartLoad() {
  if (IsActive()) {
    EntityGOC()->GetArea()->ConnectOneTimePumpScriptMsgsCallback(
        CGameArea::TManagerCallback(this, &CLoadUnitControllerGOC::StartLoadAfterMessagesPumped));
  }
}

void CLoadUnitControllerGOC::StartUnload() {
  if (IsActive()) {
    EntityGOC()->GetArea()->ConnectOneTimePumpScriptMsgsCallback(
        CGameArea::TManagerCallback(this, &CLoadUnitControllerGOC::StartUnloadAfterMessagesPumped));
  }
}

void CLoadUnitControllerGOC::StartLoadAfterMessagesPumped(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeginLoadUnitLoad(mgr, Properties< SLdrLoadUnitController >().x8_, GetUniqueId());
}

void CLoadUnitControllerGOC::StartUnloadAfterMessagesPumped(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeginLoadUnitUnload(mgr, Properties< SLdrLoadUnitController >().x8_, GetUniqueId());
}

void CLoadUnitControllerGOC::NotifyLoadFinished(CStateManager& mgr) {
  QueueScriptMsgs(skLoadFinished, mgr);
  if (CDynamicLoadManagerGOC* const manager = DynamicLoadManager(mgr)) {
    manager->NotifyLoadFinished(mgr, *this);
  }
}

CDynamicLoadManagerGOC* CLoadUnitControllerGOC::DynamicLoadManager(CStateManager& mgr) {
  if (x40_ == kInvalidUniqueId) {
    return nullptr;
  }
  return CDynamicLoadManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(x40_));
}

void CLoadUnitControllerGOC::NotifyUnloadFinished(CStateManager& mgr) {
  QueueScriptMsgs(skUnloadFinished, mgr);
  if (CDynamicLoadManagerGOC* const manager = DynamicLoadManager(mgr)) {
    manager->NotifyUnloadFinished(mgr, *this);
  }
}

COMPONENT_CONSTRUCT(CLoadUnitControllerGOC)
COMPONENT_SIZE(CLoadUnitControllerGOC)
