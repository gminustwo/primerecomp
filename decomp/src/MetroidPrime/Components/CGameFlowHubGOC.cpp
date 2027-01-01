#include "MetroidPrime/Components/CGameFlowHubGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"

static NGameFlow::EGameFlowState StateAfter(NGameFlow::EGameFlowEvents event) {
  switch (event) {
  case NGameFlow::kGFE_EnterGameplay:
  case NGameFlow::kGFE_ResumeGameplay:
    return NGameFlow::kGFS_Gameplay;
  case NGameFlow::kGFE_EnterPauseMenu:
    return NGameFlow::kGFS_PauseMenu;
  case NGameFlow::kGFE_EnterScanComplete:
    return NGameFlow::kGFS_ScanComplete;
  case NGameFlow::kGFE_EnterSavePointMenu:
    return NGameFlow::kGFS_SavePointMenu;
  case NGameFlow::kGFE_EnterTutorial:
    return NGameFlow::kGFS_Tutorial;
  case NGameFlow::kGFE_EnterCinematic:
    return NGameFlow::kGFS_Cinematic;
  case NGameFlow::kGFE_EnterFrontEnd:
    return NGameFlow::kGFS_FrontEnd;
  case NGameFlow::kGFE_EnterNewGameFE:
    return NGameFlow::kGFS_NewGameFE;
  case NGameFlow::kGFE_EnterEndGame:
    return NGameFlow::kGFS_EndGame;
  default:
    return NGameFlow::kGFS_None;
  }
}

COMPONENT_CASTS_SOURCE(CGameFlowHubGOC, 0x46b12081)

CGameFlowHubGOC::CGameFlowHubGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CGameFlowHubGOC, 0x46b12081)

COMPONENT_INTERFACE_SOURCE(CGameFlowHubGOC, 0x46b12081)

void CGameFlowHubGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x5dc3253:
    OnAction_EnterScanComplete(mgr, msg);
    break;
  case 0xa4c6c53:
    OnAction_ExitTutorial(mgr, msg);
    break;
  case 0xb4421ab:
    OnAction_LoadPauseMenu(mgr, msg);
    break;
  case 0x2c710de4:
    OnAction_EnterTutorial(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4277e8a5:
    OnAction_CloseSavePointMenu(mgr, msg);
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
  case 0x5cf8d4bb:
    OnAction_ExitScanComplete(mgr, msg);
    break;
  case 0x6b0903a0:
    OnAction_EnterEndGame(mgr, msg);
    break;
  case 0x6b9f93da:
    OnAction_EnterNewGameFE(mgr, msg);
    break;
  case 0x6c2e3c96:
    OnAction_EnterGameplay(mgr, msg);
    break;
  case 0x6e10639d:
    OnAction_LoadFrontEnd(mgr, msg);
    break;
  case 0x8d6c4663:
    OnAction_EnterSavePointMenu(mgr, msg);
    break;
  case 0x922b11ed:
    OnAction_ExitCinematic(mgr, msg);
    break;
  case 0x9264dc4b:
    OnAction_UnloadFrontEnd(mgr, msg);
    break;
  case 0x96c02998:
    OnAction_UnloadPauseMenu(mgr, msg);
    break;
  case 0x98a1207c:
    OnAction_ExitFrontEnd(mgr, msg);
    break;
  case 0xa6e6b83e:
    OnAction_ResumeGameplay(mgr, msg);
    break;
  case 0xaa07cad0:
    OnAction_ExitPauseMenu(mgr, msg);
    break;
  case 0xaca5035d:
    OnAction_ExitEndGame(mgr, msg);
    break;
  case 0xb60e35b3:
    OnAction_EnterPauseMenu(mgr, msg);
    break;
  case 0xbc5281fc:
    OnAction_ExitSavePointMenu(mgr, msg);
    break;
  case 0xd29e7aa5:
    OnAction_EnterCinematic(mgr, msg);
    break;
  case 0xd4fb4139:
    OnAction_ExitGameplay(mgr, msg);
    break;
  case 0xe61fe6c1:
    OnAction_ClosePauseMenu(mgr, msg);
    break;
  case 0xf3d01906:
    OnAction_EnterFrontEnd(mgr, msg);
    break;
  case 0xf71768cc:
    OnAction_ExitNewGameFE(mgr, msg);
    break;
  }
}

void CGameFlowHubGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CGameFlowHubGOC::~CGameFlowHubGOC() {}

void CGameFlowHubGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mMessageSlot.reset();
}

void CGameFlowHubGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  mMessageSlot = mgr.Signals().mGameFlowMessage.Connect(
      TFunctorR< void, CStateManager&, const NGameFlow::EGameFlowMessages >(this, &CGameFlowHubGOC::OnGameFlowMessage));
}

void CGameFlowHubGOC::OnGameFlowMessage(CStateManager& mgr, NGameFlow::EGameFlowMessages message) {
  if (IsReallyActive()) {
    static const NScriptMsg::EScriptEvent skEvents[] = {
        {0x6d7300c6}, {0xdc46a329}, {0x7138c717}, {0x279fd9e3}, {0x869036f4}, {0xbf1129ae}, {0xed9d2adf}, {0x386f76fd},
        {0x4b56b42},  {0x9b5a48ac}, {0xde18dadc}, {0xabf6425e}, {0xf080b9bf}, {0xb3a9cde2}, {0xa2c7e11f}, {0x1888d140},
        {0xa1406691}, {0x22e3df13}, {0x4d2ba8d3}, {0xa1721114}, {0xcb1cd700}, {0x893a776f}, {0x40767735}, {0x2040224f},
    };
    QueueScriptMsgs(skEvents[message], mgr);
  }
}

void CGameFlowHubGOC::HandleGameFlowEvent(CStateManager& mgr, NGameFlow::EGameFlowEvents event) {
  if (IsReallyActive()) {
    mgr.GameInstanceState()->GameFlowRequests().QueueGameFlowEvent(mgr, event);
    const NGameFlow::EGameFlowState state = StateAfter(event);
    mgr.GameInstanceState()->GameFlowState(mgr) = state;
  }
}

void CGameFlowHubGOC::OnAction_EnterGameplay(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterGameplay);
}

void CGameFlowHubGOC::OnAction_ResumeGameplay(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ResumeGameplay);
}

void CGameFlowHubGOC::OnAction_ExitGameplay(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitGameplay);
}

void CGameFlowHubGOC::OnAction_EnterPauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterPauseMenu);
}

void CGameFlowHubGOC::OnAction_ClosePauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ClosePauseMenu);
}

void CGameFlowHubGOC::OnAction_ExitPauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitPauseMenu);
}

void CGameFlowHubGOC::OnAction_EnterScanComplete(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterScanComplete);
}

void CGameFlowHubGOC::OnAction_ExitScanComplete(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitScanComplete);
}

void CGameFlowHubGOC::OnAction_EnterSavePointMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterSavePointMenu);
}

void CGameFlowHubGOC::OnAction_CloseSavePointMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_CloseSavePointMenu);
}

void CGameFlowHubGOC::OnAction_ExitSavePointMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitSavePointMenu);
}

void CGameFlowHubGOC::OnAction_EnterTutorial(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterTutorial);
}

void CGameFlowHubGOC::OnAction_ExitTutorial(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitTutorial);
}

void CGameFlowHubGOC::OnAction_EnterCinematic(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterCinematic);
}

void CGameFlowHubGOC::OnAction_ExitCinematic(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitCinematic);
}

void CGameFlowHubGOC::OnAction_EnterFrontEnd(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterFrontEnd);
}

void CGameFlowHubGOC::OnAction_ExitFrontEnd(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitFrontEnd);
}

void CGameFlowHubGOC::OnAction_EnterNewGameFE(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterNewGameFE);
}

void CGameFlowHubGOC::OnAction_ExitNewGameFE(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitNewGameFE);
}

void CGameFlowHubGOC::OnAction_EnterEndGame(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_EnterEndGame);
}

void CGameFlowHubGOC::OnAction_ExitEndGame(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_ExitEndGame);
}

void CGameFlowHubGOC::OnAction_LoadPauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_LoadPauseMenu);
}

void CGameFlowHubGOC::OnAction_UnloadPauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_UnloadPauseMenu);
}

void CGameFlowHubGOC::OnAction_LoadFrontEnd(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_LoadFrontEnd);
}

void CGameFlowHubGOC::OnAction_UnloadFrontEnd(CStateManager& mgr, const CScriptMsg& msg) {
  HandleGameFlowEvent(mgr, NGameFlow::kGFE_UnloadFrontEnd);
}

COMPONENT_CONSTRUCT(CGameFlowHubGOC)
COMPONENT_SIZE(CGameFlowHubGOC)
