#include "MetroidPrime/Components/CSetInventoryGOC.hpp"

#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSetInventory.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_InventorySet = {0xe3c5b949};

COMPONENT_CASTS_SOURCE(CSetInventoryGOC, 0x7a38cc26)

COMPONENT_TYPE_SOURCE(CSetInventoryGOC, 0x7a38cc26)

COMPONENT_INTERFACE_SOURCE(CSetInventoryGOC, 0x7a38cc26)

void CSetInventoryGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xf3ec006:
    OnAction_SetInventory(mgr, msg);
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
  }
}

void CSetInventoryGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSetInventoryGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CSetInventoryGOC::CSetInventoryGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mInventoryValues(IInventoryValues::BuildFromScriptData(
      InterfaceOf< SLdrIInventoryValues >(Properties< SLdrSetInventory >().x8_))) {}

CSetInventoryGOC::~CSetInventoryGOC() {}

void CSetInventoryGOC::OnAction_SetInventory(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetInventory(mgr);
  }
}

void CSetInventoryGOC::SetInventory(CStateManager& mgr) {
  if (mInventoryValues.get() != nullptr) {
    mInventoryValues->Unknown3();
    QueueScriptMsgs(skSE_InventorySet, mgr);
  }
}

COMPONENT_CONSTRUCT(CSetInventoryGOC)
COMPONENT_SIZE(CSetInventoryGOC)
