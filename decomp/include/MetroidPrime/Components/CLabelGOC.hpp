#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CDataEnumValue;
class CTextPaneGOC;
class CUIWidgetGOC;
struct SLdrLabelActionPayload;

class CLabelGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLabelGOC);

  CLabelGOC(SGOComponentInfo& info);
  ~CLabelGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateThinkHandle();

  void ShowLabelEvent(CStateManager& mgr, const SLdrLabelActionPayload& payload);

  void HideLabelEvent(CStateManager& mgr);

  void ShowText(CStateManager& mgr, const rstl::string& text);

  void HideText(CStateManager& mgr);

  void ShowWidget(CStateManager& mgr);

  void HideWidget(CStateManager& mgr);

  void SetCommand(CStateManager& mgr, const CDataEnumValue& command);

  CTextPaneGOC* TextPane(CStateManager& mgr) const;

  CUIWidgetGOC* UIWidget(CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mTextPane;
  TUniqueId mWidget;
  bool mShown;
  float mTimeLeft; // 0 when it stays
};
CHECK_SIZEOF(CLabelGOC, 0xc0);
