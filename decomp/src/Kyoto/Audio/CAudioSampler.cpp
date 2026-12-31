#include "Kyoto/Audio/CAudioSampler.hpp"

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/algorithm.hpp"

// What a channel that doesn't exist answers, and what a reset gives back.
static const SAudioSamplerChannelParameters sDefaultParameters;

namespace {

struct SVoiceIsNull {
  inline bool operator()(const CAudioSamplerVoice& voice) const { return !voice.GetHandle().IsValid(); }
};

struct SIsMonophonic {
  inline bool operator()(const TLockedToken< ISampleBankResource >& bank) const { return !bank->IsPolyphonic(); }
};

struct SIsBank {
  const CObjectTag& mTag;
  inline explicit SIsBank(const CObjectTag& tag) : mTag(tag) {}
  inline bool operator()(const TLockedToken< ISampleBankResource >& bank) const {
    return bank.GetObjectTag() == mTag;
  }
};

} // namespace

inline const SAudioSamplerChannelParameters& CAudioSampler::GetParameters(uint channel) const {
  return channel < kChannels ? mParameters[channel] : sDefaultParameters;
}

uint CAudioSampler::GetPolyphonicKey(const CAudioMIDI::SNote& note) {
  return 1 << 16 | note.mChannel << 8 | note.mKey;
}

uint CAudioSampler::GetChannelKey(const CAudioMIDI::SNote& note) { return 1 << 16 | note.mChannel << 8 | 0xff; }

CAudioSampler::CAudioSampler() : mBanks(), mParameters(), mVoices(), mSustainedVoices() { mCleanupList.reserve(17); }

CAudioSampler::CAudioSampler(CAudioSampler&& other) = default;

CAudioSampler& CAudioSampler::operator=(CAudioSampler&& other) {
  mBanks = rstl::move(other.mBanks);
  mParameters = rstl::move(other.mParameters);
  mVoices = rstl::move(other.mVoices);
  mCleanupList = rstl::move(other.mCleanupList);
  mSustainedVoices = rstl::move(other.mSustainedVoices);
  return *this;
}

CAudioSampler::~CAudioSampler() {}

void CAudioSampler::Update(float) {
  CullFinishedVoices();
  UpdateCleanupList();
}

void CAudioSampler::CullFinishedVoices() {
  for (TVoices& voices : mVoices.values()) {
    if (!voices.empty()) {
      CullVoiceList(voices);
    }
  }
  for (TVoices& voices : mSustainedVoices.values()) {
    if (!voices.empty()) {
      CullVoiceList(voices);
    }
  }
}

void CAudioSampler::UpdateCleanupList() {
  for (CAudioSamplerVoice& voice : mCleanupList) {
    if (!voice.GetHandle().HasActiveMetaSamples() && !voice.GetHandle().HasPendingActivations()) {
      voice.SetNull();
    }
  }
  mCleanupList.erase(rstl::remove_if(mCleanupList.begin(), mCleanupList.end(), SVoiceIsNull()), mCleanupList.end());
}

void CAudioSampler::Release() {
  for (TBanks& banks : mBanks) {
    banks.clear();
  }
}

bool CAudioSampler::IsDestroyable() const { return !HasAnyActiveBanks(); }

bool CAudioSampler::HasAnyActiveBanks() const {
  for (const TBanks& banks : mBanks) {
    if (!banks.empty()) {
      return true;
    }
  }
  return false;
}

void CAudioSampler::CullVoiceList(TVoices& voices) {
  for (CAudioSamplerVoice& voice : voices) {
    if (voice.GetHandle().IsValid() && !voice.GetHandle().IsPlaying()) {
      if (voice.GetHandle().HasActiveMetaSamples()) {
        mCleanupList.reserve(ulong(long(mCleanupList.size()) + 1));
        mCleanupList.push_back(voice);
      }
      voice.SetNull();
    }
  }
  voices.erase(rstl::remove_if(voices.begin(), voices.end(), SVoiceIsNull()), voices.end());
}

void CAudioSampler::SetChannelBank(uint channel, const CObjectTag& bank, IObjectStore& store) {
  ClearChannelBank(channel);
  AddChannelBank(channel, bank, store);
}

void CAudioSampler::ClearChannelBank(uint channel) {
  if (channel < kChannels) {
    mBanks[channel].clear();
  }
}

void CAudioSampler::AddChannelBank(uint channel, const CObjectTag& bank, IObjectStore& store) {
  if (channel < kChannels) {
    TBanks& banks = mBanks[channel];
    banks.reserve(ulong(long(banks.size()) + 1));
    banks.emplace_back(store.GetObj(bank));
  }
}

void CAudioSampler::SetChannelBank(uint channel, const TLockedToken< ISampleBankResource >& bank) {
  ClearChannelBank(channel);
  AddChannelBank(channel, bank);
}

void CAudioSampler::AddChannelBank(uint channel, const TLockedToken< ISampleBankResource >& bank) {
  if (channel < kChannels) {
    TBanks& banks = mBanks[channel];
    banks.reserve(ulong(long(banks.size()) + 1));
    banks.emplace_back(bank);
  }
}

void CAudioSampler::RemoveChannelBank(uint channel, const CObjectTag& bank) {
  TBanks& banks = mBanks[channel];
  const TBanks::iterator at = rstl::find_if(banks.begin(), banks.end(), SIsBank(bank));
  if (banks.end() != at) {
    banks.erase(at, at + 1);
  }
}

void CAudioSampler::SetMuted(uint channel, bool muted) {
  if (channel == 0) {
    for (SAudioSamplerChannelParameters& parameters : mParameters) {
      parameters.mMuted = muted;
    }
  } else if (channel < kChannels) {
    mParameters[channel].mMuted = muted;
  }
  SetVoiceEntriesMuted(mVoices, channel, muted);
  SetVoiceEntriesMuted(mSustainedVoices, channel, muted);
}

void CAudioSampler::SetVoiceEntriesMuted(TVoiceMap& voices, uint channel, bool muted) {
  const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(voices, channel, 1);
  for (TKeyIterator it = range.first; it != range.second; ++it) {
    for (CAudioSamplerVoice& voice : VoiceVectorFromKeyIterator(voices, it)) {
      if (voice.GetHandle().IsPlaying()) {
        voice.Handle().SetMuted(muted);
      }
    }
  }
}

rstl::pair< CAudioSampler::TKeyIterator, CAudioSampler::TKeyIterator >
CAudioSampler::GetKeyRangeForChannel(TVoiceMap& voices, uint channel, uint group) {
  const uint first = (channel == 0 ? 1 << 8 : channel << 8) + (group << 16);
  const uint last = (channel == 0 ? kChannels << 8 : (channel << 8) + (1 << 8)) + (group << 16);
  const TKeyIterator begin =
      rstl::lower_bound(voices.keys().begin(), voices.keys().end(), first, rstl::less< uint >());
  const TKeyIterator end = rstl::upper_bound(begin, voices.keys().end(), last, rstl::less< uint >());
  return rstl::pair< TKeyIterator, TKeyIterator >(begin, end);
}

CAudioSampler::TVoices& CAudioSampler::VoiceVectorFromKeyIterator(TVoiceMap& voices, const TKeyIterator& key) {
  return voices.values()[int(key - voices.keys().begin())];
}

bool CAudioSampler::IsMuted(uint channel) const { return channel < kChannels && mParameters[channel].mMuted; }

void CAudioSampler::SetModWheel(uint channel, uint value) {
  const uchar scale = value < 127 ? value : 127;
  if (channel == 0) {
    for (SAudioSamplerChannelParameters& parameters : mParameters) {
      parameters.mControllers[kCM_ModWheel] = scale;
    }
  } else if (channel < kChannels) {
    mParameters[channel].mControllers[kCM_ModWheel] = scale;
  }
}

uchar CAudioSampler::GetChannelModWheel(uint channel) const {
  return GetParameters(channel).mControllers[kCM_ModWheel];
}

void CAudioSampler::SetVolume(uint channel, float volume) {
  if (channel < kChannels) {
    mParameters[channel].mVolume = volume;
    UpdatePlayingSoundVolume(channel);
  }
}

void CAudioSampler::UpdatePlayingSoundVolume(uint channel) {
  const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(mVoices, channel, 1);
  for (TKeyIterator it = range.first; it != range.second; ++it) {
    const float volume = mParameters[uchar(*it >> 8)].GetChannelVolume();
    for (CAudioSamplerVoice& voice : VoiceVectorFromKeyIterator(mVoices, it)) {
      if (voice.GetHandle().IsPlaying()) {
        voice.Handle().SetVolume(volume * voice.GetVolume());
      }
    }
  }
}

float CAudioSampler::GetVolume(uint channel) const { return GetParameters(channel).mVolume; }

float CAudioSampler::GetChannelVolume(uint channel) const { return GetParameters(channel).GetChannelVolume(); }

void CAudioSampler::SetExpression(uint channel, uint value) {
  if (channel < kChannels) {
    mParameters[channel].mControllers[kCM_Expression] = value < 127 ? value : 127;
    UpdatePlayingSoundVolume(channel);
  }
}

uchar CAudioSampler::GetExpression(uint channel) const { return GetParameters(channel).mControllers[kCM_Expression]; }

void CAudioSampler::PlayEvent(const CMIDIEvent& event) {
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    PlayNote(event.GetNote(), rstl::optional_object< CVector3f >(), CObjectId::Invalid());
    break;
  case CMIDIEvent::kT_NoteOff:
    StopNote(event.GetNote());
    break;
  case CMIDIEvent::kT_CC:
    SetCC(event.GetChannel(), event.GetController(), event.GetData() & 0xffffff);
    break;
  case CMIDIEvent::kT_Pitch:
    SetPitchWheel(event.GetChannel(), event.GetData());
    break;
  default:
    break;
  }
}

void CAudioSampler::PlayNote(const CAudioMIDI::SNote& note, const rstl::optional_object< CVector3f >& position,
                             const CObjectId& area) {
  mParameters[note.mChannel].RecordNoteOn(note);
  PlayNoteInternal(note, position, area);
}

void CAudioSampler::StopNote(const CAudioMIDI::SNote& note) {
  SAudioSamplerChannelParameters& parameters = mParameters[note.mChannel];
  parameters.RecordNoteOff(note);
  const TBanks& banks = GetBanksForChannel(note.mChannel, true);
  const bool polyphonic = rstl::find_if(banks.begin(), banks.end(), SIsMonophonic()) == banks.end();
  TVoices* const voices = mVoices.find_sorted(polyphonic ? GetPolyphonicKey(note) : GetChannelKey(note));
  if (voices == nullptr || voices->empty()) {
    return;
  }
  if (polyphonic) {
    if (parameters.mSustain) {
      SustainVoiceList(*voices);
      return;
    }
  } else if (note.mKey != (*voices)[0].GetNote().mKey) {
    return; // another one plays there by now
  }
  StopVoiceList(*voices);
}

void CAudioSampler::SetCC(uint channel, uint controller, uint value) {
  switch (controller) {
  case kCM_ModWheel:
    SetModWheel(channel, value);
    break;
  case kCM_Muted:
    SetMuted(channel, value > 63);
    break;
  case kCM_Volume:
    SetVolume(channel, NAxal::ConvertMIDICCToScale(value < 127 ? value : 127));
    break;
  case kCM_Pan:
    SetPan(channel, float(value) / 127.f * 2.f + -1.f);
    break;
  case kCM_Expression:
    SetExpression(channel, value);
    break;
  case kCM_SurroundPan:
    SetSurroundPan(channel, float(value) / 127.f * 2.f + -1.f);
    break;
  case kCM_Sustain:
    SetSustain(channel, value > 63);
    break;
  case kCM_AllSoundOff:
    AllSoundOff(channel);
    break;
  case kCM_ResetControllers:
    ResetControllers(channel);
    break;
  case kCM_AllNotesOff:
    AllNotesOff(channel);
    break;
  default:
    break;
  }
}

void CAudioSampler::SetPitchWheel(uint channel, uint value) {
  SetPitchWheel(channel, NAxal::ConvertMIDIBendToNormalized(int(value)));
}

void CAudioSampler::PlayNoteInternal(const CAudioMIDI::SNote& note,
                                     const rstl::optional_object< CVector3f >& position, const CObjectId& area) {
  const uint channel = note.mChannel;
  const TBanks& banks = GetBanksForChannel(channel, true);
  const bool polyphonic = rstl::find_if(banks.begin(), banks.end(), SIsMonophonic()) == banks.end();
  TVoices& voices = VoiceVectorForKey(polyphonic ? GetPolyphonicKey(note) : GetChannelKey(note));
  const SAudioSamplerChannelParameters& parameters = mParameters[channel];
  if (!voices.empty()) {
    if (parameters.mSustain) {
      SustainVoiceList(voices);
    } else {
      StopVoiceList(voices);
    }
  }
  for (const TLockedToken< ISampleBankResource >& bank : banks) {
    if (position.valid()) {
      bank->Play3D(voices, note, parameters, 1.f, 0.f, *position, area, 0, 0);
    } else {
      bank->Play2D(voices, note, parameters, 1.f, 0.f, area, 0, 0);
    }
  }
  if (parameters.mMuted) {
    for (CAudioSamplerVoice& voice : voices) {
      voice.Handle().SetMuted(true);
    }
  }
}

void CAudioSampler::PlayPortamentoNote(const CAudioMIDI::SNote& note, const CAudioMIDI::SNote& from,
                                       const rstl::optional_object< CVector3f >& position, const CObjectId& area) {
  SAudioSamplerChannelParameters& parameters = mParameters[note.mChannel];
  parameters.mLastNote = from;
  parameters.ComputePortamento(note);
  PlayNoteInternal(note, position, area);
  parameters.RecordNoteOn(note);
}

const CAudioSampler::TBanks& CAudioSampler::GetBanksForChannel(uint channel, bool unlessMuted) const {
  static const TBanks sNoBanks;
  if (channel >= kChannels || (unlessMuted && mParameters[channel].mMuted)) {
    return sNoBanks;
  }
  const TBanks& banks = mBanks[channel];
  return banks.empty() ? mBanks[0] : banks;
}

CAudioSampler::TVoices& CAudioSampler::VoiceVectorForKey(uint key) {
  if (TVoices* const voices = mVoices.find_sorted(key)) {
    return *voices;
  }
  TVoices voices;
  voices.reserve(4);
  mVoices.insert_sorted(key, rstl::move(voices));
  return *mVoices.find_sorted(key);
}

void CAudioSampler::SustainVoiceList(TVoices& voices) {
  const uint key = GetChannelKey(voices[0].GetNote());
  if (TVoices* const sustained = mSustainedVoices.find_sorted(key)) {
    sustained->reserve(ulong(long(sustained->size()) + long(voices.size())));
    sustained->insert_into(sustained->end(), ulong(voices.end() - voices.begin()), voices.begin());
    voices.clear();
  } else {
    mSustainedVoices.insert_sorted(key, rstl::move(voices));
  }
}

void CAudioSampler::StopVoiceList(TVoices& voices) {
  if (voices.empty()) {
    return;
  }
  for (CAudioSamplerVoice& voice : voices) {
    voice.Handle().Stop();
    if (voice.GetHandle().HasActiveMetaSamples()) {
      mCleanupList.reserve(ulong(long(mCleanupList.size()) + 1));
      mCleanupList.push_back(voice);
    }
    voice.SetNull();
  }
  voices.clear();
}

void CAudioSampler::SetPan(uint channel, float pan) {
  if (channel == 0) {
    for (SAudioSamplerChannelParameters& parameters : mParameters) {
      parameters.mPan = pan;
    }
  } else if (channel < kChannels) {
    mParameters[channel].mPan = pan;
  }
  const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(mVoices, channel, 1);
  for (TKeyIterator it = range.first; it != range.second; ++it) {
    for (CAudioSamplerVoice& voice : VoiceVectorFromKeyIterator(mVoices, it)) {
      if (voice.GetHandle().IsPlaying()) {
        voice.Handle().SetPan(pan);
      }
    }
  }
}

void CAudioSampler::SetSurroundPan(uint channel, float pan) {
  if (channel == 0) {
    for (SAudioSamplerChannelParameters& parameters : mParameters) {
      parameters.mSurroundPan = pan;
    }
  } else if (channel < kChannels) {
    mParameters[channel].mSurroundPan = pan;
  }
  const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(mVoices, channel, 1);
  for (TKeyIterator it = range.first; it != range.second; ++it) {
    for (CAudioSamplerVoice& voice : VoiceVectorFromKeyIterator(mVoices, it)) {
      if (voice.GetHandle().IsPlaying()) {
        voice.Handle().SetSurroundPan(pan);
      }
    }
  }
}

void CAudioSampler::SetSustain(uint channel, bool sustain) {
  if (channel == 0) {
    for (uint i = 1; i < kChannels; ++i) {
      SetSustain(i, sustain);
    }
  } else if (channel < kChannels) {
    SAudioSamplerChannelParameters& parameters = mParameters[channel];
    if (parameters.mSustain != sustain) {
      if (!sustain) {
        const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(mSustainedVoices, channel, 1);
        for (TKeyIterator it = range.first; it != range.second; ++it) {
          StopVoiceList(VoiceVectorFromKeyIterator(mSustainedVoices, it));
        }
      }
      parameters.mSustain = sustain;
    }
  }
}

void CAudioSampler::ResetControllers(uint channel) {
  if (channel == 0) {
    for (uint i = 1; i < kChannels; ++i) {
      ResetControllers(i);
    }
  } else if (channel < kChannels) {
    SetSustain(channel, false);
    SetMuted(channel, false);
    SetPan(channel, sDefaultParameters.mPan);
    SetPitchWheel(channel, sDefaultParameters.mPitchWheel);
    SetExpression(channel, sDefaultParameters.mControllers[kCM_Expression]);
    SetVolume(channel, sDefaultParameters.mVolume);
    UpdatePlayingSoundVolume(channel);
  }
}

void CAudioSampler::AllNotesOff(uint channel) {
  const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(mVoices, channel, 1);
  for (TKeyIterator it = range.first; it != range.second; ++it) {
    StopVoiceList(VoiceVectorFromKeyIterator(mVoices, it));
  }
}

void CAudioSampler::AllSoundOff(uint channel) {
  const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(mVoices, channel, 1);
  for (TKeyIterator it = range.first; it != range.second; ++it) {
    StopVoiceList(VoiceVectorFromKeyIterator(mVoices, it));
  }
}

void CAudioSampler::SetPitchWheel(uint channel, float value) {
  if (channel == 0) {
    for (SAudioSamplerChannelParameters& parameters : mParameters) {
      parameters.mPitchWheel = value;
    }
  } else if (channel < kChannels) {
    mParameters[channel].mPitchWheel = value;
  }
  const rstl::pair< TKeyIterator, TKeyIterator > range = GetKeyRangeForChannel(mVoices, channel, 1);
  for (TKeyIterator it = range.first; it != range.second; ++it) {
    for (CAudioSamplerVoice& voice : VoiceVectorFromKeyIterator(mVoices, it)) {
      if (voice.GetHandle().IsPlaying()) {
        // The game does nothing here: only new notes hear the wheel.
      }
    }
  }
}

bool CAudioSampler::IsSustained(uint channel) const { return channel < kChannels && mParameters[channel].mSustain; }

void CAudioSampler::SelectPatch(uint, uint) {}

void CAudioSampler::SetAfterTouch(uint, uint, uint) {}

void CAudioSampler::SetChannelPressure(uint, uint) {}
