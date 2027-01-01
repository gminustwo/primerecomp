// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CIncandescenceModulatorGOC.hpp"

COMPONENT_CASTS_SOURCE(CIncandescenceModulatorGOC, 0x1955e30c)

CIncandescenceModulatorGOC::CIncandescenceModulatorGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CIncandescenceModulatorGOC::~CIncandescenceModulatorGOC() {}

COMPONENT_TYPE_SOURCE(CIncandescenceModulatorGOC, 0x1955e30c)

COMPONENT_INTERFACE_SOURCE(CIncandescenceModulatorGOC, 0x1955e30c)

void CIncandescenceModulatorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CIncandescenceModulatorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CIncandescenceModulatorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CIncandescenceModulatorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CIncandescenceModulatorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CIncandescenceModulatorGOC)
COMPONENT_SIZE(CIncandescenceModulatorGOC)
