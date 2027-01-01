#include "MetroidPrime/Components/CMIDIResponderArpeggiatorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrArpeggiatorModeActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIResponderArpeggiator.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSequenceRhythmActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0x5c2a7f66};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {0x35d0dc8f};
static const NScriptMsg::EScriptLink skSL_Responder = {0xd2b9def4};

COMPONENT_CASTS_SOURCE(CMIDIResponderArpeggiatorGOC, 0xd9c9a3f5)

COMPONENT_TYPE_SOURCE(CMIDIResponderArpeggiatorGOC, 0xd9c9a3f5)

void CMIDIResponderArpeggiatorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xcd35388:
    OnAction_SetRepeats(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x181e432f:
    OnAction_Reset(mgr, msg);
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
  case 0x91f1ef69:
    OnAction_Step(mgr, msg);
    break;
  case 0x9d33ef78:
    OnAction_ReleaseKeys(mgr, msg);
    break;
  case 0xa0932cda:
    OnAction_Enable(mgr, msg);
    break;
  case 0xb8db432d:
    OnAction_SetMode(mgr, msg, PayloadOf< SLdrArpeggiatorModeActionPayload >(msg));
    break;
  case 0xc3617728:
    OnAction_SetRhythm(mgr, msg, PayloadOf< SLdrSequenceRhythmActionPayload >(msg));
    break;
  case 0xf7278325:
    OnAction_Disable(mgr, msg);
    break;
  }
}

CMIDIResponderArpeggiatorGOC::CMIDIResponderArpeggiatorGOC(SGOComponentInfo& info)
: IMIDIResponderGOC(info)
, mLatch()
, mRhythm(ESequenceRhythm(Properties< SLdrMIDIResponderArpeggiator >().mSequenceRhythm))
, mRandom(1234)
, mEnabled(Properties< SLdrMIDIResponderArpeggiator >().x18_)
, mArpeggiator(NEW CArpeggiator()) {
  mArpeggiator->SetMode(CArpeggiator::EMode(Properties< SLdrMIDIResponderArpeggiator >().mArpeggiatorMode));
  mArpeggiator->SetRepeats(Properties< SLdrMIDIResponderArpeggiator >().x10_);
}

CMIDIResponderArpeggiatorGOC::~CMIDIResponderArpeggiatorGOC() {}

void CMIDIResponderArpeggiatorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mRandom.SetSeed(EntityGOC()->GetArea()->Random().GetSeed());
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
}

void CMIDIResponderArpeggiatorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    StopLastNote(mgr);
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  StopLastNote(mgr);
}

void CMIDIResponderArpeggiatorGOC::OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = true;
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mEnabled) {
      ResetEverything(mgr);
    }
    mEnabled = false;
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mArpeggiator->Reset();
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_ReleaseKeys(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLatch.ReleaseAllNotes();
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_SetMode(CStateManager& mgr, const CScriptMsg& msg,
                                                    const SLdrArpeggiatorModeActionPayload& payload) {
  if (IsReallyActive()) {
    mArpeggiator->SetMode(CArpeggiator::EMode(payload.mArpeggiatorMode));
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_SetRhythm(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrSequenceRhythmActionPayload& payload) {
  if (IsReallyActive()) {
    mRhythm = ESequenceRhythm(payload.mSequenceRhythm);
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_SetRepeats(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    mArpeggiator->SetRepeats(payload.x8_);
  }
}

void CMIDIResponderArpeggiatorGOC::OnAction_Step(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopLastNote(mgr);
    Step(mgr);
  }
}

void CMIDIResponderArpeggiatorGOC::StartNote(CStateManager& mgr, CAudioMIDI::SNote& note) {
  if (note.mChannel != 0xff) {
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOn(0, note, 0.f));
    NMIDIResponderUtil::SendNotePayloadMsg(mgr, *this, skSE_NoteOn, note);
  }
}

void CMIDIResponderArpeggiatorGOC::StopLastNote(CStateManager& mgr) {
  if (mLastNote.mChannel != 0xff) {
    mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), CMIDIEvent::FromNoteOff(0, mLastNote, 0.f));
    NMIDIResponderUtil::SendNotePayloadMsg(mgr, *this, skSE_NoteOff, mLastNote);
    mLastNote = CAudioMIDI::SNote();
  }
}

void CMIDIResponderArpeggiatorGOC::ResetEverything(CStateManager& mgr) {
  StopLastNote(mgr);
  mLatch.ReleaseAllNotes();
  mArpeggiator->Reset();
}

void CMIDIResponderArpeggiatorGOC::Step(CStateManager& mgr) {
  const int index = mArpeggiator->GetNoteIndex(mRandom, mLatch.GetNoteCount());
  mArpeggiator->Advance();
  if (index >= 0) {
    mLastNote =
        mArpeggiator->GetMode() == CArpeggiator::kM_AsPlayed ? mLatch.GetNote(index) : mLatch.GetSortedNote(index);
    const SLdrMIDIResponderArpeggiator& properties = Properties< SLdrMIDIResponderArpeggiator >();
    if (properties.x1b_) {
      mLastNote.mVelocity = uchar(properties.x14_);
    }
    StartNote(mgr, mLastNote);
  }
}

void CMIDIResponderArpeggiatorGOC::Enter(CStateManager& mgr, TUniqueId id) {
  if (IsReallyActive()) {
    mResponders.BroadcastEnter(mgr, id);
  }
}

void CMIDIResponderArpeggiatorGOC::Leave(CStateManager& mgr, TUniqueId id) {
  if (IsReallyActive()) {
    if (mEnabled) {
      StopLastNote(mgr);
      mLatch.ReleaseAllNotes();
    }
    mResponders.BroadcastLeave(mgr, id);
  }
}

void CMIDIResponderArpeggiatorGOC::ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (IsReallyActive()) {
    if (mEnabled) {
      if (event.GetType() == CMIDIEvent::kT_NoteOff) {
        mLatch.ReleaseNote(event.GetNote());
      }
      if (event.GetType() == CMIDIEvent::kT_NoteOn) {
        mLatch.AddNote(event.GetNote());
      }
    }
    if (Properties< SLdrMIDIResponderArpeggiator >().x19_) {
      mResponders.BroadcastChannelMessage(mgr, id, event);
    }
  }
}

void CMIDIResponderArpeggiatorGOC::ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (!IsReallyActive() || !mEnabled) {
    return;
  }
  const uint system = event.GetSystemEvent();
  if (system == 3 || system == 7) {
    ResetEverything(mgr);
  } else if (system == kSSE_Rhythm) {
    mResponders.BroadcastSystemMessage(mgr, id, event);
    const CMIDIEvent::TRhythm rhythm = event.GetRhythm();
    if (Properties< SLdrMIDIResponderArpeggiator >().x1a_ && rhythm.Has(kSR_FirstBeat)) {
      mArpeggiator->Reset();
    }
    if (mRhythm != kSR_None && rhythm.Has(mRhythm)) {
      StopLastNote(mgr);
      Step(mgr);
    }
    return;
  }
  mResponders.BroadcastSystemMessage(mgr, id, event);
}

void CMIDIResponderArpeggiatorGOC::ProcessMetaMessages(CStateManager& mgr, TUniqueId id,
                                                       const CAudioMIDI::CMetaMessage& message) {
  if (IsReallyActive() && mEnabled) {
    mResponders.BroadcastMetaMessages(mgr, id, message);
  }
}

COMPONENT_CONSTRUCT(CMIDIResponderArpeggiatorGOC)
COMPONENT_SIZE(CMIDIResponderArpeggiatorGOC)
