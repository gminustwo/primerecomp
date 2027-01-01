#include "MetroidPrime/Components/CDebugMenuItemsDefinitionGOC.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugMenuItemsDefinition.hpp"

COMPONENT_CASTS_SOURCE(CDebugMenuItemsDefinitionGOC, 0x5a82703d)

CDebugMenuItemsDefinitionGOC::CDebugMenuItemsDefinitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAdded(false) {}

CDebugMenuItemsDefinitionGOC::~CDebugMenuItemsDefinitionGOC() {}

COMPONENT_TYPE_SOURCE(CDebugMenuItemsDefinitionGOC, 0x5a82703d)

COMPONENT_INTERFACE_SOURCE(CDebugMenuItemsDefinitionGOC, 0x5a82703d)

void CDebugMenuItemsDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

COMPONENT_SIZE(CDebugMenuItemsDefinitionGOC)

CGameObjectComponent* LoadDebugMenuItemsDefinitionGOC(CInputStream& in, SGOComponentInfo& info) {
  return NScriptLoader::ConstructComponent< CDebugMenuItemsDefinitionGOC >(in, info);
}

void CDebugMenuItemsDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveDebugMenuItems();
}

void CDebugMenuItemsDefinitionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  InitializeDebugMenuItems();
}

void CDebugMenuItemsDefinitionGOC::InitializeDebugMenuItems() {
  if (IsReallyActive()) {
    AddDebugMenuItems();
  }
}

void CDebugMenuItemsDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    AddDebugMenuItems();
  } else {
    RemoveDebugMenuItems();
  }
}

void CDebugMenuItemsDefinitionGOC::AddDebugMenuItems() {
  if (!mAdded) {
    mAdded = true;
    rstl::vector< CDebugMenuItem* > items; // only its values count in the finished game
    CGameGlobalObjects::ScriptingDefaultsDataManager().InsertEntries(
        Properties< SLdrDebugMenuItemsDefinition >().x8_, items);
  }
}

void CDebugMenuItemsDefinitionGOC::RemoveDebugMenuItems() {
  if (mAdded) {
    mAdded = false;
  }
}

