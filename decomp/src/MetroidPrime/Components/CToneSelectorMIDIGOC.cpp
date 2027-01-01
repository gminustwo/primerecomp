#include "MetroidPrime/Components/CToneSelectorMIDIGOC.hpp"

#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CMIDISequenceGOC.hpp"
#include "MetroidPrime/Components/CMIDITransmitterGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIChannelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIValueOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrToneSelectorMIDI.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Responder = {0x65cac428};
static const NScriptMsg::EScriptLink skSL_Transmitter = {0x297715f1};
static const NScriptMsg::EScriptLink skSL_Sequence = {0x4d57f922};
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0x1938c018};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {0xd0efa76d};
static const ELdrAudioSamplerPositionSource skFromThis = ELdrAudioSamplerPositionSource(1);
static const ELdrAudioSamplerPositionSource skFromSender = ELdrAudioSamplerPositionSource(2);
static const uchar kNoChannel = 0xff;
static const uchar kModulationWheel = 1;
static const uchar kPortamentoControl = 84;

COMPONENT_CASTS_SOURCE(CToneSelectorMIDIGOC, 0x49d039cd)

COMPONENT_TYPE_SOURCE(CToneSelectorMIDIGOC, 0x49d039cd)

void CToneSelectorMIDIGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x237b37b5:
    OnAction_SendCurrentNote(mgr, msg);
    break;
  case 0x37b47ee4:
    OnAction_SendCurrentNoteUsingSoneme(mgr, msg, PayloadOf< SLdrMIDIValueOverride >(msg));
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
  case 0x7a526db0:
    OnAction_SetChannel(mgr, msg, PayloadOf< SLdrMIDIChannelActionPayload >(msg));
    break;
  case 0x7f5eb6b0:
    OnAction_EndNotesPlaying(mgr, msg);
    break;
  case 0x83fc8286:
    OnAction_BeginNotesPlaying(mgr, msg);
    break;
  case 0xbd28f38b:
    OnAction_PortamentoNextNote(mgr, msg);
    break;
  case 0xca72745d:
    OnAction_ReleaseLastNote(mgr, msg);
    break;
  case 0xf6e71bac:
    OnAction_SendCurrentNoteIfNotPlaying(mgr, msg);
    break;
  }
}

void CToneSelectorMIDIGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

CToneSelectorMIDIGOC::CToneSelectorMIDIGOC(SGOComponentInfo& info)
: IToneSelectorGOC(info)
, mThinkSlot(*this, &CToneSelectorMIDIGOC::Think)
, mChannel(Properties< SLdrToneSelectorMIDI >().x8_)
, mIsPlaying(false)
, mStopTime(0.f)
, mSoneme(0)
, mCutoffTime(-1.f)
, mState(kS_Stopped) {}

CToneSelectorMIDIGOC::~CToneSelectorMIDIGOC() {}

void CToneSelectorMIDIGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  DetachMIDI();
}

void CToneSelectorMIDIGOC::OnAction_SendCurrentNote(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const NScriptMsg::SOriginator originator = GetOriginator(mgr, msg);
    SendSystemMessage(mgr, originator.mId, CMIDIEvent::FromSystemEvent(0, kSSE_NoteSelected, 0.f, 0));
    SelectCurrentNote(mgr, originator);
  }
}

void CToneSelectorMIDIGOC::OnAction_SendCurrentNoteIfNotPlaying(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && (!mIsPlaying || (mNote.mChannel != kNoChannel && !(mPlayingNote == mNote)))) {
    OnAction_SendCurrentNote(mgr, msg);
  }
}

void CToneSelectorMIDIGOC::OnAction_ReleaseLastNote(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ReleaseLastNote(mgr, GetOriginator(mgr, msg));
  }
}

void CToneSelectorMIDIGOC::OnAction_PortamentoNextNote(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendMessage(mgr, GetOriginator(mgr, msg).mId, CMIDIEvent::FromCC(0, mChannel, kPortamentoControl, 127, 0.f));
  }
}

void CToneSelectorMIDIGOC::OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIChannelActionPayload& payload) {
  if (IsReallyActive() && mChannel != int(payload.x8_)) {
    DetachMIDI();
    mChannel = payload.x8_;
    AttachMIDI(mgr);
  }
}

void CToneSelectorMIDIGOC::OnAction_SendCurrentNoteUsingSoneme(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIValueOverride& payload) {
  if (IsReallyActive()) {
    const NScriptMsg::SOriginator originator = GetOriginator(mgr, msg);
    SendSystemMessage(mgr, originator.mId, CMIDIEvent::FromSystemEvent(0, kSSE_NoteSelected, 0.f, 0));
    SelectCurrentSoneme(mgr, originator, payload.x8_);
    SelectCurrentNote(mgr, originator);
  }
}

void CToneSelectorMIDIGOC::OnAction_BeginNotesPlaying(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mState = kS_Playing;
  }
}

void CToneSelectorMIDIGOC::OnAction_EndNotesPlaying(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ReleaseLastNote(mgr, OriginatorOf(*this));
    mState = kS_Stopped;
  }
}

void CToneSelectorMIDIGOC::Think(CStateManager& mgr, float dt) {
  mCutoffTime -= dt;
  if (mCutoffTime <= 0.f) {
    CancelCurrentNote(mgr, OriginatorOf(*this));
    mCutoffTime = -1.f;
    mThinkSlot.SetActive(false);
  }
}

void CToneSelectorMIDIGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Transmitter, EComponentInterfaceType(0xe6a64862), mTransmitters);
  if (IsReallyActive()) {
    AttachMIDI(mgr);
  }
}

void CToneSelectorMIDIGOC::AttachMIDI(CStateManager& mgr) {
  if (mChannel <= 0) {
    DetachMIDI();
    return;
  }
  const TUniqueId sequenceId =
      FindLinkedComponent(mgr.GetObjectManager(), skSL_Sequence, EComponentInterfaceType(0x18e10190));
  const float offset = AsReal(Properties< SLdrToneSelectorMIDI >().xc_);
  if (sequenceId == kInvalidUniqueId) {
    CMusicManager& music = *mgr.MusicManager();
    mChannelConnection = music.RegisterMIDIChannelCallback(
        mgr, offset, mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CToneSelectorMIDIGOC::OnMIDIChannelEvent));
    mSystemConnection = music.RegisterMIDISystemCallback(
        mgr, AsReal(Properties< SLdrToneSelectorMIDI >().xc_), kSR_None,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CToneSelectorMIDIGOC::OnMIDISystemEvent));
    const CMIDIEvent last =
        music.GetLastMIDIEvent(AsReal(Properties< SLdrToneSelectorMIDI >().xc_), mChannel, CMIDIEvent::kT_NoteOn);
    if (last.GetType() != CMIDIEvent::kT_None) {
      mNote = last.GetNote();
    }
  } else if (CMIDISequenceGOC* const sequence =
                 static_cast< CMIDISequenceGOC* >(mgr.ObjectManager().ComponentById(sequenceId))) {
    mChannelConnection = sequence->RegisterMIDIChannelCallback(
        mgr, offset, mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CToneSelectorMIDIGOC::OnMIDIChannelEvent));
    mSystemConnection = sequence->RegisterMIDISystemCallback(
        mgr, AsReal(Properties< SLdrToneSelectorMIDI >().xc_), kSR_None,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CToneSelectorMIDIGOC::OnMIDISystemEvent));
    const CMIDIEvent last =
        sequence->GetLastEvent(AsReal(Properties< SLdrToneSelectorMIDI >().xc_), mChannel, CMIDIEvent::kT_NoteOn);
    if (last.GetType() != CMIDIEvent::kT_None) {
      mNote = last.GetNote();
    }
  }
}

void CToneSelectorMIDIGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    AttachMIDI(mgr);
    mThinkSlot.SetActive(mCutoffTime > 0.f);
  } else {
    mThinkSlot.SetActive(false);
    DetachMIDI();
  }
}

void CToneSelectorMIDIGOC::DetachMIDI() {
  mChannelConnection.reset();
  mSystemConnection.reset();
}

void CToneSelectorMIDIGOC::CancelCurrentNote(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mIsPlaying) {
    QueueScriptMsgs(skSE_NoteOff, mgr, originator);
    SendMessage(mgr, originator.mId, CMIDIEvent::FromNoteOff(0, mPlayingNote, 0.f));
    mIsPlaying = false;
    mStopTime = mgr.GameData()->GetRenderTime();
  }
}

void CToneSelectorMIDIGOC::RestartNoteCutoffTimer() {
  if (!IsReallyActive() || Properties< SLdrToneSelectorMIDI >().x14_ <= 0.f) {
    return;
  }
  mCutoffTime = Properties< SLdrToneSelectorMIDI >().x14_;
  mThinkSlot.SetActive(true);
}

NScriptMsg::SOriginator CToneSelectorMIDIGOC::GetOriginator(const CStateManager& mgr, const CScriptMsg& msg) const {
  const ELdrAudioSamplerPositionSource source = Properties< SLdrToneSelectorMIDI >().mAudioSamplerPositionSource;
  if (source == skFromSender) {
    if (const CGameObjectComponent* const sender = mgr.GetObjectManager().GetComponentById(msg.GetSender())) {
      return NScriptMsg::SOriginator(msg.GetSender(), sender->EntityGOC()->Placement().mTransform);
    }
  } else if (source == skFromThis) {
    return OriginatorOf(*this);
  }
  return msg.GetOriginator();
}

void CToneSelectorMIDIGOC::SendSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  mResponders.BroadcastSystemMessage(mgr, id, event);
  for (const TUniqueId& transmitterId : mTransmitters) {
    if (CMIDITransmitterGOC* const transmitter =
            static_cast< CMIDITransmitterGOC* >(mgr.ObjectManager().ComponentById(transmitterId))) {
      transmitter->OnMIDISystemEvent(mgr, event);
    }
  }
}

void CToneSelectorMIDIGOC::SelectCurrentNote(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  const CAudioMIDI::SNote note = mNote;
  if (note.mChannel != kNoChannel) {
    QueueScriptMsgs(skSE_NoteOn, mgr, originator);
    SendMessage(mgr, originator.mId, CMIDIEvent::FromNoteOn(0, note, 0.f));
    mPlayingNote = note;
    mIsPlaying = true;
    RestartNoteCutoffTimer();
  }
}

void CToneSelectorMIDIGOC::ReleaseLastNote(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  SendSystemMessage(mgr, originator.mId, CMIDIEvent::FromSystemEvent(0, kSSE_NoteReleased, 0.f, 0));
  CancelCurrentNote(mgr, originator);
}

void CToneSelectorMIDIGOC::SendMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  mResponders.BroadcastChannelMessage(mgr, id, event);
  for (const TUniqueId& transmitterId : mTransmitters) {
    if (CMIDITransmitterGOC* const transmitter =
            static_cast< CMIDITransmitterGOC* >(mgr.ObjectManager().ComponentById(transmitterId))) {
      transmitter->OnMIDIChannelEvent(mgr, event);
    }
  }
}

void CToneSelectorMIDIGOC::SelectCurrentSoneme(CStateManager& mgr, const NScriptMsg::SOriginator& originator, int soneme) {
  if (mNote.mChannel != kNoChannel) {
    const uchar value = soneme < 0 ? mSoneme : soneme;
    SendMessage(mgr, originator.mId, CMIDIEvent::FromCC(0, mNote.mChannel, kModulationWheel, value, 0.f));
  }
}

CAudioMIDI::SNote CToneSelectorMIDIGOC::GetSelectedNote(const CStateManager& mgr) const { return mNote; }

SToneSelection CToneSelectorMIDIGOC::GetToneSelection(const CStateManager& mgr, int index) const {
  return SToneSelection(mNote, kInvalidUniqueId);
}

void CToneSelectorMIDIGOC::OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event) {
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    mNote = event.GetNote();
    if (mState == kS_Playing) {
      const NScriptMsg::SOriginator originator = OriginatorOf(*this);
      SendSystemMessage(mgr, originator.mId, CMIDIEvent::FromSystemEvent(0, kSSE_NoteSelected, 0.f, 0));
      SelectCurrentNote(mgr, originator);
    }
    return;
  case CMIDIEvent::kT_NoteOff:
    if (mNote == event.GetNote() && mState == kS_Playing) {
      ReleaseLastNote(mgr, OriginatorOf(*this));
    }
    return;
  case CMIDIEvent::kT_CC:
    if (event.GetController() == kModulationWheel) {
      mSoneme = event.GetData() & 0x7f;
    }
    break;
  default:
    break;
  }
  mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), event);
}

void CToneSelectorMIDIGOC::OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event) {
  // Only 6 and 8 to 10 are known; these seem to be about stopping and starting again.
  switch (int(event.GetSystemEvent())) {
  case 2:
  case 3:
  case 4:
  case 5:
  case 11:
  case 12:
    CancelCurrentNote(mgr, OriginatorOf(*this));
    break;
  }
}

COMPONENT_CONSTRUCT(CToneSelectorMIDIGOC)
COMPONENT_SIZE(CToneSelectorMIDIGOC)
