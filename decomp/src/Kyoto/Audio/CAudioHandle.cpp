#include "Kyoto/Audio/CAudioHandle.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffectInstance.hpp"

static const CAudioHandle skNullHandle;

const CAudioHandle& CAudioHandle::NullHandle() { return skNullHandle; }

CAudioHandle::CAudioHandle() : mId(uint(-1)) {}

CAudioHandle::CAudioHandle(TAudioInstanceId id) : mId(id) {}

void CAudioHandle::SetNull() { mId = TAudioInstanceId(uint(-1)); }

void CAudioHandle::Stop() {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->Stop();
  }
}

void CAudioHandle::ForceStop() {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->StopNoFadeOut();
  }
}

bool CAudioHandle::IsPlaying() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr && instance->IsAllocated() && !instance->mStopping;
}

bool CAudioHandle::IsAllocated() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->IsAllocated() : false;
}

bool CAudioHandle::IsStreaming() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr && instance->IsAllocated() && instance->IsStreaming();
}

void CAudioHandle::SetDistanceAttenuation(bool attenuated) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetDistanceAttenuation(attenuated);
  }
}

void CAudioHandle::SetTransform(const CTransform4f& xf) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetTransformVelocity(xf, CVector3f::skZeroVector);
  }
}

void CAudioHandle::SetTransformAndVelocity(const CTransform4f& xf, const CVector3f& velocity) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetTransformVelocity(xf, velocity);
  }
}

void CAudioHandle::SetTransformAndFrameDelta(const CTransform4f& xf, const CVector3f& delta, float dt) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetTransformVelocity(xf, 1.f / dt * delta);
  }
}

void CAudioHandle::SetTransformWithTimeDelta(const CTransform4f& xf, float dt) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetTransformVelocity(
        xf, 1.f / dt * (xf.GetTranslation() - instance->mTransform.GetTranslation()));
  }
}

void CAudioHandle::SetPan(float pan) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mPan = pan;
  }
}

void CAudioHandle::SetPanBend(float bend) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mPanBend = bend;
  }
}

void CAudioHandle::SetPanTime(float time) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mPanTime = time;
  }
}

void CAudioHandle::ClearPanTime() {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mPanTime = -1.f;
  }
}

void CAudioHandle::SetSurroundSend(float send) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mSurroundSend = send;
  }
}

void CAudioHandle::SetSurroundPan(float pan) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mSurroundPan = pan;
  }
}

void CAudioHandle::SetSurroundPanBend(float bend) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mSurroundPanBend = bend;
  }
}

void CAudioHandle::SetSurroundPanTime(float time) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mSurroundPanTime = time;
  }
}

void CAudioHandle::ClearSurroundPanTime() {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mSurroundPanTime = -1.f;
  }
}

void CAudioHandle::SetVolume(float volume) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mVolume = volume;
  }
}

void CAudioHandle::SetPitchBend(float bend) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mPitchBend = bend;
  }
}

void CAudioHandle::SetPitchShift(float shift) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mPitchShift = shift;
  }
}

bool CAudioHandle::GetMuted() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this);
  return instance != nullptr && instance->mMuted;
}

void CAudioHandle::SetMuted(bool muted) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetMuted(muted);
  }
}

bool CAudioHandle::IsPaused() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->IsPaused() : false;
}

void CAudioHandle::SetPaused(bool paused) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetPaused(paused);
  }
}

void CAudioHandle::Set3DMinMaxDistance(float min, float max) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->Set3DMinMaxDistance(min, max);
  }
}

void CAudioHandle::Set3DMinMaxDistance(float min, float max, float curve) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->Set3DMinMaxDistance(min, max, curve);
  }
}

void CAudioHandle::SetFadeOutTime(float time, float curve) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetFadeOutTime(time, curve);
  }
}

void CAudioHandle::SetFadeInTime(float time, float curve) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetFadeInTime(time, curve);
  }
}

void CAudioHandle::SetPositionInSeconds(float time) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetPositionInSeconds(time);
  }
}

bool CAudioHandle::IsLooped() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->IsLooped() : false;
}

const CTransform4f& CAudioHandle::GetTransform() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->mTransform : CTransform4f::skIdentity;
}

bool CAudioHandle::IsVocal() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->IsVocal() : false;
}

float CAudioHandle::GetVocalPriority() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->GetVocalPriority() : 0.f;
}

void CAudioHandle::SetEmitterRadius(float radius) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mEmitterRadius = radius;
  }
}

void CAudioHandle::SetVoiceFilter(const NAxal::SFilterSettings& filter) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetVoiceFilter(filter);
  }
}

void CAudioHandle::SetVolumeCategory(NAudioManager::EVolumeCategory category) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetVolumeCategory(category);
  }
}

NAudioManager::EVolumeCategory CAudioHandle::GetVolumeCategory() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->mVolumeCategory : NAudioManager::EVolumeCategory(0);
}

void CAudioHandle::SetGameState(NAudioManager::EGameState state) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mGameState = state;
  }
}

void CAudioHandle::AdjustSurroundAngleMultiplier(float factor) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->AdjustSurroundAngleMultiplier(factor);
  }
}

void CAudioHandle::SetUserCenterChannelUsage(float usage) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mCenterChannelUsage = usage;
  }
}

void CAudioHandle::SetSpatialUserFactor(uint factor, float value) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetSpatialUserFactor(factor, value);
  }
}

void CAudioHandle::SetObstructOnce(bool once) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mObstructOnce = once;
  }
}

rstl::single_ptr< ISlot > CAudioHandle::ConnectToRetronome(FRetronomeCallback callback, float offset, ulong events) {
  CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this);
  if (instance == nullptr) {
    return rstl::single_ptr< ISlot >();
  }
  return instance->ConnectToRetronome(callback, offset, events);
}

bool CAudioHandle::HasActiveMetaSamples() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr && !instance->mSamples.empty();
}

bool CAudioHandle::HasPendingActivations() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->HasPendingActivations() : false;
}

void CAudioHandle::MakeRetronomeMusicForChannel(int channel) {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->MakeRetronomeMusicForChannel(channel);
  }
}

float CAudioHandle::GetRetronomeTime() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->GetRetronomeTime() : 0.f;
}

float CAudioHandle::GetRemainingTime() const {
  const CAudioSoundEffectInstance* instance = CAudioManager::GetAudioSoundEffectInstance(*this);
  return instance != nullptr ? instance->GetRemainingTime() : 0.f;
}

void CAudioHandle::MarkAsMusic() {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->SetVolumeCategory(NAudioManager::kVC_Unknown1);
  }
}

void CAudioHandle::MarkAsContinuesThroughPlayerRespawn() {
  if (CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(*this)) {
    instance->mContinuesThroughPlayerRespawn = true;
  }
}
