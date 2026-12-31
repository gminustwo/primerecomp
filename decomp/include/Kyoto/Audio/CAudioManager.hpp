#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Audio/CAudioSoundEffectEvent.hpp"
#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"
#include "Kyoto/Audio/CAxalAudioBusOverrides.hpp"
#include "Kyoto/Audio/CAxalVoiceEffect.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/bitset.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioBusHierarchy;
class CAudioBusHierarchyInstance;
class CAudioBusInstance;
class CAudioEmitterData;
class CAudioHandle;
class CAudioMetaSample;
class CAudioOutputDeviceManager;
class CAudioSampler;
class CAudioSoundEffect;
class CAudioSoundEffectInstance;
class CAxalHandle;
class CAxalSystem;
class CMayaSpline;
class CRandom16;
class CReaderWriterLock;
class CSoundLevelListener;
class CVector2f;
class IAudioEnvironmentEvaluator;
template < typename T >
class TLockedToken;

namespace NAudioManager {
enum EBooleanOverride : int;
// The names of the values are guesses, here and below.
enum EGameState : int { kGS_None = -1, kGS_Playing, kGS_Unknown1, kGS_Paused, kGS_Always };
enum EExitingLevel : int { kEL_No, kEL_Yes };
enum EReasonForStoppingSounds : int { kRSS_Unknown0, kRSS_PlayerRespawn };
enum EVolumeCategory : int { kVC_Unknown1 = 1, kVC_Unknown4 = 4 }; // these two are music
enum EEmitterCategory : int { kEC_Unknown0, kEC_Unknown1 };
enum ERoutingMode : int { kRM_Unknown0, kRM_Unknown1, kRM_Unknown2, kRM_Unknown3, kRM_Unknown4 };
enum EAudioObstructionType : int { kAOT_Blocks, kAOT_Clears };

// How to play a sound. The names of the fields are guesses.
struct SSoundParameters {
  inline SSoundParameters()
  : mAreaAssetId(CObjectId::Invalid())
  , mOwnerId(0)
  , mRoutingMode(kRM_Unknown0)
  , mAlways(false)
  , mStartSampleIndex(-1)
  , mStartTime(0.f)
  , x24_(1.f)
  , x28_(1.f)
  , x2c_(0.f)
  , x30_(0.f)
  , x34_(0.f)
  , mSurroundAngleMultiplier(1.f)
  , x3c_(0.f)
  , x40_(0.f)
  , mTransform(CTransform4f::skIdentity)
  , x74_(0)
  , x78_(0) {}

  CObjectId mAreaAssetId; // invalid: the sound's own
  uint mOwnerId;
  ERoutingMode mRoutingMode;
  bool mAlways; // even if it was played too often a moment ago; a guess
  int mStartSampleIndex; // -1: by the time
  float mStartTime;
  float x24_;
  float x28_;
  float x2c_;
  float x30_;
  float x34_;
  float mSurroundAngleMultiplier;
  float x3c_;
  float x40_;
  CTransform4f mTransform;
  int x74_; // these two: 0 as the sound says, 1 yes, 2 no
  int x78_;
};
CHECK_SIZEOF(SSoundParameters, 0x7c);

// The names of the fields are guesses.
struct SOcclusionVolume {
  inline SOcclusionVolume(uint handle, float amount, const COBBox& box) : mHandle(handle), mAmount(amount), mBox(box) {}

  uint mHandle;
  float mAmount;
  COBBox mBox;
};
struct SObstructionVolume {
  inline SObstructionVolume(uint handle, EAudioObstructionType type, const COBBox& box)
  : mHandle(handle), mType(type), mBox(box) {}

  uint mHandle;
  EAudioObstructionType mType;
  COBBox mBox;
};
} // namespace NAudioManager

// Everything that sounds: the sound effects that play, where the listener is and what is between them, the volumes, and
// the calls to the system below. All of it is static.
class CAudioManager {
public:
  // The names of the values and of the structures' fields are guesses.
  enum ERuntimeEnvironment : int { kRE_Game, kRE_Tools };
  enum ESoundEventEvent : int { kSEE_Started, kSEE_LingeringStarted, kSEE_LingeringEnded };
  typedef rstl::bitset< 255 > TBusses;
  typedef rstl::tracked_allocator< IAllocator::ECategory(13), IAllocator::kHI_None, 8 > TAllocator;
  typedef NAudioManager::SOcclusionVolume SOcclusionVolume;
  typedef NAudioManager::SObstructionVolume SObstructionVolume;
  static const NAudioManager::EAudioObstructionType kOVT_Blocks = NAudioManager::kAOT_Blocks;
  static const NAudioManager::EAudioObstructionType kOVT_Clears = NAudioManager::kAOT_Clears;

  // The words of a sample, and which table they are from.
  struct SSubtitleData {
    inline SSubtitleData() : mTable(CObjectId::Invalid()), mDuration(0.f), mRequested(false) {}
    inline SSubtitleData(const rstl::string& text, const CObjectId& table)
    : mText(text), mTable(table), mDuration(0.f), mRequested(false) {}
    inline SSubtitleData(const rstl::string& text, const CObjectId& table, float duration)
    : mText(text), mTable(table), mDuration(duration), mRequested(true) {}

    rstl::string mText;
    CObjectId mTable;
    float mDuration;
    bool mRequested;
  };

  // A place where the reverb is known. The listener hears a mix of those around.
  struct SReverbFieldNode {
    inline SReverbFieldNode(uint id, const CObjectId& area, const CVector3f& position,
                            const NAxal::SReverbI3DL2Properties& properties)
    : mId(id), mArea(area), mPosition(position), mProperties(properties) {}
    inline bool Is(uint id, const CObjectId& area) const { return mId == id && mArea == area; }

    uint mId;
    CObjectId mArea;
    CVector3f mPosition;
    NAxal::SReverbI3DL2Properties mProperties;
  };
  typedef rstl::vector< SReverbFieldNode, TAllocator > TReverbFieldNodes;

  // The places of the sound effects' instances. The name is a guess.
  class CInstanceIds {
  public:
    static const uint kCount = 126;

    inline CInstanceIds() : mFirst(0), mLast(kCount - 1) {
      mVersions.assign(0);
      for (uint i = 0; i < mLast; ++i) {
        mNext[i] = ushort(i + 1);
      }
      mNext[mLast] = kCount;
    }
    inline bool IsFull() const { return mFirst == kCount; }
    inline CValueVersionId< uint, ushort, uint, 7, 25 > Allocate() {
      const ushort place = mFirst;
      mFirst = mNext[place];
      mNext[place] = kCount;
      if (place == mLast) {
        mLast = kCount;
      }
      mVersions[place] = (mVersions[place] + 1) & 0x1ffffff;
      return CValueVersionId< uint, ushort, uint, 7, 25 >(place, mVersions[place]);
    }
    inline void Free(CValueVersionId< uint, ushort, uint, 7, 25 > id) {
      const ushort place = id.Value();
      if (mNext[place] == kCount && mLast != place) {
        if (mFirst == kCount) {
          mFirst = place;
        }
        if (mLast != kCount) {
          mNext[mLast] = place;
        }
        mLast = place;
      }
    }

  private:
    rstl::array< uint, kCount > mVersions;
    ushort mNext[kCount]; // the free places in a row. kCount: in use, or the last
    ushort mFirst;
    ushort mLast;
  };

  static void Init(ERuntimeEnvironment environment);
  static void CreateSystem(ERuntimeEnvironment environment);
  static void ReInit(ERuntimeEnvironment environment);
  static void ModifySoundEffectsVolume(float factor);
  static void PrepareForShutdown();
  static void ClearAudioEnvironmentEvaluator();
  static void ForceStopAllSoundsForShutdown();
  static bool HasAudioSampler();
  static CAudioSampler& AudioSampler();
  static const CAudioSampler& GetAudioSampler();
  static bool CanShutdown();
  static bool UpdateForShutdown();
  static void StopSounds();
  static void Shutdown();
  static bool IsInit();

  static void UpdateForLoading();
  static void Update(float dt);
  static void PreScriptingUpdate(float dt);
  static void PostScriptingUpdate(float dt);
  static void UpdateVolumeCategories(float dt);
  static void UpdateSoundEffectInstances(float dt);
  static void UpdateEnvironmental();
  static void UpdateVolumeFade(float dt);

  static void UpdateListener(const CTransform4f& xf, const CVector3f& velocity);
  static void UpdateListenerAreaAssetId(const CObjectId& area);
  static const CObjectId& GetListenerAreaAssetId();
  static void SetListenerFrozen(bool frozen);
  static bool HasListenerPosition();
  static const CTransform4f& GetListenerTransform();
  static const CTransform4f& GetFlattenedListenerTransform(); // turned around the vertical axis only
  static const CVector3f& GetListenerVelocity();
  static bool IsListenerChanged();
  static const CVector3f& GetCameraPositionForAcousticBoundsFade();
  static bool CameraPositionForAcousticBoundsFadeChanged();
  static void SetCameraPositionForAcousticBoundsFade(const CVector3f& position);

  static TReverbFieldNodes::iterator FindReverbFieldNode(uint id, const CObjectId& area);
  static void AddReverbFieldNode(uint id, const CObjectId& area, const CVector3f& position,
                                 const NAxal::SReverbI3DL2Properties& properties, const CGuid& guid);
  static void RemoveReverbFieldNode(uint id, const CObjectId& area);
  static void UpdateReverbFieldNodePosition(uint id, const CObjectId& area, const CVector3f& position);
  // False when there are no nodes.
  static bool GetReverbFieldParameters(const CObjectId& area, const CTransform4f& xf,
                                       NAxal::SReverbI3DL2Properties& out);
  static const NAxal::SReverbI3DL2Properties& GetListenerReverbFieldParameters();

  static void RegisterLeafEmitter(NAudioManager::EEmitterCategory category, uint id,
                                  const CObjectId& area, const CTransform4f& xf, float radius);
  static CAudioEmitterData* EmitterData(uint id, const CObjectId& area);
  static const CAudioEmitterData* GetEmitterData(uint id, const CObjectId& area);
  static void UpdateLeafEmitter(uint id, const CObjectId& area, const CTransform4f& xf);
  static void UnregisterLeafEmitter(uint id, const CObjectId& area);

  static void AddAcousticEffect(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                                const NAxal::SAcousticEffectsProperties& properties,
                                const NAxal::SAcousticBounds& bounds, NAxal::EAudioEffectSplineType splineType,
                                const NAxal::SChannelContribution& contribution);
  static void AddAcousticEffectChain(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                                     const rstl::vector< NAxal::SAcousticEffectsProperties >& properties,
                                     const NAxal::SAcousticBounds& bounds,
                                     NAxal::EAudioEffectSplineType splineType,
                                     const NAxal::SChannelContribution& contribution);
  static void RemoveAcousticEffect(uint id);
  static void UpdateEffectReturnLevel(uint id, float level);
  static void UpdateReverbFieldEffect(uint id, uint index, const NAxal::SReverbI3DL2Properties& properties);
  static float ReadSoundLevelMeter(uint id, uint channel);
  static void MuteAcousticEffectChainLink(uint id, uint index, bool muted);
  static void SetAcousticEffectCrossfadeShape(uint id, const NAxal::SAcousticShape& shape);
  static void SetAcousticEffectCrossfadeSpline(uint id, const CMayaSpline& spline);
  static void AddVoiceEffect(uint id, const NAxal::SAcousticBounds& bounds,
                             const NAxal::SVoiceEffectModulation& modulation,
                             const NAxal::SVoiceEffectSettings& settings, NAxal::EAudioEffectSplineType splineType);
  static void UpdateVoiceEffect(uint id, const NAxal::SVoiceEffectSettings& settings, float duration);
  static void RemoveVoiceEffect(uint id);

  static bool AddAudioBusCommand(uint id, const NAxal::SAudioBusCommand& command, const CGuid& guid,
                                 const CObjectId& area);
  static bool RemoveAudioBusCommand(uint id);
  static bool HasAudioBusCommand(uint id);
  static bool SalvageAudioBusCommand(uint id);
  static TBusses GetAllAffectedBusses(const NAxal::SAudioBusCommand& command);

  static void AddAudioBusOverride(uint id, uint priority, float fadeInTime, float fadeOutTime,
                                  NAxal::EAudioBusDriverPolicy policy, const TBusses& busses,
                                  const TBusses& otherBusses, const CGuid& guid, const CObjectId& area);
  static void RemoveAudioBusOverrides(uint id);
  static void UpdateAudioBusOverrideVolume_dB(uint id, uint priority, const TBusses& busses, float value);
  static void UpdateAudioBusOverrideClampedVolume_dB(uint id, uint priority, const TBusses& busses, float value);
  static void UpdateAudioBusOverrideSend_dB(uint id, uint priority, const TBusses& busses, float value);
  static void UpdateAudioBusOverrideDryLevel_dB(uint id, uint priority, const TBusses& busses, float value);
  static void UpdateAudioBusOverridePitch(uint id, uint priority, const TBusses& busses, float value);
  static void UpdateAudioBusOverrideVoiceFilter(uint id, uint priority, const TBusses& busses,
                                                const NAxal::SFilterSettings& filter);
  static void UpdateAudioBusOverrideAuxFilter(uint id, uint priority, const TBusses& busses,
                                              const NAxal::SFilterSettings& filter);
  static void ClearAudioBusOverrideVolume(uint id, uint priority, const TBusses& busses);
  static void ClearAudioBusOverrideClampedVolume(uint id, uint priority, const TBusses& busses);
  static void ClearAudioBusOverrideSend(uint id, uint priority, const TBusses& busses);
  static void ClearAudioBusOverrideDryLevel(uint id, uint priority, const TBusses& busses);
  static void ClearAudioBusOverridePitch(uint id, uint priority, const TBusses& busses);
  static void ClearAudioBusOverrideVoiceFilter(uint id, uint priority, const TBusses& busses);
  static void ClearAudioBusOverrideAuxFilter(uint id, uint priority, const TBusses& busses);

  static CAudioHandle AllocateSoundEffectInstance(uchar busId);
  static bool IsValidHandle(const CAudioHandle& handle);
  static const CAudioSoundEffectInstance* GetAudioSoundEffectInstance(const CAudioHandle& handle);
  static CAudioSoundEffectInstance* AudioSoundEffectInstance(const CAudioHandle& handle);
  static void ReleaseSoundEffectInstance(const CAudioHandle& handle);
  static void ReleaseAudioHandle(const CAudioHandle& handle);
  static CAudioSoundEffectInstance* FindPlayingAudioSoundEffectInstance(const CAudioSoundEffect& sound);
  static CRandom16& AudioRandom();
  static bool WaitingForStoppedAreaSounds(const CObjectId& area);

  static void ForceStopAllSounds(); // but those that always play
  static void StopAllSounds(const CObjectId& area);
  static void StopAllSounds(NAudioManager::EGameState state);
  static void ForceStopAllSounds(NAudioManager::EGameState state);
  static void ForceStopAllSounds(const TBusses& busses, NAudioManager::EReasonForStoppingSounds reason);
  static void SetAllSoundsPaused(NAudioManager::EGameState state, bool paused);
  static void SetMuteAcoustics(bool muted);
  static void SetGameState(NAudioManager::EGameState state, NAudioManager::EExitingLevel exiting);
  static NAudioManager::EGameState GetGameState();
  static void SetMuted(bool muted);
  static int GetPlaybackSet();
  static void IncrementPlaybackSet();

  static bool HasAudioBusHierarchy();
  static const CAudioBusInstance* GetAudioBusById(uchar id);
  static CAudioBusInstance* AudioBusById(uchar id);
  static void RegisterAudioBusHierarchy(const TLockedToken< CAudioBusHierarchy >& hierarchy);
  static void UnregisterAudioBusHierarchy();
  static bool CheckAudioBusHierarchyResourceId(const CObjectId& id);
  static void ApplySoloToBuses(const TBusses& busses, float time);
  static void UnapplySoloToBuses(const TBusses& busses, float time);

  static void SetMasterVolume(float volume);
  static void SetMusicVolume(float volume);
  static float GetSoundEffectsVolume();
  static void SetSoundEffectsVolume(float volume);
  static void SetSpeechVolume(float volume);
  static float GetModifiedSoundEffectsVolume();
  static float GetVolumeCategoryVolume(NAudioManager::EVolumeCategory category);
  static void StopOldestMetaSample(const CAudioMetaSample* sample);
  static void SetDopplerScale(float scale);
  static void SetDistanceFactor(float factor);
  static void SetRolloffScale(float scale); // does nothing
  static float GetVoiceDopplerPitchRatio(const CTransform4f& source, CVector3f velocity, float factor);
  static const CVector2f& Get3DPanBlend();

  static void EvaluateEnvironmentalFactors();
  static void UpdateObstruction();
  static bool IsObstructionDisabled();
  static void IncrementDisableOcclusion();
  static void DecrementDisableOcclusion();
  static bool IsOcclusionDisabled();
  static void IncrementDisableObstruction();
  static void DecrementDisableObstruction();
  static void RegisterAudioEnvironmentEvaluator(rstl::ncrc_ptr< IAudioEnvironmentEvaluator >& evaluator);
  static uint AddOcclusionVolume(const COBBox& box, float amount); // 0 when there is no room, here and below
  static void UpdateOcclusionVolume(uint id, const COBBox& box, float amount);
  static void RemoveOcclusionVolume(uint id);
  static uint AddObstructionVolume(NAudioManager::EAudioObstructionType type, const COBBox& box);
  static void RemoveObstructionVolume(uint id);
  static void UpdateObstructionVolume(uint id, const COBBox& box);

  // tellStarted: what lingers already is told at once.
  static rstl::single_ptr< ISlot > AddAudioEffectEventListener(
      const TFunctorR< void, const CAudioSoundEffectEvent&, ESoundEventEvent >& callback, bool tellStarted);
  static rstl::pair< int, CAudioSoundEffectEvent >* FindStartedSoundEffect(const CAudioSoundEffectEvent& event);
  static bool HasStartedSoundEffectEvent(const CAudioSoundEffectEvent& event);
  static void EmitSoundEffectEvent(const CAudioSoundEffectEvent& event, ESoundEventEvent what,
                                   const CAudioSoundEffectInstance& instance);
  static rstl::single_ptr< ISlot > AddPreScriptingUpdateCallback(const TFunctorR< void, float >& callback);
  static rstl::single_ptr< ISlot > AddPostScriptingUpdateCallback(const TFunctorR< void, float >& callback);
  static rstl::single_ptr< ISlot > AddShutdownCallback(const TFunctorR< void >& callback);

  static void PauseForControllerAlert(bool pause);
  static bool PauseForMenuOrTools();
  static void UnpauseForMenuOrTools();
  static void ResetForMenuOrTools();
  static rstl::single_ptr< ISlot > ConnectMusicChannelPlayed(int channel, TFunctorR< void, CAxalHandle& > callback);
  static void SetHardwareMode(NHardwareContext::EMode mode);
  static CAxalHandle GetRetronomeMusicChannel(int channel);
  static void RefreshControllerMute(int controller);
  static int GetAcousticEffectsPauseCounter();
  static int GetOutputDevice(); // 0 to 3

  static void AddToSubtitleMap(CGuid sample, rstl::string text, CObjectId table);
  static void RemoveSubtitlesFromMap(CObjectId table);
  static void TryRequestSubtitle(CGuid sound, float duration);
  static bool ConsumeRequestedSubtitle(SSubtitleData& out);

  static CAxalSystem* mpAxalSystem;
  static CSoundLevelListener mSoundLevelListener;
  static CAudioOutputDeviceManager mOutputDeviceManager;
  static rstl::reserved_vector< SOcclusionVolume, 32 > mOcclusionVolumes;     // in the order of their handles
  static rstl::reserved_vector< SObstructionVolume, 32 > mObstructionVolumes; // these too

private:
  typedef rstl::vector< rstl::pair< int, CAudioSoundEffectEvent >, TAllocator > TStartedEvents;

  static inline void ApplySoundEffectsVolume();
  static inline TStartedEvents::iterator FindStarted(const CAudioSoundEffectEvent& event);

  static float mOcclusionApplyTime;
  static float mObstructionApplyTime;
  static float mSfxVolumeModifier;
  static float mSfxVolumeFade;
  static float mMutedDestVolume;
  static float mMutedCurrentVolume;
  static rstl::single_ptr< CAudioBusHierarchyInstance > mpAudioBusHierarchyInstance;
  static rstl::reserved_vector< CAudioSoundEffectInstance, 127 > mSoundEffectInstanceVector;
  static CInstanceIds mSoundEffectIdManager;
  static rstl::key_value_vector< CGuid, SSubtitleData > mAudioToSubtitleMap;
  static CReaderWriterLock mAudioToSubtitleMapLock;
  static SSubtitleData mRequestedSubtitle;
  static CRandom16 mAudioRandom;
  static NAudioManager::EGameState mGameState;
  static NAudioManager::EGameState mStateBeforeControllerAlert;
  static uint mObstructionVolumeHandle; // the last one
  static uint mOcclusionVolumeHandle;
  static float mUpdateMutedVolumeDelay;
  static int mInHomeButtonMenuRefCount; // a name from the Wii
  static bool mPausedForControllerAlert;
  static int mPlaybackSet;
  static int mDisableObstruction;
  static int mDisableOcclusion;
  static rstl::ncrc_ptr< IAudioEnvironmentEvaluator > mAudioEnvironmentEvaluator;
  static TSignalR< void, const CAudioSoundEffectEvent&, ESoundEventEvent > mSoundEffectEventSignal;
  static TStartedEvents mStartedSoundEffectEvents; // how many linger of each
  static TSignalR< void, float > mPreScriptingUpdateSignal;
  static TSignalR< void, float > mPostScriptingUpdateSignal;
  static TSignalR< void > mShutdownSignal;
  static TReverbFieldNodes sReverbFieldNodes;
  static rstl::optional_object< CAudioSampler > mAudioSampler;
};
CHECK_SIZEOF(CAudioManager::SSubtitleData, 0x30);
CHECK_SIZEOF(CAudioManager::SReverbFieldNode, 0x2e0);
CHECK_SIZEOF(CAudioManager::CInstanceIds, 0x2f8);
