#include "MetroidPrime/Components/CSettingsMenuManagerGOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CLabelGOC.hpp"
#include "MetroidPrime/Components/CUIListViewGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLabelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrStringActionPayload.hpp"

static const NScriptMsg::EScriptEvent skSE_Saved = {0x9ec0e2cf}; // the name is a guess

static inline void ShowLabel(CStateManager& mgr, CLabelGOC& label, const rstl::string& text) {
  SLdrLabelActionPayload payload;
  payload.x8_ = text;
  payload.x2c_ = true;
  payload.x20_ = CDataEnumValue::Invalid();
  label.ShowLabelEvent(mgr, payload);
}

COMPONENT_CASTS_SOURCE(CSettingsMenuManagerGOC, 0x91666769)

CSettingsMenuManagerGOC::CSettingsMenuManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CSettingsMenuManagerGOC::Think)
, mPageLeftLabel(kInvalidUniqueId)
, mPageRightLabel(kInvalidUniqueId)
, mIsSaving(false) {}

CSettingsMenuManagerGOC::~CSettingsMenuManagerGOC() {}

COMPONENT_TYPE_SOURCE(CSettingsMenuManagerGOC, 0x91666769)

COMPONENT_INTERFACE_SOURCE(CSettingsMenuManagerGOC, 0x91666769)

void CSettingsMenuManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x191b31c1:
    OnAction_ShowPageLeftButton(mgr, msg, PayloadOf< SLdrStringActionPayload >(msg));
    break;
  case 0x2ae8138f:
    OnAction_SaveGame(mgr, msg);
    break;
  case 0x3911fcc9:
    OnAction_HidePageRightButton(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x477915cc:
    OnAction_ShowPageRightButton(mgr, msg, PayloadOf< SLdrStringActionPayload >(msg));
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
  case 0x5b1fb98d:
    OnAction_SaveGameAtPoint(mgr, msg);
    break;
  case 0x6189d7ca:
    OnAction_HidePageLeftButton(mgr, msg);
    break;
  case 0x73f0b177:
    OnAction_ClosePauseMenu(mgr, msg);
    break;
  case 0xb7387b2b:
    OnAction_QuitGame(mgr, msg);
    break;
  case 0xbc74c1bd:
    OnAction_SetupPauseMenu(mgr, msg);
    break;
  }
}

void CSettingsMenuManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CSettingsMenuManagerGOC::OnAction_SetupPauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameInstanceState()->PauseState().SetShouldDraw(mgr, true);
}

void CSettingsMenuManagerGOC::OnAction_ClosePauseMenu(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameInstanceState()->PauseState().SetShouldDraw(mgr, false);
}

void CSettingsMenuManagerGOC::OnAction_SaveGame(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameState().PlayerState().CommitInventory(NPlayerState::EPersistenceLevel(3));
  mgr.StartAutoSave();
  SetIsSaving(true);
}

void CSettingsMenuManagerGOC::OnAction_SaveGameAtPoint(CStateManager& mgr, const CScriptMsg& msg) {
  if (const CPlayerInstanceStateMPT* const player = mgr.GetGameInstanceState()->GetPlayerState()) {
    const CObjectId savePoint = player->GetSavePointId();
    mgr.GameState().PreSave(savePoint);
    mgr.GameState().PlayerState().CommitInventory(NPlayerState::EPersistenceLevel(3));
    mgr.StartAutoSave();
    SetIsSaving(true);
  }
}

void CSettingsMenuManagerGOC::OnAction_QuitGame(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameInstanceState()->QuitGame(NGameInstanceState::EQuitReason(2));
}

void CSettingsMenuManagerGOC::OnAction_ShowPageLeftButton(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload) {
  if (CLabelGOC* const label = Label(mgr, mPageLeftLabel)) {
    ShowLabel(mgr, *label, payload.x8_);
  }
}

void CSettingsMenuManagerGOC::OnAction_ShowPageRightButton(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload) {
  if (CLabelGOC* const label = Label(mgr, mPageRightLabel)) {
    ShowLabel(mgr, *label, payload.x8_);
  }
}

void CSettingsMenuManagerGOC::OnAction_HidePageLeftButton(CStateManager& mgr, const CScriptMsg& msg) {
  if (CLabelGOC* const label = Label(mgr, mPageLeftLabel)) {
    label->HideLabelEvent(mgr);
  }
}

void CSettingsMenuManagerGOC::OnAction_HidePageRightButton(CStateManager& mgr, const CScriptMsg& msg) {
  if (CLabelGOC* const label = Label(mgr, mPageRightLabel)) {
    label->HideLabelEvent(mgr);
  }
}

void CSettingsMenuManagerGOC::Think(CStateManager& mgr, float dt) {
  if (mIsSaving && !mgr.IsAutoSaving()) {
    QueueScriptMsgs(skSE_Saved, mgr);
    SetIsSaving(false);
  }
}

void CSettingsMenuManagerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle();
}

void CSettingsMenuManagerGOC::UpdateThinkHandle() { mThinkSlot.SetActive(mIsSaving && IsReallyActive()); }

void CSettingsMenuManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkHandle(); }

void CSettingsMenuManagerGOC::SetIsSaving(bool saving) {
  mIsSaving = saving;
  UpdateThinkHandle();
}

CLabelGOC* CSettingsMenuManagerGOC::Label(CStateManager& mgr, TUniqueId id) const { return CLabelGOC::CastToPtr(mgr.ObjectManager().ComponentById(id)); }

CUIListViewGOC* CSettingsMenuManagerGOC::ListView(CStateManager& mgr, TUniqueId id) const { return CUIListViewGOC::CastToPtr(mgr.ObjectManager().ComponentById(id)); }

COMPONENT_CONSTRUCT(CSettingsMenuManagerGOC)
COMPONENT_SIZE(CSettingsMenuManagerGOC)
