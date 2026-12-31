#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CLoadGame.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrIntActionPayload;
struct SLdrSlotSelectActionPayload;
class CSaveSlotGOC;
class CTextPaneGOC;

// The screens for the saved games: picks, copies, erases and loads one.
class CFrontEndManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFrontEndManagerGOC);

  CFrontEndManagerGOC(SGOComponentInfo& info);
  ~CFrontEndManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SaveGameOptionsIfChanged(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDifficulty(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QuerySaveSlotStatus(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EraseSaveSlot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetupCopyConfirm(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetSlotScreenType(CStateManager& mgr, const CScriptMsg& msg,
                                  const SLdrSlotSelectActionPayload& payload);
  void OnAction_QueryPasteSlotStatus(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QuerySaveSlotIndex(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CopySaveSlot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DeleteSaveData(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_LoadSaveData(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetupEraseConfirm(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RetrySaveData(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DEBUG_ClearSaveData(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_HighlightSaveSlot(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_LoadSaveSlot(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void SetCurrentSaveSlot(CStateManager& mgr, int slot);

  void SaveFileLoaded();

private:
  // The names of the values are guesses.
  enum EState {
    kS_Invalid = -1,
    kS_Idle,
    kS_FindLinks,
    kS_WaitForLoad,
    kS_LoadSaveData,
    kS_Failed,
    kS_StartSlot,
    kS_Rebooting
  };
  enum ESlotScreen { kSS_Select = 1, kSS_Paste = 2 };

  bool IsSaveSlotValid(int slot);
  CSaveSlotGOC* SaveSlot(CStateManager& mgr, TUniqueId id) const;
  CTextPaneGOC* TextPane(CStateManager& mgr, TUniqueId id) const;
  void HighlightSaveSlot(CStateManager& mgr, int slot);
  void SendSlotIndexEvent(CStateManager& mgr, int slot);
  void SendSlotStatusEvent(CStateManager& mgr, int slot);
  void RefreshLinks(CStateManager& mgr);
  void UpdateLoadGame(CStateManager& mgr, float dt);
  void UpdateSaveInfo(CStateManager& mgr);

  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CLoadGame > mLoadGame;
  int mSlotScreen; // ESlotScreen
  EState mState;
  NGameFlow::EGameFlowMessages mFlowMessage; // sent when the screen goes away
  rstl::reserved_vector< TUniqueId, 3 > mSaveSlotIds;
  TUniqueId mConfirmTextId;
  int mCurrentSlot;
  int mCopySlot;
  int mPasteSlot;
  bool mHasNewGameSlot;
};
CHECK_SIZEOF(CFrontEndManagerGOC, 0xc0);
