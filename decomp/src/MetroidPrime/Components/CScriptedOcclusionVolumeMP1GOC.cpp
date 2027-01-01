// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CScriptedOcclusionVolumeMP1GOC.hpp"

COMPONENT_CASTS_SOURCE(CScriptedOcclusionVolumeMP1GOC, 0xc1fac87d)

CScriptedOcclusionVolumeMP1GOC::CScriptedOcclusionVolumeMP1GOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CScriptedOcclusionVolumeMP1GOC::~CScriptedOcclusionVolumeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CScriptedOcclusionVolumeMP1GOC, 0xc1fac87d)

COMPONENT_INTERFACE_SOURCE(CScriptedOcclusionVolumeMP1GOC, 0xc1fac87d)

void CScriptedOcclusionVolumeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CScriptedOcclusionVolumeMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CScriptedOcclusionVolumeMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CScriptedOcclusionVolumeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CScriptedOcclusionVolumeMP1GOC)
COMPONENT_SIZE(CScriptedOcclusionVolumeMP1GOC)
