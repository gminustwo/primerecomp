#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
struct SLdrLabelActionPayload;
struct SLdrTransitionActionPayload;
struct SLdrTutorialActionPayload;

struct SLdrLabelActionPayload;

class CUIRelayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CUIRelayGOC);

  CUIRelayGOC(SGOComponentInfo& info);
  ~CUIRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_HideLabel(CStateManager& mgr, const CScriptMsg& msg, const SLdrLabelActionPayload& payload);
  void OnAction_CloseTransition(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_KillTransition(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnablePause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendFilteredEvent(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_DisablePause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwapTransition(CStateManager& mgr, const CScriptMsg& msg, const SLdrTransitionActionPayload& payload);
  void OnAction_QueueTutorial(CStateManager& mgr, const CScriptMsg& msg, const SLdrTutorialActionPayload& payload);
  void OnAction_OpenTransition(CStateManager& mgr, const CScriptMsg& msg, const SLdrTransitionActionPayload& payload);
  void OnAction_ShowLabel(CStateManager& mgr, const CScriptMsg& msg, const SLdrLabelActionPayload& payload);

  void ShowLabel(CStateManager& mgr, const SLdrLabelActionPayload& payload);
  void HideLabel(CStateManager& mgr, const SLdrLabelActionPayload& payload);

private:
  bool mPauseDisabled; // by this one
};
CHECK_SIZEOF(CUIRelayGOC, 0x80);
