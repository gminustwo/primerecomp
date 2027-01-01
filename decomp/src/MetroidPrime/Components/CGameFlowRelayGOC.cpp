#include "MetroidPrime/Components/CGameFlowRelayGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"

COMPONENT_CASTS_SOURCE(CGameFlowRelayGOC, 0x70292d3d)

CGameFlowRelayGOC::CGameFlowRelayGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CGameFlowRelayGOC::~CGameFlowRelayGOC() {}

COMPONENT_TYPE_SOURCE(CGameFlowRelayGOC, 0x70292d3d)

COMPONENT_INTERFACE_SOURCE(CGameFlowRelayGOC, 0x70292d3d)

void CGameFlowRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x493b53b:
    OnAction_PauseMenuClosed(mgr, msg);
    break;
  case 0x151ee9dc:
    OnAction_ClosePauseMenu(mgr, msg);
    break;
  case 0x240f04fb:
    OnAction_OpenCinematic(mgr, msg);
    break;
  case 0x24b856e4:
    OnAction_EndGameFinished(mgr, msg);
    break;
  case 0x30bac87c:
    OnAction_OpenSavePointMenu(mgr, msg);
    break;
  case 0x30e0162c:
    OnAction_SavePointMenuClosed(mgr, msg);
    break;
  case 0x36e7f5f9:
    OnAction_OpenTutorial(mgr, msg);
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
  case 0x52640471:
    OnAction_OpenPauseMenu(mgr, msg);
    break;
  case 0x61484edb:
    OnAction_PauseMenuLoaded(mgr, msg);
    break;
  case 0x631a8a76:
    OnAction_CloseFrontEnd(mgr, msg);
    break;
  case 0x6bea68a9:
    OnAction_CloseScanComplete(mgr, msg);
    break;
  case 0x79e06f52:
    OnAction_StartGameplay(mgr, msg);
    break;
  case 0x7bd76b23:
    OnAction_FrontEndLoaded(mgr, msg);
    break;
  case 0x829cae75:
    OnAction_FrontEndClosed(mgr, msg);
    break;
  case 0x8d1d0a9a:
    OnAction_CloseEndGame(mgr, msg);
    break;
  case 0x9c492474:
    OnAction_CloseSavePointMenu(mgr, msg);
    break;
  case 0xad5cf5c6:
    OnAction_CloseCinematic(mgr, msg);
    break;
  case 0xb2ecca50:
    OnAction_OpenNewGameFE(mgr, msg);
    break;
  case 0xbb35a3ff:
    OnAction_CloseNewGameFE(mgr, msg);
    break;
  case 0xcc27b176:
    OnAction_OpenScanComplete(mgr, msg);
    break;
  case 0xdf25713f:
    OnAction_OpenEndGame(mgr, msg);
    break;
  case 0xe46d2582:
    OnAction_OpenFrontEnd(mgr, msg);
    break;
  case 0xf67a1b2a:
    OnAction_EndGameplay(mgr, msg);
    break;
  case 0xf8ff0d9f:
    OnAction_CloseTutorial(mgr, msg);
    break;
  }
}

void CGameFlowRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CGameFlowRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

inline void CGameFlowRelayGOC::Relay(CStateManager& mgr, NGameFlow::EGameFlowMessages message) const {
  if (IsReallyActive()) {
    mgr.GameInstanceState()->GameFlowRequests().QueueGameFlowMessage(message);
  }
}

void CGameFlowRelayGOC::OnAction_StartGameplay(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown0);
}

void CGameFlowRelayGOC::OnAction_EndGameplay(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown1);
}

void CGameFlowRelayGOC::OnAction_OpenPauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown2);
}

void CGameFlowRelayGOC::OnAction_ClosePauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown3);
}

void CGameFlowRelayGOC::OnAction_OpenScanComplete(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown4);
}

void CGameFlowRelayGOC::OnAction_CloseScanComplete(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown5);
}

void CGameFlowRelayGOC::OnAction_OpenSavePointMenu(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown6);
}

void CGameFlowRelayGOC::OnAction_CloseSavePointMenu(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown7);
}

void CGameFlowRelayGOC::OnAction_OpenTutorial(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown8);
}

void CGameFlowRelayGOC::OnAction_CloseTutorial(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown9);
}

void CGameFlowRelayGOC::OnAction_OpenCinematic(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown10);
}

void CGameFlowRelayGOC::OnAction_CloseCinematic(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown11);
}

void CGameFlowRelayGOC::OnAction_OpenFrontEnd(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown12);
}

void CGameFlowRelayGOC::OnAction_CloseFrontEnd(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown13);
}

void CGameFlowRelayGOC::OnAction_OpenNewGameFE(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown14);
}

void CGameFlowRelayGOC::OnAction_CloseNewGameFE(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown15);
}

void CGameFlowRelayGOC::OnAction_OpenEndGame(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown16);
}

void CGameFlowRelayGOC::OnAction_CloseEndGame(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown17);
}

void CGameFlowRelayGOC::OnAction_PauseMenuLoaded(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown18);
}

void CGameFlowRelayGOC::OnAction_PauseMenuClosed(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown19);
}

void CGameFlowRelayGOC::OnAction_SavePointMenuClosed(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown20);
}

void CGameFlowRelayGOC::OnAction_FrontEndLoaded(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown21);
}

void CGameFlowRelayGOC::OnAction_FrontEndClosed(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown22);
}

void CGameFlowRelayGOC::OnAction_EndGameFinished(CStateManager& mgr, const CScriptMsg& msg) {
  Relay(mgr, NGameFlow::kGFM_Unknown23);
}

COMPONENT_CONSTRUCT(CGameFlowRelayGOC)
COMPONENT_SIZE(CGameFlowRelayGOC)
