#include "Kyoto/Audio/CAudioMIDISequencer.hpp"

#include "Kyoto/Audio/CAudioMIDIInstance.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/list.hpp"

typedef rstl::list< rstl::ncrc_ptr< CAudioMIDIInstance > > TSequences;

static uint sNextId;
static TSequences sSequences;

static inline TSequences::iterator FindSequence(uint id) {
  TSequences::iterator it = sSequences.begin();
  for (; it != sSequences.end(); ++it) {
    if (it->get() != nullptr && (*it)->GetId() == id) {
      break;
    }
  }
  return it;
}

static inline CAudioMIDIInstance* GetInstance(uint id) {
  if (id != uint(-1)) {
    const TSequences::iterator it = FindSequence(id);
    if (it != sSequences.end()) {
      return it->get();
    }
  }
  return nullptr;
}

static inline bool IsResource(const CObjectTag& tag) {
  return !(tag == CObjectTag::Invalid()) && !(tag.GetId() == CObjectId::Invalid());
}

void CAudioMIDISequencer::Initialize() {}

void CAudioMIDISequencer::Shutdown() { sSequences.clear(); }

void CAudioMIDISequencer::UpdateGameThread(float dt) {
  for (TSequences::iterator it = sSequences.begin(), last = sSequences.end(); it != last; ++it) {
    (*it)->AdvanceTime(dt);
  }
}

void CAudioMIDISequencer::PauseSounds(NAudioManager::EGameState state) {
  for (TSequences::iterator it = sSequences.begin(), last = sSequences.end(); it != last; ++it) {
    (*it)->Pause();
  }
}

void CAudioMIDISequencer::UnPauseSounds(NAudioManager::EGameState state) {
  for (TSequences::iterator it = sSequences.begin(), last = sSequences.end(); it != last; ++it) {
    (*it)->Resume();
  }
}

rstl::ncrc_ptr< CAudioMIDIInstance > CAudioMIDISequencer::CreateSequence(IObjectStore* store, const CObjectTag& tag) {
  if (!IsResource(tag)) {
    return rstl::make_ncrc_ptr< CAudioMIDIInstance >();
  }
  const TCachedToken< CAudioMIDI > midi(store->GetObj(tag));
  return rstl::make_ncrc_ptr< CAudioMIDIInstance >(midi);
}

uint CAudioMIDISequencer::AddSequence(IObjectStore* store, const CObjectTag& tag) {
  if (sNextId > 0x7ffffffe) {
    sNextId = 0;
  }
  const uint id = sNextId++;
  const rstl::ncrc_ptr< CAudioMIDIInstance > instance = CreateSequence(store, tag);
  instance->SetId(id);
  sSequences.push_back(instance);
  return id;
}

void CAudioMIDISequencer::ReleaseSequence(uint sequence) {
  const TSequences::iterator it = FindSequence(sequence);
  if (it != sSequences.end()) {
    (*it)->NotifyEvent(CMIDIEvent::FromSystemEvent(0, kSSE_Released, 0.f, 0));
    sSequences.erase(it);
  }
}

rstl::ncrc_ptr< CAudioMIDIInstance > CAudioMIDISequencer::GetSequencePointer(uint sequence) {
  if (sequence != uint(-1)) {
    const TSequences::iterator it = FindSequence(sequence);
    if (it != sSequences.end()) {
      return *it;
    }
  }
  return rstl::ncrc_ptr< CAudioMIDIInstance >();
}

void CAudioMIDISequencer::ReplaceMIDIResource(uint sequence, IObjectStore* store, const CObjectTag& tag) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    if (IsResource(tag) && store != nullptr) {
      const TCachedToken< CAudioMIDI > token(store->GetObj(tag));
      instance->ReplaceMIDIResource(token);
    } else {
      instance->ClearMIDIResource();
    }
  }
}

void CAudioMIDISequencer::SlaveToVoice(uint sequence, int voiceId, float timeScale) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->SlaveToSound(voiceId, CAudioMIDIInstance::kTS_Voice);
    instance->SetTimeScale(timeScale);
  }
}

void CAudioMIDISequencer::SlaveToMusicChannel(uint sequence, uint channel, float timeScale) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->SlaveToSound(channel, CAudioMIDIInstance::kTS_MusicChannel);
    instance->SetTimeScale(timeScale);
  }
}

void CAudioMIDISequencer::Unslave(uint sequence) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Unslave();
  }
}

void CAudioMIDISequencer::SetTimeOffset(uint sequence, float offset) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->SetTimeOffset(offset);
  }
}

void CAudioMIDISequencer::SetBeatResolution(uint sequence, ESequenceRhythm rhythm) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->SetBeatResolution(rhythm);
  }
}

void CAudioMIDISequencer::Start(uint sequence) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Start();
  }
}

void CAudioMIDISequencer::Stop(uint sequence) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Stop();
  }
}

void CAudioMIDISequencer::Pause(uint sequence) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Pause();
  }
}

void CAudioMIDISequencer::Restart(uint sequence) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Restart();
  }
}

void CAudioMIDISequencer::Resume(uint sequence) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Resume();
  }
}

void CAudioMIDISequencer::Rewind(uint sequence) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Rewind();
  }
}

void CAudioMIDISequencer::Step(uint sequence, EMIDIStepSize step) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->Step(step);
  }
}

bool CAudioMIDISequencer::IsLoaded(uint sequence) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->IsLoaded() : false;
}

bool CAudioMIDISequencer::IsPlaying(uint sequence) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->GetState() == CAudioMIDIInstance::kPS_Playing : false;
}

bool CAudioMIDISequencer::IsPaused(uint sequence) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->GetState() == CAudioMIDIInstance::kPS_Paused : false;
}

bool CAudioMIDISequencer::IsStopped(uint sequence) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->GetState() == CAudioMIDIInstance::kPS_Stopped : false;
}

float CAudioMIDISequencer::TimeUntilNextBeat(uint sequence, ESequenceRhythm rhythm) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->TimeUntilNextBeat(rhythm) : 0.f;
}

float CAudioMIDISequencer::TimeSinceLastBeat(uint sequence, ESequenceRhythm rhythm) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->TimeSinceLastBeat(rhythm) : 0.f;
}

void CAudioMIDISequencer::CollectEvents(uint sequence, uint pulse, float duration,
                                        rstl::vector< CMIDIEvent >& events) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->CollectEvents(pulse, duration, events);
  }
}

uint CAudioMIDISequencer::GetLastNotifiedPulse(uint sequence) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->GetLastNotifiedPulse() : 0;
}

CMIDIEvent CAudioMIDISequencer::GetLastEvent(uint sequence, uint channel, CMIDIEvent::EType type) {
  CAudioMIDIInstance* const instance = GetInstance(sequence);
  return instance != nullptr ? instance->GetLastEvent(channel, type) : CMIDIEvent();
}

rstl::single_ptr< ISlot > CAudioMIDISequencer::ConnectMIDIEvent(uint sequence,
                                                                TFunctorR< void, const CMIDIEvent& > callback) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    instance->ConnectMIDIEvent(callback);
  }
  return rstl::single_ptr< ISlot >();
}

rstl::single_ptr< ISlot >
CAudioMIDISequencer::ConnectMIDIMetaMessage(uint sequence,
                                            TFunctorR< void, const CAudioMIDI::CMetaMessage& > callback) {
  if (CAudioMIDIInstance* const instance = GetInstance(sequence)) {
    return instance->ConnectMIDIMetaMessage(callback);
  }
  return rstl::single_ptr< ISlot >();
}
