#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// // Lets scripts tell the whole game what goes on, and tells them what it is told.
class CGameFlowHubGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGameFlowHubGOC);

  CGameFlowHubGOC(SGOComponentInfo& info);
  ~CGameFlowHubGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ExitGameplay(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnloadPauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitPauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterTutorial(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitTutorial(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterCinematic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterEndGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterNewGameFE(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterSavePointMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitEndGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterFrontEnd(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitCinematic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitSavePointMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResumeGameplay(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_LoadPauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitFrontEnd(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitNewGameFE(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ExitScanComplete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterPauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseSavePointMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnloadFrontEnd(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterGameplay(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnterScanComplete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClosePauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_LoadFrontEnd(CStateManager& mgr, const CScriptMsg& msg);

  void OnGameFlowMessage(CStateManager& mgr, NGameFlow::EGameFlowMessages message);

  void HandleGameFlowEvent(CStateManager& mgr, NGameFlow::EGameFlowEvents event);

private:
  rstl::single_ptr< ISlot > mMessageSlot;
};
CHECK_SIZEOF(CGameFlowHubGOC, 0x80);
