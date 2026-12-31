#include "Kyoto/Audio/CAxalSystem.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioHeapAllocator.hpp"
#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"
#include "Kyoto/Audio/CAxalChannelMixer.hpp"
#include "Kyoto/Audio/CAxalFinalMixEffect.hpp"
#include "Kyoto/Audio/CBiQuadEffect.hpp"
#include "Kyoto/Audio/CInstanceLimit.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/tracked_allocator.hpp"

extern "C" int strcmp(const char* a, const char* b);

typedef rstl::tracked_allocator< IAllocator::ECategory(13), IAllocator::kHI_None, 8 > TAudioAllocator;

static const uint kNumSysVoices = 128;
static const uint kNumChannels = 6;
static const size_t kRendererPage = 0x1000;
static const size_t kSystemPoolSize = 0x1400000;
static const IAllocator::EHint kMappedHint = IAllocator::EHint(0x2000 | IAllocator::kHI_Aligned);

const uint CAxalSystem::sMaxRealVoiceCount = 64;
uint CAxalSystem::sCurrentMaxRealVoiceCount = 64;
float CAxalSystem::sCurrentMaxRealVoiceCountCooldown = 0.f;

static NAxalInternal::SSysVoiceInfo sSysVoices[kNumSysVoices];
static uint sRetronomeFrameCount;
static ushort sLastSerial;
static NAxal::ESRCQuality sDefaultSRCQuality = NAxal::kSQ_Default;
static int sSystemCount;
static CAxalSystem* spSystem;
static CThread sAudioThread;
static nn::os::SystemEvent sDeviceStarted(nn::os::EventClearMode_AutoClear, false);

static const signed char kDeviceInputs[] = {0, 1, 2, 3, 4, 5};
static const signed char kOutputMixerIndices[] = {0, 1, 4, 5, 2, 3};
static const signed char kWorldMixerIndices[] = {2, 1, 0, 3, 4, 5};
// By NAxal::EDataFormat.
static const nn::audio::SampleFormat kSampleFormats[] = {nn::audio::SampleFormat_Adpcm,
                                                         nn::audio::SampleFormat_PcmInt16};
// Where the four speakers are that turn with the listener, in the order of kTurningChannels.
static const CVector3f kSpeakerDirections[] = {
    CVector3f(0.70710677f, 0.f, 0.70710677f), CVector3f(0.70710677f, 0.f, -0.70710677f),
    CVector3f(-0.70710677f, 0.f, 0.70710677f), CVector3f(-0.70710677f, 0.f, -0.70710677f)};
static const uint kTurningChannels[] = {nn::audio::ChannelMapping_FrontLeft, nn::audio::ChannelMapping_RearLeft,
                                        nn::audio::ChannelMapping_FrontRight, nn::audio::ChannelMapping_RearRight};

// The name is a guess; CResourceLoaderManager.cpp and CAudioHeapAllocator.cpp have it as well.
class CScopedReaderLock {
public:
  inline explicit CScopedReaderLock(CReaderWriterLock& lock) : mLock(lock) { mLock.AcquireReaderLock(); }
  inline ~CScopedReaderLock() { mLock.ReleaseReaderLock(); }

private:
  CReaderWriterLock& mLock;
};

CAxalSystem::SAcousticEffectInstance::~SAcousticEffectInstance() {}

CAxalSystem::SAcousticEffectInstance::SAcousticEffectInstance() : mLevel(0.f) {}

CAxalSystem::SAcousticEffectInstance::SAcousticEffectInstance(rstl::ncrc_ptr< CAxalAcousticsData >& data)
: mData(data), mLevel(0.f) {}

NAxalInternal::SSysVoiceInfo* CAxalSystem::VoiceInfo(uint index) {
  return index < kNumSysVoices ? &sSysVoices[index] : nullptr;
}

NAxalInternal::SSysVoiceInfo& CAxalSystem::VoiceInfoRequired(uint index) { return sSysVoices[index]; }

const NAxalInternal::SSysVoiceInfo* CAxalSystem::GetVoiceInfo(uint index) {
  return index < kNumSysVoices ? &sSysVoices[index] : nullptr;
}

const NAxalInternal::SSysVoiceInfo& CAxalSystem::GetVoiceInfoRequired(uint index) { return sSysVoices[index]; }

CAxalVoice* CAxalSystem::GetAxalVoice(const NAxalInternal::SSysVoiceInfo& voice) {
  return spSystem != nullptr ? spSystem->GetVoiceFromId(voice.mVoiceId) : nullptr;
}

CAxalVoice* CAxalSystem::GetVoiceFromId(int id) const {
  const short index = id == -1 ? short(-1) : short(uint(id) >> 16);
  if (index < 0 || index >= mVoices.size()) {
    return nullptr;
  }
  const CAxalVoice& voice = mVoices[index];
  return voice.mInUse && voice.mId == id ? const_cast< CAxalVoice* >(&voice) : nullptr;
}

static inline void StopVoiceInfo(NAxalInternal::SSysVoiceInfo& voice) {
  if (voice.IsLive()) {
    nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Stop);
    voice.SetState(NAxalInternal::kVS_Stopping);
  }
}

void CAxalSystem::StopSysVoiceByIndex(uint index) {
  if (index < kNumSysVoices) {
    StopVoiceInfo(sSysVoices[index]);
  }
}

void CAxalSystem::StopSysVoice(NAxalInternal::SSysVoiceInfo& voice) { StopVoiceInfo(voice); }

// The names of the next two are guesses.
static int AudioThread(void* arg) {
  CAxalSystem* const system = static_cast< CAxalSystem* >(arg);
  nn::os::WaitSystemEvent(sDeviceStarted.GetBase());
  system->RunAudioThread(sSystemCount);
  return 0;
}

// Computes the effects that aren't the renderer's, after each of its frames.
inline void CAxalSystem::RunAudioThread(const int& running) {
  if (__atomic_load_n(&running, __ATOMIC_ACQUIRE) != 0) {
    nn::os::WaitSystemEvent(mFrameEvent.GetBase());
  }
  while (__atomic_load_n(&running, __ATOMIC_ACQUIRE) != 0) {
    ProcessAuxEffects();
    ProcessCircularBufferSink();
    nn::os::SignalSystemEvent(mMixedEvent.GetBase());
    nn::os::TimedWaitSystemEvent(mFrameEvent.GetBase(), nn::TimeSpan::FromMilliSeconds(250));
  }
  nn::os::SignalSystemEvent(mMixedEvent.GetBase());
}

CAxalSystem::CAxalSystem()
: mVoices(128)
, x14c08_(0)
, x14c0c_(100.f)
, x14c10_(-1)
, mSurroundAngleMultiplier(1.f)
, mCenterChannelUsage(1.f)
, x14c1c_(-1)
, mEffectsPauseCounter(0)
, mEffectsAudibleCounter(0)
, mOcclusionVolume(NAxal::ConvertDbToSaturatedScale(-23.f))
, mOcclusionFilter(NAxal::kFT_LowPassOnePole, 250, 0.f, 1.f)
, mRoutingChanged(false)
, mEffectsAudible(true)
, mHasCircularBufferSink(false)
, x14c3c_3_(false)
, mCircularBufferSinkMutex(CMutex::kR_Yes)
, mCircularBufferSinkRefCount(0)
, mMixedEvent(nn::os::EventClearMode_AutoClear, false)
, mCircularBufferSize(0)
, mCircularBuffer(nullptr)
, mCircularBufferOutput(nullptr)
, mSilence(nullptr)
, mDecoderParameters(nullptr)
, mConfigMutex(CMutex::kR_No)
, mObstructionFilter(NAxal::kFT_HighShelf, 600.f, 0.f, -6.f)
, x18438_(NAxal::kSQ_High)
, mMasterVolume(1.f) {
  for (int& voice : mMusicChannelVoices) {
    voice = -1;
  }
  spSystem = this;
  nn::os::ClearSystemEvent(mMixedEvent.GetBase());
  if (__atomic_fetch_add(&sSystemCount, 1, __ATOMIC_ACQ_REL) == 0) {
    sAudioThread.Run(rstl::string_l("AudioThread"), AudioThread, this, CThread::kRH_Core2);
    sAudioThread.SetPriority(CThread::kP_Highest);
  }
  mChannelMixer = NAxal::GetMixChannels() == 6 ? CAxalChannelMixer::Create_5_1() : CAxalChannelMixer::Create_Stereo();
}

CAxalSystem::~CAxalSystem() {
  ForceStopAllVoices();
  if (__atomic_sub_fetch(&sSystemCount, 1, __ATOMIC_ACQ_REL) == 0) {
    sAudioThread.Join(5000);
  }
  CloseAudioDevice();
  spSystem = nullptr;
}

void CAxalSystem::ForceStopAllVoices() {
  for (NAxalInternal::SSysVoiceInfo& voice : sSysVoices) {
    StopVoiceInfo(voice);
  }
  for (SAcousticEffectInstance& effect : mNewAcousticEffects) {
    if (effect.mData.get() != nullptr) {
      effect.mData->Cancel();
      effect.mData = rstl::ncrc_ptr< CAxalAcousticsData >();
    }
  }
  mNewAcousticEffects.clear();
  for (SAcousticEffectInstance& effect : mAcousticEffects) {
    if (effect.mData.get() != nullptr) {
      effect.mData->Kill(*this);
      effect.mData = rstl::ncrc_ptr< CAxalAcousticsData >();
    }
  }
  mAcousticEffects.clear();
}

void CAxalSystem::CloseAudioDevice() {
  if (mConfigMemory.get() == nullptr) {
    return;
  }
  mObstructionEffect.reset();
  mFinalMixEffect.reset();
  NAxalInternal::ClearAuxWorkingBuffer();
  UpdateAudioRenderer();
  if (mSilence != nullptr) {
    mSystemPool->FreeMappedMemory(mSilence);
    mSilence = nullptr;
  }
  if (mDecoderParameters != nullptr) {
    mSystemPool->FreeMappedMemory(mDecoderParameters);
    mDecoderParameters = nullptr;
  }
  UpdateAudioRenderer();
  nn::os::TimedWaitSystemEvent(mFrameEvent.GetBase(), nn::TimeSpan::FromMilliSeconds(250));
  FreeAuxEffectBuffers();
  nn::audio::ReleaseSubMix(&mConfig, &mObstructionMix);
  for (int i = 0; i < mWetMixes.size(); ++i) {
    ReleaseWetSubMixer(i);
  }
  nn::audio::ReleaseSubMix(&mConfig, &mWorldMix);
  nn::audio::ReleaseSubMix(&mConfig, &mMasterMix);
  ReleaseCircularBufferSink();
  nn::audio::RemoveDeviceSink(&mConfig, &mDeviceSink, &mFinalMix);
  nn::audio::ReleaseFinalMix(&mConfig, &mFinalMix);
  mSystemPool.reset();
  mSystemPoolMemory.reset();
  UpdateAudioRenderer();
  nn::audio::StopAudioRenderer(mHandle);
  nn::audio::CloseAudioRenderer(mHandle);
  mRendererMemory.reset();
  mConfigMemory.reset();
}

void CAxalSystem::UpdateForShutdown() {
  for (NAxalInternal::SSysVoiceInfo& voice : sSysVoices) {
    AdvanceSysVoiceState(voice);
  }
  UpdateAudioRenderer();
}

float CAxalSystem::BeginUpdate(float dt) {
  const float elapsed = mUpdateTimer.GetElapsedTime();
  mUpdateTimer.Reset();
  if (dt > 0.f) {
    return __builtin_fabsf(dt) < 0.00001f ? elapsed : dt;
  }
  return elapsed;
}

void CAxalSystem::UpdateCoreProc() {}

void CAxalSystem::EndUpdate() {
  mRoutingChanged = false;
  mChangedVoiceEffects.clear();
}

void CAxalSystem::UpdateSystemVoices(float dt) {
  for (NAxalInternal::SSysVoiceInfo& voice : sSysVoices) {
    AdvanceSysVoiceState(voice);
  }
  UpdateAudioRenderer();

  // The renderer has dropped voices: it gets one more each tenth of a second until all are back.
  if (sCurrentMaxRealVoiceCountCooldown > 0.f) {
    sCurrentMaxRealVoiceCountCooldown -= dt;
    if (sCurrentMaxRealVoiceCountCooldown <= 0.f) {
      if (sCurrentMaxRealVoiceCount < sMaxRealVoiceCount) {
        ++sCurrentMaxRealVoiceCount;
      } else if (sCurrentMaxRealVoiceCount > sMaxRealVoiceCount) {
        --sCurrentMaxRealVoiceCount;
      }
      sCurrentMaxRealVoiceCountCooldown = sCurrentMaxRealVoiceCount != sMaxRealVoiceCount ? 0.1f : 0.f;
    }
  } else {
    sCurrentMaxRealVoiceCount = sMaxRealVoiceCount;
  }
}

void CAxalSystem::AdvanceSysVoiceState(NAxalInternal::SSysVoiceInfo& voice) {
  switch (voice.mState) {
  case NAxalInternal::kVS_Free:
    voice.mVoiceId = -1;
    break;
  case NAxalInternal::kVS_Starting:
    nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Play);
    voice.SetState(NAxalInternal::kVS_Started);
    break;
  case NAxalInternal::kVS_StartingPaused:
    nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Pause);
    voice.SetState(NAxalInternal::kVS_Paused);
    break;
  case NAxalInternal::kVS_Started:
    if (nn::audio::IsVoiceDroppedFlagOn(&voice.mVoice)) {
      ReleaseDroppedVoice(voice);
    } else if (voice.mVoiceId != -1) {
      voice.SetState(NAxalInternal::kVS_Playing);
    } else {
      StopVoiceInfo(voice);
    }
    break;
  case NAxalInternal::kVS_Playing:
    if (nn::audio::IsVoiceDroppedFlagOn(&voice.mVoice)) {
      ReleaseDroppedVoice(voice);
    } else if (voice.mVoiceId == -1) {
      StopVoiceInfo(voice);
    } else if (nn::audio::GetVoicePlayState(&voice.mVoice) == nn::audio::VoiceType::PlayState_Stop) {
      if (CAxalVoice* owner = GetVoiceFromId(voice.mVoiceId)) {
        owner->CancelVoice();
        voice.mVoiceId = -1;
      }
    } else if (const nn::audio::WaveBuffer* finished = voice.FinishedBuffer()) {
      if (CAxalVoice* owner = GetVoiceFromId(voice.mVoiceId)) {
        if (!finished->isEndOfStream) {
          if (voice.PlayingBufferCount() > 0) {
            break;
          }
          ISampleDataProvider* provider = owner->mProvider.get();
          if (provider != nullptr && !provider->IsSoundOver()) {
            provider->HasMoreData();
            break;
          }
        }
        owner->CancelVoice();
        voice.mVoiceId = -1;
      }
    } else if (voice.mPaused) {
      nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Pause);
      voice.SetState(NAxalInternal::kVS_Paused);
    }
    break;
  case NAxalInternal::kVS_Paused:
    if (nn::audio::IsVoiceDroppedFlagOn(&voice.mVoice)) {
      ReleaseDroppedVoice(voice);
    } else if (voice.mVoiceId == -1) {
      StopVoiceInfo(voice);
    } else if (!voice.mPaused) {
      nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Play);
      voice.SetState(NAxalInternal::kVS_Playing);
    }
    break;
  case NAxalInternal::kVS_Stopping:
    if (nn::audio::GetVoicePlayState(&voice.mVoice) != nn::audio::VoiceType::PlayState_Stop) {
      nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Stop);
    }
    voice.SetState(NAxalInternal::kVS_Dropped);
    break;
  case NAxalInternal::kVS_Dropped:
    nn::audio::GetReleasedWaveBuffer(&voice.mVoice);
    if (voice.PlayingBufferCount() > 0 && !voice.DropBuffersTimedOut()) {
      voice.DropAllBuffers();
    } else {
      voice.Reset(&mConfig);
    }
    break;
  default:
    break;
  }
}

void CAxalSystem::ReleaseDroppedVoice(NAxalInternal::SSysVoiceInfo& voice) {
  uint count = 0;
  for (NAxalInternal::SSysVoiceInfo& other : sSysVoices) {
    if (other.IsLive() && !nn::audio::IsVoiceDroppedFlagOn(&other.mVoice)) {
      ++count;
    }
  }
  nn::audio::ResetVoiceDroppedFlag(&voice.mVoice);
  nn::audio::FlushWaveBuffers(&voice.mVoice);
  if (count < sCurrentMaxRealVoiceCount + 1) {
    sCurrentMaxRealVoiceCount = count - 1;
    sCurrentMaxRealVoiceCountCooldown = 0.1f;
  }
  if (CAxalVoice* owner = GetVoiceFromId(voice.mVoiceId)) {
    owner->MakeVirtual();
  } else {
    nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Stop);
    voice.SetState(NAxalInternal::kVS_Dropped);
  }
}

void CAxalSystem::UpdateVoiceEffects(float dt, bool listenerMoved) {
  for (uint i = 0; i < 20; ++i) {
    rstl::optional_object< CAxalVoiceEffect >& effect = mVoiceEffects[i];
    if (!effect.valid()) {
      continue;
    }
    bool changed = false;
    bool finished = false;
    effect->Update(dt, &changed, &finished);
    if (changed || finished) {
      mChangedVoiceEffects.set(i);
    }
    if (finished) {
      effect.clear();
    } else if (listenerMoved && effect->GetBounds().mVoiceMode == 1) {
      mChangedVoiceEffects.set(i);
    }
  }
}

void CAxalSystem::UpdateAcousticEffects(float dt, const CTransform4f& listener) {
  const CVector3f position = listener.GetTranslation();
  if (mEffectsPauseCounter == 0) {
    for (SAcousticEffectInstance* it = mAcousticEffects.begin(); it != mAcousticEffects.end();) {
      rstl::ncrc_ptr< CAxalAcousticsData > data = it->mData;
      bool finished = false;
      data->ProcessFadeAndShutdown(*this, dt, &finished);
      if (!finished) {
        ++it;
        continue;
      }
      const uint id = data->GetId();
      {
        CScopedWriterLock lock(mEffectsLock);
        it = mAcousticEffects.erase(it, it + 1);
        data->ShutdownInternal(*this);
        data = rstl::ncrc_ptr< CAxalAcousticsData >();
      }
      ReleaseWetMix(id);
    }
    // One new effect at a time.
    if (!mNewAcousticEffects.empty()) {
      CAxalAcousticsData* const data = mNewAcousticEffects.back().mData.get();
      if (data == nullptr) {
        mNewAcousticEffects.pop_back();
      } else if (AllocateWetMix(data->GetId(), data->GetChannelContribution())) {
        data->Begin(*this, data->DistanceInside(position));
        CScopedWriterLock lock(mEffectsLock);
        mAcousticEffects.push_back(mNewAcousticEffects.back());
        mNewAcousticEffects.pop_back();
      }
    }
  }

  const bool audible = mEffectsAudible && mEffectsPauseCounter == 0;
  const float step = dt + dt;
  for (SAcousticEffectInstance& effect : mAcousticEffects) {
    CAxalAcousticsData* const data = effect.mData.get();
    if (mEffectsAudibleCounter == 0) {
      effect.mLevel = CMath::FastMin(step + effect.mLevel, 1.f);
    } else {
      effect.mLevel = CMath::FastMax(effect.mLevel - step, 0.f);
    }
    data->Update(*this, audible, effect.mLevel, data->DistanceInside(position));
  }
}

void CAxalSystem::ReleaseWetMix(uint id) {
  for (int i = 0; i < mWetMixes.size(); ++i) {
    if (MatchWetMix(i, id)) {
      ReleaseWetSubMixer(i);
      return;
    }
  }
}

bool CAxalSystem::AllocateWetMix(uint id, const NAxal::SChannelContribution& contribution) {
  const int count = mWetMixes.size();
  int unused = count;
  for (int i = 0; i < count; ++i) {
    if (!mWetMixes[i].mUsed) {
      unused = i < unused ? i : unused;
    } else if (mWetMixes[i].mId == id) {
      return false;
    }
  }
  if (unused == count && count < mWetMixes.capacity()) {
    mWetMixes.emplace_back();
  }
  if (unused >= mWetMixes.size() || !AllocateWetSubMixer(unused)) {
    return false;
  }
  SWetMix& mix = mWetMixes[unused];
  mix.mUsed = true;
  mix.mId = id;
  mix.mContribution = contribution;
  for (rstl::array< float, 6 >& volumes : mix.mVolumes) {
    for (float& volume : volumes) {
      volume = -1.f;
    }
  }
  return true;
}

void CAxalSystem::UpdateWorldToMasterMix(const CTransform4f& listener) {
  const NAxal::SChannelContribution everything(1.f, 1.f, 1.f, 1.f);
  CVector2f directions[4];
  for (int i = 0; i < 4; ++i) {
    const CVector3f direction = listener.Rotate(kSpeakerDirections[i]);
    directions[i] = CVector2f(direction.GetX(), direction.GetZ()).AsNormalizedOrZero();
  }
  MixdownWorldToMasterMix(&mWorldMix, mWorldVolumes, directions, everything);
  for (int i = 0; i < mWetMixes.size(); ++i) {
    SWetMix& mix = mWetMixes[i];
    if (mix.mUsed) {
      MixdownWorldToMasterMix(&mWetSubMixes[i], mix.mVolumes, directions, mix.mContribution);
    }
  }
}

// So that turning around isn't heard as clicks. A volume below 0 wasn't set yet. The name is a guess.
static inline float ApproachVolume(float volume, float target) {
  const float step = 1.f / 15.f;
  if (volume < 0.f) {
    return target;
  }
  if (volume > target) {
    return CMath::FastMax(volume - step, target);
  }
  return CMath::FastMin(volume + step, target);
}

void CAxalSystem::MixdownWorldToMasterMix(nn::audio::SubMixType* mix, TMixVolumes& volumes,
                                          const CVector2f* directions,
                                          const NAxal::SChannelContribution& contribution) {
  for (int i = 0; i < 4; ++i) {
    const uint channel = kTurningChannels[i];
    float level = 1.f;
    if (channel == nn::audio::ChannelMapping_RearLeft || channel == nn::audio::ChannelMapping_RearRight) {
      level = contribution.mBack;
    } else if (channel <= nn::audio::ChannelMapping_FrontRight) {
      level = contribution.mFront;
    }
    // Front, right, left and back of the world; what is above and below it doesn't turn.
    const float x = directions[i].GetX();
    const float z = directions[i].GetY();
    const float targets[6] = {CMath::FastMax(0.f, level * z),
                              CMath::FastMax(0.f, level * -x),
                              CMath::FastMax(0.f, level * x),
                              CMath::FastMax(0.f, level * -z),
                              0.f,
                              0.f};
    for (int source = 0; source < 6; ++source) {
      const float volume = ApproachVolume(volumes[i][source], targets[source]);
      nn::audio::SetSubMixMixVolume(mix, &mMasterMix, volume, source, channel);
      volumes[i][source] = volume;
    }
  }
  nn::audio::SetSubMixMixVolume(mix, &mMasterMix, contribution.mCenter, 4, nn::audio::ChannelMapping_FrontCenter);
  nn::audio::SetSubMixMixVolume(mix, &mMasterMix, contribution.mLowFrequency, 5,
                                nn::audio::ChannelMapping_LowFrequency);
}

void CAxalSystem::SetMasterVolume(float volume) {
  mMasterVolume = volume;
  nn::audio::SetSubMixVolume(&mMasterMix, volume);
}

short CAxalSystem::GetUnusedAxalVoiceIndex() const {
  for (int i = 0; i < mVoices.size(); ++i) {
    if (!mVoices[i].mInUse) {
      return short(i);
    }
  }
  return -1;
}

void CAxalSystem::InitMemory() {}

void CAxalSystem::Init() {
  InitAudioDevice();
  InitAuxEffectBuffers(4);
  AddFinalMixEffect();
  AddObstructionFilter();
  AllocateSilenceBuffer();
  StartAudioDevice();
  nn::os::SignalSystemEvent(sDeviceStarted.GetBase());
}

template < typename T >
static inline T* AllocPages(size_t size, size_t align, const char* type) {
  return static_cast< T* >(CMemory::Alloc(
      size, IAllocator::EHint(IAllocator::kHI_TopOfHeap | IAllocator::kHI_Aligned), IAllocator::kSC_Default, align,
      "NA", type));
}

static inline void* AlignToPage(char* memory) {
  return reinterpret_cast< void* >((ulong(memory) + kRendererPage - 1) & ~(kRendererPage - 1));
}

void CAxalSystem::InitAudioDevice() {
  const uint outputs = NAxal::GetOutputChannels();
  const uint channels = NAxal::GetMixChannels();
  nn::audio::InitializeAudioRendererParameter(&mParameter);
  mParameter.sampleRate = NAxal::GetSampleRate();
  mParameter.sampleCount = NAxalInternal::GetFrameSampleCount();
  mParameter.mixBufferCount = outputs * 2 + 216;
  mParameter.subMixCount = 34;
  mParameter.voiceCount = kNumSysVoices;
  mParameter.sinkCount = 2;
  mParameter.effectCount = 68;
  mParameter.performanceFrameCount = 12;
  mParameter.isVoiceDropEnabled = true;
  mParameter.splitterCount = kNumSysVoices;
  mParameter.splitterSendChannelCount = 640;
  nn::audio::AcquireAudioDeviceNotificationForOutput(&mOutputDeviceEvent);

  const size_t rendererSize =
      (nn::audio::GetAudioRendererWorkBufferSize(mParameter) + kRendererPage - 1) & ~(kRendererPage - 1);
  const size_t configSize =
      (nn::audio::GetAudioRendererConfigWorkBufferSize(mParameter) + kRendererPage - 1) & ~(kRendererPage - 1);
  mRendererMemory.reset(AllocPages< char >(rendererSize + kRendererPage, kRendererPage, "char"));
  mConfigMemory.reset(AllocPages< char >(configSize + kRendererPage, kRendererPage, "char"));
  NAxalInternal::AllocateAuxWorkingBuffer();
  nn::audio::OpenAudioRenderer(&mHandle, &mFrameEvent, mParameter, AlignToPage(mRendererMemory.get()), rendererSize);
  nn::audio::InitializeAudioRendererConfig(&mConfig, mParameter, AlignToPage(mConfigMemory.get()), configSize);

  nn::audio::AcquireFinalMix(&mConfig, &mFinalMix, outputs * 2);
  nn::audio::SetFinalMixVolume(&mFinalMix, 1.f);
  nn::audio::AddDeviceSink(&mConfig, &mDeviceSink, &mFinalMix, kDeviceInputs, outputs, "MainAudioOut");

  nn::audio::AcquireSubMix(&mConfig, &mMasterMix, mParameter.sampleRate, channels);
  nn::audio::SetSubMixDestination(&mConfig, &mMasterMix, &mFinalMix);
  mMasterVolume = 1.f;
  nn::audio::SetSubMixVolume(&mMasterMix, 1.f);
  if (outputs == 2 && channels == 6) {
    const float half = 0.70710677f;
    const float low = 0.24999997f;
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, 1.f, nn::audio::ChannelMapping_FrontLeft, 0);
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, 1.f, nn::audio::ChannelMapping_FrontRight, 1);
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, half, nn::audio::ChannelMapping_FrontCenter, 0);
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, half, nn::audio::ChannelMapping_FrontCenter, 1);
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, low, nn::audio::ChannelMapping_LowFrequency, 0);
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, low, nn::audio::ChannelMapping_LowFrequency, 1);
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, half, nn::audio::ChannelMapping_RearLeft, 0);
    nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, half, nn::audio::ChannelMapping_RearRight, 1);
  } else {
    const uint count = channels < outputs ? channels : outputs;
    for (uint i = 0; i < count; ++i) {
      nn::audio::SetSubMixMixVolume(&mMasterMix, &mFinalMix, 1.f, i, i);
    }
  }

  for (rstl::array< float, 6 >& volumes : mWorldVolumes) {
    for (float& volume : volumes) {
      volume = -1.f;
    }
  }
  nn::audio::AcquireSubMix(&mConfig, &mWorldMix, mParameter.sampleRate, kNumChannels);
  nn::audio::SetSubMixDestination(&mConfig, &mWorldMix, &mMasterMix);
  nn::audio::SetSubMixVolume(&mWorldMix, 1.f);
  UpdateWorldToMasterMix(CTransform4f::skIdentity);

  nn::audio::AcquireSubMix(&mConfig, &mObstructionMix, mParameter.sampleRate, kNumChannels * 2);
  nn::audio::SetSubMixDestination(&mConfig, &mObstructionMix, &mWorldMix);
  nn::audio::SetSubMixVolume(&mObstructionMix, 1.f);
  for (uint i = 0; i < kNumChannels; ++i) {
    nn::audio::SetSubMixMixVolume(&mObstructionMix, &mWorldMix, 1.f, i, i);
    nn::audio::SetSubMixMixVolume(&mObstructionMix, &mWorldMix, 1.f, i + kNumChannels, i);
  }

  mWetMixes.clear();

  mSystemPoolMemory.reset(AllocPages< uchar >(kSystemPoolSize + kRendererPage, 8, "uint8"));
  mSystemPool.reset(NEW CAudioHeapAllocator(mSystemPoolMemory.get(), kSystemPoolSize));
  mCircularBufferSize = nn::audio::GetRequiredBufferSizeForCircularBufferSink(&mParameter, outputs, 10,
                                                                              nn::audio::SampleFormat_PcmInt16);
  mDecoderParameters =
      mSystemPool->AllocMappedMemory(kNumSysVoices * 0x40, 0x40, kMappedHint, IMappedMemory::kMT_Audio, nullptr);
}

void CAxalSystem::InitAuxEffectBuffers(uint count) {
  rstl::vector< IMappedMemory* > buffers;
  buffers.reserve(count);
  for (uint i = 0; i < count; ++i) {
    buffers.push_back(AllocateAuxEffectBuffer());
  }
  FreeAuxEffectBuffers();
  mAuxBuffers = rstl::move(buffers);
}

void CAxalSystem::AddFinalMixEffect() {
  rstl::single_ptr< CAxalFinalMixEffect > effect(NEW CAxalFinalMixEffect(mSystemPool.get()));
  if (effect.get() != nullptr) {
    effect->Init(*this);
    effect->Begin(*this);
    mFinalMixEffect = rstl::move(effect);
  }
}

void CAxalSystem::AddObstructionFilter() {
  rstl::single_ptr< CBiQuadEffect > effect(NEW CBiQuadEffect(mObstructionFilter, NAxal::SChannelContribution()));
  if (effect.get() != nullptr) {
    effect->InitOnSubMix(*this, &mObstructionMix, kNumChannels, 1);
    effect->SetReturnLevel(*this, 1.f);
    effect->ResetProperties(mObstructionFilter);
    effect->Begin(*this);
    mObstructionEffect = rstl::move(effect);
  }
}

void CAxalSystem::AllocateSilenceBuffer() {
  const uint size = (NAxal::GetSampleRate() * uint(sizeof(short)) + 0x3f) & ~0x3fu;
  mSilence = mSystemPool->AllocMappedMemory(size, 0x40, kMappedHint, IMappedMemory::kMT_Audio, nullptr);
  char silence[0x40];
  CBasics::FastMemSet(silence, 0, sizeof(silence));
  for (size_t at = 0; at < size; at += sizeof(silence)) {
    mSilence->Write(at, silence, sizeof(silence));
  }
}

void CAxalSystem::StartAudioDevice() {
  UpdateAudioRenderer();
  nn::audio::StartAudioRenderer(mHandle);
  nn::os::WaitSystemEvent(mFrameEvent.GetBase());
}

void CAxalSystem::InitTools() {
  CAxalChannelMixer::EnableLFE(true);
  InitAudioDevice();
  AllocateSilenceBuffer();
  StartAudioDevice();
  nn::os::SignalSystemEvent(sDeviceStarted.GetBase());
}

void CAxalSystem::ForceStopAreaVoices(const CObjectId& area) {
  for (CAxalVoice& voice : mVoices) {
    if (voice.mInUse && voice.IsAudible() && voice.GetSampleAreaId() == area) {
      StopVoice(voice.mId);
    }
  }
  for (NAxalInternal::SSysVoiceInfo& voice : sSysVoices) {
    if (voice.IsLive() && voice.mAreaId == area) {
      nn::audio::SetVoicePlayState(&voice.mVoice, nn::audio::VoiceType::PlayState_Stop);
      voice.SetState(NAxalInternal::kVS_Stopping);
    }
  }
}

inline void CAxalSystem::ReleaseMusicChannels(int id) {
  for (int i = 0; i < kNumMusicChannels; ++i) {
    if (mMusicChannelVoices[i] == id) {
      CAxalHandle nothing;
      mMusicChannelSignals[i].Send(nothing);
      mMusicChannelVoices[i] = -1;
    }
  }
}

void CAxalSystem::StopVoice(int id) {
  if (CAxalVoice* voice = GetVoiceFromId(id)) {
    voice->CancelVoice();
    ReleaseMusicChannels(id);
  }
}

bool CAxalSystem::AreAnyVoicesInArea(const CObjectId& area) {
  for (const NAxalInternal::SSysVoiceInfo& voice : sSysVoices) {
    if (voice.mState != NAxalInternal::kVS_Free && voice.mAreaId == area) {
      return true;
    }
  }
  return false;
}

bool CAxalSystem::AreAnyVoicesAlive() const {
  for (const NAxalInternal::SSysVoiceInfo& voice : sSysVoices) {
    if (voice.mState != NAxalInternal::kVS_Free) {
      return true;
    }
  }
  return false;
}

void CAxalSystem::ShutdownAllAcousticEffects() {
  for (SAcousticEffectInstance& effect : mAcousticEffects) {
    if (effect.mData.get() != nullptr) {
      effect.mData->End(*this);
    }
  }
  if (mObstructionEffect.get() != nullptr) {
    mObstructionEffect->End(*this);
  }
  if (mFinalMixEffect.get() != nullptr) {
    mFinalMixEffect->End(*this);
  }
  UpdateAudioRenderer();
}

bool CAxalSystem::AreAllAcousticEffectsShutDown() {
  CScopedWriterLock lock(mEffectsLock);
  for (SAcousticEffectInstance* it = mAcousticEffects.begin(); it != mAcousticEffects.end();) {
    if (it->mData.get() != nullptr) {
      if (it->mData->IsFadingIn()) {
        it->mData->End(*this);
      }
      bool finished = false;
      it->mData->ProcessFadeAndShutdown(*this, 1.f, &finished);
      if (!finished) {
        return false;
      }
      it->mData->ShutdownInternal(*this);
      ReleaseWetMix(it->mData->GetId());
      it->mData = rstl::ncrc_ptr< CAxalAcousticsData >();
    }
    it = mAcousticEffects.erase(it, it + 1);
  }
  if (mObstructionEffect.get() != nullptr) {
    if (!mObstructionEffect->HasEnded(*this)) {
      return false;
    }
    mObstructionEffect.reset();
  }
  if (mFinalMixEffect.get() != nullptr) {
    if (!mFinalMixEffect->HasEnded(*this)) {
      return false;
    }
    mFinalMixEffect.reset();
  }
  return true;
}

const rstl::array< signed char, 6 >& CAxalSystem::GetOutputMixerIndices() const {
  return reinterpret_cast< const rstl::array< signed char, 6 >& >(kOutputMixerIndices);
}

const rstl::array< signed char, 6 >& CAxalSystem::GetWorldMixerIndices() const {
  return reinterpret_cast< const rstl::array< signed char, 6 >& >(kWorldMixerIndices);
}

IAllocator* CAxalSystem::GetSystemPoolAllocator() const { return mSystemPool.get(); }

void CAxalSystem::UpdateAudioRenderer() {
  mConfigMutex.Lock();
  nn::audio::RequestUpdateAudioRenderer(mHandle, &mConfig);
  mConfigMutex.Unlock();
}

void CAxalSystem::FreeAuxEffectBuffers() {
  for (IMappedMemory* buffer : mAuxBuffers) {
    mSystemPool->FreeMappedMemory(buffer);
  }
  mAuxBuffers.clear();
}

void CAxalSystem::ReleaseWetSubMixer(uint index) {
  if (!mWetMixes[index].mUsed) {
    return;
  }
  nn::audio::ReleaseSubMix(&mConfig, &mWetSubMixes[index]);
  mWetMixes[index].mUsed = false;
  while (!mWetMixes.empty() && !mWetMixes.back().mUsed) {
    mWetMixes.pop_back();
  }
}

void CAxalSystem::ReleaseCircularBufferSink() {
  if (!mHasCircularBufferSink) {
    return;
  }
  mHasCircularBufferSink = false;
  nn::audio::RemoveCircularBufferSink(&mConfig, &mCircularBufferSink, &mFinalMix);
  if (mCircularBuffer != nullptr) {
    mCircularBufferPool->FreeMappedMemory(mCircularBuffer);
    mCircularBuffer = nullptr;
  }
  if (mCircularBufferOutput != nullptr) {
    mCircularBufferPool->FreeMappedMemory(mCircularBufferOutput);
    mCircularBufferOutput = nullptr;
  }
  mCircularBufferPool.reset();
}

bool CAxalSystem::IsSystemPoolAllocated(IAllocator::IMapped* mapped) const {
  return mapped != nullptr && mSystemPool.get() != nullptr && mSystemPool->Contains(mapped);
}

IMappedMemory* CAxalSystem::AllocateAuxEffectBuffer() {
  const size_t size = nn::audio::GetRequiredBufferSizeForAuxSendReturnBuffer(&mParameter, 4, kNumChannels);
  return mSystemPool->AllocMappedMemory((size + 0x3f) & ~0x3ful, 0x40, kMappedHint, IMappedMemory::kMT_Audio, nullptr);
}

IMappedMemory* CAxalSystem::GetAuxEffectBuffer() {
  if (!mAuxBuffers.empty()) {
    IMappedMemory* const buffer = mAuxBuffers.front();
    mAuxBuffers.erase(mAuxBuffers.begin());
    return buffer;
  }
  return AllocateAuxEffectBuffer();
}

void CAxalSystem::ReleaseAuxEffectBuffer(IMappedMemory* buffer) {
  if (buffer == nullptr) {
    return;
  }
  if (uint(mAuxBuffers.capacity()) < uint(mAuxBuffers.size()) + 1) {
    mAuxBuffers.reserve(mAuxBuffers.capacity() + 2);
  }
  mAuxBuffers.push_back(buffer);
}

void CAxalSystem::WaitForAudioFrame() {
  nn::os::TimedWaitSystemEvent(mMixedEvent.GetBase(), nn::TimeSpan::FromMilliSeconds(5));
}

inline CAxalSystem::SAcousticEffectInstance* CAxalSystem::FindEffect(TAcousticEffects& effects, uint id) {
  SAcousticEffectInstance* it = effects.begin();
  for (; it != effects.end(); ++it) {
    if (it->mData.get() != nullptr && it->mData->GetId() == id) {
      break;
    }
  }
  return it;
}

inline CAxalAcousticsData* CAxalSystem::FindAcousticsData(uint id) {
  SAcousticEffectInstance* found = FindEffect(mNewAcousticEffects, id);
  if (found != mNewAcousticEffects.end()) {
    return found->mData.get();
  }
  found = FindEffect(mAcousticEffects, id);
  return found != mAcousticEffects.end() ? found->mData.get() : nullptr;
}

inline void CAxalSystem::AddNewEffect(uint id, rstl::ncrc_ptr< CAxalAcousticsData >& data) {
  SAcousticEffectInstance* const found = FindEffect(mNewAcousticEffects, id);
  if (found != mNewAcousticEffects.end()) {
    if (found->mData.get() != nullptr) {
      found->mData->Cancel();
    }
    found->mData = data;
  } else {
    mNewAcousticEffects.push_back(SAcousticEffectInstance(data));
  }
}

void CAxalSystem::AddAcousticEffect(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                                    const NAxal::SAcousticEffectsProperties& properties,
                                    const NAxal::SAcousticBounds& bounds, NAxal::EAudioEffectSplineType splineType,
                                    const NAxal::SChannelContribution& contribution) {
  if (FindEffect(mAcousticEffects, id) != mAcousticEffects.end()) {
    RemoveAcousticEffect(id);
  }
  rstl::ncrc_ptr< CAxalAcousticsData > data = rstl::allocate_ncrc_ptr< CAxalAcousticsData >(
      TAudioAllocator(), id, returnLevel, bounds, splineType, contribution, processor);
  if (data->InitEffect(*this, properties)) {
    AddNewEffect(id, data);
  }
}

void CAxalSystem::RemoveAcousticEffect(uint id) {
  SAcousticEffectInstance* found = FindEffect(mNewAcousticEffects, id);
  if (found != mNewAcousticEffects.end()) {
    found->mData->Cancel();
    mNewAcousticEffects.erase(found, found + 1);
  }
  CScopedReaderLock lock(mEffectsLock);
  found = FindEffect(mAcousticEffects, id);
  if (found != mAcousticEffects.end()) {
    found->mData->FadeOut(*this);
  }
}

void CAxalSystem::AddAcousticEffectChain(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                                         const rstl::vector< NAxal::SAcousticEffectsProperties >& properties,
                                         const NAxal::SAcousticBounds& bounds,
                                         NAxal::EAudioEffectSplineType splineType,
                                         const NAxal::SChannelContribution& contribution) {
  if (properties.empty()) {
    return;
  }
  if (FindEffect(mAcousticEffects, id) != mAcousticEffects.end()) {
    RemoveAcousticEffect(id);
  }
  rstl::ncrc_ptr< CAxalAcousticsData > data = rstl::allocate_ncrc_ptr< CAxalAcousticsData >(
      TAudioAllocator(), id, returnLevel, bounds, splineType, contribution, processor);
  if (!data->InitChainHead(*this)) {
    return;
  }
  uint count = 1;
  for (const NAxal::SAcousticEffectsProperties& effect : properties) {
    count = data->AppendEffect(*this, effect);
  }
  if (count != 0) {
    AddNewEffect(id, data);
  }
}

void CAxalSystem::SetAcousticEffectCrossfadeShape(uint id, const NAxal::SAcousticShape& shape) {
  SAcousticEffectInstance* found = FindEffect(mNewAcousticEffects, id);
  if (found != mNewAcousticEffects.end()) {
    found->mData->SetCrossfadeShape(shape);
  }
  CScopedReaderLock lock(mEffectsLock);
  found = FindEffect(mAcousticEffects, id);
  if (found != mAcousticEffects.end()) {
    found->mData->SetCrossfadeShape(shape);
  }
}

void CAxalSystem::SetAcousticEffectCrossfadeSpline(uint id, const CMayaSpline& spline) {
  SAcousticEffectInstance* found = FindEffect(mNewAcousticEffects, id);
  if (found != mNewAcousticEffects.end()) {
    found->mData->SetCrossfadeSpline(spline);
  }
  found = FindEffect(mAcousticEffects, id);
  if (found != mAcousticEffects.end()) {
    found->mData->SetCrossfadeSpline(spline);
  }
}

void CAxalSystem::MuteAcousticEffectChainLink(uint id, uint index, bool muted) {
  if (CAxalAcousticsData* data = FindAcousticsData(id)) {
    data->SetEffectMuted(index, muted);
  }
}

void CAxalSystem::UpdateEffectReturnLevel(uint id, float level) {
  if (CAxalAcousticsData* data = FindAcousticsData(id)) {
    data->SetReturnVolume_dB(*this, level);
    data->ResetReturnLevel(*this);
  }
}

void CAxalSystem::UpdateAcousticReverb(uint id, uint index, const NAxal::SReverbI3DL2Properties& properties) {
  if (CAxalAcousticsData* data = FindAcousticsData(id)) {
    data->UpdateI3DL2Reverb(index, properties);
  }
}

float CAxalSystem::ReadSoundLevelMeter(uint id, uint index) {
  SAcousticEffectInstance* const found = FindEffect(mAcousticEffects, id);
  return found != mAcousticEffects.end() ? found->mData->ReadSoundLevelMeter(index) : 0.f;
}

// The end of the array when there is none.
static rstl::optional_object< CAxalVoiceEffect >* FindVoiceEffect(TVoiceEffects& effects, uint id) {
  rstl::optional_object< CAxalVoiceEffect >* it = effects.data();
  for (; it != effects.data() + 20; ++it) {
    if (it->valid() && (*it)->GetId() == id) {
      break;
    }
  }
  return it;
}

void CAxalSystem::AddVoiceEffect(uint id, const NAxal::SAcousticBounds& bounds,
                                 const NAxal::SVoiceEffectModulation& modulation,
                                 const NAxal::SVoiceEffectSettings& settings,
                                 NAxal::EAudioEffectSplineType splineType) {
  rstl::optional_object< CAxalVoiceEffect >* const end = mVoiceEffects.data() + 20;
  rstl::optional_object< CAxalVoiceEffect >* effect = FindVoiceEffect(mVoiceEffects, id);
  if (effect != end) {
    (*effect)->FadeInAndContinue();
    (*effect)->UpdateModulation(modulation);
    (*effect)->UpdateSettings(settings, 0.1f);
  } else {
    for (effect = mVoiceEffects.data(); effect != end; ++effect) {
      if (!effect->valid()) {
        break;
      }
    }
    if (effect == end) {
      return;
    }
    effect->assign(CAxalVoiceEffect(id, bounds, modulation, settings));
  }
  mChangedVoiceEffects.set(uint(effect - mVoiceEffects.data()));
}

void CAxalSystem::UpdateVoiceEffect(uint id, const NAxal::SVoiceEffectSettings& settings, float duration) {
  rstl::optional_object< CAxalVoiceEffect >* const effect = FindVoiceEffect(mVoiceEffects, id);
  if (effect != mVoiceEffects.data() + 20) {
    (*effect)->UpdateSettings(settings, duration);
    mChangedVoiceEffects.set(uint(effect - mVoiceEffects.data()));
  }
}

void CAxalSystem::RemoveVoiceEffect(uint id) {
  rstl::optional_object< CAxalVoiceEffect >* const effect = FindVoiceEffect(mVoiceEffects, id);
  if (effect != mVoiceEffects.data() + 20) {
    (*effect)->FadeOutAndShutdown();
    mChangedVoiceEffects.set(uint(effect - mVoiceEffects.data()));
  }
}

void CAxalSystem::IncrementAcousticEffectsPauseCounter() { ++mEffectsPauseCounter; }

void CAxalSystem::DecrementAcousticEffectsPauseCounter() { --mEffectsPauseCounter; }

void CAxalSystem::ResetAcousticEffectsPauseCounter() { mEffectsPauseCounter = 0; }

int CAxalSystem::GetAcousticEffectsPauseCounter() const { return mEffectsPauseCounter; }

void CAxalSystem::IncrementAcousticEffectsAudibleCounter() { ++mEffectsAudibleCounter; }

void CAxalSystem::DecrementAcousticEffectsAudibleCounter() { --mEffectsAudibleCounter; }

void CAxalSystem::ResetAcousticEffectsAudibleCounter() { mEffectsAudibleCounter = 0; }

void CAxalSystem::PauseSoundsForHBM() {
  for (CAxalVoice& voice : mVoices) {
    if (voice.mInUse) {
      voice.SetPaused(voice.mPaused, true);
    }
  }
  IncrementAcousticEffectsPauseCounter();
}

void CAxalSystem::UnPauseSoundsForHBM() {
  DecrementAcousticEffectsPauseCounter();
  for (CAxalVoice& voice : mVoices) {
    if (voice.mInUse) {
      voice.SetPaused(voice.mPaused, false);
    }
  }
}

void CAxalSystem::RefreshControllerMute(int controller) {}

void CAxalSystem::RegisterRetronomeHandle(CAxalHandle& handle) { RegisterRetronomeChannelHandle(0, handle); }

void CAxalSystem::RegisterRetronomeChannelHandle(int channel, CAxalHandle& handle) {
  mMusicChannelSignals[channel].Send(handle);
  mMusicChannelVoices[channel] = handle.GetId();
}

// -1 when all are taken. The name is a guess.
static inline int ReserveSysVoice() {
  for (uint i = 0; i < kNumSysVoices; ++i) {
    if (sSysVoices[i].mState == NAxalInternal::kVS_Free) {
      sSysVoices[i].SetState(NAxalInternal::kVS_Reserved);
      return i;
    }
  }
  return -1;
}

bool CAxalSystem::AcquireSysVoices(CAxalVoice& voice,
                                   rstl::reserved_vector< NAxalInternal::SSysVoiceInfo*, 6 >& out, int count) {
  const int kParameterSize = 0x20;
  const NAxal::EDataFormat format = voice.mProvider->GetDataFormat();
  for (int i = 0; i < count; ++i) {
    const int index = ReserveSysVoice();
    if (index == -1) {
      break;
    }
    NAxalInternal::SSysVoiceInfo& info = sSysVoices[index];
    const void* parameter = nullptr;
    size_t parameterSize = 0;
    if (format == NAxal::kDF_Adpcm) {
      parameter = mDecoderParameters->Write(index * 0x40, voice.mDecoderParameters[i], kParameterSize);
      parameterSize = kParameterSize;
    }
    if (!nn::audio::AcquireVoiceSlot(&mConfig, &info.mVoice, voice.mSampleRate, 1, kSampleFormats[format],
                                     voice.mDynamicPriority, parameter, parameterSize)) {
      break;
    }
    voice.mSystemVoices.push_back(index);
    info.mVoiceId = voice.mId;
    info.mAreaId = voice.GetSampleAreaId();
    out.push_back(&info);
    info.SetSrcQuality(sDefaultSRCQuality);
  }
  if (out.size() == count) {
    return true;
  }
  for (NAxalInternal::SSysVoiceInfo* info : out) {
    StopVoiceInfo(*info);
  }
  out.clear();
  return false;
}

CAxalHandle CAxalSystem::PlaySoundFX(rstl::single_ptr< ISampleDataProvider > provider, float startTime, bool loop) {
  const short index = GetUnusedAxalVoiceIndex();
  if (index == -1) {
    return CAxalHandle();
  }
  const int id = int(uint(index) << 16 | GetNextSerialValue());
  CAxalVoice& voice = mVoices[index];
  voice.~CAxalVoice();
  ::new (static_cast< void* >(&voice)) CAxalVoice(rstl::move(provider), id);
  voice.mProvider->PlayOnVoice(voice, startTime, loop);
  return CAxalHandle(id, this);
}

// 0 is left out, so that no id is only a place.
ushort CAxalSystem::GetNextSerialValue() {
  const uint next = uint(sLastSerial) + 1;
  sLastSerial = (next & 0x10000) != 0 ? 1 : ushort(next);
  return sLastSerial;
}

rstl::single_ptr< ISlot > CAxalSystem::ConnectToVoiceRetronome(int id, FRetronomeCallback callback, float offset,
                                                               ulong events) {
  rstl::single_ptr< ISlot > slot;
  CAxalVoice* const voice = GetVoiceFromId(id);
  if (voice == nullptr) {
    return slot;
  }
  for (CRetronomeSignalData& signal : voice->mRetronomeSignals) {
    if (signal.mOffset == offset && signal.mEvents == events) {
      slot = signal.mSignal->Connect(callback);
      if (slot.get() != nullptr) {
        return slot;
      }
      break;
    }
  }
  voice->mRetronomeSignals.push_back(CRetronomeSignalData());
  CRetronomeSignalData& signal = *--voice->mRetronomeSignals.end();
  signal.mOffset = offset;
  signal.mEvents = events;
  signal.mSignal = rstl::auto_ptr< CRetronomeSignal >(NEW CRetronomeSignal());
  slot = signal.mSignal->Connect(callback);
  return slot;
}

rstl::single_ptr< ISlot > CAxalSystem::ConnectToMusicChannelPlayedSignal(
    int channel, TFunctorR< void, CAxalHandle& > callback) {
  const int id = mMusicChannelVoices[channel];
  if (GetVoiceFromId(id) != nullptr) {
    CAxalHandle handle(id, this);
    callback(handle);
  }
  return mMusicChannelSignals[channel].Connect(callback);
}

uint CAxalSystem::GetRetronomeFrameCount() { return sRetronomeFrameCount; }

void CAxalSystem::SetRetronomeMusicChannel(int channel, CAxalHandle& handle) {
  const int id = handle.GetId();
  if (id != mMusicChannelVoices[channel]) {
    mMusicChannelSignals[channel].Send(handle);
    mMusicChannelVoices[channel] = id;
  }
}

int CAxalSystem::GetRetronomeMusicChannelVoiceId(int channel) const { return mMusicChannelVoices[channel]; }

CAxalHandle CAxalSystem::GetRetronomeMusicChannel(int channel) {
  return CAxalHandle(mMusicChannelVoices[channel], this);
}

bool CAxalSystem::CheckOutputDeviceChanged() { return nn::os::TryWaitSystemEvent(mOutputDeviceEvent.GetBase()); }

int CAxalSystem::GetCurrentOutputDevice() {
  nn::audio::AudioDeviceName device;
  nn::audio::GetActiveAudioDeviceName(&device);
  nn::audio::GetActiveAudioDeviceChannelCountForOutput();
  if (strcmp(device.name, "AudioTvOutput") == 0) {
    return 0;
  }
  if (strcmp(device.name, "AudioStereoJackOutput") == 0) {
    return 1;
  }
  if (strcmp(device.name, "AudioBuiltInSpeakerOutput") == 0) {
    return 2;
  }
  if (strcmp(device.name, "AudioUsbDeviceOutput") == 0) {
    return 3;
  }
  return -1;
}

void CAxalSystem::AddRefCircularBufferSink() {
  if (__atomic_load_n(&mCircularBufferSinkRefCount, __ATOMIC_ACQUIRE) == 0) {
    AcquireCircularBufferSink();
  }
  __atomic_fetch_add(&mCircularBufferSinkRefCount, 1, __ATOMIC_ACQ_REL);
}

void CAxalSystem::AcquireCircularBufferSink() {
  if (mHasCircularBufferSink) {
    return;
  }
  const size_t size = (mCircularBufferSize * 4 + 0x7ffc) & ~0x3ffful;
  mCircularBufferPoolMemory.reset(AllocPages< uchar >(size, 8, "uint8"));
  mCircularBufferPool.reset(NEW CAudioHeapAllocator(mCircularBufferPoolMemory.get(), size));
  mCircularBuffer = mCircularBufferPool->AllocMappedMemory(mCircularBufferSize, kRendererPage, kMappedHint,
                                                           IMappedMemory::kMT_Audio, nullptr);
  mCircularBufferOutput = mCircularBufferPool->AllocMappedMemory(mCircularBufferSize, kRendererPage, kMappedHint,
                                                                 IMappedMemory::kMT_Audio, nullptr);
  const int channels = NAxal::GetOutputChannels();
  mHasCircularBufferSink =
      nn::audio::AddCircularBufferSink(&mConfig, &mCircularBufferSink, &mFinalMix, kDeviceInputs, channels,
                                       mCircularBuffer->Address(), mCircularBufferSize,
                                       nn::audio::SampleFormat_PcmInt16)
          .IsSuccess();
}

void CAxalSystem::DelRefCircularBufferSink() {
  if (__atomic_load_n(&mCircularBufferSinkRefCount, __ATOMIC_ACQUIRE) == 0) {
    return;
  }
  mCircularBufferSinkMutex.Lock();
  if (__atomic_sub_fetch(&mCircularBufferSinkRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
    ReleaseCircularBufferSink();
  }
  mCircularBufferSinkMutex.Unlock();
}

bool CAxalSystem::MatchWetMix(uint index, uint id) const {
  return mWetMixes[index].mUsed && mWetMixes[index].mId == id;
}

bool CAxalSystem::AllocateWetSubMixer(uint index) {
  nn::audio::SubMixType* const mix = &mWetSubMixes[index];
  const bool acquired = nn::audio::AcquireSubMix(&mConfig, mix, mParameter.sampleRate, kNumChannels);
  if (acquired) {
    nn::audio::SetSubMixDestination(&mConfig, mix, &mMasterMix);
    nn::audio::SetSubMixVolume(mix, 1.f);
    for (uint to = 0; to < kNumChannels; ++to) {
      for (uint source = 0; source < kNumChannels; ++source) {
        nn::audio::SetSubMixMixVolume(mix, &mMasterMix, 0.f, source, to);
      }
    }
  }
  return acquired;
}

nn::audio::SubMixType* CAxalSystem::WetMix(uint id) {
  if (id != 0) {
    for (int i = 0; i < mWetMixes.size(); ++i) {
      if (MatchWetMix(i, id)) {
        return &mWetSubMixes[i];
      }
    }
  }
  return nullptr;
}

const void* CAxalSystem::GetWetMixControl(uint id) const {
  if (id != 0) {
    for (int i = 0; i < mWetMixes.size(); ++i) {
      if (MatchWetMix(i, id)) {
        return &mWetMixes[i];
      }
    }
  }
  return nullptr;
}

bool CAxalSystem::IsDSPAvailable() const { return true; }

void CAxalSystem::SwapFinalMixEffects(rstl::vector< rstl::ncrc_ptr< IAxalCPUEffect > >& effects) {
  if (mFinalMixEffect.get() != nullptr) {
    CScopedWriterLock lock(mEffectsLock);
    mFinalMixEffect->SwapEffectChain(*this, effects);
  }
}

void CAxalSystem::ProcessAuxEffects() {
  CScopedReaderLock lock(mEffectsLock);
  for (SAcousticEffectInstance& effect : mAcousticEffects) {
    if (effect.mData.get() != nullptr) {
      effect.mData->AuxUpdate();
    }
  }
  if (mFinalMixEffect.get() != nullptr) {
    mFinalMixEffect->AuxUpdate();
  }
}

void CAxalSystem::SetHardwareMode(NHardwareContext::EMode mode) {}

void CAxalSystem::SetDefaultSRCQuality(NAxal::ESRCQuality quality) { sDefaultSRCQuality = quality; }

void CAxalSystem::ProcessCircularBufferSink() {
  if (__atomic_load_n(&mCircularBufferSinkRefCount, __ATOMIC_ACQUIRE) == 0) {
    return;
  }
  const uint channels = NAxal::GetOutputChannels();
  const uint samples = NAxalInternal::GetFrameSampleCount() * channels;
  const size_t sampleSize = nn::audio::GetSampleByteSize(nn::audio::SampleFormat_PcmInt16);
  void* const out = mCircularBufferOutput->Address();
  mCircularBufferSinkMutex.Lock();
  if (__atomic_load_n(&mCircularBufferSinkRefCount, __ATOMIC_ACQUIRE) != 0) {
    // Goes through what was read frame by frame, but does nothing with it.
    const size_t read = nn::audio::ReadCircularBufferSink(&mCircularBufferSink, out, mCircularBufferSize);
    for (size_t at = 0; at != read; at += sampleSize * samples) {
    }
  }
  mCircularBufferSinkMutex.Unlock();
}

void CAxalSystem::ClearFinishedVoices() {
  for (CAxalVoice& voice : mVoices) {
    if (!voice.mInUse) {
      continue;
    }
    if (voice.mCanceled) {
      if (voice.mProvider.get() != nullptr && voice.mProvider->IsProviderBusy()) {
        continue;
      }
    } else if (!voice.IsVirtual() || voice.mLooping || !(voice.mCurrentTime >= voice.mDuration)) {
      continue;
    }
    ReleaseMusicChannels(voice.mId);
    voice.mSystemVoices.clear();
    voice.~CAxalVoice();
    ::new (static_cast< void* >(&voice)) CAxalVoice();
  }
}

// The name is a guess.
struct SVoiceOrder {
  inline SVoiceOrder(float priority, CAxalVoice* voice) : mPriority(priority), mVoice(voice) {}

  // The least important first. Of those alike the ones that don't play yet, then those with the fewest channels.
  inline bool operator<(const SVoiceOrder& other) const {
    if (__builtin_fabsf(mPriority - other.mPriority) < 0.0001f) {
      if (mVoice->IsVirtual() != other.mVoice->IsVirtual()) {
        return mVoice->IsVirtual();
      }
      return mVoice->mDecoderParameters.size() < other.mVoice->mDecoderParameters.size();
    }
    return mPriority < other.mPriority;
  }

  float mPriority;
  CAxalVoice* mVoice;
};

void CAxalSystem::UpdateVirtualVoices(float dt) {
  rstl::reserved_vector< SVoiceOrder, 128 > voices;
  int channels = 0;
  bool limited = false;
  for (CAxalVoice& voice : mVoices) {
    if (!voice.mInUse) {
      continue;
    }
    float priority = voice.CalculatePriorityFraction();
    if (voice.mStreaming || voice.mIsMusic) {
      priority = 1.f;
    }
    voice.SetDynamicPriority(priority);
    if (voice.mInstanceLimit.get() != nullptr) {
      voice.mInstanceLimit->ResetCount();
      limited = true;
    }
    // An important sound that has just begun.
    if (voice.mPriority > 50 && voice.mCurrentTime < 0.2f) {
      priority = 0.99f;
    }
    if (voice.IsPaused() || voice.mCanceled) {
      continue;
    }
    const SVoiceOrder order(priority, &voice);
    SVoiceOrder* at = voices.begin();
    for (long count = voices.size(); count > 0;) {
      const long half = count / 2;
      if (at[half] < order) {
        at += half + 1;
        count -= half + 1;
      } else {
        count = half;
      }
    }
    voices.insert(at, order);
    channels += voice.mDecoderParameters.size();
  }

  if (limited) {
    for (SVoiceOrder* it = voices.end(); it != voices.begin();) {
      --it;
      CAxalVoice* const voice = it->mVoice;
      if (voice->mInstanceLimit.get() != nullptr && !voice->mInstanceLimit->AddInstance()) {
        channels -= voice->mDecoderParameters.size();
        voice->MakeVirtual();
        voices.erase(it, it + 1);
      }
    }
  }

  const uint possible = rstl::min_val(uint(channels), sCurrentMaxRealVoiceCount);
  int excess = channels - possible;
  for (SVoiceOrder& order : voices) {
    CAxalVoice* const voice = order.mVoice;
    if (possible == 0) {
      if (excess > 0) {
        voice->MakeVirtual();
      }
    } else if (excess > 0) {
      excess -= voice->mDecoderParameters.size();
      voice->MakeVirtual();
    } else if (order.mPriority <= 1.1920929e-07f) {
      voice->MakeVirtual();
    } else if (voice->IsVirtual()) {
      voice->MakeReal(*this, CAxalVoice::kPS_Playing);
    }
  }
  for (CAxalVoice& voice : mVoices) {
    if (voice.mInUse) {
      voice.UpdatePlaybackTime(dt);
    }
  }
}

void CAxalSystem::UpdateVoiceEffectUsage(CAxalVoice& voice, float dt, const CAxalAudioBusCommands& commands,
                                         const CVector3f& listener) {
  if (!voice.IsVirtual() && !voice.mApplyAll) {
    voice.UpdateVoiceEffectUsage(dt, mChangedVoiceEffects, mVoiceEffects, commands, listener);
  } else {
    voice.BindVoiceEffectUsage(mVoiceEffects, commands, listener);
  }
}

void CAxalSystem::UpdateVoiceEffectUsages(float dt, const CAxalAudioBusCommands& commands,
                                          const CVector3f& listener) {
  for (CAxalVoice& voice : mVoices) {
    if (voice.mInUse) {
      UpdateVoiceEffectUsage(voice, dt, commands, listener);
    }
  }
}

void CAxalSystem::UpdateAcousticUsage(CAxalVoice& voice, uchar busId, float dt,
                                      const rstl::optional_object< CVector3f >& position,
                                      const CTransform4f& listener, float effectSend, float dryLevel,
                                      const CAxalAudioBusCommands& commands) {
  rstl::reserved_vector< CAxalAcousticFade, 4 > fades;
  if (busId != 0) {
    for (SAcousticEffectInstance& effect : mAcousticEffects) {
      const CAxalAcousticsData* const data = effect.mData.get();
      if (data == nullptr) {
        continue;
      }
      const rstl::optional_object< CAxalAcousticFade > busFade = commands.GetAcousticEffectFade(data->GetId(), busId);
      if (!busFade.valid()) {
        continue;
      }
      CAxalAcousticFade fade(busFade->mId, busFade->mWet + effectSend, busFade->mDry + dryLevel);
      if (data->AdjustFadeForBounds(position, listener, fade) && (fade.mDry < 0.f || fade.mWet > -96.f)) {
        fades.push_back(fade);
        if (fades.size() == fades.capacity()) {
          break;
        }
      }
    }
  }
  voice.SetAcousticFades(fades, dt);
}

void CAxalSystem::SetGameFrameCount(uint count) {}

void CAxalSystem::SetGlobalSurroundAngleMultiplier(float multiplier) {
  if (mSurroundAngleMultiplier != multiplier) {
    mSurroundAngleMultiplier = multiplier;
    mRoutingChanged = true;
  }
}

void CAxalSystem::SetGlobalCenterChannelUsage(float usage) {
  if (mCenterChannelUsage != usage) {
    mCenterChannelUsage = usage;
    mRoutingChanged = true;
  }
}

void CAxalSystem::UpdateForRetronome() {
  ++sRetronomeFrameCount;
  for (CAxalVoice& voice : mVoices) {
    if (voice.mInUse && !voice.IsPaused() && voice.mLabels != nullptr) {
      UpdateForRetronomeInternal(voice, voice.mCurrentTime);
    }
  }
}

void CAxalSystem::UpdateForRetronomeInternal(CAxalVoice& voice, float time) {
  const float last = voice.mRetronomeTime;
  voice.mRetronomeTime = time;
  // It may go back a little without having looped.
  if (last == time || (voice.mDuration > 0.25f && time + 0.25f > last && last > time)) {
    return;
  }
  const float loopStart = voice.mLoopStart;
  const float loopEnd = voice.mLoopEnd;
  for (CRetronomeSignalData& signal : voice.mRetronomeSignals) {
    float from = last + signal.mOffset;
    float to = signal.mOffset + time;
    if (voice.mLooping) {
      if (to < from) {
        signal.mWrapped = true;
      }
      if (from >= loopEnd) {
        from = loopStart + (from - loopEnd);
        signal.mWrapped = true;
      }
      if (to >= loopEnd) {
        to = loopStart + (to - loopEnd);
        signal.mWrapped = true;
      }
      if (signal.mWrapped) {
        if (from < loopStart) {
          from = loopEnd - (loopStart - from);
        }
        if (to < loopStart) {
          to = loopEnd - (loopStart - to);
        }
      }
    }
    if (!signal.mSynchronized) {
      AdvanceRetronomeLabels(signal, voice, from, kRSM_Skip);
      signal.mSynchronized = true;
    }
    if (!(from < to)) {
      if (from < loopEnd) {
        ProcessRetronomeEvents(voice, from, loopEnd, signal, kRSM_Send);
      }
      signal.mBeat = NAxal::SRetronomeBeatSettings();
      signal.mLastLabelTime = 0.f;
      signal.mNextLabel = 0;
      AdvanceRetronomeLabels(signal, voice, loopStart, kRSM_Skip);
      from = loopStart;
    }
    ProcessRetronomeEvents(voice, from, to, signal, kRSM_Send);
  }
}

void CAxalSystem::MarkVoiceEffectAsChanged(uint id) {
  for (uint i = 0; i < 20; ++i) {
    if (mVoiceEffects[i].valid() && mVoiceEffects[i]->GetId() == id) {
      mChangedVoiceEffects.set(i);
      return;
    }
  }
}

// All beats start again where the tempo or the measure changes. The name is a guess.
static inline void EmitBeats(CRetronomeSignalData& signal) {
  signal.Emit(NAxal::kET_Beat, 0);
  signal.Emit(NAxal::kET_HalfBeat, 0);
  signal.Emit(NAxal::kET_QuarterBeat, 0);
  signal.Emit(NAxal::kET_EighthBeat, 0);
}

void CAxalSystem::AdvanceRetronomeLabels(CRetronomeSignalData& signal, const CAxalVoice& voice, float time,
                                         ERetronomeSignalMode mode) {
  const rstl::vector< NAxal::SParsedLabelData >& labels = *voice.mLabels;
  bool synchronize = false;
  uint next = signal.mNextLabel;
  for (; next < uint(labels.size()); ++next) {
    const NAxal::SParsedLabelData& label = labels[next];
    if (!(label.mTime <= time)) {
      break;
    }
    const bool send = mode == kRSM_Send || __builtin_fabsf(label.mTime - time) < 0.00001f;
    switch (label.mType) {
    case NAxal::SParsedLabelData::kT_Marker:
      if (send) {
        signal.Emit(NAxal::kET_Marker, label.mValue);
      }
      break;
    case NAxal::SParsedLabelData::kT_Tempo: {
      const float before = signal.mBeat.mTempo;
      signal.mBeat.mTempo = label.mTempo;
      if (!send) {
        synchronize = true;
      } else if (label.mTempo != 0.f) {
        signal.Emit(before == 0.f ? NAxal::kET_TempoStart : NAxal::kET_TempoChange, 0);
        EmitBeats(signal);
      } else if (before != 0.f) {
        signal.Emit(NAxal::kET_TempoEnd, 0);
      }
      signal.mLastLabelTime = label.mTime;
      break;
    }
    case NAxal::SParsedLabelData::kT_BeatsPerMeasure: {
      const uint before = signal.mBeat.mBeatsPerMeasure;
      signal.mBeat.mBeatsPerMeasure = label.mValue;
      if (!send) {
        synchronize = true;
      } else if (label.mValue != 0) {
        signal.Emit(before == 0 ? NAxal::kET_MeasureStart : NAxal::kET_MeasureChange, 0);
        signal.Emit(NAxal::kET_Measure, 0);
        EmitBeats(signal);
      } else if (before != 0) {
        signal.Emit(NAxal::kET_MeasureEnd, 0);
      }
      signal.mLastLabelTime = label.mTime;
      break;
    }
    case NAxal::SParsedLabelData::kT_MeasuresPerPhrase: {
      const uint before = signal.mBeat.mMeasuresPerPhrase;
      signal.mBeat.mMeasuresPerPhrase = label.mValue;
      if (!send) {
        synchronize = true;
      } else if (label.mValue != 0) {
        signal.Emit(before == 0 ? NAxal::kET_PhraseStart : NAxal::kET_PhraseChange, 0);
        signal.Emit(NAxal::kET_Phrase, 0);
        signal.Emit(NAxal::kET_Measure, 0);
        EmitBeats(signal);
      } else if (before != 0) {
        signal.Emit(NAxal::kET_PhraseEnd, 0);
      }
      signal.mLastLabelTime = label.mTime;
      break;
    }
    }
  }
  if (synchronize) {
    signal.Emit(NAxal::kET_Synchronize, 0);
  }
  signal.mNextLabel = next;
}

void CAxalSystem::ProcessRetronomeEvents(const CAxalVoice& voice, float from, float to, CRetronomeSignalData& signal,
                                         ERetronomeSignalMode mode) {
  // As it was before the labels on the way.
  const NAxal::SRetronomeBeatSettings settings = signal.mBeat;
  const float start = signal.mLastLabelTime;
  AdvanceRetronomeLabels(signal, voice, to, mode);
  if (mode != kRSM_Send || !(settings.mTempo > 1.1920929e-07f)) {
    return;
  }
  const float eighthsPerSecond = settings.mTempo * 8.f * FastReciprocalF(60.f);
  const int fromEighth = int((from - start) * eighthsPerSecond);
  const int toEighth = int((to - start) * eighthsPerSecond);
  const int beat = toEighth / 8;
  if (beat > fromEighth / 8) {
    if (settings.mTempo > 0.f && settings.mBeatsPerMeasure != 0 && uint(beat) % settings.mBeatsPerMeasure == 0) {
      const uint measure = uint(beat) / settings.mBeatsPerMeasure;
      if (settings.mMeasuresPerPhrase != 0 && measure % settings.mMeasuresPerPhrase == 0) {
        signal.Emit(NAxal::kET_Phrase, 0);
      }
      signal.Emit(NAxal::kET_Measure, 0);
    }
    signal.Emit(NAxal::kET_Beat, 0);
  }
  if (toEighth > fromEighth) {
    if (toEighth % 2 == 0) {
      if (toEighth % 4 == 0) {
        signal.Emit(NAxal::kET_HalfBeat, 0);
      }
      signal.Emit(NAxal::kET_QuarterBeat, 0);
    }
    signal.Emit(NAxal::kET_EighthBeat, 0);
  }
}
