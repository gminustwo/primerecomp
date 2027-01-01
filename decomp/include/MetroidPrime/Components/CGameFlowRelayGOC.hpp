#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "types.h"

class CGameFlowRelayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGameFlowRelayGOC);

  CGameFlowRelayGOC(SGOComponentInfo& info);
  ~CGameFlowRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_OpenNewGameFE(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FrontEndClosed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PauseMenuLoaded(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartGameplay(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseNewGameFE(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenEndGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseFrontEnd(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenFrontEnd(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseScanComplete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EndGameFinished(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseEndGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenPauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenSavePointMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PauseMenuClosed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FrontEndLoaded(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenScanComplete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseSavePointMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EndGameplay(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenCinematic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClosePauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SavePointMenuClosed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseTutorial(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenTutorial(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseCinematic(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline void Relay(CStateManager& mgr, NGameFlow::EGameFlowMessages message) const;
};
CHECK_SIZEOF(CGameFlowRelayGOC, 0x40);
