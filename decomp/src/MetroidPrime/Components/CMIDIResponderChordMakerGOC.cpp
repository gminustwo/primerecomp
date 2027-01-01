#include "MetroidPrime/Components/CMIDIResponderChordMakerGOC.hpp"

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/NMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChordIntervalEntry.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIResponderChordMaker.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0x6440c6b8};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {0x572cd76d};
static const NScriptMsg::EScriptLink skSL_Responder = {0xb66d4ed9};

static const int skMajorScale[] = {0, 2, 4, 5, 7, 9, 11}; // in semitones

enum { kNIT_Semitones = 0, kNIT_MajorScale = 1 };
enum { kCHM_PassNotesOn = 1 };

COMPONENT_CASTS_SOURCE(CMIDIResponderChordMakerGOC, 0xba249e78)

COMPONENT_TYPE_SOURCE(CMIDIResponderChordMakerGOC, 0xba249e78)

void CMIDIResponderChordMakerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1cd32b55:
    OnAction_Enable(mgr, msg);
    break;
  case 0x2f22171b:
    OnAction_ReleaseChord(mgr, msg);
    break;
  case 0x3770aeee:
    OnAction_Disable(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

CMIDIResponderChordMakerGOC::CMIDIResponderChordMakerGOC(SGOComponentInfo& info)
: IMIDIResponderGOC(info)
, mEnabled(Properties< SLdrMIDIResponderChordMaker >().x60_)
, mSequence(0) {}

CMIDIResponderChordMakerGOC::~CMIDIResponderChordMakerGOC() {}

void CMIDIResponderChordMakerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
}

void CMIDIResponderChordMakerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    StopCurrentChord(mgr);
  }
}

void CMIDIResponderChordMakerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  StopCurrentChord(mgr);
}

void CMIDIResponderChordMakerGOC::OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = true;
  }
}

void CMIDIResponderChordMakerGOC::OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopCurrentChord(mgr);
    mEnabled = false;
  }
}

void CMIDIResponderChordMakerGOC::OnAction_ReleaseChord(CStateManager& mgr, const CScriptMsg& msg) {
  if (AcceptingNotes()) {
    StopCurrentChord(mgr);
  }
  mNote = CAudioMIDI::SNote();
}

bool CMIDIResponderChordMakerGOC::AcceptingNotes() const {
  return IsReallyActive() && mEnabled;
}

void CMIDIResponderChordMakerGOC::StopCurrentChord(CStateManager& mgr) {
  if (HasChord()) {
    StopChord(mgr, CMIDIEvent::FromNoteOff(mSequence, mNote, 0.f));
  }
}

void CMIDIResponderChordMakerGOC::Enter(CStateManager& mgr, TUniqueId id) {
  mResponders.BroadcastEnter(mgr, id);
  if (AcceptingNotes() && HasChord()) {
    StartChord(mgr, CMIDIEvent::FromNoteOn(mSequence, mNote, 0.f));
  }
}

void CMIDIResponderChordMakerGOC::Leave(CStateManager& mgr, TUniqueId id) {
  if (AcceptingNotes() && HasChord()) {
    StopChord(mgr, CMIDIEvent::FromNoteOff(mSequence, mNote, 0.f));
  }
  mResponders.BroadcastLeave(mgr, id);
}

void CMIDIResponderChordMakerGOC::ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (!AcceptingNotes()) {
    if (!Properties< SLdrMIDIResponderChordMaker >().x61_) {
      return;
    }
  } else if (event.GetType() == CMIDIEvent::kT_NoteOn || event.GetType() == CMIDIEvent::kT_NoteOff) {
    // A note that starts or stops the chord isn't passed on, another one only if the properties say so.
    const SLdrMIDIResponderChordMaker& properties = Properties< SLdrMIDIResponderChordMaker >();
    const bool passOn = int(properties.mChordHoldMode) == kCHM_PassNotesOn;
    if (event.GetType() == CMIDIEvent::kT_NoteOn) {
      if (!HasChord() && NMIDINoteEventCriteria::match_criteria(properties.x8_, event.GetNote())) {
        StartChord(mgr, event);
        return;
      }
    } else if (HasChord() && mNote == event.GetNote()) {
      StopChord(mgr, event);
      return;
    }
    if (!passOn) {
      return;
    }
  }
  mResponders.BroadcastChannelMessage(mgr, id, event);
}

void CMIDIResponderChordMakerGOC::ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (AcceptingNotes()) {
    const uint system = event.GetSystemEvent();
    if (system == 3 || system == 7) {
      StopCurrentChord(mgr);
    }
    mResponders.BroadcastSystemMessage(mgr, id, event);
  }
}

void CMIDIResponderChordMakerGOC::ProcessMetaMessages(CStateManager& mgr, TUniqueId id,
                                                      const CAudioMIDI::CMetaMessage& message) {
  if (AcceptingNotes()) {
    mResponders.BroadcastMetaMessages(mgr, id, message);
  }
}

void CMIDIResponderChordMakerGOC::StartChord(CStateManager& mgr, const CMIDIEvent& event) {
  mNote = event.GetNote();
  mSequence = event.GetSequence();
  const SLdrMIDIResponderChordMaker& properties = Properties< SLdrMIDIResponderChordMaker >();
  if (properties.x30_.empty()) {
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOn(mSequence, mNote, 0.f));
    NMIDIResponderUtil::SendNotePayloadMsg(mgr, *this, skSE_NoteOn, mNote);
    return;
  }
  for (int i = 0; i < properties.x30_.size(); ++i) {
    const CAudioMIDI::SNote note = NoteFromInterval(properties.x30_[i]);
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOn(mSequence, note, 0.f));
    NMIDIResponderUtil::SendNotePayloadMsg(mgr, *this, skSE_NoteOn, note);
  }
}

void CMIDIResponderChordMakerGOC::StopChord(CStateManager& mgr, const CMIDIEvent& event) {
  mSequence = event.GetSequence();
  const SLdrMIDIResponderChordMaker& properties = Properties< SLdrMIDIResponderChordMaker >();
  if (properties.x30_.empty()) {
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOff(mSequence, mNote, 0.f));
    NMIDIResponderUtil::SendNotePayloadMsg(mgr, *this, skSE_NoteOff, mNote);
  } else {
    for (int i = 0; i < properties.x30_.size(); ++i) {
      const CAudioMIDI::SNote note = NoteFromInterval(properties.x30_[i]);
      mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOff(mSequence, note, 0.f));
      NMIDIResponderUtil::SendNotePayloadMsg(mgr, *this, skSE_NoteOff, note);
    }
  }
  mNote = CAudioMIDI::SNote();
}

CAudioMIDI::SNote CMIDIResponderChordMakerGOC::NoteFromInterval(const SLdrChordIntervalEntry& interval) const {
  CAudioMIDI::SNote note = mNote;
  float velocity = interval.x4_ * float(mNote.mVelocity);
  velocity = velocity <= 0.f ? 0.f : velocity;
  velocity = velocity > 128.f ? 128.f : velocity;
  note.mVelocity = uchar(int(velocity));
  switch (int(Properties< SLdrMIDIResponderChordMaker >().mNoteIntervalType)) {
  case kNIT_MajorScale: {
    const int step = interval.x0_ - 1;
    note.mKey = uchar(CMath::Clamp< int >(0, skMajorScale[step % 7] + mNote.mKey + step / 7 * 12, 128));
    break;
  }
  case kNIT_Semitones:
    note.mKey = uchar(CMath::Clamp< int >(0, interval.x0_ + mNote.mKey, 128));
    break;
  default:
    break;
  }
  return note;
}

COMPONENT_CONSTRUCT(CMIDIResponderChordMakerGOC)
COMPONENT_SIZE(CMIDIResponderChordMakerGOC)
