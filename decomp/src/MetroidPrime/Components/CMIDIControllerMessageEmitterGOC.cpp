#include "MetroidPrime/Components/CMIDIControllerMessageEmitterGOC.hpp"

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIControllerMessageEmitter.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_ValueSent = {0x6f0d83f9};
static const NScriptMsg::EScriptLink skSL_Responder = {0xe4c284e2};

// Controllers that are only on or off.
static inline bool IsSwitch(int controller) {
  switch (controller) {
  case 3:
  case 64:
  case 65:
  case 84:
  case 120:
  case 121:
  case 123:
    return true;
  default:
    return false;
  }
}

COMPONENT_CASTS_SOURCE(CMIDIControllerMessageEmitterGOC, 0x9d97d9c1)

COMPONENT_TYPE_SOURCE(CMIDIControllerMessageEmitterGOC, 0x9d97d9c1)

COMPONENT_INTERFACE_SOURCE(CMIDIControllerMessageEmitterGOC, 0x9d97d9c1)

void CMIDIControllerMessageEmitterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1a03bc61:
    OnAction_ControllerOnWithPayload(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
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
  case 0x4bfec80e:
    OnAction_ControllerOn(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x7a3959bb:
    OnAction_ControllerOff(mgr, msg);
    break;
  }
}

CMIDIControllerMessageEmitterGOC::CMIDIControllerMessageEmitterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mOn(false)
, mHasPayloadValue(false) {}

CMIDIControllerMessageEmitterGOC::~CMIDIControllerMessageEmitterGOC() {}

void CMIDIControllerMessageEmitterGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
}

void CMIDIControllerMessageEmitterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mOn) {
    if (IsReallyActive()) {
      SendControllerValue(mgr, GetControllerValue());
    } else {
      SendControllerValue(mgr, 0);
    }
  }
}

void CMIDIControllerMessageEmitterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mOn) {
    SendControllerValue(mgr, 0);
  }
  mOn = false;
}

void CMIDIControllerMessageEmitterGOC::OnAction_ControllerOn(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mOn = true;
    mHasPayloadValue = false;
    SendControllerValue(mgr, GetControllerValue());
  }
}

void CMIDIControllerMessageEmitterGOC::OnAction_ControllerOnWithPayload(CStateManager& mgr, const CScriptMsg& msg,
                                                                        const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    mOn = true;
    mPayloadValue = payload.x8_;
    mHasPayloadValue = true;
    SendControllerValue(mgr, payload.x8_);
  }
}

void CMIDIControllerMessageEmitterGOC::OnAction_ControllerOff(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendControllerValue(mgr, 0);
    mOn = false;
    mHasPayloadValue = false;
  }
}

void CMIDIControllerMessageEmitterGOC::SendControllerValue(CStateManager& mgr, int value) {
  const SLdrMIDIControllerMessageEmitter& properties = Properties< SLdrMIDIControllerMessageEmitter >();
  QueueScriptMsgs(skSE_ValueSent, mgr);
  mResponders.BroadcastChannelMessage(
      mgr, GetUniqueId(),
      CMIDIEvent::FromCC(0, uchar(properties.x8_), uchar(properties.mMIDIControllerMessage), value, 0.f));
}

int CMIDIControllerMessageEmitterGOC::GetControllerValue() {
  if (mHasPayloadValue) {
    return mPayloadValue;
  }
  const SLdrMIDIControllerMessageEmitter& properties = Properties< SLdrMIDIControllerMessageEmitter >();
  return IsSwitch(int(properties.mMIDIControllerMessage)) ? 127 : int(properties.x10_);
}

COMPONENT_CONSTRUCT(CMIDIControllerMessageEmitterGOC)
COMPONENT_SIZE(CMIDIControllerMessageEmitterGOC)
