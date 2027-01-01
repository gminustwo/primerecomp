#include "MetroidPrime/Components/CInventoryInitializerGOC.hpp"

#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Player/CGameState.hpp"

COMPONENT_CASTS_SOURCE(CInventoryInitializerGOC, 0x24d8fdd0)

CInventoryInitializerGOC::CInventoryInitializerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CInventoryInitializerGOC::~CInventoryInitializerGOC() {}

COMPONENT_TYPE_SOURCE(CInventoryInitializerGOC, 0x24d8fdd0)

COMPONENT_INTERFACE_SOURCE(CInventoryInitializerGOC, 0x24d8fdd0)

void CInventoryInitializerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CInventoryInitializerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CInventoryInitializerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CInventoryInitializerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mgr.GameState().PlayerState().InitializeInventory(*this);
}

COMPONENT_CONSTRUCT(CInventoryInitializerGOC)
COMPONENT_SIZE(CInventoryInitializerGOC)
