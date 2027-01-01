#include "MetroidPrime/Components/CAudioPluginEffectGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NAcousticEffectBoundsUtils.hpp"
#include "MetroidPrime/NAudioEffectParameters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffect.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "rstl/algorithm.hpp"

static NScriptMsg::EScriptEvent skListenerEntered = {0x98b1c848};
static NScriptMsg::EScriptEvent skListenerLeft = {0xda5ffd1c};
static NScriptMsg::EScriptEvent skStartedByListener = {0xc38eed7d};
static NScriptMsg::EScriptEvent skStoppedByListener = {0x390ba9f9};
static NScriptMsg::EScriptEvent skStarted = {0xd00bc967};
static NScriptMsg::EScriptEvent skStopped = {0xf1ba0601};

COMPONENT_CASTS_SOURCE(CAudioPluginEffectGOC, 0x57312ed0)

COMPONENT_TYPE_SOURCE(CAudioPluginEffectGOC, 0x57312ed0)

COMPONENT_INTERFACE_SOURCE(CAudioPluginEffectGOC, 0x57312ed0)

static inline NAxal::SAudioBusCommand BusCommandOf(const SLdrAudioPluginEffect& properties, uint effect) {
  NAxal::TAudioBusses busses;
  for (const uchar bus : properties.mAudioBusSelectionSettings.x10_) {
    busses.set(bus);
  }
  NAxal::SAudioBusCommand command;
  command.mBusses = busses;
  command.mWithBussesBelow = int(properties.mAudioBusSelectionSettings.mAudioBusSettingsApplyMode) == 0;
  command.mAllOthers = properties.mAudioBusSelectionSettings.x3c_;
  command.mMute = false;
  command.mSeparateVolume = false;
  command.mPriority = 50;
  command.mFadeInTime = properties.mAudioPluginEffectOptionSettings.mAudioPluginEffectActivationSettings.x0_;
  command.mFadeOutTime = properties.mAudioPluginEffectOptionSettings.mAudioPluginEffectActivationSettings.x4_;
  command.mVolume = 0.f;
  command.mFilter = NAxal::SFilterSettings();
  command.mSharedFilter = NAxal::SFilterSettings();
  command.mWet = AsReal(properties.mAudioPluginEffectVolumeSettings.x0_);
  command.mDry = AsReal(properties.mAudioPluginEffectVolumeSettings.x4_);
  command.mPitch = 1.f;
  command.mAcousticEffect = effect;
  command.mVoiceEffect = uint(-1);
  return command;
}

CAudioPluginEffectGOC::CAudioPluginEffectGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAudioPluginEffectGOC::Think)
, mProcessSlot(*this, &CAudioPluginEffectGOC::Process)
, mTransformSlot(*this, &CAudioPluginEffectGOC::TransformChanged)
, mProcessor(NAxal::EEffectProcessor(Properties< SLdrAudioPluginEffect >().mEffectProcessor))
, mContribution(NAudioEffectParameters::ConvertChannelContribution(
      Properties< SLdrAudioPluginEffect >().mChannelContributionModifiers))
, mHasEffect(false)
, mHasBusCommand(false)
, mStarted(false)
, mWantsToStart(Properties< SLdrAudioPluginEffect >()
                    .mAudioPluginEffectOptionSettings.mAudioPluginEffectActivationSettings.x8_)
, mListenerInside(false)
, mOverrides(0)
, mBusCommand(BusCommandOf(Properties< SLdrAudioPluginEffect >(), uint(-1)))
, mReverbField(0) {
  ConvertScriptData();
}

CAudioPluginEffectGOC::~CAudioPluginEffectGOC() {}

void CAudioPluginEffectGOC::ConvertScriptData() {
  const SLdrAudioPluginEffect& properties = Properties< SLdrAudioPluginEffect >();
  mBusCommand = BusCommandOf(properties, uint(-1));
  mBusCommand.mAcousticEffect = EffectId();
  mEffects.clear();
  mEffects.reserve(ulong(long(properties.xa8_.size())));
  mEffectTypes.clear();
  mEffectTypes.reserve(ulong(long(mEffects.capacity())));
  mReverbField = 0;
  for (const SLdrAudioPluginEffectSettings& settings : Properties< SLdrAudioPluginEffect >().xa8_) {
    if (settings.x63c_) {
      continue;
    }
    const NAxal::EEffectType type = NAxal::EEffectType(settings.mAcousticEffectType);
    mEffectTypes.push_back(type);
    mEffects.emplace_back(NAxal::EEffectType(settings.mAcousticEffectType),
                          NAudioEffectParameters::ConvertDelay(settings.mDelaySettings),
                          NAudioEffectParameters::ConvertReverb(settings.mReverbSettings),
                          NAudioEffectParameters::ConvertReverbI3DL2(settings.mReverbI3DL2Settings),
                          NAudioEffectParameters::ConvertCompressor(settings.mCompressorSettings),
                          NAudioEffectParameters::ConvertFilter(settings.mBiquadFilterSettings),
                          NAudioEffectParameters::ConvertMeter(settings.mSoundLevelMeterSettings),
                          NAudioEffectParameters::ConvertLimiter(settings.mLimiterSettings));
    if (int(settings.mAcousticEffectType) == NAxal::kET_ReverbField) {
      if (mReverbField == 0) {
        mReverbField = mEffectTypes.size();
      } else {
        // Only one.
        mEffectTypes.pop_back();
        mEffects.pop_back();
      }
    }
  }
}

void CAudioPluginEffectGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mProcessSlot.Disconnect();
  mThinkSlot.Disconnect();
  mTransformSlot.Disconnect();
  const uint id = EffectId();
  if (mHasBusCommand) {
    CAudioManager::RemoveAudioBusCommand(id);
    mHasBusCommand = false;
  }
  if (mOverrides != 0) {
    CAudioManager::RemoveAudioBusOverrides(id);
    mOverrides = 0;
  }
  RemoveEffect();
}

void CAudioPluginEffectGOC::OnAction_StartEffects(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mWantsToStart = true;
    StartEffect(mgr, msg.GetOriginator());
  } else if (Properties< SLdrAudioPluginEffect >()
                 .mAudioPluginEffectOptionSettings.mAudioPluginEffectActivationSettings.x9_) {
    mWantsToStart = true;
  }
}

void CAudioPluginEffectGOC::OnAction_StopEffects(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopEffect(mgr, msg.GetOriginator());
  } else if (!Properties< SLdrAudioPluginEffect >()
                  .mAudioPluginEffectOptionSettings.mAudioPluginEffectActivationSettings.x9_) {
    return;
  }
  mWantsToStart = false;
}

void CAudioPluginEffectGOC::OnAction_MuteEffect(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrIntActionPayload& payload) {
  if (IsReallyActive() && payload.x8_ >= 0 && payload.x8_ <= mEffectTypes.size()) {
    CAudioManager::MuteAcousticEffectChainLink(EffectId(), uint(payload.x8_), true);
  }
}

void CAudioPluginEffectGOC::OnAction_UnMuteEffect(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrIntActionPayload& payload) {
  if (IsReallyActive() && payload.x8_ >= 0 && payload.x8_ <= mEffectTypes.size()) {
    CAudioManager::MuteAcousticEffectChainLink(EffectId(), uint(payload.x8_), false);
  }
}

void CAudioPluginEffectGOC::Think(CStateManager& mgr, float dt) {
  const uint id = EffectId();
  if (mHasEffect && !mStarted && !CAudioManager::HasAudioBusCommand(id)) {
    RemoveEffect(); // it has faded out
    UpdateSlots();
  }
  if (!IsReallyActive() || int(mBounds.mMode) != 0) {
    return;
  }
  const SLdrAcousticEffectBounds& settings =
      Properties< SLdrAudioPluginEffect >().mAudioPluginEffectOptionSettings.mAcousticEffectBounds;
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  const CVector3f listener = CAudioManager::GetListenerTransform().GetTranslation();
  if (mFadeInShape.IsPointInside(listener) || mBounds.FindCollisionShape(listener) != nullptr) {
    if (!mListenerInside) {
      mListenerInside = true;
      QueueScriptMsgs(skListenerEntered, mgr, originator);
    }
  } else if (mListenerInside) {
    mListenerInside = false;
    QueueScriptMsgs(skListenerLeft, mgr, originator);
  }
  if (mStarted) {
    if (!mListenerInside && settings.x3d_) {
      StopEffect(mgr, originator);
      QueueScriptMsgs(skStoppedByListener, mgr, originator);
      UpdateSlots();
    }
  } else if (mListenerInside && settings.x3c_) {
    if (mHasEffect && CAudioManager::SalvageAudioBusCommand(id)) {
      mHasBusCommand = true;
      mStarted = true;
      QueueScriptMsgs(skStarted, mgr, originator);
    } else {
      StartEffect(mgr, originator);
    }
    QueueScriptMsgs(skStartedByListener, mgr, originator);
    UpdateSlots();
  }
}

void CAudioPluginEffectGOC::Process(CStateManager& mgr, float dt) {
  if (mReverbField != 0) {
    CAudioManager::UpdateReverbFieldEffect(EffectId(), uint(mReverbField),
                                           CAudioManager::GetListenerReverbFieldParameters());
  }
}

void CAudioPluginEffectGOC::TransformChanged(const CEntityGOC& entity) { ComputeBounds(); }

bool CAudioPluginEffectGOC::ShouldThink() const {
  if (IsReallyActive() && int(Properties< SLdrAudioPluginEffect >()
                                  .mAudioPluginEffectOptionSettings.mAcousticEffectBounds.mAcousticEffectBoundsType) ==
                              0) {
    return true;
  }
  return mHasEffect && !mStarted;
}

bool CAudioPluginEffectGOC::ShouldProcess() const { return IsReallyActive() && mHasEffect && mReverbField != 0; }

void CAudioPluginEffectGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  ComputeBounds();
}

void CAudioPluginEffectGOC::ComputeBounds() {
  const SLdrAcousticEffectBounds& settings =
      Properties< SLdrAudioPluginEffect >().mAudioPluginEffectOptionSettings.mAcousticEffectBounds;
  mBounds = NAxal::SAcousticBounds(NAxal::SAcousticBounds::EMode(settings.mAcousticEffectBoundsType), settings.x0_);
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const NAxal::SAcousticShape shape(COBBox(placement.mTransform, HalfExtentsOf(placement)));
  if (settings.x10_.empty()) {
    mBounds.AddCollisionShape(shape);
    mBounds.AddUsageShape(shape);
  } else {
    const CVector3f& scale = placement.mScale;
    const rstl::vector< NAxal::SAcousticShape > shapes = NAcousticEffectBoundsUtils::GetAcousticBounds(
        settings, placement.mTransform,
        CVector3f(__builtin_fabsf(scale.GetX()), __builtin_fabsf(scale.GetY()), __builtin_fabsf(scale.GetZ())));
    mBounds.AddUsageShapes(shapes);
    if (settings.x3e_) {
      mBounds.AddCollisionShape(shape);
    } else {
      mBounds.AddCollisionShapes(shapes);
    }
  }
}

void CAudioPluginEffectGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (mWantsToStart && IsReallyActive()) {
    StartEffect(mgr, OriginatorOf(*this));
  }
}

void CAudioPluginEffectGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(ShouldThink());
  EntityGOC()->GetArea()->AfterThink().Connect(mProcessSlot);
  mProcessSlot.SetActive(ShouldProcess());
  if (int(Properties< SLdrAudioPluginEffect >()
              .mAudioPluginEffectOptionSettings.mAcousticEffectBounds.mAcousticEffectBoundsType) == 0) {
    EntityGOC()->TransformSignal().Connect(mTransformSlot);
    mTransformSlot.SetActive(true);
  }
}

void CAudioPluginEffectGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mWantsToStart && !mStarted) {
      StartEffect(mgr, msg.GetOriginator());
    }
  } else if (mStarted) {
    mWantsToStart = true;
    StopEffect(mgr, msg.GetOriginator());
  }
  UpdateSlots();
}

void CAudioPluginEffectGOC::StartEffect(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mgr.GetType() != NStateManager::kSMT_Game || mStarted) {
    return;
  }
  if (mBusCommand.mBusses.any() || mBusCommand.mAllOthers) {
    mHasBusCommand = CAudioManager::AddAudioBusCommand(mBusCommand.mAcousticEffect, mBusCommand,
                                                       EntityGOC()->GetInstanceData().mEditorId,
                                                       EntityGOC()->GetAreaAssetId());
  }
  if (!mEffects.empty()) {
    InstallEffect();
    CAudioManager::SetAcousticEffectCrossfadeShape(EffectId(), mFadeInShape);
    CAudioManager::SetAcousticEffectCrossfadeSpline(EffectId(), mFadeInCurve);
  }
  mStarted = true;
  QueueScriptMsgs(skStarted, mgr, originator);
  mProcessSlot.SetActive(ShouldProcess());
}

void CAudioPluginEffectGOC::StopEffect(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mgr.GetType() != NStateManager::kSMT_Game) {
    return;
  }
  const uint id = EffectId();
  // Else it goes when the bus command has faded out.
  if (mHasEffect && (!mHasBusCommand || __builtin_fabsf(mBusCommand.mFadeOutTime) < 0.00001f)) {
    CAudioManager::RemoveAcousticEffect(id);
    mHasEffect = false;
  }
  if (mHasBusCommand) {
    CAudioManager::RemoveAudioBusCommand(id);
    mHasBusCommand = false;
  }
  if (mStarted) {
    mStarted = false;
    QueueScriptMsgs(skStopped, mgr, originator);
  }
  UpdateSlots();
}

void CAudioPluginEffectGOC::InstallEffect() {
  if (!mHasEffect) {
    CAudioManager::AddAcousticEffectChain(mBusCommand.mAcousticEffect, mProcessor,
                                          Properties< SLdrAudioPluginEffect >().mAudioPluginEffectVolumeSettings.x8_,
                                          mEffects, mBounds, NAxal::EAudioEffectSplineType(-1), mContribution);
    mHasEffect = true;
  }
}

void CAudioPluginEffectGOC::RemoveEffect() {
  if (mHasEffect) {
    CAudioManager::RemoveAcousticEffect(EffectId());
    mHasEffect = false;
  }
}

void CAudioPluginEffectGOC::RegisterOverride(uint priority, NAxal::EAudioBusDriverPolicy policy) {
  if (mOverrides == 0) {
    CAudioManager::AddAudioBusOverride(EffectId(), priority, 0.f, 0.f, policy, mBusCommand.mBusses,
                                       mBusCommand.mBusses, EntityGOC()->GetInstanceData().mEditorId,
                                       EntityGOC()->GetAreaAssetId());
  }
  ++mOverrides;
}

void CAudioPluginEffectGOC::RemoveOverride() {
  if (mOverrides != 0 && --mOverrides == 0) {
    CAudioManager::RemoveAudioBusOverrides(EffectId());
  }
}

bool CAudioPluginEffectGOC::UpdateOverrideSendLevel(uint priority, float level) const {
  if (mOverrides != 0 && mHasBusCommand) {
    CAudioManager::UpdateAudioBusOverrideSend_dB(EffectId(), priority, mBusCommand.mBusses, level);
    return true;
  }
  return false;
}

bool CAudioPluginEffectGOC::UpdateOverrideDryLevel(uint priority, float level) const {
  if (mOverrides != 0 && mHasBusCommand) {
    CAudioManager::UpdateAudioBusOverrideDryLevel_dB(EffectId(), priority, mBusCommand.mBusses, level);
    return true;
  }
  return false;
}

bool CAudioPluginEffectGOC::UpdateReturnLevel(float level) const {
  if (mOverrides != 0 && mHasEffect) {
    CAudioManager::UpdateEffectReturnLevel(
        EffectId(), Properties< SLdrAudioPluginEffect >().mAudioPluginEffectVolumeSettings.x8_ + level);
    return true;
  }
  return false;
}

void CAudioPluginEffectGOC::SetFadeInShape(const COBBox& box) {
  mFadeInShape = NAxal::SAcousticShape(box);
  if (mHasEffect) {
    CAudioManager::SetAcousticEffectCrossfadeShape(EffectId(), mFadeInShape);
  }
}

void CAudioPluginEffectGOC::RemoveFadeInShape() {
  mFadeInShape = NAxal::SAcousticShape();
  if (mHasEffect) {
    CAudioManager::SetAcousticEffectCrossfadeShape(EffectId(), mFadeInShape);
  }
}

void CAudioPluginEffectGOC::SetFadeInCurve(const CMayaSpline& curve) {
  mFadeInCurve = curve;
  if (mHasEffect) {
    CAudioManager::SetAcousticEffectCrossfadeSpline(EffectId(), mFadeInCurve);
  }
}

bool CAudioPluginEffectGOC::HasSoundLevelMeter() const {
  return rstl::find(mEffectTypes.begin(), mEffectTypes.end(), NAxal::kET_SoundLevelMeter) != mEffectTypes.end();
}

float CAudioPluginEffectGOC::GetSoundLevel() const {
  const auto at = rstl::find(mEffectTypes.begin(), mEffectTypes.end(), NAxal::kET_SoundLevelMeter);
  if (at == mEffectTypes.end()) {
    return 0.f;
  }
  return CAudioManager::ReadSoundLevelMeter(EffectId(), uint(at - mEffectTypes.begin()) + 1);
}

void CAudioPluginEffectGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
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
  case 0xb72eb7b8:
    OnAction_UnMuteEffect(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xc833c444:
    OnAction_StopEffects(mgr, msg);
    break;
  case 0xcc62e4f8:
    OnAction_StartEffects(mgr, msg);
    break;
  case 0xf994447a:
    OnAction_MuteEffect(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

COMPONENT_CONSTRUCT(CAudioPluginEffectGOC)
COMPONENT_SIZE(CAudioPluginEffectGOC)
