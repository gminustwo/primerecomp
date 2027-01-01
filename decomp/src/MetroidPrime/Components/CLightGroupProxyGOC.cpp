// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CLightGroupProxyGOC.hpp"

COMPONENT_CASTS_SOURCE(CLightGroupProxyGOC, 0xd2cac9a5)

CLightGroupProxyGOC::CLightGroupProxyGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CLightGroupProxyGOC::~CLightGroupProxyGOC() {}

COMPONENT_TYPE_SOURCE(CLightGroupProxyGOC, 0xd2cac9a5)

COMPONENT_INTERFACE_SOURCE(CLightGroupProxyGOC, 0xd2cac9a5)

void CLightGroupProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CLightGroupProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CLightGroupProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CLightGroupProxyGOC)
COMPONENT_SIZE(CLightGroupProxyGOC)
