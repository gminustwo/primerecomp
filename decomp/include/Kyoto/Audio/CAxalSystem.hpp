#pragma once

#include "Kyoto/Audio/CAxalAcousticsData.hpp"
#include "Kyoto/Audio/CAxalHandle.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/Audio/NAxalInternal.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "nn/audio.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/bitset.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioHeapAllocator;
class CAxalAudioBusCommands;
class CAxalChannelMixer;
class CAxalFinalMixEffect;
class CBiQuadEffect;
class CTransform4f;
class CVector2f;
class IAxalCPUEffect;
class IMappedMemory;

// The voices, the mixes they go through and the effects on those. Everything is mixed for a sphere of six
// channels around the world first, then turned the way the listener looks. There is only one.
class CAxalSystem {
public:
  static const int kNumMusicChannels = 21;

  struct SAcousticEffectInstance {
    SAcousticEffectInstance();
    explicit SAcousticEffectInstance(rstl::ncrc_ptr< CAxalAcousticsData >& data);
    ~SAcousticEffectInstance();

    rstl::ncrc_ptr< CAxalAcousticsData > mData;
    float mLevel;
  };

  // The names are guesses.
  enum ERetronomeSignalMode : int {
    kRSM_Send,
    kRSM_Skip, // only takes the labels in
  };

  CAxalSystem();
  ~CAxalSystem();

  // The first gives null for an index that doesn't exist.
  static NAxalInternal::SSysVoiceInfo* VoiceInfo(uint index);
  static NAxalInternal::SSysVoiceInfo& VoiceInfoRequired(uint index);
  static const NAxalInternal::SSysVoiceInfo* GetVoiceInfo(uint index);
  static const NAxalInternal::SSysVoiceInfo& GetVoiceInfoRequired(uint index);
  static CAxalVoice* GetAxalVoice(const NAxalInternal::SSysVoiceInfo& voice);
  CAxalVoice* GetVoiceFromId(int id) const;
  static void StopSysVoiceByIndex(uint index);
  void StopSysVoice(NAxalInternal::SSysVoiceInfo& voice);
  void ForceStopAllVoices();
  void CloseAudioDevice();
  void UpdateForShutdown();
  float BeginUpdate(float dt); // the time since the last one, if none is given
  void UpdateCoreProc();
  void EndUpdate();
  void UpdateSystemVoices(float dt);
  void AdvanceSysVoiceState(NAxalInternal::SSysVoiceInfo& voice);
  void ReleaseDroppedVoice(NAxalInternal::SSysVoiceInfo& voice);
  void UpdateVoiceEffects(float dt, bool);
  void UpdateAcousticEffects(float dt, const CTransform4f& listener);
  void ReleaseWetMix(uint id);
  bool AllocateWetMix(uint id, const NAxal::SChannelContribution& contribution);
  void UpdateWorldToMasterMix(const CTransform4f& listener);
  void MixdownWorldToMasterMix(nn::audio::SubMixType* mix, rstl::array< rstl::array< float, 6 >, 4 >& volumes,
                               const CVector2f* directions, const NAxal::SChannelContribution& contribution);
  void SetMasterVolume(float volume);
  short GetUnusedAxalVoiceIndex() const;
  static void InitMemory();
  void Init();
  void InitAudioDevice();
  void InitAuxEffectBuffers(uint count);
  void AddFinalMixEffect();
  void AddObstructionFilter();
  void AllocateSilenceBuffer();
  void StartAudioDevice();
  void InitTools();
  void ForceStopAreaVoices(const CObjectId& area);
  void StopVoice(int id);
  bool AreAnyVoicesInArea(const CObjectId& area);
  bool AreAnyVoicesAlive() const;
  void ShutdownAllAcousticEffects();
  bool AreAllAcousticEffectsShutDown();
  // Which mix buffer each channel has.
  const rstl::array< signed char, 6 >& GetOutputMixerIndices() const;
  const rstl::array< signed char, 6 >& GetWorldMixerIndices() const;
  IAllocator* GetSystemPoolAllocator() const;
  void UpdateAudioRenderer();
  void FreeAuxEffectBuffers();
  void ReleaseWetSubMixer(uint index);
  void ReleaseCircularBufferSink();
  bool IsSystemPoolAllocated(IAllocator::IMapped* mapped) const;
  IMappedMemory* AllocateAuxEffectBuffer();
  IMappedMemory* GetAuxEffectBuffer();
  void ReleaseAuxEffectBuffer(IMappedMemory* buffer);
  void WaitForAudioFrame();
  void AddAcousticEffect(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                         const NAxal::SAcousticEffectsProperties& properties,
                         const NAxal::SAcousticBounds& bounds, NAxal::EAudioEffectSplineType splineType,
                         const NAxal::SChannelContribution& contribution);
  void RemoveAcousticEffect(uint id);
  void AddAcousticEffectChain(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                              const rstl::vector< NAxal::SAcousticEffectsProperties >& properties,
                              const NAxal::SAcousticBounds& bounds, NAxal::EAudioEffectSplineType splineType,
                              const NAxal::SChannelContribution& contribution);
  void SetAcousticEffectCrossfadeShape(uint id, const NAxal::SAcousticShape& shape);
  void SetAcousticEffectCrossfadeSpline(uint id, const CMayaSpline& spline);
  void MuteAcousticEffectChainLink(uint id, uint index, bool muted);
  void UpdateEffectReturnLevel(uint id, float level);
  void UpdateAcousticReverb(uint id, uint index, const NAxal::SReverbI3DL2Properties& properties);
  float ReadSoundLevelMeter(uint id, uint index);
  void AddVoiceEffect(uint id, const NAxal::SAcousticBounds& bounds,
                      const NAxal::SVoiceEffectModulation& modulation,
                      const NAxal::SVoiceEffectSettings& settings, NAxal::EAudioEffectSplineType splineType);
  void UpdateVoiceEffect(uint id, const NAxal::SVoiceEffectSettings& settings, float duration);
  void RemoveVoiceEffect(uint id);
  void IncrementAcousticEffectsPauseCounter();
  void DecrementAcousticEffectsPauseCounter();
  void ResetAcousticEffectsPauseCounter();
  int GetAcousticEffectsPauseCounter() const;
  void IncrementAcousticEffectsAudibleCounter();
  void DecrementAcousticEffectsAudibleCounter();
  void ResetAcousticEffectsAudibleCounter();
  void PauseSoundsForHBM(); // the Wii's Home Button menu
  void UnPauseSoundsForHBM();
  void RefreshControllerMute(int controller);
  void RegisterRetronomeHandle(CAxalHandle& handle);
  void RegisterRetronomeChannelHandle(int channel, CAxalHandle& handle);
  bool AcquireSysVoices(CAxalVoice& voice, rstl::reserved_vector< NAxalInternal::SSysVoiceInfo*, 6 >& out,
                        int count);
  CAxalHandle PlaySoundFX(rstl::single_ptr< ISampleDataProvider > provider, float startTime, bool loop);
  ushort GetNextSerialValue();
  rstl::single_ptr< ISlot > ConnectToVoiceRetronome(int id, FRetronomeCallback callback, float offset,
                                                    ulong events);
  rstl::single_ptr< ISlot > ConnectToMusicChannelPlayedSignal(int channel,
                                                              TFunctorR< void, CAxalHandle& > callback);
  static uint GetRetronomeFrameCount();
  void SetRetronomeMusicChannel(int channel, CAxalHandle& handle);
  int GetRetronomeMusicChannelVoiceId(int channel) const;
  CAxalHandle GetRetronomeMusicChannel(int channel);
  bool CheckOutputDeviceChanged();
  int GetCurrentOutputDevice();
  void AddRefCircularBufferSink();
  void AcquireCircularBufferSink();
  void DelRefCircularBufferSink();
  bool MatchWetMix(uint index, uint id) const;
  bool AllocateWetSubMixer(uint index);
  nn::audio::SubMixType* WetMix(uint id);
  const void* GetWetMixControl(uint id) const;
  bool IsDSPAvailable() const;
  void SwapFinalMixEffects(rstl::vector< rstl::ncrc_ptr< IAxalCPUEffect > >& effects);
  void ProcessAuxEffects();
  void SetHardwareMode(NHardwareContext::EMode mode);
  void SetDefaultSRCQuality(NAxal::ESRCQuality quality);
  void ProcessCircularBufferSink();
  void ClearFinishedVoices();
  void UpdateVirtualVoices(float dt);
  void UpdateVoiceEffectUsage(CAxalVoice& voice, float dt, const CAxalAudioBusCommands& commands,
                              const CVector3f& listener);
  void UpdateVoiceEffectUsages(float dt, const CAxalAudioBusCommands& commands, const CVector3f& listener);
  void UpdateAcousticUsage(CAxalVoice& voice, uchar busId, float dt,
                           const rstl::optional_object< CVector3f >& position, const CTransform4f& listener,
                           float effectSend, float dryLevel, const CAxalAudioBusCommands& commands);
  void SetGameFrameCount(uint count);
  void SetGlobalSurroundAngleMultiplier(float multiplier);
  void SetGlobalCenterChannelUsage(float usage);
  void UpdateForRetronome();
  static void UpdateForRetronomeInternal(CAxalVoice& voice, float time);
  void MarkVoiceEffectAsChanged(uint id);
  static void AdvanceRetronomeLabels(CRetronomeSignalData& signal, const CAxalVoice& voice, float time,
                                     ERetronomeSignalMode mode);
  static void ProcessRetronomeEvents(const CAxalVoice& voice, float from, float to, CRetronomeSignalData& signal,
                                     ERetronomeSignalMode mode);

  inline nn::audio::AudioRendererConfig* GetRendererConfig() { return &mConfig; }
  inline const nn::audio::AudioRendererParameter& GetRendererParameter() const { return mParameter; }
  inline nn::audio::FinalMixType* GetFinalMix() { return &mFinalMix; }
  inline nn::audio::SubMixType* GetMasterMix() { return &mMasterMix; }
  inline nn::audio::SubMixType* GetObstructionMix() { return &mObstructionMix; }
  inline nn::audio::AudioRendererHandle GetRendererHandle() const { return mHandle; }
  inline CMutex& ConfigMutex() { return mConfigMutex; }
  inline float GetCenterChannelUsage() const { return mCenterChannelUsage; }
  inline float GetOcclusionVolume() const { return mOcclusionVolume; }
  inline const NAxal::SFilterSettings& GetOcclusionFilter() const { return mOcclusionFilter; }
  inline bool IsRoutingChanged() const { return mRoutingChanged; }
  inline const TVoiceEffects& GetVoiceEffects() const { return mVoiceEffects; }
  inline const CAxalChannelMixer& GetChannelMixer() const { return *mChannelMixer; }
  inline CAudioHeapAllocator* SystemPool() const { return mSystemPool.get(); }
  inline CReaderWriterLock& EffectsLock() { return mEffectsLock; }
  inline void RunAudioThread(const int& running); // what the audio thread does until nothing runs any more

  static const uint sMaxRealVoiceCount;
  static uint sCurrentMaxRealVoiceCount;
  static float sCurrentMaxRealVoiceCountCooldown;

private:
  // Volumes from the world's channels to four of the master's.
  typedef rstl::array< rstl::array< float, 6 >, 4 > TMixVolumes;

  struct SWetMix {
    // Only what says that the others don't count.
    inline SWetMix() : mContribution(NAxal::SChannelContribution::kNI_NoInit), mUsed(false) {}

    uint mId;
    NAxal::SChannelContribution mContribution;
    TMixVolumes mVolumes;
    bool mUsed;
  };

  typedef rstl::reserved_vector< SAcousticEffectInstance, 32 > TAcousticEffects;

  static inline SAcousticEffectInstance* FindEffect(TAcousticEffects& effects, uint id);
  inline CAxalAcousticsData* FindAcousticsData(uint id);
  inline void AddNewEffect(uint id, rstl::ncrc_ptr< CAxalAcousticsData >& data);
  inline void ReleaseMusicChannels(int id);

  rstl::reserved_vector< CAxalVoice, 128 > mVoices;
  int x14c08_;
  float x14c0c_;
  int x14c10_;
  float mSurroundAngleMultiplier;
  float mCenterChannelUsage;
  int x14c1c_;
  int mEffectsPauseCounter;
  int mEffectsAudibleCounter;
  float mOcclusionVolume; // of what is hidden completely
  NAxal::SFilterSettings mOcclusionFilter;
  uchar mRoutingChanged : 1;
  uchar mEffectsAudible : 1;
  uchar mHasCircularBufferSink : 1;
  uchar x14c3c_3_ : 1;
  CMutex mCircularBufferSinkMutex;
  int mCircularBufferSinkRefCount;
  nn::audio::AudioRendererParameter mParameter;
  nn::audio::AudioRendererConfig mConfig;
  nn::audio::AudioRendererHandle mHandle;
  nn::audio::FinalMixType mFinalMix;
  nn::audio::DeviceSinkType mDeviceSink;
  nn::os::SystemEvent mFrameEvent;
  nn::os::SystemEvent mMixedEvent; // signaled when the audio thread is done with a frame
  nn::os::SystemEvent mOutputDeviceEvent;
  nn::audio::SubMixType mMasterMix;
  nn::audio::SubMixType mWorldMix;
  nn::audio::SubMixType mObstructionMix; // with twice the channels: the second half is filtered
  TMixVolumes mWorldVolumes;
  rstl::reserved_vector< SWetMix, 32 > mWetMixes;
  rstl::array< nn::audio::SubMixType, 32 > mWetSubMixes;
  nn::audio::CircularBufferSinkType mCircularBufferSink;
  size_t mCircularBufferSize;
  rstl::single_ptr< CAudioHeapAllocator > mCircularBufferPool;
  rstl::single_ptr< uchar > mCircularBufferPoolMemory;
  IMappedMemory* mCircularBuffer; // the renderer writes to it
  IMappedMemory* mCircularBufferOutput; // what is read from it
  rstl::single_ptr< CAudioHeapAllocator > mSystemPool;
  rstl::single_ptr< uchar > mSystemPoolMemory;
  rstl::vector< IMappedMemory* > mAuxBuffers; // those nobody uses
  IMappedMemory* mSilence;
  IMappedMemory* mDecoderParameters;
  rstl::single_ptr< char > mRendererMemory;
  rstl::single_ptr< char > mConfigMemory;
  rstl::single_ptr< CAxalChannelMixer > mChannelMixer;
  TAcousticEffects mAcousticEffects;
  TAcousticEffects mNewAcousticEffects;
  TVoiceEffects mVoiceEffects;
  rstl::bitset< 20 > mChangedVoiceEffects;
  CReaderWriterLock mEffectsLock;
  CMutex mConfigMutex;
  rstl::single_ptr< CAxalFinalMixEffect > mFinalMixEffect;
  NAxal::SFilterSettings mObstructionFilter;
  rstl::single_ptr< CBiQuadEffect > mObstructionEffect;
  NAxal::ESRCQuality x18438_;
  CStopwatch mUpdateTimer;
  rstl::array< TSignalR< void, CAxalHandle& >, kNumMusicChannels > mMusicChannelSignals;
  rstl::array< int, kNumMusicChannels > mMusicChannelVoices;
  float mMasterVolume;
};
CHECK_SIZEOF(CAxalSystem, 0x187e8);
CHECK_SIZEOF(CAxalSystem::SAcousticEffectInstance, 0x18);
