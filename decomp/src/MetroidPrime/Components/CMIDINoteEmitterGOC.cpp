#include "MetroidPrime/Components/CMIDINoteEmitterGOC.hpp"

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEmitter.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Responder = {0x4ddf528e};
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0x3aa4cc49};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {0xe21cff62};

COMPONENT_CASTS_SOURCE(CMIDINoteEmitterGOC, 0x4ca2e586)

COMPONENT_TYPE_SOURCE(CMIDINoteEmitterGOC, 0x4ca2e586)

COMPONENT_INTERFACE_SOURCE(CMIDINoteEmitterGOC, 0x4ca2e586)

void CMIDINoteEmitterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x9d4c36e8:
    OnAction_SendNoteOff(mgr, msg);
    break;
  case 0xa5f2356c:
    OnAction_SendNoteOn(mgr, msg);
    break;
  }
}

void CMIDINoteEmitterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CMIDINoteEmitterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CMIDINoteEmitterGOC::CMIDINoteEmitterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {
  CacheScriptData();
}

CMIDINoteEmitterGOC::~CMIDINoteEmitterGOC() {}

void CMIDINoteEmitterGOC::CacheScriptData() {
  const SLdrMIDINoteEmitter& from = Properties< SLdrMIDINoteEmitter >();
  mNote.mChannel = from.x8_;
  mNote.mKey = from.xc_;
  mNote.mVelocity = from.x10_;
}

void CMIDINoteEmitterGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
}

void CMIDINoteEmitterGOC::OnAction_SendNoteOn(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_NoteOn, mgr);
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOn(0, mNote, 0.f));
  }
}

void CMIDINoteEmitterGOC::OnAction_SendNoteOff(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_NoteOff, mgr);
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOff(0, mNote, 0.f));
  }
}

COMPONENT_CONSTRUCT(CMIDINoteEmitterGOC)
COMPONENT_SIZE(CMIDINoteEmitterGOC)
