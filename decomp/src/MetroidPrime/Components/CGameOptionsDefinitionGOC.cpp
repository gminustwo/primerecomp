#include "MetroidPrime/Components/CGameOptionsDefinitionGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Player/CGameOptions.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionsDefinition.hpp"

COMPONENT_CASTS_SOURCE(CGameOptionsDefinitionGOC, 0xb28e4996)

CGameOptionsDefinitionGOC::CGameOptionsDefinitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CGameOptionsDefinitionGOC::~CGameOptionsDefinitionGOC() {}

COMPONENT_TYPE_SOURCE(CGameOptionsDefinitionGOC, 0xb28e4996)

COMPONENT_INTERFACE_SOURCE(CGameOptionsDefinitionGOC, 0xb28e4996)

void CGameOptionsDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CGameOptionsDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CGameOptionsDefinitionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    mgr.GameState().GameOptions()->Initialize(Properties< SLdrGameOptionsDefinition >().x8_);
  }
}

void CGameOptionsDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameState().GameOptions()->Initialize(Properties< SLdrGameOptionsDefinition >().x8_);
  }
}

COMPONENT_CONSTRUCT(CGameOptionsDefinitionGOC)
COMPONENT_SIZE(CGameOptionsDefinitionGOC)
