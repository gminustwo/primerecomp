#include "Kyoto/Audio/CAxalHandle.hpp"

#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "rstl/algorithm.hpp"

static const int kLeastImportant = 255;

CAxalHandle::CAxalHandle(int id, CAxalSystem* system) : mId(id), mSystem(system) {}

CAxalVoice* CAxalHandle::GetAxalVoice() const { return mSystem->GetVoiceFromId(mId); }

CAxalVoice* CAxalHandle::AxalVoice() const { return mSystem->GetVoiceFromId(mId); }

void CAxalHandle::SetTransform(const CTransform4f& xf) {
  if (CAxalVoice* voice = AxalVoice()) {
    voice->SetTransform(xf);
  }
}

void CAxalHandle::SetPaused(bool paused) {
  if (CAxalVoice* voice = AxalVoice()) {
    voice->SetPaused(paused, voice->mPausedBySystem);
  }
}

void CAxalHandle::SetInstanceLimit(const rstl::ncrc_ptr< NAxal::CInstanceLimit >& limit) {
  if (CAxalVoice* voice = AxalVoice()) {
    voice->mInstanceLimit = limit;
  }
}

uint CAxalHandle::GetDefaultFrequency() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->mSampleRate;
  }
  return RProductionFlags::gAudioOutputRate;
}

uint CAxalHandle::GetSampleCount() const {
  const CAxalVoice* voice = GetAxalVoice();
  if (voice != nullptr && voice->mProvider.get() != nullptr) {
    return voice->mProvider->GetSampleCount();
  }
  return 0;
}

void CAxalHandle::Stop() { mSystem->StopVoice(mId); }

bool CAxalHandle::IsHandlePlaying() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->mInUse && !voice->IsPaused() && !voice->mCanceled;
  }
  return false;
}

bool CAxalHandle::IsVirtual() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->IsVirtual();
  }
  return false;
}

bool CAxalHandle::IsLooping() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->mLooping;
  }
  return false;
}

bool CAxalHandle::IsStreaming() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->mStreaming;
  }
  return false;
}

float CAxalHandle::GetAudibility() const { return 0.f; }

void CAxalHandle::SetPriority(int priority) {
  if (CAxalVoice* voice = AxalVoice()) {
    voice->mPriority = priority > kLeastImportant ? 0 : rstl::min_val(kLeastImportant - priority, 100);
  }
}

int CAxalHandle::GetPriority() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->mPriority;
  }
  return 0;
}

float CAxalHandle::GetDynamicPriority() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->GetDynamicPriority();
  }
  return 0.f;
}

void CAxalHandle::AllowAcoustics(bool allow) {
  if (CAxalVoice* voice = AxalVoice()) {
    voice->SetAllowAcoustics(allow);
  }
}

void CAxalHandle::SetPositionInSeconds(float time) {
  if (CAxalVoice* voice = AxalVoice()) {
    voice->SetPositionInSeconds(time);
  }
}

void CAxalHandle::SetIsMusic(bool music) {
  if (CAxalVoice* voice = AxalVoice()) {
    voice->mIsMusic = music;
  }
}

rstl::single_ptr< ISlot > CAxalHandle::ConnectToRetronome(FRetronomeCallback callback, float offset, ulong events) {
  return mSystem->ConnectToVoiceRetronome(mId, callback, offset, events);
}

float CAxalHandle::GetCurrentPlaybackTime() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->mCurrentTime;
  }
  return 0.f;
}

float CAxalHandle::GetDuration() const {
  if (const CAxalVoice* voice = GetAxalVoice()) {
    return voice->mDuration;
  }
  return 0.f;
}

void CAxalHandle::MakeRetronomeMusicForChannel(int channel) { mSystem->SetRetronomeMusicChannel(channel, *this); }
