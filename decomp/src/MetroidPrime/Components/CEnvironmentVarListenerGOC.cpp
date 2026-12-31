#include "MetroidPrime/Components/CEnvironmentVarListenerGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarListener.hpp"

static const NScriptMsg::EScriptEvent skPinged = {0x74d0b032}; // the name is a guess

COMPONENT_CASTS_SOURCE(CEnvironmentVarListenerGOC, 0x2f0c8179)

CEnvironmentVarListenerGOC::CEnvironmentVarListenerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CEnvironmentVarListenerGOC::~CEnvironmentVarListenerGOC() {}

COMPONENT_TYPE_SOURCE(CEnvironmentVarListenerGOC, 0x2f0c8179)

COMPONENT_INTERFACE_SOURCE(CEnvironmentVarListenerGOC, 0x2f0c8179)

void CEnvironmentVarListenerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CEnvironmentVarListenerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnvironmentVarListenerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mPingedSlot = EntityGOC()->GetArea()->ConnectEnvironmentVarPingedcallback(
      CGameArea::TEnvironmentVarPingedCallback(this, &CEnvironmentVarListenerGOC::EnvironmentVarPingedCallback));
}

void CEnvironmentVarListenerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mPingedSlot.reset();
}

void CEnvironmentVarListenerGOC::EnvironmentVarPingedCallback(CStateManager& mgr, const CGuid& id,
                                                              const NScriptMsg::SOriginator& originator) {
  if (IsReallyActive() && id == Properties< SLdrEnvironmentVarListener >().x8_) {
    QueueScriptMsgs(skPinged, mgr, originator);
  }
}

COMPONENT_CONSTRUCT(CEnvironmentVarListenerGOC)
COMPONENT_SIZE(CEnvironmentVarListenerGOC)
