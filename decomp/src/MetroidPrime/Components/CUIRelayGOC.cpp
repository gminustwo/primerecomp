#include "MetroidPrime/Components/CUIRelayGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLabelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTransitionActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTutorialActionPayload.hpp"

COMPONENT_CASTS_SOURCE(CUIRelayGOC, 0x2376de64)

CUIRelayGOC::CUIRelayGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mPauseDisabled(false) {}

CUIRelayGOC::~CUIRelayGOC() {}

COMPONENT_TYPE_SOURCE(CUIRelayGOC, 0x2376de64)

COMPONENT_INTERFACE_SOURCE(CUIRelayGOC, 0x2376de64)

void CUIRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xcd8551f:
    OnAction_HideLabel(mgr, msg, PayloadOf< SLdrLabelActionPayload >(msg));
    break;
  case 0x3fdd0401:
    OnAction_CloseTransition(mgr, msg);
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
  case 0x4d2a897d:
    OnAction_SendFilteredEvent(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x8176fa68:
    OnAction_QueueTutorial(mgr, msg, PayloadOf< SLdrTutorialActionPayload >(msg));
    break;
  case 0xa7469334:
    OnAction_DisablePause(mgr, msg);
    break;
  case 0xab8e9be9:
    OnAction_SwapTransition(mgr, msg, PayloadOf< SLdrTransitionActionPayload >(msg));
    break;
  case 0xaf2cd732:
    OnAction_OpenTransition(mgr, msg, PayloadOf< SLdrTransitionActionPayload >(msg));
    break;
  case 0xbb7b16d4:
    OnAction_KillTransition(mgr, msg);
    break;
  case 0xc9018f67:
    OnAction_EnablePause(mgr, msg);
    break;
  case 0xd0496c77:
    OnAction_ShowLabel(mgr, msg, PayloadOf< SLdrLabelActionPayload >(msg));
    break;
  }
}

void CUIRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CUIRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPauseDisabled) {
    mPauseDisabled = false;
    mgr.GameInstanceState()->PauseState().ReleasePause();
  }
}

void CUIRelayGOC::OnAction_ShowLabel(CStateManager& mgr, const CScriptMsg& msg, const SLdrLabelActionPayload& payload) {
  if (IsReallyActive()) {
    ShowLabel(mgr, payload);
  }
}

void CUIRelayGOC::OnAction_HideLabel(CStateManager& mgr, const CScriptMsg& msg, const SLdrLabelActionPayload& payload) {
  if (IsReallyActive()) {
    HideLabel(mgr, payload);
  }
}

void CUIRelayGOC::OnAction_EnablePause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mPauseDisabled) {
    mPauseDisabled = false;
    mgr.GameInstanceState()->PauseState().ReleasePause();
  }
}

void CUIRelayGOC::OnAction_DisablePause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mPauseDisabled) {
    mPauseDisabled = true;
    mgr.GameInstanceState()->PauseState().RequestPause();
  }
}

void CUIRelayGOC::OnAction_OpenTransition(CStateManager& mgr, const CScriptMsg& msg, const SLdrTransitionActionPayload& payload) {
  if (IsReallyActive()) {
    NUIRelayGOC::SUIProxyEventData data;
    data.mEvent = NUIRelayGOC::kUPE_OpenTransition;
    data.mTransition = SLdrTransitionActionPayload::MakeCopy(payload);
    mgr.EmitUIProxyEvent(data);
  }
}

void CUIRelayGOC::OnAction_CloseTransition(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.EmitUIProxyEvent(NUIRelayGOC::kUPE_CloseTransition);
  }
}

void CUIRelayGOC::OnAction_SwapTransition(CStateManager& mgr, const CScriptMsg& msg, const SLdrTransitionActionPayload& payload) {
  if (IsReallyActive()) {
    NUIRelayGOC::SUIProxyEventData data;
    data.mEvent = NUIRelayGOC::kUPE_SwapTransition;
    data.mTransition = SLdrTransitionActionPayload::MakeCopy(payload);
    mgr.EmitUIProxyEvent(data);
  }
}

void CUIRelayGOC::OnAction_KillTransition(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.EmitUIProxyEvent(NUIRelayGOC::kUPE_KillTransition);
  }
}

void CUIRelayGOC::OnAction_QueueTutorial(CStateManager& mgr, const CScriptMsg& msg, const SLdrTutorialActionPayload& payload) {
  if (IsReallyActive()) {
    NUIRelayGOC::SUIProxyEventData data;
    data.mEvent = NUIRelayGOC::kUPE_QueueTutorial;
    data.mTutorial = SLdrTutorialActionPayload::MakeCopy(payload);
    mgr.EmitUIProxyEvent(data);
  }
}

void CUIRelayGOC::OnAction_SendFilteredEvent(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    NUIRelayGOC::SUIProxyEventData data;
    data.mEvent = NUIRelayGOC::kUPE_FilteredEvent;
    data.mFilter = SLdrDataEnumValueActionPayload::MakeCopy(payload);
    mgr.EmitUIProxyEvent(data);
  }
}

void CUIRelayGOC::ShowLabel(CStateManager& mgr, const SLdrLabelActionPayload& payload) {
  NUIRelayGOC::SUIProxyEventData data;
  data.mEvent = NUIRelayGOC::kUPE_ShowLabel;
  data.mLabel = SLdrLabelActionPayload::MakeCopy(payload);
  mgr.EmitUIProxyEvent(data);
}

void CUIRelayGOC::HideLabel(CStateManager& mgr, const SLdrLabelActionPayload& payload) {
  NUIRelayGOC::SUIProxyEventData data;
  data.mEvent = NUIRelayGOC::kUPE_HideLabel;
  data.mLabel = SLdrLabelActionPayload::MakeCopy(payload);
  mgr.EmitUIProxyEvent(data);
}

COMPONENT_CONSTRUCT(CUIRelayGOC)
COMPONENT_SIZE(CUIRelayGOC)
