// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CInputMacroRecorderGOC.hpp"

COMPONENT_CASTS_SOURCE(CInputMacroRecorderGOC, 0x83eb0628)

CInputMacroRecorderGOC::CInputMacroRecorderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CInputMacroRecorderGOC::~CInputMacroRecorderGOC() {}

COMPONENT_TYPE_SOURCE(CInputMacroRecorderGOC, 0x83eb0628)

COMPONENT_INTERFACE_SOURCE(CInputMacroRecorderGOC, 0x83eb0628)

void CInputMacroRecorderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {}

void CInputMacroRecorderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CInputMacroRecorderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroRecorderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroRecorderGOC::OnAction_PauseRecording(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroRecorderGOC::OnAction_BeginRecording(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroRecorderGOC::OnAction_EndRecording(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CInputMacroRecorderGOC)
COMPONENT_SIZE(CInputMacroRecorderGOC)
