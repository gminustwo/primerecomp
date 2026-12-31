#include "Kyoto/Audio/CAxalSubMixDSPEffect.hpp"

#include "Kyoto/Audio/CAxalSubMixCPUEffect.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CBiQuadEffect.hpp"
#include "Kyoto/Audio/CCompressorEffect.hpp"
#include "Kyoto/Audio/CDelayEffect.hpp"
#include "Kyoto/Audio/CReverbEffect.hpp"
#include "Kyoto/Audio/CReverbI3DL2Effect.hpp"

CAxalSubMixDSPEffect::CAxalSubMixDSPEffect(const NAxal::SChannelContribution& contribution, IAllocator* allocator)
: IAxalSubMixEffect(contribution, allocator) {
  mEffects.reserve(1);
}

CAxalSubMixDSPEffect::~CAxalSubMixDSPEffect() {
  mEffects.clear();
  mEndingEffects.clear();
}

void CAxalSubMixDSPEffect::Begin(CAxalSystem& system) {
  CAxalAcousticEffect::Begin(system);
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    effect->Begin(system);
  }
}

// Makes room for so many more, at least twice what there was.
static inline void ReserveMore(rstl::vector< rstl::ncrc_ptr< CAxalAcousticEffect > >& effects, ulong more) {
  const ulong needed = ulong(effects.size()) + more;
  if (needed > ulong(effects.capacity())) {
    ulong capacity = ulong(long(effects.capacity() * 2));
    if (capacity <= more) {
      capacity = more;
    }
    while (capacity < needed) {
      capacity *= 2;
    }
    effects.reserve(capacity);
  }
}

void CAxalSubMixDSPEffect::End(CAxalSystem& system) {
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    effect->End(system);
  }
  if (mEndingEffects.empty()) {
    CScopedWriterLock lock(system.EffectsLock());
    mEndingEffects.swap(mEffects);
  } else {
    ReserveMore(mEffects, mEndingEffects.size()); // meant for the other one, it seems
    for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
      mEndingEffects.push_back(effect);
    }
    CScopedWriterLock lock(system.EffectsLock());
    mEffects.clear();
  }
}

bool CAxalSubMixDSPEffect::HasEnded(CAxalSystem& system) {
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEndingEffects) {
    if (!effect->HasEnded(system)) {
      return false;
    }
  }
  mEndingEffects.clear();
  return mEffects.empty();
}

bool CAxalSubMixDSPEffect::InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels,
                                        uint lane) {
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    if (!effect->InitOnSubMix(system, mix, channels, lane)) {
      return false;
    }
  }
  mReturnLevel = 1.f;
  SetReturnLevel(system, 1.f);
  mWetMix = 0;
  mInitialized = true;
  return true;
}

void CAxalSubMixDSPEffect::SetReturnLevel(CAxalSystem& system, float level) {
  if (!mInitialized || mWetMix == 0) {
    return;
  }
  if (nn::audio::SubMixType* mix = system.WetMix(mWetMix)) {
    nn::audio::SetSubMixVolume(mix, mReturnLevel * level);
  }
}

bool CAxalSubMixDSPEffect::Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                                float t) {
  if (!InitOnSubMix(system, system.WetMix(wetMix), channels, 0)) {
    return false;
  }
  mWetMix = wetMix;
  SetWetDryMix(system, wetDry);
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    effect->Update(system, t);
  }
  mReturnLevel = returnLevel;
  SetReturnLevel(system, 0.f);
  SendAllProperties();
  return true;
}

void CAxalSubMixDSPEffect::SendAllProperties() {
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    effect->SendAllProperties();
  }
}

bool CAxalSubMixDSPEffect::Update(CAxalSystem& system, float t) {
  bool changed = true;
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    changed &= effect->Update(system, t);
  }
  // one that ended leaves an empty place until all have
  int left = 0;
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEndingEffects) {
    if (effect->HasEnded(system)) {
      effect = rstl::ncrc_ptr< CAxalAcousticEffect >();
    } else {
      ++left;
    }
  }
  if (left == 0) {
    mEndingEffects.clear();
  }
  return changed;
}

void CAxalSubMixDSPEffect::AuxUpdate() {
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    effect->AuxUpdate();
  }
}

void CAxalSubMixDSPEffect::ClearEffectChain(CAxalSystem& system) {
  End(system);
  mEffects.clear();
}

uint CAxalSubMixDSPEffect::AddEffectInternal(rstl::ncrc_ptr< CAxalAcousticEffect > effect) {
  ReserveMore(mEffects, 1);
  mEffects.push_back(effect);
  return mEffects.size();
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system, const NAxal::SCompressorProperties& properties) {
  return AddEffectInternal(rstl::make_ncrc_ptr< CCompressorEffect >(properties, mContribution, mAllocator));
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system, const NAxal::SDelayProperties& properties) {
  return AddEffectInternal(rstl::make_ncrc_ptr< CDelayEffect >(properties, mContribution, mAllocator));
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system, const NAxal::SFilterEffectProperties& properties) {
  return AddEffectInternal(rstl::make_ncrc_ptr< CBiQuadEffect >(properties, mContribution));
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system, const NAxal::SReverbProperties& properties) {
  return AddEffectInternal(rstl::make_ncrc_ptr< CReverbEffect >(properties, mContribution, mAllocator));
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system, const NAxal::SReverbI3DL2Properties& properties) {
  return AddEffectInternal(rstl::make_ncrc_ptr< CReverbI3DL2Effect >(properties, mContribution, mAllocator));
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system, const NAxal::SReverbFieldProperties& properties) {
  return AddEffectInternal(
      rstl::make_ncrc_ptr< CReverbI3DL2Effect >(NAxal::SReverbI3DL2Properties(), mContribution, mAllocator));
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system,
                                     const NAxal::SSoundLevelMeterEffectProperties& properties) {
  rstl::ncrc_ptr< CAxalSubMixCPUEffect > effect =
      rstl::make_ncrc_ptr< CAxalSubMixCPUEffect >(mContribution, mAllocator);
  effect->AddEffect(system, properties);
  return AddEffectInternal(effect);
}

uint CAxalSubMixDSPEffect::AddEffect(CAxalSystem& system, const NAxal::SLimiterProperties& properties) {
  rstl::ncrc_ptr< CAxalSubMixCPUEffect > effect =
      rstl::make_ncrc_ptr< CAxalSubMixCPUEffect >(mContribution, mAllocator);
  effect->AddEffect(system, properties);
  return AddEffectInternal(effect);
}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SCompressorProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CCompressorEffect* >(mEffects[index - 1].get())->ResetProperties(properties);
  }
}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SDelayProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CDelayEffect* >(mEffects[index - 1].get())->ResetProperties(properties);
  }
}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SFilterEffectProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CBiQuadEffect* >(mEffects[index - 1].get())->ResetProperties(properties);
  }
}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SReverbProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CReverbEffect* >(mEffects[index - 1].get())->ResetProperties(properties);
  }
}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SReverbI3DL2Properties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CReverbI3DL2Effect* >(mEffects[index - 1].get())->ResetProperties(properties);
  }
}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SReverbFieldProperties& properties) {}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SSoundLevelMeterEffectProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CAxalSubMixCPUEffect* >(mEffects[index - 1].get())->UpdateEffect(1, properties);
  }
}

void CAxalSubMixDSPEffect::UpdateEffect(uint index, const NAxal::SLimiterProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CAxalSubMixCPUEffect* >(mEffects[index - 1].get())->UpdateEffect(1, properties);
  }
}

void CAxalSubMixDSPEffect::SetMuted(bool muted) {
  for (rstl::ncrc_ptr< CAxalAcousticEffect >& effect : mEffects) {
    effect->SetMuted(muted);
  }
}

void CAxalSubMixDSPEffect::SetEffectMuted(uint index, bool muted) {
  if (index == 0) {
    SetMuted(muted);
  } else if (index <= uint(mEffects.size())) {
    mEffects[index - 1]->SetMuted(muted);
  }
}

float CAxalSubMixDSPEffect::ReadSoundLevel(uint index) const {
  if (index != 0 && index <= uint(mEffects.size())) {
    if (const CAxalAcousticEffect* effect = mEffects[index - 1].get()) {
      return static_cast< const IAxalSubMixEffect* >(effect)->ReadSoundLevel(1);
    }
  }
  return 0.f;
}
