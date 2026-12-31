#include "MetroidPrime/Components/CHUDSuppressorGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"

COMPONENT_CASTS_SOURCE(CHUDSuppressorGOC, 0xa02cf18f)

CHUDSuppressorGOC::CHUDSuppressorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CHUDSuppressorGOC::~CHUDSuppressorGOC() {}

COMPONENT_TYPE_SOURCE(CHUDSuppressorGOC, 0xa02cf18f)

COMPONENT_INTERFACE_SOURCE(CHUDSuppressorGOC, 0xa02cf18f)

void CHUDSuppressorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CHUDSuppressorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameInstanceState()->HUDState(mgr).ChangeSuppressors(-1);
  }
}

void CHUDSuppressorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    mgr.GameInstanceState()->HUDState(mgr).ChangeSuppressors(1);
  }
}

void CHUDSuppressorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameInstanceState()->HUDState(mgr).ChangeSuppressors(IsReallyActive() ? 1 : -1);
}

COMPONENT_CONSTRUCT(CHUDSuppressorGOC)
COMPONENT_SIZE(CHUDSuppressorGOC)
