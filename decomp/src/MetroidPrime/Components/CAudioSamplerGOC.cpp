#include "MetroidPrime/Components/CAudioSamplerGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioSampleBankGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioSampler.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIControllerActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINamedControllerActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIValueOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/array.hpp"

enum EPositionSource { // the names are guesses
  kPS_None,
  kPS_Sampler,
  kPS_Sender,
  kPS_Originator,
};

static const NScriptMsg::EScriptEvent skSE_NotePlayed = {0x4fb47d4c};
static const NScriptMsg::EScriptLink skSL_SampleBank = {0x56b3c93f};

static const uint skMonoKey = 0xff; // where all notes go when only one can play

namespace {

struct SVoiceIsNull {
  inline bool operator()(const CAudioSamplerVoice& voice) const { return !voice.GetHandle().IsValid(); }
};

inline int ClampKey(int key) { return key < 0 ? 0 : key > 126 ? 127 : key; }

inline CAudioMIDI::SNote NoteOf(const SLdrMIDINoteActionPayload& payload) {
  CAudioMIDI::SNote note;
  note.mKey = payload.x10_;
  note.mVelocity = payload.x14_;
  note.mChannel = payload.x8_;
  note.mTrack = payload.xc_;
  return note;
}

} // namespace

// The game keeps no name for it.
static void CullVoices(rstl::vector< CAudioSamplerVoice >& voices) {
  for (CAudioSamplerVoice& voice : voices) {
    if (!voice.GetHandle().HasActiveMetaSamples() && !voice.GetHandle().HasPendingActivations()) {
      voice.SetNull();
    }
  }
  voices.erase(rstl::remove_if(voices.begin(), voices.end(), SVoiceIsNull()), voices.end());
}

COMPONENT_CASTS_SOURCE(CAudioSamplerGOC, 0xdc777c06)

COMPONENT_TYPE_SOURCE(CAudioSamplerGOC, 0xdc777c06)

COMPONENT_INTERFACE_SOURCE(CAudioSamplerGOC, 0xdc777c06)

void CAudioSamplerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3e7096cc:
    OnAction_AllNotesOff(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x43ce7a90:
    OnAction_ControllerChange(mgr, msg, PayloadOf< SLdrMIDIControllerActionPayload >(msg));
    break;
  case 0x4730fb3e:
    OnAction_SetExpressionOverride(mgr, msg, PayloadOf< SLdrMIDIValueOverride >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x54499cde:
    OnAction_NamedControllerChange(mgr, msg, PayloadOf< SLdrMIDINamedControllerActionPayload >(msg));
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x86fe15e1:
    OnAction_SetPitchWheel(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x8bbd4229:
    OnAction_ResetControllers(mgr, msg);
    break;
  case 0xb983ba61:
    OnAction_NoteOn(mgr, msg, PayloadOf< SLdrMIDINoteActionPayload >(msg));
    break;
  case 0xcd342733:
    OnAction_SetSonemeOverride(mgr, msg, PayloadOf< SLdrMIDIValueOverride >(msg));
    break;
  case 0xdd0896b4:
    OnAction_NoteOff(mgr, msg, PayloadOf< SLdrMIDINoteActionPayload >(msg));
    break;
  case 0xe00e34ad:
    OnAction_SetVelocityOverride(mgr, msg, PayloadOf< SLdrMIDIValueOverride >(msg));
    break;
  }
}

COMPONENT_CONSTRUCT(CAudioSamplerGOC)
COMPONENT_SIZE(CAudioSamplerGOC)

CAudioSamplerGOC::CAudioSamplerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(this, &CAudioSamplerGOC::Think), mVoices() {
  const SLdrAudioSampler& properties = Properties< SLdrAudioSampler >();
  mVelocityOverride = properties.x38_;
  mSonemeOverride = properties.x3c_;
  mExpressionOverride = properties.x40_;
  if (properties.x4c_) {
    mParameters.mMono = true;
    mParameters.mMonoByDefault = true;
  } else {
    mParameters.mMono = false;
    mParameters.mMonoByDefault = false;
  }
}

CAudioSamplerGOC::~CAudioSamplerGOC() {}

void CAudioSamplerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CAudioManager::RegisterLeafEmitter(NAudioManager::EEmitterCategory(2), GetEntityUniqueId().GetRaw(),
                                     EntityGOC()->GetAreaAssetId(), EntityGOC()->Placement().mTransform, 0.f);
  LoadInternalSampleBanks();
}

void CAudioSamplerGOC::LoadInternalSampleBanks() {
  const SLdrAudioSampler& properties = Properties< SLdrAudioSampler >();
  mInternalBanks.reserve(properties.x8_.size());
  for (const SLdrAudioSampleBankData& data : properties.x8_) {
    if (data.x0_ != CObjectId::Invalid()) {
      const uint type = gpResourceFactory->GetTypeById(data.x0_);
      const CObjectId& area = EntityGOC()->GetAreaAssetId();
      IAllocator* const allocator = CGameGlobalObjects::GameAreaMemoryManager().GetAllocatorForArea(area);
      rstl::optional_object< TLockedToken< ISampleBankResource > > bank;
      bank = TLockedToken< ISampleBankResource >(
          gpResourceStore->GetObj(CObjectTag(type, data.x0_, area, allocator)));
      mInternalBanks.push_back(bank);
    }
  }
}

void CAudioSamplerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkSlot();
}

void CAudioSamplerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateSampleBankList(mgr);
}

void CAudioSamplerGOC::UpdateSampleBankList(CStateManager& mgr) {
  rstl::vector< TUniqueId > linked;
  FindLinkedComponents(mgr.ObjectManager(), skSL_SampleBank, EComponentInterfaceType(0x17982019), linked);
  mBanks.clear();
  mBanks.reserve(linked.size() + mInternalBanks.size());
  int index = 0;
  for (const SLdrAudioSampleBankData& data : Properties< SLdrAudioSampler >().x8_) {
    if (data.x0_ != CObjectId::Invalid()) {
      if (mInternalBanks[index].valid()) {
        const SBank bank = {AsReal(data.x10_), **mInternalBanks[index]};
        mBanks.push_back(bank);
      }
      ++index;
    }
  }
  for (const TUniqueId id : linked) {
    if (const CAudioSampleBankGOC* const component =
            static_cast< const CAudioSampleBankGOC* >(mgr.ObjectManager().GetComponentById(id))) {
      const ISampleBankResource* const resource = component->GetBankResource();
      const SBank bank = {component->GetVolumeAdjustment(), resource};
      mBanks.push_back(bank);
    }
  }
}

void CAudioSamplerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkSlot(); }

void CAudioSamplerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  ForceStopAllVoices();
  mBanks.clear();
  mInternalBanks.clear();
  mThinkSlot.Disconnect();
  CAudioManager::UnregisterLeafEmitter(GetEntityUniqueId().GetRaw(), EntityGOC()->GetAreaAssetId());
}

void CAudioSamplerGOC::OnAction_NoteOn(CStateManager& mgr, const CScriptMsg& msg,
                                       const SLdrMIDINoteActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  const CAudioMIDI::SNote note = NoteOf(payload);
  const int source = Properties< SLdrAudioSampler >().mAudioSamplerPositionSource;
  const TUniqueId id = source == kPS_Originator ? msg.GetOriginator().mId
                       : source == kPS_Sender   ? msg.GetSender()
                                                : kInvalidUniqueId;
  if (NoteOn(mgr, note, id) > 0) {
    QueueScriptMsgs(skSE_NotePlayed, mgr);
  }
}

void CAudioSamplerGOC::OnAction_NoteOff(CStateManager& mgr, const CScriptMsg& msg,
                                        const SLdrMIDINoteActionPayload& payload) {
  if (IsReallyActive()) {
    NoteOff(NoteOf(payload));
  }
}

void CAudioSamplerGOC::OnAction_ControllerChange(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrMIDIControllerActionPayload& payload) {
  if (IsReallyActive()) {
    SetCC(EControllerMessage(payload.xc_), payload.x10_);
  }
  UpdateThinkSlot();
}

void CAudioSamplerGOC::OnAction_NamedControllerChange(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrMIDINamedControllerActionPayload& payload) {
  if (IsReallyActive()) {
    SetCC(EControllerMessage(payload.mMIDIControllerMessage), payload.xc_);
  }
  UpdateThinkSlot();
}

void CAudioSamplerGOC::OnAction_AllNotesOff(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetCC(kCM_AllNotesOff, 0);
  }
  UpdateThinkSlot();
}

void CAudioSamplerGOC::OnAction_ResetControllers(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mParameters.RecordControllerChange(kCM_ResetControllers, 0);
    SetPitchWheel(0.f);
    const SLdrAudioSampler& properties = Properties< SLdrAudioSampler >();
    mVelocityOverride = properties.x38_;
    mSonemeOverride = properties.x3c_;
    mExpressionOverride = properties.x40_;
  }
  UpdateThinkSlot();
}

void CAudioSamplerGOC::OnAction_SetVelocityOverride(CStateManager& mgr, const CScriptMsg& msg,
                                                    const SLdrMIDIValueOverride& payload) {
  if (IsReallyActive()) {
    mVelocityOverride = payload.x8_;
  }
}

void CAudioSamplerGOC::OnAction_SetSonemeOverride(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrMIDIValueOverride& payload) {
  if (IsReallyActive()) {
    mSonemeOverride = payload.x8_;
  }
}

void CAudioSamplerGOC::OnAction_SetExpressionOverride(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrMIDIValueOverride& payload) {
  if (IsReallyActive()) {
    mExpressionOverride = payload.x8_;
  }
}

void CAudioSamplerGOC::OnAction_SetPitchWheel(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    float pitch = -1.f - payload.mValue >= 0.f ? -1.f : payload.mValue;
    pitch = pitch + -1.f >= 0.f ? 1.f : pitch;
    SetPitchWheel(pitch);
  }
}

void CAudioSamplerGOC::Think(CStateManager& mgr, float dt) {
  CullVoices(mFadingVoices);
  bool playing = false;
  for (TVoices& voices : mVoices.values()) {
    CullVoices(voices);
    if (!voices.empty()) {
      const int source = Properties< SLdrAudioSampler >().mAudioSamplerPositionSource;
      for (CAudioSamplerVoice& voice : voices) {
        if (source == kPS_Sender || source == kPS_Originator) {
          if (const CGameObjectComponent* const component =
                  mgr.ObjectManager().GetComponentById(TUniqueId(voice.GetX4()))) {
            voice.Handle().SetTransform(component->EntityGOC()->Placement().mTransform);
          }
        } else if (source == kPS_Sampler) {
          voice.Handle().SetTransform(EntityGOC()->Placement().mTransform);
        }
      }
      playing = true;
    }
  }
  mThinkSlot.SetActive(playing || ShouldThink());
}

bool CAudioSamplerGOC::ShouldThink() const { return IsReallyActive() && HasPlayingSounds(); }

bool CAudioSamplerGOC::HasPlayingSounds() const { return !mFadingVoices.empty() || HasPlayingNotes(); }

bool CAudioSamplerGOC::HasPlayingNotes() const {
  for (const TVoices& voices : mVoices.values()) {
    if (!voices.empty()) {
      return true;
    }
  }
  return false;
}

void CAudioSamplerGOC::StopAllVoices() {
  if (IsReallyActive()) {
    for (TVoices& voices : mVoices.values()) {
      StopVoices(voices);
    }
  }
}

void CAudioSamplerGOC::ForceStopAllVoices() {
  for (TVoices& voices : mVoices.values()) {
    ForceStopVoices(voices);
  }
  ForceStopVoices(mFadingVoices);
}

void CAudioSamplerGOC::ForceStopVoices(TVoices& voices) {
  for (CAudioSamplerVoice& voice : voices) {
    voice.Handle().ForceStop();
    voice.SetNull();
  }
  voices.clear();
}

void CAudioSamplerGOC::StopVoices(TVoices& voices) {
  mFadingVoices.reserve(ulong(long(mFadingVoices.size()) + long(voices.size())));
  const TVoices::iterator end = voices.end();
  for (TVoices::iterator voice = voices.begin(); voice != end; ++voice) {
    voice->Handle().Stop();
    mFadingVoices.push_back(*voice);
    voice->SetNull();
  }
  voices.clear();
}

void CAudioSamplerGOC::DampenVoices(TVoices& voices) {
  for (CAudioSamplerVoice& voice : mFadingVoices) {
    voice.Dampen();
  }
  mFadingVoices.reserve(ulong(long(mFadingVoices.size()) + long(voices.size())));
  for (CAudioSamplerVoice& voice : voices) {
    voice.Dampen();
    voice.Handle().Stop();
    mFadingVoices.push_back(voice);
    voice.SetNull();
  }
  voices.clear();
}

void CAudioSamplerGOC::SustainVoices(TVoices& voices) {
  for (CAudioSamplerVoice& voice : voices) {
    mFadingVoices.reserve(ulong(long(mFadingVoices.size()) + 1));
    mFadingVoices.push_back(voice);
    voice.SetNull();
  }
  voices.clear();
}

void CAudioSamplerGOC::UpdateVoicesPitch(TVoices& voices) {
  for (CAudioSamplerVoice& voice : voices) {
    voice.SetPitchBend(mParameters.mPitchWheel);
  }
}

int CAudioSamplerGOC::NoteOn(const CStateManager& mgr, const CAudioMIDI::SNote& note, TUniqueId source) {
  if (!IsReallyActive()) {
    return 0;
  }
  mParameters.RecordNoteOn(note);
  CAudioMIDI::SNote played = note;
  played.mKey = AdjustNoteNumber(note.mKey);
  if (mVelocityOverride != -1) {
    played.mVelocity = mVelocityOverride;
  }
  rstl::array< uchar, 128 > controllers;
  __builtin_memcpy(&controllers, mParameters.mControllers, sizeof(controllers));
  bool changed = false;
  if (mSonemeOverride != -1) {
    changed = true;
    mParameters.mControllers[kCM_ModWheel] = mSonemeOverride;
  }
  if (mExpressionOverride != -1) {
    changed = true;
    mParameters.mControllers[kCM_Expression] = mExpressionOverride;
  }
  TVoices& voices = VoiceVectorForKey(mParameters.mMono ? skMonoKey : played.mKey);
  if (mParameters.mMono) {
    DampenVoices(voices);
  } else {
    mParameters.mPortamentoStep = kP_None;
    if (mParameters.mSustain) {
      SustainVoices(voices);
    } else {
      StopVoices(voices);
    }
  }
  switch (int(Properties< SLdrAudioSampler >().mAudioSamplerPositionSource)) {
  case kPS_Sender:
  case kPS_Originator: {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(source);
    PlayNote3D(voices, played, component, source.GetRaw(), component->GetEntityUniqueId().GetRaw());
    break;
  }
  case kPS_None: {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(source);
    PlayNote2D(voices, played, component, source.GetRaw(), component->GetEntityUniqueId().GetRaw());
    break;
  }
  case kPS_Sampler:
    PlayNote3D(voices, played, this, GetUniqueId().GetRaw(), GetEntityUniqueId().GetRaw());
    break;
  }
  if (changed) {
    __builtin_memcpy(mParameters.mControllers, &controllers, sizeof(controllers));
  }
  mThinkSlot.SetActive(true);
  return voices.size();
}

void CAudioSamplerGOC::PlayNote3D(TVoices& voices, const CAudioMIDI::SNote& note, const CGameObjectComponent* source,
                                  uint x4, uint x8) const {
  const CVector3f& position =
      source != nullptr ? source->EntityGOC()->Placement().mTranslation : CVector3f::skZeroVector;
  const CObjectId area = source != nullptr ? source->EntityGOC()->GetAreaAssetId() : CObjectId::Invalid();
  for (const SBank& bank : mBanks) {
    if (bank.mBank != nullptr) {
      const float volume = GetSamplerVolume() + bank.mVolume;
      const CAudioMIDI::SNote adjusted =
          Properties< SLdrAudioSampler >().x4d_ ? note : bank.mBank->AdjustNote(note, mParameters);
      bank.mBank->Play3D(voices, adjusted, mParameters, volume, 0.f, position, area, x4, x8);
    }
  }
}

void CAudioSamplerGOC::PlayNote2D(TVoices& voices, const CAudioMIDI::SNote& note, const CGameObjectComponent* source,
                                  uint x4, uint x8) const {
  const CObjectId area = source != nullptr ? source->EntityGOC()->GetAreaAssetId() : CObjectId::Invalid();
  for (const SBank& bank : mBanks) {
    if (bank.mBank != nullptr) {
      const float volume = GetSamplerVolume() + bank.mVolume;
      const CAudioMIDI::SNote adjusted =
          Properties< SLdrAudioSampler >().x4d_ ? note : bank.mBank->AdjustNote(note, mParameters);
      bank.mBank->Play2D(voices, adjusted, mParameters, volume, 0.f, area, x4, x8);
    }
  }
}

void CAudioSamplerGOC::NoteOff(const CAudioMIDI::SNote& note) {
  mParameters.RecordNoteOff(note);
  const uint key = AdjustNoteNumber(note.mKey);
  if (mParameters.mMono) {
    if (note == mParameters.mLastNote) {
      StopVoices(VoiceVectorForKey(skMonoKey));
    }
  } else {
    TVoices& voices = VoiceVectorForKey(key);
    if (mParameters.mSustain) {
      SustainVoices(voices);
    } else {
      StopVoices(voices);
    }
  }
  UpdateThinkSlot();
}

void CAudioSamplerGOC::SetCC(EControllerMessage message, uint value) {
  if (!IsReallyActive()) {
    return;
  }
  const float volume = mParameters.mVolume;
  const float pan = mParameters.mPan;
  const float surroundPan = mParameters.mSurroundPan;
  const bool muted = mParameters.mMuted;
  mParameters.RecordControllerChange(message, value);
  switch (message) {
  case kCM_Muted:
    if (muted != mParameters.mMuted) {
      SetMuted(mParameters.mMuted);
    }
    break;
  case kCM_Volume:
    if (volume != mParameters.mVolume) {
      SetVolume(mParameters.mVolume);
    }
    break;
  case kCM_Pan:
    if (pan != mParameters.mPan) {
      SetPan(mParameters.mPan);
    }
    break;
  case kCM_SurroundPan:
    if (surroundPan != mParameters.mSurroundPan) {
      SetSurroundPan(mParameters.mSurroundPan);
    }
    break;
  case kCM_Sustain:
    if (!mParameters.mSustain && !mFadingVoices.empty()) {
      StopVoices(mFadingVoices);
    }
    break;
  case kCM_AllSoundOff:
    ForceStopAllVoices();
    UpdateThinkSlot();
    break;
  case kCM_AllNotesOff:
  case kCM_MonoMode:
  case kCM_PolyMode:
    StopAllVoices();
    UpdateThinkSlot();
    break;
  default:
    break;
  }
}

void CAudioSamplerGOC::SetPitchWheel(float pitch) {
  const float semitones = Properties< SLdrAudioSampler >().x44_ * pitch;
  if (!(__builtin_fabsf(semitones - mParameters.mPitchWheel) < 1e-05f)) {
    mParameters.mPitchWheel = semitones;
    for (TVoices& voices : mVoices.values()) {
      UpdateVoicesPitch(voices);
    }
  }
}

void CAudioSamplerGOC::SetMuted(bool muted) {
  if (IsReallyActive()) {
    for (TVoices& voices : mVoices.values()) {
      for (CAudioSamplerVoice& voice : voices) {
        voice.Handle().SetMuted(muted);
      }
    }
    for (CAudioSamplerVoice& voice : mFadingVoices) {
      voice.Handle().SetMuted(muted);
    }
  }
}

void CAudioSamplerGOC::SetVolume(float volume) {
  if (IsReallyActive()) {
    for (TVoices& voices : mVoices.values()) {
      for (CAudioSamplerVoice& voice : voices) {
        voice.Handle().SetVolume(voice.GetVolume() * volume);
      }
    }
    for (CAudioSamplerVoice& voice : mFadingVoices) {
      voice.Handle().SetVolume(voice.GetVolume() * volume);
    }
  }
}

void CAudioSamplerGOC::SetPan(float pan) {
  if (IsReallyActive()) {
    for (TVoices& voices : mVoices.values()) {
      for (CAudioSamplerVoice& voice : voices) {
        voice.Handle().SetPan(pan);
      }
    }
    for (CAudioSamplerVoice& voice : mFadingVoices) {
      voice.Handle().SetPan(pan);
    }
  }
}

void CAudioSamplerGOC::SetSurroundPan(float pan) {
  if (IsReallyActive()) {
    for (TVoices& voices : mVoices.values()) {
      for (CAudioSamplerVoice& voice : voices) {
        voice.Handle().SetSurroundPan(pan);
      }
    }
    for (CAudioSamplerVoice& voice : mFadingVoices) {
      voice.Handle().SetSurroundPan(pan);
    }
  }
}

void CAudioSamplerGOC::AcceptMIDIEvent(CStateManager& mgr, const CMIDIEvent& event, TUniqueId id) {
  if (!IsReallyActive()) {
    return;
  }
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    NoteOn(mgr, event.GetNote(), id);
    break;
  case CMIDIEvent::kT_NoteOff:
    NoteOff(event.GetNote());
    break;
  case CMIDIEvent::kT_CC:
    SetCC(EControllerMessage(event.GetController()), event.GetData() & 0xffffff);
    break;
  case CMIDIEvent::kT_Pitch:
    SetPitchWheel(event.GetPitchWheelRange());
    break;
  case CMIDIEvent::kT_System: {
    const int system = event.GetSystemEvent();
    if (system == 3 || system == 7) {
      mParameters.Reset();
      StopAllVoices();
      UpdateThinkSlot();
    }
    break;
  }
  default:
    break;
  }
}

uint CAudioSamplerGOC::AdjustNoteNumber(int key) const {
  return ClampKey(int(Properties< SLdrAudioSampler >().x34_ + key));
}

CAudioSamplerGOC::TVoices& CAudioSamplerGOC::VoiceVectorForKey(uint key) {
  if (TVoices* const voices = mVoices.find_sorted(key)) {
    return *voices;
  }
  TVoices voices;
  voices.reserve(4);
  mVoices.insert_sorted(key, rstl::move(voices));
  return *mVoices.find_sorted(key);
}

float CAudioSamplerGOC::GetSamplerVolume() const { return AsReal(Properties< SLdrAudioSampler >().x48_); }
