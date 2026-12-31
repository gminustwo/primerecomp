#include "MetroidPrime/Components/CMIDIRetronomeGOC.hpp"

#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CMIDISequenceGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIChannelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIRetronome.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Responder = {0xd622a0ab};
static const NScriptMsg::EScriptLink skSL_Sequence = {0x4b401127};
static const NScriptMsg::EScriptEvent skSE_None = {0};
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0xf7067b1b};
static const NScriptMsg::EScriptEvent skSE_NoteOnIf = {0x839bb8f4};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {0x2b3c7f42};
static const NScriptMsg::EScriptEvent skSE_NoteOffIf = {0x16a480};
static const NScriptMsg::EScriptEvent skSE_Controller = {0xc95193cd};
static const NScriptMsg::EScriptEvent skSE_Pitch = {0x7650c89e};
static const NScriptMsg::EScriptEvent skSE_ProgramChange = {0x79845925};
static const NScriptMsg::EScriptEvent skSE_AfterTouch = {0x6bb3027};
static const NScriptMsg::EScriptEvent skSE_Pressure = {0x1b5112fe};
static const NScriptMsg::EScriptEvent skSE_Beat = {0x11f93720};
static const NScriptMsg::EScriptEvent skSE_FirstBeat = {0xad619bf6};

// Without a list everything is listened to.
static inline bool IsListenedTo(const TSLdrVector< int >& list, int value) {
  return list.empty() || rstl::find(list.begin(), list.end(), value) != list.end();
}

COMPONENT_CASTS_SOURCE(CMIDIRetronomeGOC, 0x76aac155)

COMPONENT_TYPE_SOURCE(CMIDIRetronomeGOC, 0x76aac155)

COMPONENT_INTERFACE_SOURCE(CMIDIRetronomeGOC, 0x76aac155)

void CMIDIRetronomeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xf0c39004:
    OnAction_SetChannel(mgr, msg, PayloadOf< SLdrMIDIChannelActionPayload >(msg));
    break;
  }
}

CMIDIRetronomeGOC::CMIDIRetronomeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mChannel(Properties< SLdrMIDIRetronome >().x58_) {}

CMIDIRetronomeGOC::~CMIDIRetronomeGOC() {}

void CMIDIRetronomeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    StartListening(mgr);
  }
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
}

void CMIDIRetronomeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StartListening(mgr);
  } else {
    StopListening(mgr);
  }
}

void CMIDIRetronomeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  StopListening(mgr);
}

void CMIDIRetronomeGOC::OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrMIDIChannelActionPayload& payload) {
  if (IsReallyActive()) {
    StopListening(mgr);
    mChannel = payload.x8_;
    StartListening(mgr);
  }
}

void CMIDIRetronomeGOC::StartListening(CStateManager& mgr) {
  const ESequenceRhythm wanted = ESequenceRhythm(Properties< SLdrMIDIRetronome >().mSequenceRhythm);
  const ESequenceRhythm rhythm = wanted == kSR_None ? kSR_FirstBeat : wanted;
  const TUniqueId sequenceId =
      FindLinkedComponent(mgr.GetObjectManager(), skSL_Sequence, EComponentInterfaceType(0x18e10190));
  if (sequenceId == kInvalidUniqueId) {
    CMusicManager& music = *mgr.MusicManager();
    mChannelConnection = music.RegisterMIDIChannelCallback(
        mgr, AsReal(Properties< SLdrMIDIRetronome >().x5c_), mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIRetronomeGOC::OnMIDIChannelEvent));
    mSystemConnection = music.RegisterMIDISystemCallback(
        mgr, AsReal(Properties< SLdrMIDIRetronome >().x5c_), rhythm,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIRetronomeGOC::OnMIDISystemEvent));
  } else if (CMIDISequenceGOC* const sequence =
                 static_cast< CMIDISequenceGOC* >(mgr.ObjectManager().ComponentById(sequenceId))) {
    mChannelConnection = sequence->RegisterMIDIChannelCallback(
        mgr, AsReal(Properties< SLdrMIDIRetronome >().x5c_), mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIRetronomeGOC::OnMIDIChannelEvent));
    mSystemConnection = sequence->RegisterMIDISystemCallback(
        mgr, AsReal(Properties< SLdrMIDIRetronome >().x5c_), rhythm,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDIRetronomeGOC::OnMIDISystemEvent));
  }
}

void CMIDIRetronomeGOC::StopListening(CStateManager& mgr) {
  mChannelConnection.reset();
  mSystemConnection.reset();
}

void CMIDIRetronomeGOC::OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (event.GetType() == CMIDIEvent::kT_System || (mChannel != 0 && mChannel != event.GetChannel())) {
    return;
  }
  bool pass = true;
  if (event.GetType() == CMIDIEvent::kT_NoteOn || event.GetType() == CMIDIEvent::kT_NoteOff) {
    const SLdrMIDIRetronome& info = Properties< SLdrMIDIRetronome >();
    pass = IsListenedTo(info.x30_, event.GetNote().mKey);
  } else if (event.GetType() == CMIDIEvent::kT_CC) {
    pass = IsListenedTo(Properties< SLdrMIDIRetronome >().x8_, event.GetController());
  }
  if (pass) {
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), event);
  }
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    OnNoteEvent(mgr, skSE_NoteOn, event.GetNote());
    break;
  case CMIDIEvent::kT_NoteOff:
    OnNoteEvent(mgr, skSE_NoteOff, event.GetNote());
    break;
  case CMIDIEvent::kT_CC:
    OnCC(mgr, event.GetChannel(), event.GetController(), event.GetData());
    break;
  case CMIDIEvent::kT_Pitch:
    QueueScriptMsgs(skSE_Pitch, mgr);
    break;
  case CMIDIEvent::kT_ProgramChange:
    QueueScriptMsgs(skSE_ProgramChange, mgr);
    break;
  case CMIDIEvent::kT_AfterTouch:
    QueueScriptMsgs(skSE_AfterTouch, mgr);
    break;
  case CMIDIEvent::kT_Pressure:
    QueueScriptMsgs(skSE_Pressure, mgr);
    break;
  default:
    break;
  }
}

void CMIDIRetronomeGOC::OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (event.GetType() != CMIDIEvent::kT_System) {
    return;
  }
  // What the ones without a name stand for isn't known.
  switch (int(event.GetSystemEvent())) {
  case 0:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xeece00a4}, mgr);
    break;
  case 1:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xdfa4c65c}, mgr);
    break;
  case 2:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xdaf524a6}, mgr);
    break;
  case 3:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0x76ad310d}, mgr);
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
    break;
  case 4:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0x150e220f}, mgr);
    break;
  case 5:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xaf6aa9c4}, mgr);
    break;
  case kSSE_Rhythm:
    OnMIDIRhythmEvent(mgr, event);
    break;
  case 7:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0x8a32e525}, mgr);
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
    break;
  case kSSE_PulseLength:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xe1abc70c}, mgr);
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
    break;
  case kSSE_KeySignature:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0x578afe54}, mgr);
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
    break;
  case kSSE_TimeSignature:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xf1461d1c}, mgr);
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
    break;
  case 11:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0x638fe51}, mgr);
    break;
  case 12:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0x55036d84}, mgr);
    break;
  }
}

void CMIDIRetronomeGOC::OnNoteEvent(CStateManager& mgr, NScriptMsg::EScriptEvent event, const CAudioMIDI::SNote& note) {
  const NScriptMsg::SOriginator originator(GetUniqueId());
  if (!IsListenedTo(Properties< SLdrMIDIRetronome >().x30_, note.mKey)) {
    return;
  }
  QueueScriptMsgs(event, mgr, originator);
  const rstl::rc_ptr< const SLdrActionPayload > payload;
  const SConnectionRange connections =
      GetConnectionRange(GetConditionalEvent(event), ETypedefInterfaceType(0xab15c81a));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrMIDINoteEventCriteria* const criterion =
        static_cast< const SLdrMIDINoteEventCriteria* >(it->mCriteria.get());
    if (criterion == nullptr || NMIDINoteEventCriteria::match_criterion(*criterion, note)) {
      QueueScriptMessagesForConnection(mgr, *it, payload, originator);
    }
  }
}

void CMIDIRetronomeGOC::OnCC(CStateManager& mgr, uchar channel, uchar controller, uint value) {
  if (IsListenedTo(Properties< SLdrMIDIRetronome >().x8_, controller)) {
    QueueScriptMsgs(skSE_Controller, mgr);
  }
}

void CMIDIRetronomeGOC::OnMIDIRhythmEvent(CStateManager& mgr, const CMIDIEvent& event) {
  const CMIDIEvent::TRhythm rhythm = event.GetRhythm();
  const uint wanted = 1 << Properties< SLdrMIDIRetronome >().mSequenceRhythm;
  if ((rhythm.GetBits() & (wanted | 1 << kSR_FirstBeat)) != 0) {
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
  }
  if ((rhythm.GetBits() & 1 << Properties< SLdrMIDIRetronome >().mSequenceRhythm) != 0) {
    QueueScriptMsgs(skSE_Beat, mgr);
  }
  if (rhythm.Has(kSR_FirstBeat)) {
    QueueScriptMsgs(skSE_FirstBeat, mgr);
  }
}

NScriptMsg::EScriptEvent CMIDIRetronomeGOC::GetConditionalEvent(NScriptMsg::EScriptEvent event) const {
  return event == skSE_NoteOn ? skSE_NoteOnIf : event == skSE_NoteOff ? skSE_NoteOffIf : skSE_None;
}

COMPONENT_CONSTRUCT(CMIDIRetronomeGOC)
COMPONENT_SIZE(CMIDIRetronomeGOC)
