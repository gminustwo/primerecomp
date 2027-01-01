#include "MetroidPrime/Components/CSoundGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSound.hpp"
#include "rstl/algorithm.hpp"

static const NScriptMsg::EScriptEvent kStoppedEvent = {0xa3652994};
static const NScriptMsg::EScriptEvent kStartedEvent = {0x4c8bee99};
static const NScriptMsg::EScriptEvent kCompletedEvent = {0xf3cd3d8d};
static const NScriptMsg::EScriptLink kRegionLink = {0xd8831557};

// Which way of routing makes the sound one of the world, at a place. The name is a guess.
static const int kRoutingMode_InWorld = 4;

COMPONENT_CASTS_SOURCE(CSoundGOC, 0xfdd83489)

CSoundGOC::CSoundGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CSoundGOC::Think)
, mUpdateEffectsSlot(*this, &CSoundGOC::UpdateEffects)
, mCurrentRegion(nullptr)
, mVolume(0.f)
, mRegionVolume(1.f)
, mDelay(AsReal(Properties< SLdrSound >().x58_))
, mRandom(0)
, mLooped(false)
, mWaiting(false)
, mGenerated(false)
, mListenLater(false)
, mStartWhenActive(false)
, mWaitsForFirstBeat(false)
, mBeatsLeft(0)
, mBeatsCounted(0) {}

COMPONENT_TYPE_SOURCE(CSoundGOC, 0xfdd83489)

COMPONENT_INTERFACE_SOURCE(CSoundGOC, 0xfdd83489)

void CSoundGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x29db7768:
    OnAction_UnMute(mgr, msg);
    break;
  case 0x3ae60ec2:
    OnAction_ToggleMute(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4644f773:
    OnAction_PlayImmediate(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6993e32b:
    OnAction_Mute(mgr, msg);
    break;
  case 0x73263fa4:
    OnAction_Play(mgr, msg);
    break;
  case 0xa6396ef1:
    OnAction_Stop(mgr, msg);
    break;
  case 0xc629ec1b:
    OnAction_PlayAtStartTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

void CSoundGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
  EntityGOC()->GetArea()->UpdateEffects().Connect(mUpdateEffectsSlot);
  mUpdateEffectsSlot.SetActive(false);
}

void CSoundGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  StopSound(mgr);
  if (!mDecayingSounds.empty()) {
    QueueScriptMsgs(kCompletedEvent, mgr, OriginatorOf(*this));
    mDecayingSounds.clear();
  }
  mThinkSlot.Disconnect();
  mUpdateEffectsSlot.Disconnect();
  mStartWhenActive = false;
  StopListeningToBeats(mgr);
}

void CSoundGOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRandom.SetSeed(EntityGOC()->GetArea()->Random().GetSeed());
    RequestPlaySound(mgr);
  }
}

void CSoundGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopSound(mgr);
  }
}

void CSoundGOC::OnAction_Mute(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mHandle.IsValid()) {
      mHandle.SetMuted(true);
    }
    for (CAudioHandle& sound : mDecayingSounds) {
      sound.SetMuted(true);
    }
  }
}

void CSoundGOC::OnAction_UnMute(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mHandle.IsValid()) {
      mHandle.SetMuted(false);
    }
    for (CAudioHandle& sound : mDecayingSounds) {
      sound.SetMuted(false);
    }
  }
}

void CSoundGOC::OnAction_ToggleMute(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mHandle.IsValid()) {
      mHandle.SetMuted(!mHandle.GetMuted());
    }
    for (CAudioHandle& sound : mDecayingSounds) {
      sound.SetMuted(!sound.GetMuted());
    }
  }
}

void CSoundGOC::OnAction_PlayImmediate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRandom.SetSeed(EntityGOC()->GetArea()->Random().GetSeed());
    PlaySound(mgr, 0.f);
  }
}

void CSoundGOC::OnAction_PlayAtStartTime(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mRandom.SetSeed(EntityGOC()->GetArea()->Random().GetSeed());
    PlaySound(mgr, payload.mValue);
  }
}

NScriptMsg::EScriptEvent CSoundGOC::GetSoundStartedEvent() { return kStartedEvent; }

NScriptMsg::EScriptEvent CSoundGOC::GetSoundCompletedEvent() { return kCompletedEvent; }

void CSoundGOC::Think(CStateManager& mgr, float dt) {
  mRecorder.Update(mgr);
  SweepDecayedSounds(mgr);
  if (mGenerated) {
    if (!Properties< SLdrSound >().x94_) {
      if (!HasDeleter()) {
        mgr.ObjectManager().DeleteEntityRequest(*this);
        return;
      }
    } else if (!mWaiting && mHandle.IsValid() && !mHandle.IsPlaying()) {
      QueueScriptMsgs(kCompletedEvent, mgr, OriginatorOf(*this));
      mgr.ObjectManager().DeleteEntityRequest(*this);
      return;
    }
  }
  if (!mRegions.empty()) {
    ProcessAmbientVolumeRegions(mgr);
  }
  if (mWaiting) {
    mDelay -= dt;
    if (mDelay <= 0.f) {
      mWaiting = false;
      RequestPlaySound(mgr);
    }
  }
  if (mHandle.IsValid() && !mHandle.IsAllocated()) {
    QueueScriptMsgs(kCompletedEvent, mgr, OriginatorOf(*this));
    mUpdateEffectsSlot.SetActive(false);
    mHandle.SetNull();
  }
  if (mListenLater && mHandle.HasActiveMetaSamples()) {
    mListenLater = false;
    mRecorder.ListenToAudioHandle(mHandle);
  }
}

void CSoundGOC::UpdateEffects(const CStateManager& mgr, float dt) {
  const SLdrSound& properties = Properties< SLdrSound >();
  const CTransform4f xf = CalculateTransformWithOffset();
  const int routingMode = properties.mSoundRoutingSettings.mSoundRoutingMode;
  if (properties.x90_ ? routingMode == kRoutingMode_InWorld : !properties.x92_) {
    const CVector3f delta = xf.GetColumn(3) - mLastTransform.GetColumn(3);
    if (mHandle.IsValid()) {
      mHandle.SetTransformAndFrameDelta(xf, delta, dt);
    }
    for (CAudioHandle& sound : mDecayingSounds) {
      sound.SetTransformAndFrameDelta(xf, delta, dt);
    }
  } else if (!properties.x90_ || routingMode == 1 || routingMode == 3) {
    if (mHandle.IsValid()) {
      mHandle.SetTransform(xf);
    }
    for (CAudioHandle& sound : mDecayingSounds) {
      sound.SetTransform(xf);
    }
  }
  mLastTransform = xf;
}

CSoundGOC::~CSoundGOC() {}

void CSoundGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mGenerated = !Properties< SLdrSound >().x99_ && info.mGenerated;
}

void CSoundGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, Properties< SLdrSound >().x8_,
                                                             EntityGOC()->GetAreaAssetId());
  mLooped = mSound.valid() && (*mSound)->IsLooped();
  mDelay += EntityGOC()->GetArea()->Random().RangeF(0.f, AsReal(Properties< SLdrSound >().x5c_));
  if (Properties< SLdrSound >().x94_) {
    const bool active = IsReallyActive();
    mWaiting = active;
    mStartWhenActive = !active;
  }
  if (Properties< SLdrSound >().x9d_) {
    StartListeningToBeats(mgr);
  }
  mLastTransform = CalculateTransformWithOffset();
}

void CSoundGOC::StartListeningToBeats(CStateManager& mgr) {
  const ESequenceRhythm rhythm = ESequenceRhythm(Properties< SLdrSound >().mSequenceRhythm);
  if (rhythm != kSR_None) {
    mBeatConnection = mgr.MusicManager()->RegisterMIDISystemCallback(
        mgr, AsReal(Properties< SLdrSound >().x8c_), rhythm,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CSoundGOC::OnMIDISystemEvent));
  }
}

CTransform4f CSoundGOC::CalculateTransformWithOffset() const {
  const CVector3f& offset = Properties< SLdrSound >().x34_;
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  if (offset.GetX() == 0.f && offset.GetY() == 0.f && offset.GetZ() == 0.f) {
    return placement.mTransform;
  }
  const CTransform4f& xf = placement.mTransform;
  const CVector3f& scale = placement.mScale;
  const CTransform4f scaled(xf.Get(0, 0) * scale.GetX(), xf.Get(0, 1) * scale.GetY(), xf.Get(0, 2) * scale.GetZ(), 0.f,
                            xf.Get(1, 0) * scale.GetX(), xf.Get(1, 1) * scale.GetY(), xf.Get(1, 2) * scale.GetZ(), 0.f,
                            xf.Get(2, 0) * scale.GetX(), xf.Get(2, 1) * scale.GetY(), xf.Get(2, 2) * scale.GetZ(), 0.f);
  return placement.mTransform.AsTranslated(scaled * offset);
}

void CSoundGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindAllLinkedObjects(mgr);
  UpdateThinkHandle();
}

void CSoundGOC::FindAllLinkedObjects(CStateManager& mgr) {
  if (!AllowAmbientRegions()) {
    return;
  }
  rstl::vector< TUniqueId > ids;
  FindLinkedObjects(mgr.GetObjectManager(), kRegionLink, ids);
  const int count = ids.size() < mRegions.capacity() ? ids.size() : mRegions.capacity();
  for (int i = 0; i < count; ++i) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(ids[i]);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      const CEntityGOC::SPlacement& placement = component->EntityGOC()->Placement();
      const NAxal::SAcousticShape shape(COBBox(placement.mTransform, HalfExtentsOf(placement)));
      mRegions.emplace_back(Properties< SLdrSound >().x28_);
      mRegions.back().AddCollisionShape(shape);
      mRegions.back().AddUsageShape(shape);
    }
  }
}

void CSoundGOC::UpdateThinkHandle() { mThinkSlot.SetActive(ShouldThink()); }

void CSoundGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const SLdrSound& properties = Properties< SLdrSound >();
  if (IsReallyActive()) {
    if (mStartWhenActive) {
      mDelay = AsReal(properties.x58_) + EntityGOC()->GetArea()->Random().RangeF(0.f, AsReal(properties.x5c_));
      mWaiting = true;
      mStartWhenActive = false;
    }
    if (properties.x9d_) {
      StartListeningToBeats(mgr);
    }
  } else {
    mStartWhenActive = properties.x94_ && (mLooped || !IsReallyActiveButForLayer());
    StopSound(mgr);
    if (mGenerated && !HasDeleter()) {
      mgr.ObjectManager().DeleteEntityRequest(*this);
    }
    StopListeningToBeats(mgr);
  }
  UpdateThinkHandle();
  UpdateEffectsHandle();
}

void CSoundGOC::StopSound(CStateManager& mgr) {
  mWaiting = false;
  mListenLater = false;
  if (mHandle.IsValid() && mHandle.IsPlaying()) {
    mHandle.Stop();
    QueueScriptMsgs(kStoppedEvent, mgr, NScriptMsg::SOriginator(GetUniqueId(), CalculateTransformWithOffset()));
    DisposeOfCurrentSound(mgr);
    UpdateThinkHandle();
  }
}

bool CSoundGOC::HasDeleter() const { return EntityGOC()->HasAnyFlag(8); }

void CSoundGOC::StopListeningToBeats(CStateManager& mgr) {
  mBeatsLeft = 0;
  mBeatsCounted = 0;
  mWaitsForFirstBeat = false;
  mBeatConnection.reset();
}

void CSoundGOC::UpdateEffectsHandle() {
  const SLdrSound& properties = Properties< SLdrSound >();
  mUpdateEffectsSlot.SetActive(IsReallyActive() && HasTransformation() && !properties.x96_ && IsPlayingOrDecaying() &&
                               !properties.x9a_);
}

void CSoundGOC::RequestPlaySound(CStateManager& mgr) {
  const SLdrSound& properties = Properties< SLdrSound >();
  if (!properties.x9d_) {
    PlaySound(mgr, 0.f);
    return;
  }
  mBeatsLeft = ushort(properties.x88_);
  mWaitsForFirstBeat = false;
  if (properties.x9e_) {
    const int left = properties.x88_ - mBeatsCounted;
    if (left > 0) {
      mBeatsLeft = ushort(left);
    } else {
      mWaitsForFirstBeat = true;
    }
  }
}

void CSoundGOC::PlaySound(CStateManager& mgr, float startTime) {
  mWaitsForFirstBeat = false;
  mBeatsLeft = 0;
  if (!mSound.valid()) {
    return;
  }
  if (mHandle.IsValid() && mHandle.IsAllocated()) {
    if (!Properties< SLdrSound >().x95_) {
      return;
    }
    if (mHandle.IsLooped()) {
      StopSound(mgr);
    } else {
      DisposeOfCurrentSound(mgr);
      QueueScriptMsgs(kStoppedEvent, mgr, NScriptMsg::SOriginator(GetUniqueId(), CalculateTransformWithOffset()));
    }
  }
  StartSound(startTime);
  UpdateEffectsHandle();
  QueueScriptMsgs(kStartedEvent, mgr);
  UpdateThinkHandle();
}

void CSoundGOC::DisposeOfCurrentSound(CStateManager& mgr) {
  if (mHandle.IsValid()) {
    if (mHandle.IsAllocated()) {
      mDecayingSounds.reserve_by_double_for_push_back_if_overflowed();
      mDecayingSounds.push_back(mHandle);
    } else {
      QueueScriptMsgs(kCompletedEvent, mgr, OriginatorOf(*this));
    }
    mHandle.SetNull();
  }
}

static inline bool IsOver(const CAudioHandle& sound) { return !sound.IsAllocated(); }

void CSoundGOC::SweepDecayedSounds(CStateManager& mgr) {
  typedef rstl::growable_reserved_vector< CAudioHandle, 8 >::iterator TIterator;
  const TIterator last = rstl::remove_if(mDecayingSounds.begin(), mDecayingSounds.end(), IsOver);
  if (last != mDecayingSounds.end()) {
    mDecayingSounds.erase(last, mDecayingSounds.end());
    if (!IsPlayingOrDecaying()) {
      QueueScriptMsgs(kCompletedEvent, mgr, OriginatorOf(*this));
    }
  }
}

void CSoundGOC::ProcessAmbientVolumeRegions(CStateManager& mgr) {
  bool updated = false;
  if (Properties< SLdrSound >().x9b_ && !mHandle.IsPlaying() && mCurrentRegion == nullptr) {
    UpdateAmbientVolumeRegionWithCamera();
    if (mCurrentRegion != nullptr) {
      RequestPlaySound(mgr);
    }
    updated = true;
  } else if (Properties< SLdrSound >().x9c_ && mHandle.IsPlaying() && mCurrentRegion != nullptr) {
    UpdateAmbientVolumeRegionWithCamera();
    if (mCurrentRegion == nullptr) {
      StopSound(mgr);
    }
    updated = true;
  }
  if (mHandle.IsPlaying()) {
    if (!updated) {
      UpdateAmbientVolumeRegionWithCamera();
    }
    UpdateAmbientRegionVolume();
    mHandle.SetVolume(mRegionVolume * mVolume);
  }
}

bool CSoundGOC::AllowAmbientRegions() const {
  const SLdrSound& properties = Properties< SLdrSound >();
  if (properties.x90_) {
    return properties.mSoundRoutingSettings.mSoundRoutingMode != kRoutingMode_InWorld;
  }
  return properties.x91_;
}

void CSoundGOC::UpdateAmbientVolumeRegionWithCamera() {
  const CVector3f& camera = CAudioManager::GetCameraPositionForAcousticBoundsFade();
  if (mCurrentRegion != nullptr && mCurrentRegion->FindUsageShape(camera) != nullptr) {
    return;
  }
  const NAxal::SAcousticBounds* found = nullptr;
  for (const NAxal::SAcousticBounds& region : mRegions) {
    if (&region != mCurrentRegion && region.FindUsageShape(camera) != nullptr) {
      found = &region;
      break;
    }
  }
  mCurrentRegion = found;
}

void CSoundGOC::UpdateAmbientRegionVolume() {
  if (mCurrentRegion != nullptr) {
    mRegionVolume = mCurrentRegion->GetFadeForPosition(CAudioManager::GetCameraPositionForAcousticBoundsFade());
  } else {
    mRegionVolume = 0.f;
  }
}

CAudioHandle CSoundGOC::GetAudioHandle() const { return mHandle; }

void CSoundGOC::SetVolume(float volume) {
  if (mHandle.IsValid()) {
    mHandle.SetVolume(volume);
  }
}

void CSoundGOC::SetPitchBend(float bend) {
  if (mHandle.IsValid()) {
    mHandle.SetPitchBend(bend);
  }
}

void CSoundGOC::SetVoiceFilter(const NAxal::SFilterSettings& filter) {
  if (mHandle.IsValid()) {
    mHandle.SetVoiceFilter(filter);
  }
}

static inline float RandomDelta(CRandom16& random, float range) { return random.RangeF(-range, range); }

void CSoundGOC::StartSound(float startTime) {
  const SLdrSound& properties = Properties< SLdrSound >();
  mVolume = RandomDelta(mRandom, AsReal(properties.x60_)) + properties.x40_;
  const float pitch = RandomDelta(mRandom, AsReal(properties.x74_));
  const float otherPitch = RandomDelta(mRandom, AsReal(properties.x78_));
  NAudioManager::SSoundParameters parameters;
  parameters.mAreaAssetId = EntityGOC()->GetAreaAssetId();
  parameters.mOwnerId = GetEntityUniqueId().GetRaw();
  parameters.mStartTime = startTime;
  parameters.x24_ = mVolume * mRegionVolume;
  parameters.x2c_ = properties.x54_;
  parameters.x30_ = pitch;
  parameters.x34_ = otherPitch;
  parameters.mTransform = CalculateTransformWithOffset();
  parameters.mAlways = properties.x93_;
  parameters.x74_ = properties.x7c_;
  parameters.x78_ = properties.x80_;
  if (properties.x90_) {
    parameters.mRoutingMode = NAudioManager::ERoutingMode(properties.mSoundRoutingSettings.mSoundRoutingMode);
    parameters.x3c_ = NAxal::ConvertDbToSaturatedScale(properties.mSoundRoutingSettings.xc_);
  } else if (properties.x92_) {
    parameters.mRoutingMode = NAudioManager::ERoutingMode(1);
  } else {
    parameters.mRoutingMode = properties.x91_ ? NAudioManager::kRM_Unknown0 : NAudioManager::kRM_Unknown4;
  }
  if (parameters.mRoutingMode == NAudioManager::kRM_Unknown4) {
    parameters.x40_ = EntityGOC()->Placement().mScale.Magnitude();
    parameters.mSurroundAngleMultiplier = properties.x50_;
    if (properties.x9a_) {
      const float distance = mRandom.RangeF(properties.x6c_, properties.x70_);
      const CRelAngle angle = CRelAngle::FromDegrees(mRandom.RangeF(properties.x64_, properties.x68_));
      const CTransform4f& listener = CAudioManager::GetListenerTransform();
      const CVector3f direction = CVector3f::Slerp(listener.GetColumn(2), -listener.GetColumn(0), angle);
      parameters.mTransform.SetTranslation(direction * distance + CAudioManager::GetListenerTransform().GetColumn(3));
    }
  }
  mHandle = (*mSound)->Play(parameters);
  if (Properties< SLdrSound >().x96_) {
    mHandle.MarkAsMusic();
  } else if (AllowAmbientRegions() && mHandle.IsLooped() && !mRegions.empty()) {
    mHandle.MarkAsContinuesThroughPlayerRespawn();
  }
  const int routingMode = properties.mSoundRoutingSettings.mSoundRoutingMode;
  if (properties.x90_ ? routingMode == kRoutingMode_InWorld || routingMode == 1 : !properties.x91_) {
    const float min = properties.x90_ ? properties.mSoundRoutingSettings.x4_ : properties.x44_;
    const float max = properties.x90_ ? properties.mSoundRoutingSettings.x8_ : properties.x48_;
    if (!(__builtin_fabsf(max) < 1e-05f) && max > min) {
      mHandle.Set3DMinMaxDistance(min, max);
    }
  }
  if (properties.x97_) {
    mHandle.MakeRetronomeMusicForChannel(0);
  }
  if (mHandle.HasActiveMetaSamples()) {
    mRecorder.ListenToAudioHandle(mHandle);
  } else {
    mListenLater = true;
  }
  mHandle.SetUserCenterChannelUsage(AsReal(properties.x4c_));
}

rstl::single_ptr< ISlot > CSoundGOC::ConnectToRetronomeSignal(FRetronomeCallback callback, float offset,
                                                              ulong eventTypes) {
  rstl::single_ptr< ISlot > connection = mRecorder.ConnectListener(callback, offset, eventTypes);
  UpdateThinkHandle();
  return connection;
}

int CSoundGOC::ModulateByMusicVolume(int volume) { return int(float(volume) / 127.f); }

bool CSoundGOC::HasTransformation() const {
  const SLdrSound& properties = Properties< SLdrSound >();
  if (properties.x90_) {
    const int mode = properties.mSoundRoutingSettings.mSoundRoutingMode;
    return mode == 1 || mode == 3 || mode == kRoutingMode_InWorld;
  }
  return !properties.x91_ || properties.x92_;
}

void CSoundGOC::OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (event.GetSystemEvent() == kSSE_Rhythm) {
    const CMIDIEvent::TRhythm rhythm = event.GetRhythm();
    if (rhythm.Has(kSR_FirstBeat)) {
      mBeatsCounted = 0;
      mWaitsForFirstBeat = false;
    }
    if (rhythm.Has(ESequenceRhythm(Properties< SLdrSound >().mSequenceRhythm))) {
      ++mBeatsCounted;
      if (!mWaitsForFirstBeat && mBeatsLeft != 0 && --mBeatsLeft == 0) {
        PlaySound(mgr, 0.f);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CSoundGOC)
COMPONENT_SIZE(CSoundGOC)
