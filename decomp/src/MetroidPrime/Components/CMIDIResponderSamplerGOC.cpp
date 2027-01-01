#include "MetroidPrime/Components/CMIDIResponderSamplerGOC.hpp"

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioSamplerGOC.hpp"
#include "MetroidPrime/NMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIChannelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIResponderSampler.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Sampler = {0x189dd766};
static const EComponentInterfaceType skSamplerInterface = EComponentInterfaceType(0xdc777c06);
static const EControllerMessage kCM_ResetAllControllers = EControllerMessage(0x79);
static const ESequenceSystemEvent kSSE_Unknown3 = ESequenceSystemEvent(3);
static const ESequenceSystemEvent kSSE_Unknown7 = ESequenceSystemEvent(7);

COMPONENT_CASTS_SOURCE(CMIDIResponderSamplerGOC, 0xf12e9c71)

COMPONENT_TYPE_SOURCE(CMIDIResponderSamplerGOC, 0xf12e9c71)

void CMIDIResponderSamplerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CMIDIResponderSamplerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x50a376b4:
    OnAction_SetChannel(mgr, msg, PayloadOf< SLdrMIDIChannelActionPayload >(msg));
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CMIDIResponderSamplerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CMIDIResponderSamplerGOC::CMIDIResponderSamplerGOC(SGOComponentInfo& info)
: IMIDIResponderGOC(info)
, mChannel(0) {
  mChannel = Properties< SLdrMIDIResponderSampler >().x30_;
}

CMIDIResponderSamplerGOC::~CMIDIResponderSamplerGOC() {}

void CMIDIResponderSamplerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSamplers.clear();
}

void CMIDIResponderSamplerGOC::OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg,
                                                   const SLdrMIDIChannelActionPayload& payload) {
  if (IsReallyActive()) {
    mChannel = payload.x8_;
  }
}

void CMIDIResponderSamplerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Sampler, skSamplerInterface, mSamplers);
}

void CMIDIResponderSamplerGOC::Enter(CStateManager& mgr, TUniqueId id) {}

static inline CAudioSamplerGOC* FindSampler(CStateManager& mgr, const TUniqueId& id) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  return component != nullptr ? CAudioSamplerGOC::CastToPtr(component) : nullptr;
}

void CMIDIResponderSamplerGOC::Leave(CStateManager& mgr, TUniqueId id) {
  if (IsReallyActive()) {
    for (const TUniqueId& sampler : mSamplers) {
      if (CAudioSamplerGOC* const component = FindSampler(mgr, sampler)) {
        component->SetCC(kCM_AllNotesOff, 0);
        component->SetCC(kCM_ResetAllControllers, 0);
      }
    }
  }
}

void CMIDIResponderSamplerGOC::ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (!IsReallyActive() || (mChannel != 0 && mChannel != event.GetChannel())) {
    return;
  }
  if (event.GetType() == CMIDIEvent::kT_NoteOn || event.GetType() == CMIDIEvent::kT_NoteOff) {
    const SLdrMIDIResponderSampler& data = Properties< SLdrMIDIResponderSampler >();
    if (!data.x8_.empty() && !NMIDINoteEventCriteria::match_criterion_array(data.x8_, event.GetNote())) {
      return;
    }
  }
  SendChannelEventToLinkedGOCs(mgr, id, event);
}

void CMIDIResponderSamplerGOC::SendChannelEventToLinkedGOCs(CStateManager& mgr, TUniqueId id,
                                                            const CMIDIEvent& event) const {
  for (const TUniqueId& sampler : mSamplers) {
    if (CAudioSamplerGOC* const component = FindSampler(mgr, sampler)) {
      component->AcceptMIDIEvent(mgr, event, id);
    }
  }
}

void CMIDIResponderSamplerGOC::ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (IsReallyActive()) {
    SendSystemEventToLinkedGOCs(mgr, id, event);
  }
}

void CMIDIResponderSamplerGOC::SendSystemEventToLinkedGOCs(CStateManager& mgr, TUniqueId id,
                                                           const CMIDIEvent& event) const {
  const ESequenceSystemEvent type = event.GetSystemEvent();
  if (type == kSSE_Unknown3 || type == kSSE_Unknown7) {
    SendChannelEventToLinkedGOCs(mgr, id, event);
  }
}

COMPONENT_CONSTRUCT(CMIDIResponderSamplerGOC)
COMPONENT_SIZE(CMIDIResponderSamplerGOC)
