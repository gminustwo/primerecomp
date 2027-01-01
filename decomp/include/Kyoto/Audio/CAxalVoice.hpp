#pragma once

#include "Kyoto/Audio/CAxalVoiceEffect.hpp"
#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "Kyoto/Audio/ISampleDataProvider.hpp"
#include "Kyoto/Audio/NAxalInternal.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/array.hpp"
#include "rstl/bitset.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAxalAudioBusCommands;
class CAxalSystem;
class CTransform4f;

namespace NAxal {
class CInstanceLimit;
}

typedef rstl::array< rstl::optional_object< CAxalVoiceEffect >, 20 > TVoiceEffects; // the name is a guess

// How loud one channel of a voice is in one channel of the mix.
struct SChannelRouting {
  inline SChannelRouting(short source, short destination, float volume)
  : mSource(source), mDestination(destination), mVolume(volume) {}

  short mSource;
  short mDestination;
  float mVolume;
};
CHECK_SIZEOF(SChannelRouting, 0x8);

typedef rstl::growable_reserved_vector< SChannelRouting, 6 > TChannelRoutings; // the name is a guess

// How much of a voice goes through an acoustic effect. In dB or as factors, depending on who asks.
struct CAxalAcousticFade {
  inline CAxalAcousticFade() : mId(0), mWet(0.f), mDry(1.f) {}
  inline CAxalAcousticFade(uint id, float wet, float dry) : mId(id), mWet(wet), mDry(dry) {}

  uint mId; // 0 for none
  float mWet;
  float mDry;
};
CHECK_SIZEOF(CAxalAcousticFade, 0xc);

struct SAxalFilter {
  inline SAxalFilter() : mPriority(0) {}
  inline SAxalFilter(const NAxal::SFilterSettings& filter, uint priority) : mFilter(filter), mPriority(priority) {}

  NAxal::SFilterSettings mFilter;
  uint mPriority;
};
CHECK_SIZEOF(SAxalFilter, 0x14);

// What the voice effects make of a voice.
struct CAxalVoiceRendering {
  inline CAxalVoiceRendering(float volume, float effectSend, float pitch, bool muted)
  : mVolume(volume), mEffectSend(effectSend), mPitch(pitch), mMuted(muted) {}

  // Joins it with one that is there, if they are alike.
  void AddFilter(const NAxal::SFilterSettings& filter, uint priority);

  float mVolume;
  float mEffectSend; // in dB
  float mPitch;
  bool mMuted;
  rstl::growable_reserved_vector< SAxalFilter, 16 > mFilters;
};
CHECK_OFFSETOF(CAxalVoiceRendering, mFilters, 0x10);

// A sound that plays or would play: when there are too many, the least important ones become virtual,
// which means that only their time goes on.
class CAxalVoice {
public:
  // The names are guesses.
  enum EPauseState : int {
    kPS_Playing,
    kPS_Paused,
  };

  // How much a voice gets of one voice effect.
  struct SEffectUsage {
    inline SEffectUsage(uint id, float current, float target) : mId(id), mCurrent(current), mTarget(target) {}

    uint mId;
    float mCurrent;
    float mTarget;
  };

  // What was given to the renderer last. The name is a guess.
  struct SOutput {
    inline SOutput() : mVolume(1.f), mPitch(1.f), mMuted(false) {}

    float mVolume;
    float mPitch;
    bool mMuted;
    rstl::array< NAxal::SFilterSettings, 2 > mFilters;
  };

  CAxalVoice();
  CAxalVoice(rstl::single_ptr< ISampleDataProvider > provider, int id);
  ~CAxalVoice();

  void SetDynamicPriority(float priority); // from 0 to 1, the most important
  float GetDynamicPriority() const;
  void ZeroVolumeImmediately();
  void ApplyAllWetFades(CAxalSystem& system, const TChannelRoutings& routings);
  void ApplyWetFade(CAxalSystem& system, const TChannelRoutings& routings, uint fade);
  void ApplyVoiceEffects(const TVoiceEffects& effects, const NAxal::CVoiceSpatialParameters& spatial,
                         CAxalVoiceRendering& rendering);
  void ApplySettings(const CAxalVoiceRendering& rendering);
  void ApplyFilters(const CAxalVoiceRendering& rendering);
  void ApplyPitch(float pitch);
  void ApplyVolume(float volume, bool muted);
  void SetVoiceEffectUsage(uint index, const CAxalVoiceEffect& effect, float current, float target);
  void ClearVoiceEffectUsage(uint index);
  void BindVoiceEffectUsage(const TVoiceEffects& effects, const CAxalAudioBusCommands& commands,
                            const CVector3f& listener);
  void UpdateVoiceEffectUsage(float dt, rstl::bitset< 20 > changed, const TVoiceEffects& effects,
                              const CAxalAudioBusCommands& commands, const CVector3f& listener);
  void UpdateMixSettings(CAxalSystem& system, float obstruction, const TChannelRoutings& routings);
  void UpdateSampleProvider(float dt);
  void UpdatePlaybackTime(float dt);
  float CalculateTime(int sample) const;
  uint CalculateLoopedSample(long sample) const;
  long CalculateSample(float time) const;
  const CObjectId& GetSampleAreaId() const;
  void StopLooping();
  void CancelVoice();
  void CancelVoiceInternal();
  void CancelVirtualVoice(const rstl::reserved_vector< NAxalInternal::SSysVoiceInfo*, 6 >& voices);
  bool MakeReal(CAxalSystem& system, EPauseState pause);
  void SetAllowAcoustics(bool allow);
  void MakeVirtual();
  float CalculatePriorityFraction() const;
  void SetAcousticFades(const rstl::reserved_vector< CAxalAcousticFade, 4 >& fades, float dt);
  void SetPaused(bool paused, bool pausedBySystem);
  void SetPositionInSeconds(float time);
  void SetTransform(const CTransform4f& xf);
  const NAxal::SChannelInfo& GetChannelInfo() const;
  float GetPlaybackSoundLevel() const;
  float GetSoundLevelAtTime(float time) const;

  inline bool IsVirtual() const { return mSystemVoices.empty(); }
  // Whether there is something of the console's renderer behind it that can be changed.
  inline bool IsAudible() const { return !mSystemVoices.empty() && !mCanceled; }
  inline bool IsPaused() const { return mPaused || mPausedBySystem; }

  int mId; // the place in the system's list and a number that goes up; -1 for none
  uchar mBusId;
  rstl::list< CRetronomeSignalData > mRetronomeSignals;
  // The next two belong to the sample.
  const rstl::vector< NAxal::SParsedLabelData >* mLabels;
  const NAxal::CSampleEnvelopeData* mEnvelope;
  rstl::reserved_vector< uint, 6 > mSystemVoices; // one for each channel
  rstl::single_ptr< ISampleDataProvider > mProvider;
  rstl::reserved_vector< const void*, 6 > mDecoderParameters; // one for each channel too
  int mPriority;        // from 0 to 100
  int mDynamicPriority; // from 0, the most important, to 255
  uint mStartSample;
  int mSampleRate;
  float mDuration; // the times are in seconds
  float mLoopStart;
  float mLoopEnd;
  float mEffectScale; // a guess: always 1 at first
  uint mInUse : 1;
  uint mApplyAll : 1; // even what didn't change
  uint mResetTime : 1;
  uint mSpatial : 1; // goes through the world's mix
  uint mPositional : 1;
  uint mHeadRelative : 1;
  uint mLooping : 1;
  uint mStreaming : 1;
  uint mAllowAcoustics : 1;
  uint mIsMusic : 1;
  uint mPaused : 1;
  uint mPausedBySystem : 1;
  uint mCanceled : 1;
  uint mMoved : 1;
  CVector3f mPosition;
  int mCurrentSample;
  float mCurrentTime;
  float mRetronomeTime; // up to where the retronome's events were sent
  int mVirtualSample;   // where it was when it became virtual
  float mVirtualTime;
  rstl::array< CAxalAcousticFade, 4 > mAcousticFades;
  rstl::bitset< 20 > mEffectsUsed;
  rstl::array< rstl::optional_object< SEffectUsage >, 20 > mEffectUsages;
  SOutput mOutput;
  rstl::ncrc_ptr< NAxal::CInstanceLimit > mInstanceLimit;
};
CHECK_SIZEOF(CAxalVoice, 0x298);
CHECK_OFFSETOF(CAxalVoice, mLabels, 0x30);
CHECK_OFFSETOF(CAxalVoice, mSystemVoices, 0x40);
CHECK_OFFSETOF(CAxalVoice, mDecoderParameters, 0x68);
CHECK_OFFSETOF(CAxalVoice, mPosition, 0xc4);
CHECK_OFFSETOF(CAxalVoice, mAcousticFades, 0xe4);
CHECK_OFFSETOF(CAxalVoice, mEffectsUsed, 0x114);
CHECK_OFFSETOF(CAxalVoice, mOutput, 0x258);
CHECK_OFFSETOF(CAxalVoice, mInstanceLimit, 0x288);
