#include "Kyoto/Audio/CAudioOutputDeviceManager.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalCPUEffects.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/NAxal.hpp"

static const float kFadeRate = 8.f; // per second; the name is a guess

void CAudioOutputDeviceManager::Startup() {
  NAxal::SCompressorProperties soft;
  soft.mActive = true;
  soft.mThreshold = -9.f;
  soft.mRatio = 4.f;
  soft.mAttack = 3.f;
  soft.mRelease = 30.f;
  soft.mInputGain = 1.f;
  soft.mOutputGain = -1.f;
  NAxal::SCompressorProperties loud;
  loud.mActive = true;
  loud.mThreshold = -12.f;
  loud.mRatio = 4.f;
  loud.mAttack = 3.f;
  loud.mRelease = 30.f;
  loud.mInputGain = 1.5f;
  loud.mOutputGain = 1.f;

  ConfigureEffectChainBegin(1);
  AddEffect(soft);
  ConfigureEffectChainEnd(NAxal::kOD_0);
  ConfigureEffectChainBegin(1);
  AddEffect(soft);
  ConfigureEffectChainEnd(NAxal::kOD_1);
  ConfigureEffectChainBegin(1);
  AddEffect(loud);
  ConfigureEffectChainEnd(NAxal::kOD_2);
}

void CAudioOutputDeviceManager::ConfigureEffectChainBegin(uint count) {
  mNewEffects.clear();
  mNewEffects.reserve(count);
}

void CAudioOutputDeviceManager::AddEffect(const NAxal::SCompressorProperties& properties) {
  mNewEffects.push_back(rstl::make_ncrc_ptr< CAxalCPUEffectCompressor >(properties));
}

void CAudioOutputDeviceManager::ConfigureEffectChainEnd(NAxal::EOutputDevice device) {
  mEffects[device] = rstl::move(mNewEffects);
  if (mDevice == device) {
    mWantedDevice = device;
    mState = kS_FadeOut;
    mFade = 1.f;
  }
}

void CAudioOutputDeviceManager::PrepareForShutdown() {
  mNewEffects = TEffects();
  TEffects none;
  CAudioManager::mpAxalSystem->SwapFinalMixEffects(none);
  mState = kS_ShutDown;
}

bool CAudioOutputDeviceManager::CanShutDown() const { return mState == kS_ShutDown; }

void CAudioOutputDeviceManager::Shutdown() {
  for (TEffects& effects : mEffects) {
    effects = TEffects();
  }
}

void CAudioOutputDeviceManager::SetOutputDeviceImmediate(NAxal::EOutputDevice device) {
  mWantedDevice = device;
  mState = kS_Ready;
  mFade = 0.f;
  ApplyDevice();
}

void CAudioOutputDeviceManager::ApplyDevice() {
  mDevice = mWantedDevice;
  TEffects effects;
  effects.reserve(mEffects[mDevice].size());
  for (const rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects[mDevice]) {
    effects.push_back(effect);
  }
  CAudioManager::mpAxalSystem->SwapFinalMixEffects(effects);
}

void CAudioOutputDeviceManager::SetOutputDeviceGradual(NAxal::EOutputDevice device) {
  if (mDevice == device) {
    return;
  }
  switch (mState) {
  case kS_Ready:
    mWantedDevice = device;
    mState = kS_FadeOut;
    mFade = 1.f;
    break;
  case kS_FadeOut:
    mWantedDevice = device;
    break;
  case kS_FadeIn:
    mWantedDevice = device;
    mFade = 1.f - mFade;
    mState = kS_FadeOut;
    break;
  default:
    break;
  }
}

void CAudioOutputDeviceManager::Update(float dt) {
  switch (mState) {
  case kS_FadeOut:
    mFade += dt * -kFadeRate;
    if (mFade <= 0.f) {
      CAudioManager::SetMasterVolume(0.f);
      ApplyDevice();
      mState = kS_FadeIn;
      mFade = 1.f;
    } else {
      CAudioManager::SetMasterVolume(mFade);
    }
    break;
  case kS_FadeIn:
    mFade += dt * -kFadeRate;
    if (mFade <= 0.f) {
      CAudioManager::SetMasterVolume(1.f);
      mState = kS_Ready;
      mFade = 0.f;
    } else {
      CAudioManager::SetMasterVolume(1.f - mFade);
    }
    break;
  default:
    break;
  }
}

void CAudioOutputDeviceManager::AddEffect(const NAxal::SDelayProperties& properties) {
  mNewEffects.push_back(rstl::make_ncrc_ptr< CAxalCPUEffectDelay >(
      properties, CAudioManager::mpAxalSystem->GetSystemPoolAllocator()));
}

void CAudioOutputDeviceManager::AddEffect(const NAxal::SFilterEffectProperties& properties) {
  mNewEffects.push_back(rstl::make_ncrc_ptr< CAxalCPUEffectBiQuad >(properties, NAxal::GetSampleRate()));
}

void CAudioOutputDeviceManager::AddEffect(const NAxal::SSoundLevelMeterEffectProperties& properties) {
  mNewEffects.push_back(rstl::make_ncrc_ptr< CAxalCPUEffectSoundLevelMeter >(properties));
}

void CAudioOutputDeviceManager::AddEffect(const NAxal::SLimiterProperties& properties) {
  mNewEffects.push_back(rstl::make_ncrc_ptr< CAxalCPUEffectLimiter >(properties));
}

void CAudioOutputDeviceManager::AddEffect(const NAxal::SInterAuralCrosstalkSettings& settings) {
  mNewEffects.push_back(rstl::make_ncrc_ptr< CAxalCPUEffectInterAuralCrosstalk >(settings));
}
