#include "Kyoto/Audio/CAudioManager.hpp"

#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Audio/CAudioBusHierarchyInstance.hpp"
#include "Kyoto/Audio/CAudioEmitterData.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioMIDISequencer.hpp"
#include "Kyoto/Audio/CAudioMetaSampleInstance.hpp"
#include "Kyoto/Audio/CAudioOutputDeviceManager.hpp"
#include "Kyoto/Audio/CAudioSampler.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/CAudioSoundEffectInstance.hpp"
#include "Kyoto/Audio/CAxalHandle.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CSoundLevelListener.hpp"
#include "Kyoto/Audio/IAudioEnvironmentEvaluator.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"
#include "rstl/reserve_by_doubling.hpp"

extern "C" double atan2(double y, double x);

// The names of what only this file has are guesses.
namespace {
const int kNumVolumes = 3; // sound effects, music, speech
const int kNumVolumeCategories = 6;
const float kVolumeFadeTime = 0.25f;
const float kSpeedOfSound = 340.f;
const int kMaxObstructionTests = 16; // in one frame

struct SVolumeCategory {
  inline void SetVolume(float volume) {
    if (mVolume != volume) {
      mChanged = true;
      mVolume = volume;
    }
  }
  inline void SetMute(float mute) {
    if (mMute != mute) {
      mMute = mute;
      mChanged = true;
    }
  }

  float mVolume;
  float mMute; // a factor: 0 when muted
  bool mChanged;
};

struct SEmitterKey {
  inline SEmitterKey(uint id, const CObjectId& area) : mId(id), mArea(area.GetHashValue()) {}
  inline bool operator==(const SEmitterKey& other) const { return mId == other.mId && mArea == other.mArea; }

  uint mId;
  uint mArea;
};

struct SPlayingSound {
  inline SPlayingSound(CAudioSoundEffectInstance* sound, CAudioEmitterData* emitter)
  : mSound(sound), mEmitter(emitter) {}

  CAudioSoundEffectInstance* mSound;
  CAudioEmitterData* mEmitter;
};

struct SCompareHandles {
  template < typename T >
  inline bool operator()(const T& volume, uint handle) const {
    return volume.mHandle < handle;
  }
  template < typename T >
  inline bool operator()(uint handle, const T& volume) const {
    return handle < volume.mHandle;
  }
};

class CScopedReaderLock {
public:
  inline explicit CScopedReaderLock(CReaderWriterLock& lock) : mLock(lock) { mLock.AcquireReaderLock(); }
  inline ~CScopedReaderLock() { mLock.ReleaseReaderLock(); }

private:
  CReaderWriterLock& mLock;
};
} // namespace

static float sWantedMusicVolume = 1.f;
static float sWantedSoundEffectsVolume = 1.f;
static float sWantedSpeechVolume = 1.f;
static float sMusicVolume = 1.f;
static float sSoundEffectsVolume = 1.f;
static float sSpeechVolume = 1.f;
static float sDopplerScale = 1.f;
static float sSpeedOfSound = kSpeedOfSound;
static SVolumeCategory sVolumeCategories[kNumVolumeCategories] = {
    {1.f, 1.f, false}, {1.f, 1.f, false}, {1.f, 1.f, false},
    {1.f, 1.f, false}, {1.f, 1.f, false}, {1.f, 1.f, false},
};
static const CVector2f sk3DPanBlend(0.5f, 4.f);

static uint sNextSoundToObstruct;
static bool sListenerChanged;
static bool sListenerFrozen;
static bool sReverbKnown;
static bool sHasListenerPosition;
static bool sCameraPositionChanged;
static int sInitCount;
static CVector3f sListenerVelocity;
static CVector3f sCameraPosition;
static CObjectId sListenerArea;
static rstl::vector< float > sReverbWeights;
static rstl::key_value_vector< SEmitterKey, CAudioEmitterData > sEmitters;
static CTransform4f sListener = CTransform4f::skIdentity;
static CTransform4f sFlattenedListener = CTransform4f::skIdentity;
static NAxal::SReverbI3DL2Properties sListenerReverb;

float CAudioManager::mOcclusionApplyTime = 0.8f;
float CAudioManager::mObstructionApplyTime = 0.2f;
float CAudioManager::mSfxVolumeModifier = 1.f;
float CAudioManager::mSfxVolumeFade = 1.f;
float CAudioManager::mMutedDestVolume = 1.f;
float CAudioManager::mMutedCurrentVolume = 1.f;
CAxalSystem* CAudioManager::mpAxalSystem;
rstl::single_ptr< CAudioBusHierarchyInstance > CAudioManager::mpAudioBusHierarchyInstance;
rstl::reserved_vector< CAudioSoundEffectInstance, 127 > CAudioManager::mSoundEffectInstanceVector;
CAudioManager::CInstanceIds CAudioManager::mSoundEffectIdManager;
rstl::key_value_vector< CGuid, CAudioManager::SSubtitleData > CAudioManager::mAudioToSubtitleMap;
CReaderWriterLock CAudioManager::mAudioToSubtitleMapLock;
CAudioManager::SSubtitleData CAudioManager::mRequestedSubtitle;
CSoundLevelListener CAudioManager::mSoundLevelListener;
CRandom16 CAudioManager::mAudioRandom(55);
NAudioManager::EGameState CAudioManager::mGameState;
NAudioManager::EGameState CAudioManager::mStateBeforeControllerAlert;
CAudioOutputDeviceManager CAudioManager::mOutputDeviceManager;
rstl::reserved_vector< NAudioManager::SObstructionVolume, 32 > CAudioManager::mObstructionVolumes;
uint CAudioManager::mObstructionVolumeHandle;
rstl::reserved_vector< NAudioManager::SOcclusionVolume, 32 > CAudioManager::mOcclusionVolumes;
uint CAudioManager::mOcclusionVolumeHandle;
float CAudioManager::mUpdateMutedVolumeDelay;
int CAudioManager::mInHomeButtonMenuRefCount;
bool CAudioManager::mPausedForControllerAlert;
int CAudioManager::mPlaybackSet;
int CAudioManager::mDisableObstruction;
int CAudioManager::mDisableOcclusion;
rstl::ncrc_ptr< IAudioEnvironmentEvaluator > CAudioManager::mAudioEnvironmentEvaluator;
TSignalR< void, const CAudioSoundEffectEvent&, CAudioManager::ESoundEventEvent > CAudioManager::mSoundEffectEventSignal;
CAudioManager::TStartedEvents CAudioManager::mStartedSoundEffectEvents;
TSignalR< void, float > CAudioManager::mPreScriptingUpdateSignal;
TSignalR< void, float > CAudioManager::mPostScriptingUpdateSignal;
TSignalR< void > CAudioManager::mShutdownSignal;
CAudioManager::TReverbFieldNodes CAudioManager::sReverbFieldNodes;
rstl::optional_object< CAudioSampler > CAudioManager::mAudioSampler;

inline void CAudioManager::ApplySoundEffectsVolume() {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.UseGlobalEffects()) {
      sound.mEffectsVolume = mSfxVolumeModifier * mSfxVolumeFade;
    }
  }
}

static inline void ClearVolumeChanges() {
  for (SVolumeCategory& category : sVolumeCategories) {
    category.mChanged = false;
  }
}

// Not the music's.
static inline void MuteVolumeCategories(float factor) {
  for (int i = 0; i < 3; ++i) {
    if (i != NAudioManager::kVC_Unknown1) {
      sVolumeCategories[i].SetMute(factor);
    }
  }
}

void CAudioManager::Init(ERuntimeEnvironment environment) {
  if (sInitCount++ == 0) {
    CAxalSystem::InitMemory();
    sEmitters.reserve(1024);
    CreateSystem(environment);
    CAudioMIDISequencer::Initialize();
  }
}

void CAudioManager::CreateSystem(ERuntimeEnvironment environment) {
  mpAudioBusHierarchyInstance = rstl::single_ptr< CAudioBusHierarchyInstance >(NEW CAudioBusHierarchyInstance());
  mpAxalSystem = NEW CAxalSystem();
  sWantedMusicVolume = sMusicVolume = 1.f;
  sWantedSoundEffectsVolume = sSoundEffectsVolume = 1.f;
  sWantedSpeechVolume = sSpeechVolume = 1.f;
  if (environment == kRE_Game) {
    mpAxalSystem->Init();
  } else {
    mpAxalSystem->InitTools();
  }
  mOutputDeviceManager.Startup();
  mOutputDeviceManager.SetOutputDeviceImmediate(NAxal::EOutputDevice(mpAxalSystem->GetCurrentOutputDevice()));
  SetDopplerScale(1.f);
  SetDistanceFactor(1.f);
  sListenerChanged = true;
  for (int i = 0; i < mSoundEffectInstanceVector.capacity(); ++i) {
    mSoundEffectInstanceVector.emplace_back();
  }
  mInHomeButtonMenuRefCount = 0;
}

void CAudioManager::ReInit(ERuntimeEnvironment) { ModifySoundEffectsVolume(1.f); }

void CAudioManager::ModifySoundEffectsVolume(float factor) {
  mSfxVolumeModifier = factor;
  ApplySoundEffectsVolume();
}

void CAudioManager::PrepareForShutdown() {
  mShutdownSignal.Send();
  ClearAudioEnvironmentEvaluator();
  ForceStopAllSoundsForShutdown();
  if (mAudioSampler.valid()) {
    mAudioSampler->Release();
  }
  mOutputDeviceManager.PrepareForShutdown();
  mpAxalSystem->ShutdownAllAcousticEffects();
}

void CAudioManager::ClearAudioEnvironmentEvaluator() {
  mAudioEnvironmentEvaluator = rstl::ncrc_ptr< IAudioEnvironmentEvaluator >();
}

void CAudioManager::ForceStopAllSoundsForShutdown() {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated()) {
      sound.ForceAllStopNoFadeout();
    }
  }
  Update(0.f);
}

bool CAudioManager::HasAudioSampler() { return mAudioSampler.valid(); }

CAudioSampler& CAudioManager::AudioSampler() {
  if (!mAudioSampler.valid()) {
    mAudioSampler.assign(CAudioSampler());
  }
  return *mAudioSampler;
}

const CAudioSampler& CAudioManager::GetAudioSampler() { return AudioSampler(); }

bool CAudioManager::CanShutdown() {
  if (mAudioSampler.valid() && !mAudioSampler->IsDestroyable()) {
    return false;
  }
  return !mpAxalSystem->AreAnyVoicesAlive() && mpAxalSystem->AreAllAcousticEffectsShutDown() &&
         mOutputDeviceManager.CanShutDown();
}

bool CAudioManager::UpdateForShutdown() {
  mOutputDeviceManager.Update(1.f);
  if (mpAxalSystem == nullptr) {
    return false;
  }
  mpAxalSystem->UpdateForShutdown();
  return mpAxalSystem->AreAllAcousticEffectsShutDown();
}

void CAudioManager::StopSounds() {
  if (mpAxalSystem != nullptr) {
    mShutdownSignal.Send();
    ForceStopAllSoundsForShutdown();
  }
}

void CAudioManager::Shutdown() {
  if (--sInitCount != 0) {
    return;
  }
  CAudioMIDISequencer::Shutdown();
  ForceStopAllSounds();
  mpAudioBusHierarchyInstance->ClearChangedAudioBusses();
  const float kLongTime = 10.f; // all fades end
  mpAxalSystem->ClearFinishedVoices();
  mpAxalSystem->BeginUpdate(kLongTime);
  mpAxalSystem->UpdateAcousticEffects(kLongTime, sListener);
  mpAxalSystem->UpdateCoreProc();
  mpAxalSystem->UpdateVirtualVoices(kLongTime);
  mpAxalSystem->UpdateSystemVoices(kLongTime);
  mpAxalSystem->EndUpdate();
  mpAxalSystem->ClearFinishedVoices();
  ClearVolumeChanges();
  mAudioSampler.clear();
  sReverbFieldNodes = TReverbFieldNodes();
  mSoundEffectEventSignal.Clear();
  mPreScriptingUpdateSignal.Clear();
  mPostScriptingUpdateSignal.Clear();
  mShutdownSignal.Clear();
  mStartedSoundEffectEvents = TStartedEvents();
  mSoundEffectInstanceVector.clear();
  mObstructionVolumes.clear();
  mOcclusionVolumes.clear();
  sReverbWeights = rstl::vector< float >();
  sEmitters = rstl::key_value_vector< SEmitterKey, CAudioEmitterData >();
  mOutputDeviceManager.Shutdown();
  delete mpAxalSystem;
  mpAxalSystem = nullptr;
  mpAudioBusHierarchyInstance.reset();
  mRequestedSubtitle = SSubtitleData();
  mAudioToSubtitleMap = rstl::key_value_vector< CGuid, SSubtitleData >();
}

void CAudioManager::ForceStopAllSounds() {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.mGameState != NAudioManager::kGS_Always) {
      sound.StopNoFadeOut();
    }
  }
}

const CTransform4f& CAudioManager::GetListenerTransform() { return sListener; }

bool CAudioManager::IsInit() { return sInitCount > 0; }

int CAudioManager::GetOutputDevice() { return mOutputDeviceManager.GetOutputDevice(); }

void CAudioManager::UpdateForLoading() {
  if (mpAxalSystem != nullptr) {
    mpAxalSystem->UpdateAudioRenderer();
  }
}

void CAudioManager::Update(float dt) {
  PreScriptingUpdate(dt);
  PostScriptingUpdate(dt);
}

void CAudioManager::PreScriptingUpdate(float dt) {
  if (!IsInit()) {
    return;
  }
  if (mpAxalSystem->CheckOutputDeviceChanged()) {
    mOutputDeviceManager.SetOutputDeviceGradual(NAxal::EOutputDevice(mpAxalSystem->GetCurrentOutputDevice()));
  }
  mOutputDeviceManager.Update(dt);
  mpAxalSystem->ClearFinishedVoices();
  mpAxalSystem->UpdateForRetronome();
  CAudioMIDISequencer::UpdateGameThread(dt);
  mPreScriptingUpdateSignal.Send(dt);
}

void CAudioManager::PostScriptingUpdate(float dt) {
  if (!IsInit()) {
    return;
  }
  if (mInHomeButtonMenuRefCount != 0) {
    dt = 0.f;
  }
  mPostScriptingUpdateSignal.Send(dt);
  mpAudioBusHierarchyInstance->Update(dt, *mpAxalSystem);
  if (mInHomeButtonMenuRefCount == 0) {
    UpdateVolumeCategories(dt);
    UpdateEnvironmental();
    UpdateVolumeFade(dt);
  }
  if (mAudioSampler.valid()) {
    mAudioSampler->Update(dt);
  }
  const float elapsed = mpAxalSystem->BeginUpdate(dt);
  mpAxalSystem->UpdateVoiceEffects(elapsed, sCameraPositionChanged);
  mpAxalSystem->UpdateAcousticEffects(elapsed, sListener);
  mpAxalSystem->UpdateCoreProc();
  mpAxalSystem->UpdateVirtualVoices(elapsed);
  UpdateSoundEffectInstances(dt);
  mpAxalSystem->UpdateSystemVoices(elapsed);
  mpAxalSystem->UpdateWorldToMasterMix(sFlattenedListener);
  mpAxalSystem->EndUpdate();
  mpAudioBusHierarchyInstance->ClearChangedAudioBusses();
  ClearVolumeChanges();
}

static inline void StepVolume(float& volume, float wanted, float dt, SVolumeCategory& first, SVolumeCategory& second) {
  if (volume != wanted) {
    const float step = dt * FastReciprocalF(kVolumeFadeTime);
    const float down = volume - step;
    const float up = volume + step;
    volume = volume < wanted ? rstl::min_val(wanted, up) : rstl::max_val(wanted, down);
    first.SetVolume(volume);
    second.SetVolume(volume);
  }
}

void CAudioManager::UpdateVolumeCategories(float dt) {
  StepVolume(sMusicVolume, sWantedMusicVolume, dt, sVolumeCategories[1], sVolumeCategories[4]);
  StepVolume(sSoundEffectsVolume, sWantedSoundEffectsVolume, dt, sVolumeCategories[0], sVolumeCategories[3]);
  StepVolume(sSpeechVolume, sWantedSpeechVolume, dt, sVolumeCategories[2], sVolumeCategories[5]);
}

float CAudioManager::GetVolumeCategoryVolume(NAudioManager::EVolumeCategory category) {
  if (category == NAudioManager::EVolumeCategory(-1)) {
    return 1.f;
  }
  return sVolumeCategories[category].mVolume * sVolumeCategories[category].mMute;
}

void CAudioManager::UpdateSoundEffectInstances(float dt) {
  mSoundLevelListener.ResetLevels();
  mpAxalSystem->UpdateVoiceEffectUsages(dt, mpAudioBusHierarchyInstance->Commands(), sCameraPosition);
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated()) {
      sound.ApplyEnvironmentalFactors(mOcclusionApplyTime, mObstructionApplyTime, dt);
      sound.Update(*mpAxalSystem, mpAudioBusHierarchyInstance.get(), dt);
    }
  }
}

const CVector3f& CAudioManager::GetCameraPositionForAcousticBoundsFade() { return sCameraPosition; }

void CAudioManager::UpdateEnvironmental() {
  if (mAudioEnvironmentEvaluator.get() != nullptr) {
    EvaluateEnvironmentalFactors();
  } else {
    UpdateObstruction();
  }
}

void CAudioManager::UpdateVolumeFade(float dt) {
  if (mSfxVolumeFade < 1.f) {
    mSfxVolumeFade += dt * 10.f;
    if (mSfxVolumeFade > 1.f) {
      mSfxVolumeFade = 1.f;
    }
    ApplySoundEffectsVolume();
  }
  mUpdateMutedVolumeDelay -= dt;
  if (mUpdateMutedVolumeDelay <= 0.f) {
    mUpdateMutedVolumeDelay = 0.f;
  }
  if (mMutedCurrentVolume == mMutedDestVolume) {
    return;
  }
  if (mMutedCurrentVolume < mMutedDestVolume) {
    mMutedCurrentVolume += dt * 2.f;
    if (!(mMutedCurrentVolume < mMutedDestVolume)) {
      mMutedCurrentVolume = mMutedDestVolume;
    }
  } else if (!(mUpdateMutedVolumeDelay > 0.f)) {
    mMutedCurrentVolume -= dt * 2.f;
    if (!(mMutedCurrentVolume > mMutedDestVolume)) {
      mMutedCurrentVolume = mMutedDestVolume;
    }
  }
  MuteVolumeCategories(mMutedCurrentVolume);
}

bool CAudioManager::CameraPositionForAcousticBoundsFadeChanged() { return sCameraPositionChanged; }

void CAudioManager::UpdateListener(const CTransform4f& xf, const CVector3f& velocity) {
  if (sListenerFrozen) {
    return;
  }
  sReverbKnown = false;
  CTransform4f listener = xf;
  listener.ExtractAndRemoveAxisScale();
  if (!(sListener == listener)) {
    sListener = listener;
    sHasListenerPosition = true;
    sListenerChanged = true;
    const float yaw = float(atan2(sListener.Get(0, 2), sListener.Get(2, 2)));
    sFlattenedListener = CEulerAngles::ToTransform4f(
        CEulerAngles::FromPitchRollYaw(CRelAngle::FromRadians(0.f), CRelAngle::FromRadians(0.f),
                                       CRelAngle::FromRadians(yaw), CEulerAngles::kRO_PitchYawRoll),
        listener.GetColumn(3));
  }
  if (!(sListenerVelocity == velocity)) {
    sListenerVelocity = velocity;
    sListenerChanged = true;
  }
}

void CAudioManager::UpdateListenerAreaAssetId(const CObjectId& area) {
  if (!sListenerFrozen) {
    sListenerArea = area;
    sReverbKnown = false;
  }
}

const CObjectId& CAudioManager::GetListenerAreaAssetId() { return sListenerArea; }

void CAudioManager::SetListenerFrozen(bool frozen) { sListenerFrozen = frozen; }

bool CAudioManager::HasListenerPosition() { return sHasListenerPosition; }

const CTransform4f& CAudioManager::GetFlattenedListenerTransform() { return sFlattenedListener; }

const CVector3f& CAudioManager::GetListenerVelocity() { return sListenerVelocity; }

bool CAudioManager::IsListenerChanged() { return sListenerChanged; }

CAudioManager::TReverbFieldNodes::iterator CAudioManager::FindReverbFieldNode(uint id, const CObjectId& area) {
  TReverbFieldNodes::iterator it = sReverbFieldNodes.begin();
  for (; it != sReverbFieldNodes.end(); ++it) {
    if (it->Is(id, area)) {
      break;
    }
  }
  return it;
}

void CAudioManager::AddReverbFieldNode(uint id, const CObjectId& area, const CVector3f& position,
                                       const NAxal::SReverbI3DL2Properties& properties, const CGuid&) {
  if (FindReverbFieldNode(id, area) == sReverbFieldNodes.end()) {
    rstl::reserve_by_doubling(sReverbFieldNodes, uint(sReverbFieldNodes.size() + 1), 1);
    sReverbFieldNodes.emplace_back(id, area, position, properties);
    sReverbKnown = false;
  }
}

void CAudioManager::RemoveReverbFieldNode(uint id, const CObjectId& area) {
  const TReverbFieldNodes::iterator it = FindReverbFieldNode(id, area);
  if (it != sReverbFieldNodes.end()) {
    sReverbFieldNodes.erase(it);
    sReverbKnown = false;
  }
}

void CAudioManager::UpdateReverbFieldNodePosition(uint id, const CObjectId& area, const CVector3f& position) {
  const TReverbFieldNodes::iterator it = FindReverbFieldNode(id, area);
  if (it != sReverbFieldNodes.end()) {
    it->mPosition = position;
    sReverbKnown = false;
  }
}

// Each node counts by the inverse square of its distance; one nearer than a meter counts alone.
static inline void WeighReverbNodes(const CAudioManager::SReverbFieldNode* nodes, int count, const CVector3f& position) {
  sReverbWeights.clear();
  sReverbWeights.resize(count, 0.f);
  if (count == 1) {
    sReverbWeights[0] = 1.f;
    return;
  }
  int at = -1;
  for (int i = 0; i < count && at == -1; ++i) {
    const float distance = (position - nodes[i].mPosition).Magnitude();
    sReverbWeights[i] = distance;
    if (__builtin_fabsf(distance) < 1.f) {
      at = i;
    }
  }
  if (at != -1) {
    for (int i = 0; i < at; ++i) {
      sReverbWeights[i] = 0.f;
    }
    sReverbWeights[at] = 1.f;
    return;
  }
  float sum = 0.f;
  for (float& weight : sReverbWeights) {
    weight = FastReciprocalF(weight * weight);
    sum += weight;
  }
  if (sum > 0.f) {
    const float scale = FastReciprocalF(sum);
    for (float& weight : sReverbWeights) {
      weight *= scale;
    }
  }
}

bool CAudioManager::GetReverbFieldParameters(const CObjectId&, const CTransform4f& xf,
                                             NAxal::SReverbI3DL2Properties& out) {
  const int count = sReverbFieldNodes.size();
  if (count == 0) {
    return false;
  }
  WeighReverbNodes(sReverbFieldNodes.data(), count, xf.GetColumn(3));
  NAxal::SReverbI3DL2Properties sum;
  __builtin_memset(static_cast< void* >(&sum), 0, sizeof(sum));
  for (int i = 0; i < count; ++i) {
    const float weight = sReverbWeights[i];
    if (weight > 0.001f) {
      const NAxal::SReverbI3DL2Properties& node = sReverbFieldNodes[i].mProperties;
      sum.mRoom += weight * node.mRoom;
      sum.mRoomHF += weight * node.mRoomHF;
      sum.mDecayTime += weight * node.mDecayTime;
      sum.mDecayHFRatio += weight * node.mDecayHFRatio;
      sum.mReflections += weight * node.mReflections;
      sum.mReflectionsDelay += weight * node.mReflectionsDelay;
      sum.mReverb += weight * node.mReverb;
      sum.mReverbDelay += weight * node.mReverbDelay;
      sum.mDiffusion += weight * node.mDiffusion;
      sum.mDensity += weight * node.mDensity;
      sum.mHFReference += weight * node.mHFReference;
    }
  }
  sum.ClampValues();
  out = sum;
  return true;
}

const NAxal::SReverbI3DL2Properties& CAudioManager::GetListenerReverbFieldParameters() {
  if (!sReverbKnown) {
    if (!sHasListenerPosition || !GetReverbFieldParameters(sListenerArea, sListener, sListenerReverb)) {
      sListenerReverb = NAxal::SReverbI3DL2Properties();
    }
    sReverbKnown = true;
  }
  return sListenerReverb;
}

void CAudioManager::RegisterLeafEmitter(NAudioManager::EEmitterCategory category, uint id, const CObjectId& area,
                                        const CTransform4f& xf, float radius) {
  if (id == uint(-1)) {
    return;
  }
  if (CAudioEmitterData* emitter = EmitterData(id, area)) {
    ++emitter->mRefCount;
    return;
  }
  SEmitterKey key(id, area);
  if (ulong(sEmitters.capacity()) < ulong(sEmitters.size()) + 1) {
    sEmitters.reserve(ulong(sEmitters.capacity()) + 32);
  }
  sEmitters.insert_unsorted(rstl::move(key), CAudioEmitterData(id, area, xf.GetColumn(3), radius, category));
}

CAudioEmitterData* CAudioManager::EmitterData(uint id, const CObjectId& area) {
  if (id != uint(-1)) {
    const SEmitterKey key(id, area);
    for (ulong i = 0, count = ulong(sEmitters.size()); i < count; ++i) {
      if (sEmitters.keys()[i] == key) {
        return sEmitters.values().data() + i;
      }
    }
  }
  return nullptr;
}

void CAudioManager::UpdateLeafEmitter(uint id, const CObjectId& area, const CTransform4f& xf) {
  if (CAudioEmitterData* emitter = EmitterData(id, area)) {
    emitter->mPosition = xf.GetColumn(3);
  }
}

void CAudioManager::UnregisterLeafEmitter(uint id, const CObjectId& area) {
  const SEmitterKey key(id, area);
  for (int i = sEmitters.size() - 1; i >= 0; --i) {
    if (!(sEmitters.keys()[i] == key)) {
      continue;
    }
    CAudioEmitterData& emitter = sEmitters.values()[i];
    if (emitter.mRefCount > 0) {
      --emitter.mRefCount;
    }
    if (emitter.mRefCount == 0) {
      if (i != sEmitters.keys().size()) {
        sEmitters.keys()[i] = sEmitters.keys().back();
        sEmitters.keys().pop_back();
      }
      if (i != sEmitters.values().size()) {
        sEmitters.values()[i] = rstl::move(sEmitters.values().back());
        sEmitters.values().pop_back();
      }
      return;
    }
  }
}

const CAudioEmitterData* CAudioManager::GetEmitterData(uint id, const CObjectId& area) { return EmitterData(id, area); }

void CAudioManager::AddAcousticEffect(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                                      const NAxal::SAcousticEffectsProperties& properties,
                                      const NAxal::SAcousticBounds& bounds, NAxal::EAudioEffectSplineType splineType,
                                      const NAxal::SChannelContribution& contribution) {
  mpAxalSystem->AddAcousticEffect(id, processor, returnLevel, properties, bounds, splineType, contribution);
}

void CAudioManager::AddAcousticEffectChain(uint id, NAxal::EEffectProcessor processor, float returnLevel,
                                           const rstl::vector< NAxal::SAcousticEffectsProperties >& properties,
                                           const NAxal::SAcousticBounds& bounds,
                                           NAxal::EAudioEffectSplineType splineType,
                                           const NAxal::SChannelContribution& contribution) {
  mpAxalSystem->AddAcousticEffectChain(id, processor, returnLevel, properties, bounds, splineType, contribution);
}

void CAudioManager::RemoveAcousticEffect(uint id) { mpAxalSystem->RemoveAcousticEffect(id); }

void CAudioManager::UpdateEffectReturnLevel(uint id, float level) { mpAxalSystem->UpdateEffectReturnLevel(id, level); }

void CAudioManager::UpdateReverbFieldEffect(uint id, uint index, const NAxal::SReverbI3DL2Properties& properties) {
  mpAxalSystem->UpdateAcousticReverb(id, index, properties);
}

float CAudioManager::ReadSoundLevelMeter(uint id, uint channel) { return mpAxalSystem->ReadSoundLevelMeter(id, channel); }

void CAudioManager::MuteAcousticEffectChainLink(uint id, uint index, bool muted) {
  mpAxalSystem->MuteAcousticEffectChainLink(id, index, muted);
}

void CAudioManager::SetAcousticEffectCrossfadeShape(uint id, const NAxal::SAcousticShape& shape) {
  mpAxalSystem->SetAcousticEffectCrossfadeShape(id, shape);
}

void CAudioManager::SetAcousticEffectCrossfadeSpline(uint id, const CMayaSpline& spline) {
  mpAxalSystem->SetAcousticEffectCrossfadeSpline(id, spline);
}

void CAudioManager::AddVoiceEffect(uint id, const NAxal::SAcousticBounds& bounds,
                                   const NAxal::SVoiceEffectModulation& modulation,
                                   const NAxal::SVoiceEffectSettings& settings,
                                   NAxal::EAudioEffectSplineType splineType) {
  mpAxalSystem->AddVoiceEffect(id, bounds, modulation, settings, splineType);
}

void CAudioManager::UpdateVoiceEffect(uint id, const NAxal::SVoiceEffectSettings& settings, float duration) {
  mpAxalSystem->UpdateVoiceEffect(id, settings, duration);
}

void CAudioManager::RemoveVoiceEffect(uint id) { mpAxalSystem->RemoveVoiceEffect(id); }

void CAudioManager::SetCameraPositionForAcousticBoundsFade(const CVector3f& position) {
  sCameraPositionChanged = !(sCameraPosition == position);
  sCameraPosition = position;
}

bool CAudioManager::AddAudioBusCommand(uint id, const NAxal::SAudioBusCommand& command, const CGuid& guid,
                                       const CObjectId& area) {
  return mpAudioBusHierarchyInstance->Commands().AddCommand(
      id, mpAudioBusHierarchyInstance->GetAllAffectedBusses(command), command, guid, area);
}

bool CAudioManager::RemoveAudioBusCommand(uint id) { return mpAudioBusHierarchyInstance->Commands().RemoveCommand(id); }

bool CAudioManager::HasAudioBusCommand(uint id) {
  return mpAudioBusHierarchyInstance->Commands().GetCommandForId(id) != nullptr;
}

bool CAudioManager::SalvageAudioBusCommand(uint id) { return mpAudioBusHierarchyInstance->Commands().SalvageCommand(id); }

CAudioManager::TBusses CAudioManager::GetAllAffectedBusses(const NAxal::SAudioBusCommand& command) {
  return mpAudioBusHierarchyInstance->GetAllAffectedBusses(command);
}

void CAudioManager::AddAudioBusOverride(uint id, uint priority, float fadeInTime, float fadeOutTime,
                                        NAxal::EAudioBusDriverPolicy policy, const TBusses& busses, const TBusses&,
                                        const CGuid&, const CObjectId&) {
  mpAudioBusHierarchyInstance->Overrides().AddOverride(
      CAxalAudioBusOverrides::CAudioBusOverride(id, priority, fadeInTime, fadeOutTime, policy, busses));
}

void CAudioManager::RemoveAudioBusOverrides(uint id) { mpAudioBusHierarchyInstance->Overrides().RemoveOverride(id); }

void CAudioManager::UpdateAudioBusOverrideVolume_dB(uint id, uint priority, const TBusses& busses, float value) {
  mpAudioBusHierarchyInstance->Overrides().UpdateOverrideVolume_dB(id, priority, busses, value);
}

void CAudioManager::UpdateAudioBusOverrideClampedVolume_dB(uint id, uint priority, const TBusses& busses, float value) {
  mpAudioBusHierarchyInstance->Overrides().UpdateOverrideClampedVolume_dB(id, priority, busses, value);
}

void CAudioManager::UpdateAudioBusOverrideSend_dB(uint id, uint priority, const TBusses& busses, float value) {
  mpAudioBusHierarchyInstance->Overrides().UpdateOverrideSend_dB(id, priority, busses, value);
}

void CAudioManager::UpdateAudioBusOverrideDryLevel_dB(uint id, uint priority, const TBusses& busses, float value) {
  mpAudioBusHierarchyInstance->Overrides().UpdateOverrideDryLevel_dB(id, priority, busses, value);
}

void CAudioManager::UpdateAudioBusOverridePitch(uint id, uint priority, const TBusses& busses, float value) {
  mpAudioBusHierarchyInstance->Overrides().UpdateOverridePitch(id, priority, busses, value);
}

void CAudioManager::UpdateAudioBusOverrideVoiceFilter(uint id, uint priority, const TBusses& busses,
                                                      const NAxal::SFilterSettings& filter) {
  mpAudioBusHierarchyInstance->Overrides().UpdateOverrideVoiceFilter(id, priority, busses, filter);
}

void CAudioManager::UpdateAudioBusOverrideAuxFilter(uint id, uint priority, const TBusses& busses,
                                                    const NAxal::SFilterSettings& filter) {
  mpAudioBusHierarchyInstance->Overrides().UpdateOverrideAuxFilter(id, priority, busses, filter);
}

void CAudioManager::ClearAudioBusOverrideVolume(uint id, uint priority, const TBusses& busses) {
  mpAudioBusHierarchyInstance->Overrides().ClearOverrideVolume(id, priority, busses);
}

void CAudioManager::ClearAudioBusOverrideClampedVolume(uint id, uint priority, const TBusses& busses) {
  mpAudioBusHierarchyInstance->Overrides().ClearOverrideClampedVolume(id, priority, busses);
}

void CAudioManager::ClearAudioBusOverrideSend(uint id, uint priority, const TBusses& busses) {
  mpAudioBusHierarchyInstance->Overrides().ClearOverrideSend(id, priority, busses);
}

void CAudioManager::ClearAudioBusOverrideDryLevel(uint id, uint priority, const TBusses& busses) {
  mpAudioBusHierarchyInstance->Overrides().ClearOverrideDryLevel(id, priority, busses);
}

void CAudioManager::ClearAudioBusOverridePitch(uint id, uint priority, const TBusses& busses) {
  mpAudioBusHierarchyInstance->Overrides().ClearOverridePitch(id, priority, busses);
}

void CAudioManager::ClearAudioBusOverrideVoiceFilter(uint id, uint priority, const TBusses& busses) {
  mpAudioBusHierarchyInstance->Overrides().ClearOverrideVoiceFilter(id, priority, busses);
}

void CAudioManager::ClearAudioBusOverrideAuxFilter(uint id, uint priority, const TBusses& busses) {
  mpAudioBusHierarchyInstance->Overrides().ClearOverrideAuxFilter(id, priority, busses);
}

CAudioHandle CAudioManager::AllocateSoundEffectInstance(uchar busId) {
  if (mSoundEffectIdManager.IsFull()) {
    return CAudioHandle::NullHandle();
  }
  const CAudioHandle handle(mSoundEffectIdManager.Allocate());
  if (handle.IsValid()) {
    mSoundEffectInstanceVector[handle.GetIndex()] = CAudioSoundEffectInstance(handle, busId);
  }
  return handle;
}

bool CAudioManager::IsValidHandle(const CAudioHandle& handle) {
  return handle.IsValid() && handle.GetIndex() < mSoundEffectInstanceVector.size() &&
         mSoundEffectInstanceVector[handle.GetIndex()].mHandle == handle;
}

const CAudioSoundEffectInstance* CAudioManager::GetAudioSoundEffectInstance(const CAudioHandle& handle) {
  return AudioSoundEffectInstance(handle);
}

CAudioSoundEffectInstance* CAudioManager::AudioSoundEffectInstance(const CAudioHandle& handle) {
  return IsValidHandle(handle) ? &mSoundEffectInstanceVector[handle.GetIndex()] : nullptr;
}

void CAudioManager::ReleaseSoundEffectInstance(const CAudioHandle& handle) {
  if (!handle.IsValid()) {
    return;
  }
  if (CAudioSoundEffectInstance* sound = AudioSoundEffectInstance(handle)) {
    sound->ReleaseSoundEffect();
  } else {
    ReleaseAudioHandle(handle);
  }
}

void CAudioManager::ReleaseAudioHandle(const CAudioHandle& handle) { mSoundEffectIdManager.Free(handle.GetId()); }

CAudioSoundEffectInstance* CAudioManager::FindPlayingAudioSoundEffectInstance(const CAudioSoundEffect& sound) {
  CAudioSoundEffectInstance* found = nullptr;
  float least = 2.f;
  for (CAudioSoundEffectInstance& instance : mSoundEffectInstanceVector) {
    if (instance.IsAllocated() && !instance.mStopping && instance.IsPlayingObjectId(sound.GetObjectTag().GetId())) {
      const float priority = instance.GetDynamicPriority();
      if (priority < least) {
        least = priority;
        found = &instance;
      }
    }
  }
  return found;
}

CRandom16& CAudioManager::AudioRandom() { return mAudioRandom; }

bool CAudioManager::WaitingForStoppedAreaSounds(const CObjectId& area) {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.mStopping && sound.GetSampleAreaId() == area) {
      return true;
    }
  }
  return mpAxalSystem != nullptr && mpAxalSystem->AreAnyVoicesInArea(area);
}

void CAudioManager::StopAllSounds(const CObjectId& area) {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.GetSoundAreaId() == area) {
      sound.ForceAllStopNoFadeout();
    }
  }
  if (mpAxalSystem != nullptr) {
    mpAxalSystem->ForceStopAreaVoices(area);
  }
}

void CAudioManager::StopAllSounds(NAudioManager::EGameState state) {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.mGameState == state) {
      sound.Stop();
    }
  }
}

void CAudioManager::ForceStopAllSounds(NAudioManager::EGameState state) {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.mGameState == state) {
      sound.StopNoFadeOut();
    }
  }
}

void CAudioManager::ForceStopAllSounds(const TBusses& busses, NAudioManager::EReasonForStoppingSounds reason) {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.mBusId != 0 && busses.test(sound.mBusId) &&
        !(reason == NAudioManager::kRSS_PlayerRespawn && sound.mContinuesThroughPlayerRespawn)) {
      sound.StopNoFadeOut();
    }
  }
}

void CAudioManager::SetAllSoundsPaused(NAudioManager::EGameState state, bool paused) {
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (sound.IsAllocated() && sound.mGameState == state) {
      sound.SetPausedInternal(paused);
    }
  }
  if (paused) {
    CAudioMIDISequencer::PauseSounds(state);
    mpAxalSystem->IncrementAcousticEffectsPauseCounter();
  } else {
    CAudioMIDISequencer::UnPauseSounds(state);
    mpAxalSystem->DecrementAcousticEffectsPauseCounter();
  }
}

void CAudioManager::SetMuteAcoustics(bool muted) {
  if (mpAxalSystem != nullptr) {
    if (muted) {
      mpAxalSystem->IncrementAcousticEffectsAudibleCounter();
    } else {
      mpAxalSystem->DecrementAcousticEffectsAudibleCounter();
    }
  }
}

void CAudioManager::SetGameState(NAudioManager::EGameState state, NAudioManager::EExitingLevel exiting) {
  if (exiting == NAudioManager::kEL_Yes) {
    if (mGameState == NAudioManager::kGS_Paused) {
      ForceStopAllSounds();
      mpAxalSystem->ResetAcousticEffectsPauseCounter();
      mpAxalSystem->ResetAcousticEffectsAudibleCounter();
    }
  } else if (mGameState != state) {
    if (mGameState == NAudioManager::kGS_Paused) {
      mSfxVolumeFade = 0.f;
      UpdateVolumeFade(0.f);
      SetAllSoundsPaused(state, false);
    } else if (mGameState == NAudioManager::kGS_Playing && state == NAudioManager::kGS_Paused) {
      SetAllSoundsPaused(NAudioManager::kGS_Playing, true);
    }
  }
  mGameState = state;
}

NAudioManager::EGameState CAudioManager::GetGameState() { return mGameState; }

void CAudioManager::SetMuted(bool muted) {
  if (muted) {
    if (mMutedDestVolume != 0.f) {
      MuteVolumeCategories(0.f);
      mMutedDestVolume = 0.f;
    }
  } else if (mMutedDestVolume != 1.f) {
    mMutedDestVolume = 1.f;
    mUpdateMutedVolumeDelay = 0.005f;
    for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
      if (sound.IsAllocated() && !sound.IsLooped() && sound.mGameState != NAudioManager::kGS_Always) {
        sound.StopNoFadeOut();
      }
    }
  }
}

int CAudioManager::GetPlaybackSet() { return mPlaybackSet; }

void CAudioManager::IncrementPlaybackSet() { ++mPlaybackSet; }

bool CAudioManager::HasAudioBusHierarchy() {
  return mpAudioBusHierarchyInstance.get() != nullptr && mpAudioBusHierarchyInstance->GetBusCount() > 0;
}

const CAudioBusInstance* CAudioManager::GetAudioBusById(uchar id) { return AudioBusById(id); }

CAudioBusInstance* CAudioManager::AudioBusById(uchar id) {
  return id == 0 ? nullptr : mpAudioBusHierarchyInstance->GetBus(id);
}

void CAudioManager::RegisterAudioBusHierarchy(const TLockedToken< CAudioBusHierarchy >& hierarchy) {
  mpAudioBusHierarchyInstance->RegisterAudioBusHierarchy(hierarchy);
  mpAudioBusHierarchyInstance->Commands().ClearAllCommands();
  mpAudioBusHierarchyInstance->Commands().RegisterHierarchyBits(mpAudioBusHierarchyInstance->GetAllValidBusIds());
}

void CAudioManager::UnregisterAudioBusHierarchy() {
  mpAudioBusHierarchyInstance->Commands().ClearAllCommands();
  mpAudioBusHierarchyInstance->Commands().UnregisterHierarchyBits();
  mpAudioBusHierarchyInstance->UnregisterAudioBusHierarchy();
}

bool CAudioManager::CheckAudioBusHierarchyResourceId(const CObjectId& id) {
  return mpAudioBusHierarchyInstance->CheckResourceId(id);
}

void CAudioManager::ApplySoloToBuses(const TBusses& busses, float time) {
  mpAudioBusHierarchyInstance->ApplySoloToBuses(busses, time);
}

void CAudioManager::UnapplySoloToBuses(const TBusses& busses, float time) {
  mpAudioBusHierarchyInstance->UnapplySoloToBuses(busses, time);
}

void CAudioManager::SetMasterVolume(float volume) { mpAxalSystem->SetMasterVolume(volume); }

void CAudioManager::SetMusicVolume(float volume) { sWantedMusicVolume = volume; }

float CAudioManager::GetSoundEffectsVolume() { return sWantedSoundEffectsVolume; }

void CAudioManager::SetSoundEffectsVolume(float volume) { sWantedSoundEffectsVolume = volume; }

void CAudioManager::SetSpeechVolume(float volume) { sWantedSpeechVolume = volume; }

float CAudioManager::GetModifiedSoundEffectsVolume() { return mSfxVolumeModifier * mSfxVolumeFade; }

void CAudioManager::StopOldestMetaSample(const CAudioMetaSample* sample) {
  CAudioMetaSampleInstance* oldest = nullptr;
  float age = -1.f;
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (!sound.IsAllocated()) {
      continue;
    }
    for (rstl::ncrc_ptr< CAudioMetaSampleInstance >& it : sound.mSamples) {
      CAudioMetaSampleInstance* const instance = it.get();
      if (instance->GetMetaSample() == sample && !instance->IsFadingOut() && instance->GetLifeTime() > age) {
        age = instance->GetLifeTime();
        oldest = instance;
      }
    }
  }
  if (oldest != nullptr) {
    oldest->Stop();
  }
}

void CAudioManager::SetDopplerScale(float scale) { sDopplerScale = scale; }

void CAudioManager::SetDistanceFactor(float factor) { sSpeedOfSound = factor * kSpeedOfSound; }

void CAudioManager::SetRolloffScale(float) {}

float CAudioManager::GetVoiceDopplerPitchRatio(const CTransform4f& source, CVector3f velocity, float factor) {
  const float scale = sDopplerScale * factor;
  if (scale > 0.f) {
    const CVector3f delta = source.GetColumn(3) - sListener.GetColumn(3);
    if (delta.IsNormalizable()) {
      const float away = CVector3f::Dot(velocity - sListenerVelocity, delta.AsNormalized());
      return scale * (sSpeedOfSound / (sSpeedOfSound + away) - 1.f) + 1.f;
    }
  }
  return 1.f;
}

const CVector2f& CAudioManager::Get3DPanBlend() { return sk3DPanBlend; }

void CAudioManager::EvaluateEnvironmentalFactors() {
  IAudioEnvironmentEvaluator* const evaluator = mAudioEnvironmentEvaluator.get();
  if (evaluator == nullptr) {
    return;
  }
  const bool obstruction = !IsObstructionDisabled();
  const bool occlusion = !IsOcclusionDisabled();
  for (CAudioEmitterData& emitter : sEmitters.values()) {
    emitter.ResetUse();
  }
  rstl::reserved_vector< SPlayingSound, 127 > playing;
  for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
    if (!sound.IsAllocated() || (!sound.IsAudible() && !sound.HasPendingActivations())) {
      continue;
    }
    const bool occludable = occlusion && sound.IsOccludable();
    const bool obstructable = obstruction && sound.IsObstructable();
    if (!occludable && !obstructable) {
      sound.SetWantedFactors(0.f, 0.f);
      continue;
    }
    CAudioEmitterData* const emitter = EmitterData(sound.mOwnerId, sound.GetSoundAreaId());
    playing.push_back(SPlayingSound(&sound, emitter));
    if (emitter != nullptr) {
      emitter->IncludeSphere(sound.mTransform.GetColumn(3), sound.mEmitterRadius);
      emitter->Use(obstructable, occludable);
    }
  }
  for (CAudioEmitterData& emitter : sEmitters.values()) {
    if (emitter.mUsed) {
      evaluator->UpdateEmitter(emitter);
    } else {
      emitter.mObstructionStarted = false;
    }
  }
  for (const SPlayingSound& it : playing) {
    CAudioSoundEffectInstance& sound = *it.mSound;
    if (!sound.IsAllocated()) {
      continue;
    }
    const bool obstructable = obstruction && sound.IsObstructable();
    const bool occludable = occlusion && sound.IsOccludable();
    float obstructed = 0.f;
    float occluded = 0.f;
    if (it.mEmitter != nullptr) {
      if (occludable) {
        occluded = it.mEmitter->mAreaFactor;
      }
      if (obstructable) {
        obstructed = it.mEmitter->mObstruction;
      }
    } else {
      rstl::optional_object< CVector3f > position;
      if (sound.mPositional) {
        position = sound.mTransform.GetColumn(3);
      }
      if (occludable) {
        occluded = evaluator->GetAreaFactor(sound.GetSoundAreaId(), position);
      }
      if (position.valid() && obstructable && occluded < 1.f) {
        if ((sound.mObstructOnce || sound.mStopping) && sound.mWantedFactors.mChanged) {
          obstructed = sound.mWantedFactors.mObstruction;
        } else {
          const float distanceSquared = (sListener.GetColumn(3) - sound.mTransform.GetColumn(3)).MagSquared();
          if (distanceSquared > sound.mEmitterRadius * sound.mEmitterRadius) {
            obstructed = evaluator->GetObstruction(*position);
          }
        }
      }
    }
    sound.SetWantedFactors(obstructed, occluded);
  }
}

// Without an evaluator only the obstruction volumes count: some of the sounds get their turn in each frame.
void CAudioManager::UpdateObstruction() {
  if (IsObstructionDisabled() || mObstructionVolumes.empty()) {
    for (CAudioSoundEffectInstance& sound : mSoundEffectInstanceVector) {
      if (sound.IsAllocated()) {
        sound.SetWantedObstruction(0.f);
      }
    }
    return;
  }
  if (sNextSoundToObstruct > uint(mSoundEffectInstanceVector.size())) {
    sNextSoundToObstruct = 0;
  }
  const CVector3f listener = sListener.GetColumn(3);
  uint next = sNextSoundToObstruct;
  uint tests = 0;
  do {
    if (tests >= kMaxObstructionTests) {
      break;
    }
    CAudioSoundEffectInstance& sound = mSoundEffectInstanceVector[next];
    if (sound.IsAllocated() && sound.IsObstructable()) {
      sound.SetWantedObstruction(0.f);
      for (const SObstructionVolume& volume : mObstructionVolumes) {
        const CFixedLengthRay ray(listener, sound.mTransform.GetColumn(3));
        const float obstructed = NCollisionRayCast::OBBox(ray, volume.mBox) != NCollisionRayCast::kRR_Miss ? 1.f : 0.f;
        ++tests;
        if (sound.mWantedFactors.mObstruction < obstructed) {
          sound.mWantedFactors.mObstruction = obstructed;
        }
        sound.mWantedFactors.mChanged = true;
        if (__builtin_fabsf(sound.mWantedFactors.mObstruction - 1.f) < 0.00001f) {
          break;
        }
      }
    }
    next = (next + 1) % uint(mSoundEffectInstanceVector.size());
  } while (next != sNextSoundToObstruct);
  sNextSoundToObstruct = next;
}

bool CAudioManager::IsObstructionDisabled() { return mDisableObstruction > 0; }

void CAudioManager::IncrementDisableOcclusion() { ++mDisableOcclusion; }

void CAudioManager::DecrementDisableOcclusion() {
  if (mDisableOcclusion > 0) {
    --mDisableOcclusion;
  }
}

bool CAudioManager::IsOcclusionDisabled() { return mDisableOcclusion > 0; }

void CAudioManager::IncrementDisableObstruction() { ++mDisableObstruction; }

void CAudioManager::DecrementDisableObstruction() {
  if (mDisableObstruction > 0) {
    --mDisableObstruction;
  }
}

void CAudioManager::RegisterAudioEnvironmentEvaluator(rstl::ncrc_ptr< IAudioEnvironmentEvaluator >& evaluator) {
  if (mAudioEnvironmentEvaluator.get() != evaluator.get()) {
    mAudioEnvironmentEvaluator = evaluator;
  }
}

static inline void StepHandle(uint& handle) {
  if (++handle == 0) {
    handle = 1;
  }
}

uint CAudioManager::AddOcclusionVolume(const COBBox& box, float amount) {
  if (mOcclusionVolumes.size() == mOcclusionVolumes.capacity()) {
    return 0;
  }
  SOcclusionVolume* at;
  do {
    StepHandle(mOcclusionVolumeHandle);
    at = rstl::lower_bound(mOcclusionVolumes.begin(), mOcclusionVolumes.end(), mOcclusionVolumeHandle,
                           SCompareHandles());
  } while (at->mHandle == mOcclusionVolumeHandle); // looks at the one behind the last, too
  mOcclusionVolumes.insert(at, SOcclusionVolume(mOcclusionVolumeHandle, amount, box));
  return mOcclusionVolumeHandle;
}

void CAudioManager::UpdateOcclusionVolume(uint id, const COBBox& box, float amount) {
  SOcclusionVolume* const at =
      rstl::binary_find(mOcclusionVolumes.begin(), mOcclusionVolumes.end(), id, SCompareHandles());
  if (at != mOcclusionVolumes.end()) {
    at->mAmount = amount;
    at->mBox = box;
  }
}

void CAudioManager::RemoveOcclusionVolume(uint id) {
  SOcclusionVolume* const at =
      rstl::binary_find(mOcclusionVolumes.begin(), mOcclusionVolumes.end(), id, SCompareHandles());
  if (at != mOcclusionVolumes.end()) {
    mOcclusionVolumes.erase(at, at + 1);
  }
}

uint CAudioManager::AddObstructionVolume(NAudioManager::EAudioObstructionType type, const COBBox& box) {
  if (mObstructionVolumes.size() == mObstructionVolumes.capacity()) {
    return 0;
  }
  SObstructionVolume* at;
  do {
    StepHandle(mObstructionVolumeHandle);
    at = rstl::lower_bound(mObstructionVolumes.begin(), mObstructionVolumes.end(), mObstructionVolumeHandle,
                           SCompareHandles());
  } while (at != mObstructionVolumes.end() && at->mHandle == mObstructionVolumeHandle);
  mObstructionVolumes.insert(at, SObstructionVolume(mObstructionVolumeHandle, type, box));
  return mObstructionVolumeHandle;
}

void CAudioManager::RemoveObstructionVolume(uint id) {
  SObstructionVolume* const at =
      rstl::binary_find(mObstructionVolumes.begin(), mObstructionVolumes.end(), id, SCompareHandles());
  if (at != mObstructionVolumes.end()) {
    mObstructionVolumes.erase(at, at + 1);
  }
}

void CAudioManager::UpdateObstructionVolume(uint id, const COBBox& box) {
  SObstructionVolume* const at =
      rstl::binary_find(mObstructionVolumes.begin(), mObstructionVolumes.end(), id, SCompareHandles());
  if (at != mObstructionVolumes.end()) {
    at->mBox = box;
  }
}

rstl::single_ptr< ISlot > CAudioManager::AddAudioEffectEventListener(
    const TFunctorR< void, const CAudioSoundEffectEvent&, ESoundEventEvent >& callback, bool tellStarted) {
  rstl::single_ptr< ISlot > slot = mSoundEffectEventSignal.Connect(callback);
  if (tellStarted) {
    for (const rstl::pair< int, CAudioSoundEffectEvent >& started : mStartedSoundEffectEvents) {
      callback(started.second, kSEE_LingeringStarted);
    }
  }
  return slot;
}

inline CAudioManager::TStartedEvents::iterator CAudioManager::FindStarted(const CAudioSoundEffectEvent& event) {
  TStartedEvents::iterator it = mStartedSoundEffectEvents.begin();
  for (; it != mStartedSoundEffectEvents.end(); ++it) {
    if (it->second == event) {
      break;
    }
  }
  return it;
}

rstl::pair< int, CAudioSoundEffectEvent >* CAudioManager::FindStartedSoundEffect(const CAudioSoundEffectEvent& event) {
  return &*FindStarted(event);
}

bool CAudioManager::HasStartedSoundEffectEvent(const CAudioSoundEffectEvent& event) {
  return FindStarted(event) != mStartedSoundEffectEvents.end();
}

void CAudioManager::EmitSoundEffectEvent(const CAudioSoundEffectEvent& event, ESoundEventEvent what,
                                         const CAudioSoundEffectInstance&) {
  const TStartedEvents::iterator it = FindStarted(event);
  if (what == kSEE_LingeringEnded) {
    if (it != mStartedSoundEffectEvents.end()) {
      if (it->first < 2) {
        mStartedSoundEffectEvents.erase(it);
      } else {
        --it->first;
      }
    }
  } else if (what == kSEE_LingeringStarted) {
    if (it == mStartedSoundEffectEvents.end()) {
      rstl::reserve_by_doubling(mStartedSoundEffectEvents, ulong(mStartedSoundEffectEvents.size()) + 1, 1);
      mStartedSoundEffectEvents.push_back(rstl::pair< int, CAudioSoundEffectEvent >(1, event));
    } else {
      ++it->first;
    }
  }
  mSoundEffectEventSignal.Send(event, what);
}

rstl::single_ptr< ISlot > CAudioManager::AddPreScriptingUpdateCallback(const TFunctorR< void, float >& callback) {
  return mPreScriptingUpdateSignal.Connect(callback);
}

rstl::single_ptr< ISlot > CAudioManager::AddPostScriptingUpdateCallback(const TFunctorR< void, float >& callback) {
  return mPostScriptingUpdateSignal.Connect(callback);
}

rstl::single_ptr< ISlot > CAudioManager::AddShutdownCallback(const TFunctorR< void >& callback) {
  return mShutdownSignal.Connect(callback);
}

void CAudioManager::PauseForControllerAlert(bool pause) {
  if (mpAxalSystem == nullptr) {
    return;
  }
  if (pause) {
    mStateBeforeControllerAlert = mGameState;
    SetGameState(NAudioManager::kGS_Paused, NAudioManager::kEL_No);
    mpAxalSystem->PauseSoundsForHBM();
    CAudioMIDISequencer::PauseSounds(mGameState);
  } else {
    mpAxalSystem->UnPauseSoundsForHBM();
    CAudioMIDISequencer::UnPauseSounds(mGameState);
    SetGameState(mStateBeforeControllerAlert, NAudioManager::kEL_No);
  }
  mPausedForControllerAlert = pause;
}

bool CAudioManager::PauseForMenuOrTools() {
  if (mInHomeButtonMenuRefCount++ > 0) {
    return false;
  }
  if (mpAxalSystem == nullptr) {
    return false;
  }
  mpAxalSystem->PauseSoundsForHBM();
  CAudioMIDISequencer::PauseSounds(mGameState);
  return true;
}

void CAudioManager::UnpauseForMenuOrTools() {
  if (--mInHomeButtonMenuRefCount <= 0) {
    if (!mPausedForControllerAlert) {
      mSfxVolumeFade = 0.f;
      UpdateVolumeFade(0.f);
      mpAxalSystem->UnPauseSoundsForHBM();
      CAudioMIDISequencer::UnPauseSounds(mGameState);
    }
    if (mInHomeButtonMenuRefCount < 0) {
      mInHomeButtonMenuRefCount = 0;
    }
  }
}

void CAudioManager::ResetForMenuOrTools() {
  if (mInHomeButtonMenuRefCount != 0) {
    mInHomeButtonMenuRefCount = 1;
    UnpauseForMenuOrTools();
  }
}

rstl::single_ptr< ISlot > CAudioManager::ConnectMusicChannelPlayed(int channel,
                                                                   TFunctorR< void, CAxalHandle& > callback) {
  if (mpAxalSystem == nullptr) {
    return rstl::single_ptr< ISlot >();
  }
  return mpAxalSystem->ConnectToMusicChannelPlayedSignal(channel, callback);
}

void CAudioManager::SetHardwareMode(NHardwareContext::EMode mode) {
  if (mpAxalSystem != nullptr) {
    mpAxalSystem->SetHardwareMode(mode);
  }
}

CAxalHandle CAudioManager::GetRetronomeMusicChannel(int channel) {
  if (mpAxalSystem == nullptr) {
    return CAxalHandle();
  }
  return mpAxalSystem->GetRetronomeMusicChannel(channel);
}

void CAudioManager::RefreshControllerMute(int controller) {
  if (mpAxalSystem != nullptr) {
    mpAxalSystem->RefreshControllerMute(controller);
  }
}

void CAudioManager::AddToSubtitleMap(CGuid sample, rstl::string text, CObjectId table) {
  CScopedWriterLock lock(mAudioToSubtitleMapLock);
  if (rstl::binary_find(mAudioToSubtitleMap.keys().begin(), mAudioToSubtitleMap.keys().end(), sample,
                        rstl::less< CGuid >()) == mAudioToSubtitleMap.keys().end()) {
    rstl::reserve_by_doubling(mAudioToSubtitleMap, ulong(mAudioToSubtitleMap.size()) + 1, 1);
    mAudioToSubtitleMap.insert_sorted(sample, SSubtitleData(text, table));
  }
}

void CAudioManager::RemoveSubtitlesFromMap(CObjectId table) {
  CScopedWriterLock lock(mAudioToSubtitleMapLock);
  typedef rstl::vector< SSubtitleData > TValues;
  TValues& values = mAudioToSubtitleMap.values();
  for (TValues::iterator it = values.begin(); it != values.end();) {
    if (it->mTable == table) {
      mAudioToSubtitleMap.keys().erase(mAudioToSubtitleMap.keys().begin() + (it - values.begin()));
      it = values.erase(it);
    } else {
      ++it;
    }
  }
}

void CAudioManager::TryRequestSubtitle(CGuid sound, float duration) {
  CScopedReaderLock lock(mAudioToSubtitleMapLock);
  if (const SSubtitleData* found = mAudioToSubtitleMap.find_sorted(sound)) {
    mRequestedSubtitle = SSubtitleData(found->mText, found->mTable, duration);
  }
}

bool CAudioManager::ConsumeRequestedSubtitle(SSubtitleData& out) {
  if (!mRequestedSubtitle.mRequested) {
    return false;
  }
  out = mRequestedSubtitle;
  mRequestedSubtitle.mRequested = false;
  return true;
}

int CAudioManager::GetAcousticEffectsPauseCounter() { return mpAxalSystem->GetAcousticEffectsPauseCounter(); }

template CAudioManager::SSubtitleData&
rstl::key_value_vector< CGuid, CAudioManager::SSubtitleData >::insert_sorted(const CGuid&, CAudioManager::SSubtitleData&&);
