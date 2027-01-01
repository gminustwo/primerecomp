#include "MetroidPrime/Components/CHardwareProxyGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHardwareProxy.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Console = {0xb06cf56e};
static const NScriptMsg::EScriptEvent skSE_Handheld = {0xb3e74c5a};
static const NScriptMsg::EScriptEvent skSE_AudioDevice0 = {0xf7b7ac83};
static const NScriptMsg::EScriptEvent skSE_AudioDevice1 = {0x883203c1};
static const NScriptMsg::EScriptEvent skSE_AudioDevice2 = {0x0ce7e795};
static const NScriptMsg::EScriptEvent skSE_AudioDevice3 = {0x0f05cbb7};

COMPONENT_CASTS_SOURCE(CHardwareProxyGOC, 0xea6d58e8)

CHardwareProxyGOC::CHardwareProxyGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CHardwareProxyGOC::Think)
, mMode(NHardwareContext::EMode(-1))
, mAudioDevice(-1) {}

CHardwareProxyGOC::~CHardwareProxyGOC() {}

COMPONENT_TYPE_SOURCE(CHardwareProxyGOC, 0xea6d58e8)

COMPONENT_INTERFACE_SOURCE(CHardwareProxyGOC, 0xea6d58e8)

void CHardwareProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xbee43284:
    OnAction_QueryMode(mgr, msg);
    break;
  }
}

void CHardwareProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CHardwareProxyGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CHardwareProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CHardwareProxyGOC::OnAction_QueryMode(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueryHardwareMode(mgr);
  }
}

void CHardwareProxyGOC::Think(CStateManager& mgr, float dt) {
  if (UpdateHardwareMode()) {
    SignalHardwareMode(mgr);
  }
  if (UpdateAudioOutputDevice()) {
    SignalAudioOutputDevice(mgr);
  }
}

void CHardwareProxyGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive() && Properties< SLdrHardwareProxy >().x8_) {
    QueryHardwareMode(mgr);
    QueryAudioDevice(mgr);
  }
}

void CHardwareProxyGOC::QueryHardwareMode(CStateManager& mgr) {
  UpdateHardwareMode();
  SignalHardwareMode(mgr);
}

void CHardwareProxyGOC::QueryAudioDevice(CStateManager& mgr) {
  UpdateAudioOutputDevice();
  SignalAudioOutputDevice(mgr);
}

bool CHardwareProxyGOC::UpdateHardwareMode() {
  if (mMode == gpOsContext->GetHardwareMode()) {
    return false;
  }
  mMode = gpOsContext->GetHardwareMode();
  return true;
}

bool CHardwareProxyGOC::UpdateAudioOutputDevice() {
  if (mAudioDevice == CAudioManager::GetOutputDevice()) {
    return false;
  }
  mAudioDevice = CAudioManager::GetOutputDevice();
  return true;
}

void CHardwareProxyGOC::SignalHardwareMode(CStateManager& mgr) {
  switch (mMode) {
  case NHardwareContext::kM_Handheld:
    QueueScriptMsgs(skSE_Handheld, mgr);
    break;
  case NHardwareContext::kM_Console:
    QueueScriptMsgs(skSE_Console, mgr);
    break;
  }
}

void CHardwareProxyGOC::SignalAudioOutputDevice(CStateManager& mgr) {
  switch (mAudioDevice) {
  case 0:
    QueueScriptMsgs(skSE_AudioDevice0, mgr);
    break;
  case 1:
    QueueScriptMsgs(skSE_AudioDevice1, mgr);
    break;
  case 2:
    QueueScriptMsgs(skSE_AudioDevice2, mgr);
    break;
  case 3:
    QueueScriptMsgs(skSE_AudioDevice3, mgr);
    break;
  }
}

COMPONENT_CONSTRUCT(CHardwareProxyGOC)
COMPONENT_SIZE(CHardwareProxyGOC)
