// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CCinematicMP1GOC.hpp"

COMPONENT_CASTS_SOURCE(CCinematicMP1GOC, 0xf06785e1)

CCinematicMP1GOC::CCinematicMP1GOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CCinematicMP1GOC::~CCinematicMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCinematicMP1GOC, 0xf06785e1)

COMPONENT_INTERFACE_SOURCE(CCinematicMP1GOC, 0xf06785e1)

void CCinematicMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
}

void CCinematicMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CCinematicMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCinematicMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCinematicMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CCinematicMP1GOC)
COMPONENT_SIZE(CCinematicMP1GOC)
