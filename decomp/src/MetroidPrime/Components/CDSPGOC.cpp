#include "MetroidPrime/Components/CDSPGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NAudioEffectParameters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDSP.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Entered = {0x56330f5c};
static const NScriptMsg::EScriptEvent skSE_Left = {0xe973e9f1};

COMPONENT_CASTS_SOURCE(CDSPGOC, 0xf7602744)

CDSPGOC::CDSPGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CDSPGOC::Think)
, mProperties(NAxal::EEffectType(Properties< SLdrDSP >().mAcousticEffectType),
              NAudioEffectParameters::ConvertDelay(Properties< SLdrDSP >().mDelaySettings),
              NAudioEffectParameters::ConvertReverb(Properties< SLdrDSP >().mReverbSettings),
              NAudioEffectParameters::ConvertReverbI3DL2(Properties< SLdrDSP >().mReverbI3DL2Settings),
              NAudioEffectParameters::ConvertCompressor(Properties< SLdrDSP >().mCompressorSettings),
              NAudioEffectParameters::ConvertFilter(Properties< SLdrDSP >().mBiquadFilterSettings),
              NAudioEffectParameters::ConvertMeter(Properties< SLdrDSP >().mSoundLevelMeterSettings),
              NAudioEffectParameters::ConvertLimiter(Properties< SLdrDSP >().mLimiterSettings))
, mContribution(NAudioEffectParameters::ConvertChannelContribution(Properties< SLdrDSP >().mChannelContributionModifiers))
, mStarted(Properties< SLdrDSP >().x98c_) {}

COMPONENT_TYPE_SOURCE(CDSPGOC, 0xf7602744)

COMPONENT_INTERFACE_SOURCE(CDSPGOC, 0xf7602744)

void CDSPGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x472c78b5:
    OnAction_StopEffect(mgr, msg);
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
  case 0xf0de7113:
    OnAction_StartEffect(mgr, msg);
    break;
  }
}

void CDSPGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CDSPGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  StopEffect(mgr);
}

CDSPGOC::~CDSPGOC() {}

void CDSPGOC::OnAction_StartEffect(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StartEffect(mgr);
  }
}

void CDSPGOC::OnAction_StopEffect(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopEffect(mgr);
  }
}

void CDSPGOC::Think(CStateManager& mgr, float dt) {
  const SLdrDSP& properties = Properties< SLdrDSP >();
  if (properties.mAcousticBounds.mAcousticBoundsType != 0) {
    return;
  }
  if (properties.x98d_ && !mStarted) {
    const CVector3f listener = CAudioManager::GetListenerTransform().GetTranslation();
    if (mBounds->FindCollisionShape(listener) != nullptr) {
      StartEffect(mgr);
      QueueScriptMsgs(skSE_Entered, mgr);
    }
  }
  if (Properties< SLdrDSP >().x98e_ && mStarted) {
    const CVector3f listener = CAudioManager::GetListenerTransform().GetTranslation();
    if (mBounds->FindCollisionShape(listener) == nullptr) {
      StopEffect(mgr);
      QueueScriptMsgs(skSE_Left, mgr);
    }
  }
}

void CDSPGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const SLdrAcousticBounds& bounds = Properties< SLdrDSP >().mAcousticBounds;
  mBounds.emplace(NAxal::SAcousticBounds::EMode(bounds.mAcousticBoundsType), bounds.x0_);
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const CVector3f extents = HalfExtentsOf(placement);
  const NAxal::SAcousticShape shape(CAABox(placement.mTranslation - extents, placement.mTranslation + extents),
                                    placement.mTransform);
  mBounds->AddCollisionShape(shape);
  mBounds->AddUsageShape(shape);
}

void CDSPGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (mStarted && IsReallyActive()) {
    StartEffect(mgr);
  }
}

void CDSPGOC::StartEffect(CStateManager& mgr) {
  if (mgr.GetType() == NStateManager::kSMT_Game) {
    const SLdrDSP& properties = Properties< SLdrDSP >();
    CAudioManager::AddAcousticEffect(ushort(GetUniqueId().GetRaw()), NAxal::EEffectProcessor(properties.mEffectProcessor),
                                     AsReal(properties.x97c_), mProperties, *mBounds,
                                     NAxal::EAudioEffectSplineType(properties.mAudioEffectSplineType), mContribution);
    mStarted = true;
  }
}

void CDSPGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (mStarted) {
    if (active) {
      StartEffect(mgr);
    } else {
      StopEffect(mgr);
      mStarted = true;
    }
  }
  mThinkSlot.SetActive(active);
}

void CDSPGOC::StopEffect(CStateManager& mgr) {
  if (mgr.GetType() == NStateManager::kSMT_Game && mStarted) {
    CAudioManager::RemoveAcousticEffect(ushort(GetUniqueId().GetRaw()));
    mStarted = false;
  }
}

float CDSPGOC::GetSoundLevel() const {
  if (Properties< SLdrDSP >().mAcousticEffectType == 6) {
    return CAudioManager::ReadSoundLevelMeter(ushort(GetUniqueId().GetRaw()), 1);
  }
  return 0.f;
}

COMPONENT_CONSTRUCT(CDSPGOC)
COMPONENT_SIZE(CDSPGOC)
