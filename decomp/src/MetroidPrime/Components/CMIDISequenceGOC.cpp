#include "MetroidPrime/Components/CMIDISequenceGOC.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDISequence.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Responder = {0x62051452};
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0xae4cbd74};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {'>1I9'};
static const NScriptMsg::EScriptEvent skSE_Controller = {0x801a18b2};
static const NScriptMsg::EScriptEvent skSE_Pitch = {0xd426f51a};
static const NScriptMsg::EScriptEvent skSE_ProgramChange = {0x4f4fe790};
static const NScriptMsg::EScriptEvent skSE_AfterTouch = {0xe8c3a21f};
static const NScriptMsg::EScriptEvent skSE_Pressure = {'Vu7r'};
static const NScriptMsg::EScriptEvent skSE_Beat = {0xbe1129ad};
static const NScriptMsg::EScriptEvent skSE_FirstBeat = {0xaa80393c};

COMPONENT_CASTS_SOURCE(CMIDISequenceGOC, 0x18e10190)

COMPONENT_TYPE_SOURCE(CMIDISequenceGOC, 0x18e10190)

COMPONENT_INTERFACE_SOURCE(CMIDISequenceGOC, 0x18e10190)

void CMIDISequenceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xd444f33:
    OnAction_Pause(mgr, msg);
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
  case 0x4d9a2443:
    OnAction_Stop(mgr, msg);
    break;
  case 0x53dbb8ea:
    OnAction_Reset(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xb08d85ae:
    OnAction_Start(mgr, msg);
    break;
  case 0xd479acbd:
    OnAction_Step(mgr, msg);
    break;
  }
}

void CMIDISequenceGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

CMIDISequenceGOC::CMIDISequenceGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CMIDISequenceGOC::Think)
, mMIDI(Properties< SLdrMIDISequence >().x8_)
, mMusicTrack(Properties< SLdrMIDISequence >().mMusicDataRetronomeTrack)
, mOffset(AsReal(Properties< SLdrMIDISequence >().x24_))
, mStarted(Properties< SLdrMIDISequence >().x28_)
, mSequences(2)
, mStepCallback()
, mStepSequencer() {}

CMIDISequenceGOC::~CMIDISequenceGOC() {}

void CMIDISequenceGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const CObjectTag tag(CAudioMIDI::ResType(), mMIDI, EntityGOC()->GetAreaAssetId(), nullptr);
  mSequences.SetResource(mgr, gpResourceStore, tag);
  mStepSequencer.SetMIDIResource(gpResourceStore, tag);
  RegisterCallbacks(mgr);
}

void CMIDISequenceGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
  if (mStarted && IsReallyActive()) {
    mSequences.Start(mgr, kSR_None);
    mThinkSlot.SetActive(true);
  }
}

void CMIDISequenceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mStarted && !IsPlaying()) {
      mSequences.Start(mgr, kSR_None);
    }
  } else if (mStarted) {
    mSequences.Stop(mgr, kSR_None);
  }
  mThinkSlot.SetActive(mSequences.GetState() != CMIDISequenceListV2::kS_Stopped);
}

void CMIDISequenceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  ClearCallbacks();
}

void CMIDISequenceGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (!IsPlaying()) {
      mSequences.Start(mgr, kSR_None);
    }
    mStarted = true;
  }
  mThinkSlot.SetActive(IsPlaying());
}

void CMIDISequenceGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mStarted) {
    mSequences.Stop(mgr, kSR_None);
    mStarted = false;
  }
  mThinkSlot.SetActive(IsPlaying());
}

void CMIDISequenceGOC::OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mStarted) {
    mSequences.Pause(mgr, kSR_None);
  }
  mThinkSlot.SetActive(IsPlaying());
}

void CMIDISequenceGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mStarted) {
      mSequences.Restart(mgr, kSR_None);
    } else {
      mSequences.Stop(mgr, kSR_None);
    }
    mStepSequencer.Rewind();
  }
  mThinkSlot.SetActive(IsPlaying());
}

void CMIDISequenceGOC::OnAction_Step(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mStepSequencer.StepChannelMessages(&mgr, mStepCallback,
                                       EMIDIStepSize(Properties< SLdrMIDISequence >().mMIDIStepSize));
  }
}

void CMIDISequenceGOC::Think(CStateManager& mgr, float dt) {
  if (IsPlaying()) {
    if (mMusicTrack != 0) {
      mSequences.Timeline().SetTimeFromMusicChannel(mMusicTrack);
    } else {
      mSequences.Timeline().AdvanceTime(dt);
    }
    mSequences.Advance(mgr);
  }
  mThinkSlot.SetActive(IsPlaying());
}

void CMIDISequenceGOC::RegisterCallbacks(CStateManager& mgr) {
  const ESequenceRhythm wanted = ESequenceRhythm(Properties< SLdrMIDISequence >().mSequenceRhythm);
  mSystemConnection = mSequences.RegisterMIDISystemCallback(
      mgr, mOffset, wanted == kSR_None ? kSR_FirstBeat : wanted,
      TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDISequenceGOC::OnSystemEvent));
  mChannelConnection = mSequences.RegisterMIDIChannelCallback(
      mgr, mOffset, 0, TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDISequenceGOC::OnMIDIEvent));
  mStepCallback = TFunctorR< void, void*, const CMIDIEvent& >(this, &CMIDISequenceGOC::OnMIDIStep);
}

void CMIDISequenceGOC::ClearCallbacks() {
  mSystemConnection.reset();
  mChannelConnection.reset();
  mSequences.CullMIDISequences();
}

rstl::single_ptr< ISlot >
CMIDISequenceGOC::RegisterMIDIChannelCallback(CStateManager& mgr, float offset, uint channel,
                                              TFunctorR< void, CStateManager&, const CMIDIEvent& > callback) {
  return mSequences.RegisterMIDIChannelCallback(mgr, offset, channel, callback);
}

rstl::single_ptr< ISlot >
CMIDISequenceGOC::RegisterMIDISystemCallback(CStateManager& mgr, float offset, ESequenceRhythm rhythm,
                                             TFunctorR< void, CStateManager&, const CMIDIEvent& > callback) {
  return mSequences.RegisterMIDISystemCallback(mgr, offset, rhythm, callback);
}

CMIDIEvent CMIDISequenceGOC::GetLastEvent(float offset, uint channel, CMIDIEvent::EType type) const {
  return mSequences.GetLastEvent(offset, channel, type);
}

void CMIDISequenceGOC::OnMIDIStep(void* context, const CMIDIEvent& event) {
  mSequences.SendChannelEvent(*static_cast< CStateManager* >(context), event);
}

void CMIDISequenceGOC::OnMIDIEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (!IsReallyActive()) {
    return;
  }
  if (event.GetType() == CMIDIEvent::kT_System) {
    OnSystemEvent(mgr, event);
    return;
  }
  mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), event);
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    OnNoteOn(mgr, event.GetTime(), event.GetNote());
    break;
  case CMIDIEvent::kT_NoteOff:
    OnNoteOff(mgr, event.GetTime(), event.GetNote());
    break;
  case CMIDIEvent::kT_CC:
    QueueScriptMsgs(skSE_Controller, mgr);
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

void CMIDISequenceGOC::OnNoteOn(CStateManager& mgr, float time, const CAudioMIDI::SNote& note) {
  if (IsReallyActive()) {
    QueueCriteriaMsg(mgr, skSE_NoteOn, note);
  }
}

void CMIDISequenceGOC::OnNoteOff(CStateManager& mgr, float time, const CAudioMIDI::SNote& note) {
  if (IsReallyActive()) {
    QueueCriteriaMsg(mgr, skSE_NoteOff, note);
  }
}

void CMIDISequenceGOC::OnSystemEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (!IsReallyActive()) {
    return;
  }
  // What the ones without a name stand for isn't known.
  switch (int(event.GetSystemEvent())) {
  case 1:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xb5796da3}, mgr);
    break;
  case 3:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xd26ab9ee}, mgr);
    break;
  case 4:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0x3e5629ec}, mgr);
    break;
  case 5:
    QueueScriptMsgs(NScriptMsg::EScriptEvent{0xbc0de790}, mgr);
    break;
  case kSSE_Rhythm:
    OnRhythmEvent(mgr, event);
    break;
  case kSSE_PulseLength:
  case kSSE_KeySignature:
  case kSSE_TimeSignature:
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
    break;
  }
}

void CMIDISequenceGOC::OnRhythmEvent(CStateManager& mgr, const CMIDIEvent& event) {
  const CMIDIEvent::TRhythm rhythm = event.GetRhythm();
  const uint wanted = 1 << Properties< SLdrMIDISequence >().mSequenceRhythm;
  if ((rhythm.GetBits() & (wanted | 1 << kSR_FirstBeat)) != 0) {
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
  }
  if ((rhythm.GetBits() & 1 << Properties< SLdrMIDISequence >().mSequenceRhythm) != 0) {
    QueueScriptMsgs(skSE_Beat, mgr);
  }
  if (rhythm.Has(kSR_FirstBeat)) {
    QueueScriptMsgs(skSE_FirstBeat, mgr);
  }
}

void CMIDISequenceGOC::QueueCriteriaMsg(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                        const CAudioMIDI::SNote& note) {
  const NScriptMsg::SOriginator originator(GetUniqueId());
  const SConnectionRange connections = GetConnectionRange(event, ETypedefInterfaceType(0xab15c81a));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrMIDINoteEventCriteria* const criterion =
        static_cast< const SLdrMIDINoteEventCriteria* >(it->mCriteria.get());
    if (criterion == nullptr || NMIDINoteEventCriteria::match_criterion(*criterion, note)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

COMPONENT_CONSTRUCT(CMIDISequenceGOC)
COMPONENT_SIZE(CMIDISequenceGOC)
