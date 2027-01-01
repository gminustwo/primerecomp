#include "MetroidPrime/Components/CAudioSamplerProxyGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSampler.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NSamplerUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioSamplerProxy.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIControllerActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteActionPayload.hpp"
#include "rstl/optional_object.hpp"

COMPONENT_CASTS_SOURCE(CAudioSamplerProxyGOC, 0xfc397b56)

COMPONENT_TYPE_SOURCE(CAudioSamplerProxyGOC, 0xfc397b56)

COMPONENT_INTERFACE_SOURCE(CAudioSamplerProxyGOC, 0xfc397b56)

CAudioSamplerProxyGOC::CAudioSamplerProxyGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAudioSamplerProxyGOC::~CAudioSamplerProxyGOC() {}

NScriptMsg::EScriptAction CAudioSamplerProxyGOC::GetNoteOnAction() {
  return NScriptMsg::EScriptAction{0xacd0a42a};
}

NScriptMsg::EScriptAction CAudioSamplerProxyGOC::GetNoteOffAction() {
  return NScriptMsg::EScriptAction{0xacf688a0};
}

NScriptMsg::EScriptAction CAudioSamplerProxyGOC::GetControllerChangeAction() {
  return NScriptMsg::EScriptAction{0xc2496ba1};
}

void CAudioSamplerProxyGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EstablishMIDICallback(mgr);
  }
}

void CAudioSamplerProxyGOC::EstablishMIDICallback(CStateManager& mgr) {
  mCallback.reset();
  const SLdrAudioSamplerProxy& properties = Properties< SLdrAudioSamplerProxy >();
  if (properties.x1c_) {
    mCallback = mgr.MusicManager()->RegisterMIDIChannelCallback(
        mgr, AsReal(properties.xc_), properties.x8_,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CAudioSamplerProxyGOC::OnMIDIChannelEvent));
  }
}

void CAudioSamplerProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EstablishMIDICallback(mgr);
  } else {
    CAudioManager::AudioSampler().AllNotesOff(0);
    mCallback.reset();
  }
}

void CAudioSamplerProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CAudioManager::AudioSampler().AllNotesOff(0);
  mCallback.reset();
}

uint CAudioSamplerProxyGOC::AdjustNoteNumber(uint note) const {
  int number = int(Properties< SLdrAudioSamplerProxy >().x14_ + note);
  number = number < 127 ? number : 127;
  return uint(number > 0 ? number : 0);
}

uint CAudioSamplerProxyGOC::AdjustChannel(uint channel) const {
  const int own = int(Properties< SLdrAudioSamplerProxy >().x10_);
  return own > 0 ? uint(own - 1) : channel;
}

void CAudioSamplerProxyGOC::PlayNote(const CAudioMIDI::SNote& note) {
  const rstl::optional_object< CVector3f > position = NSamplerUtils::GetPlaybackPosition(
      EAudioSamplerPositionSource(Properties< SLdrAudioSamplerProxy >().mAudioSamplerPositionSource), this, nullptr);
  CAudioManager::AudioSampler().PlayNote(note, position, CObjectId::Invalid());
}

void CAudioSamplerProxyGOC::StopNote(const CAudioMIDI::SNote& note) {
  CAudioManager::AudioSampler().StopNote(note);
}

void CAudioSamplerProxyGOC::OnAction_NoteOn(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrMIDINoteActionPayload& payload) {
  CAudioMIDI::SNote note;
  note.mTrack = uchar(payload.xc_);
  note.mChannel = uchar(AdjustChannel(uchar(payload.x8_)));
  note.mKey = uchar(AdjustNoteNumber(payload.x10_));
  note.mVelocity = uchar(payload.x14_);
  const rstl::optional_object< CVector3f > position = NSamplerUtils::GetPlaybackPosition(
      EAudioSamplerPositionSource(Properties< SLdrAudioSamplerProxy >().mAudioSamplerPositionSource), this,
      mgr.GetObjectManager().GetComponentById(msg.GetSender()));
  CAudioManager::AudioSampler().PlayNote(note, position, CObjectId::Invalid());
}

void CAudioSamplerProxyGOC::OnAction_NoteOff(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrMIDINoteActionPayload& payload) {
  CAudioMIDI::SNote note;
  note.mTrack = uchar(payload.xc_);
  note.mChannel = uchar(AdjustChannel(uchar(payload.x8_)));
  note.mKey = uchar(AdjustNoteNumber(payload.x10_));
  note.mVelocity = uchar(payload.x14_);
  StopNote(note);
}

void CAudioSamplerProxyGOC::OnAction_ControllerChange(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrMIDIControllerActionPayload& payload) {
  CAudioManager::AudioSampler().SetCC(uchar(AdjustChannel(payload.x8_)), payload.xc_, payload.x10_);
}

void CAudioSamplerProxyGOC::OnAction_AllNotesOff(CStateManager& mgr, const CScriptMsg& msg) {
  CAudioManager::AudioSampler().AllNotesOff(uchar(AdjustChannel(0)));
}

void CAudioSamplerProxyGOC::OnAction_ResetControllers(CStateManager& mgr, const CScriptMsg& msg) {
  CAudioManager::AudioSampler().ResetControllers(uchar(AdjustChannel(0)));
}

void CAudioSamplerProxyGOC::OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event) {
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn: {
    CAudioMIDI::SNote note = event.GetNote();
    note.mKey = uchar(AdjustNoteNumber(note.mKey));
    note.mChannel = uchar(AdjustChannel(note.mChannel));
    PlayNote(note);
    break;
  }
  case CMIDIEvent::kT_NoteOff: {
    CAudioMIDI::SNote note = event.GetNote();
    note.mKey = uchar(AdjustNoteNumber(note.mKey));
    note.mChannel = uchar(AdjustChannel(note.mChannel));
    StopNote(note);
    break;
  }
  case CMIDIEvent::kT_CC:
    CAudioManager::AudioSampler().SetCC(uchar(AdjustChannel(event.GetChannel())), event.GetController(),
                                         event.GetData() & 0xffffff);
    break;
  case CMIDIEvent::kT_Pitch:
    CAudioManager::AudioSampler().SetPitchWheel(uchar(AdjustChannel(event.GetChannel())), event.GetData());
    break;
  case CMIDIEvent::kT_ProgramChange:
    CAudioManager::AudioSampler().SelectPatch(uchar(AdjustChannel(event.GetChannel())), uchar(event.GetData()));
    break;
  case CMIDIEvent::kT_AfterTouch:
    CAudioManager::AudioSampler().SetAfterTouch(uchar(AdjustChannel(event.GetChannel())), event.GetController(),
                                                 event.GetData() & 0xffffff);
    break;
  case CMIDIEvent::kT_Pressure:
    CAudioManager::AudioSampler().SetChannelPressure(uchar(AdjustChannel(event.GetChannel())), event.GetData());
    break;
  default:
    break;
  }
}

void CAudioSamplerProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xa0946f9c:
    OnAction_ResetControllers(mgr, msg);
    break;
  case 0xacd0a42a:
    OnAction_NoteOn(mgr, msg, PayloadOf< SLdrMIDINoteActionPayload >(msg));
    break;
  case 0xacf688a0:
    OnAction_NoteOff(mgr, msg, PayloadOf< SLdrMIDINoteActionPayload >(msg));
    break;
  case 0xc2496ba1:
    OnAction_ControllerChange(mgr, msg, PayloadOf< SLdrMIDIControllerActionPayload >(msg));
    break;
  case 0xf82a2601:
    OnAction_AllNotesOff(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CAudioSamplerProxyGOC)
COMPONENT_SIZE(CAudioSamplerProxyGOC)
