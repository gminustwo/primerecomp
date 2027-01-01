#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrStringActionPayload;

class CLabelGOC;
class CUIListViewGOC;

class CSettingsMenuManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSettingsMenuManagerGOC);

  CSettingsMenuManagerGOC(SGOComponentInfo& info);
  ~CSettingsMenuManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SaveGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetupPauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ShowPageLeftButton(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload);
  void OnAction_QuitGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ShowPageRightButton(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload);
  void OnAction_HidePageRightButton(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SaveGameAtPoint(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClosePauseMenu(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_HidePageLeftButton(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void UpdateThinkHandle();
  void SetIsSaving(bool saving);
  CLabelGOC* Label(CStateManager& mgr, TUniqueId id) const;
  CUIListViewGOC* ListView(CStateManager& mgr, TUniqueId id) const;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mPageLeftLabel;
  TUniqueId mPageRightLabel;
  bool mIsSaving;
};
CHECK_SIZEOF(CSettingsMenuManagerGOC, 0xc0);
