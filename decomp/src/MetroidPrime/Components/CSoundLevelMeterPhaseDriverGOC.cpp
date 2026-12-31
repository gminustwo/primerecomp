#include "MetroidPrime/Components/CSoundLevelMeterPhaseDriverGOC.hpp"

#include "Kyoto/Audio/CAudioBusInstance.hpp"
#include "Kyoto/Audio/CSoundLevelListener.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioPluginEffectGOC.hpp"
#include "MetroidPrime/Components/CDSPGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundLevelMeterPhaseDriver.hpp"

static NScriptMsg::EScriptLink skPhase = {0x87012b3e};
static NScriptMsg::EScriptLink skSource = {0x67da67ac};
static EComponentInterfaceType skEffectInterface = EComponentInterfaceType(0x57312ed0);
static EComponentInterfaceType skDSPInterface = EComponentInterfaceType(0xf7602744);

COMPONENT_CASTS_SOURCE(CSoundLevelMeterPhaseDriverGOC, 0x99dc9c6e)

COMPONENT_TYPE_SOURCE(CSoundLevelMeterPhaseDriverGOC, 0x99dc9c6e)

COMPONENT_INTERFACE_SOURCE(CSoundLevelMeterPhaseDriverGOC, 0x99dc9c6e)

CSoundLevelMeterPhaseDriverGOC::CSoundLevelMeterPhaseDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CSoundLevelMeterPhaseDriverGOC::Think)
, mSource(kInvalidUniqueId)
, mPhase(0.f)
, mHoldTime(0.f) {}

CSoundLevelMeterPhaseDriverGOC::~CSoundLevelMeterPhaseDriverGOC() {}

void CSoundLevelMeterPhaseDriverGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  ComputeAudioBuses();
}

void CSoundLevelMeterPhaseDriverGOC::ComputeAudioBuses() {
  const SLdrAudioBusSelectionSettings& settings =
      Properties< SLdrSoundLevelMeterPhaseDriver >().mAudioBusSelectionSettings;
  mBusses = CAudioManager::TBusses();
  for (const uchar id : settings.x10_) {
    if (id == 0) {
      continue;
    }
    mBusses.set(id);
    if (int(settings.mAudioBusSettingsApplyMode) == 0) {
      if (const CAudioBusInstance* const bus = CAudioManager::GetAudioBusById(id)) {
        mBusses |= bus->GetBusses();
      }
    }
  }
  if (settings.x3c_) {
    mBusses = ~mBusses;
  }
}

void CSoundLevelMeterPhaseDriverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildPhaseUtil(mgr);
  RebuildSoundLevelSource(mgr);
  mPhase = 0.f;
  mHoldTime = 0.f;
  if (IsReallyActive() && Properties< SLdrSoundLevelMeterPhaseDriver >().x5c_) {
    RegisterListener();
  }
  UpdatePhaseResponders(mgr);
  UpdateThinkHandle();
}

void CSoundLevelMeterPhaseDriverGOC::RebuildPhaseUtil(CStateManager& mgr) {
  if (mPhaseUtil.get() == nullptr) {
    mPhaseUtil.reset(NEW CPhaseDriverUtil());
  }
  if (HasLinkedObject(mgr.GetObjectManager(), skPhase)) {
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skPhase);
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
    }
  } else {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CSoundLevelMeterPhaseDriverGOC::RebuildSoundLevelSource(CStateManager& mgr) {
  mSource = kInvalidUniqueId;
  mSource = FindLinkedComponent(mgr.GetObjectManager(), skSource, skEffectInterface);
  if (mSource == kInvalidUniqueId) {
    mSource = FindLinkedComponent(mgr.GetObjectManager(), skSource, skDSPInterface);
  }
}

void CSoundLevelMeterPhaseDriverGOC::RegisterListener() {
  CAudioManager::mSoundLevelListener.Register(GetListenerId(), mBusses);
}

void CSoundLevelMeterPhaseDriverGOC::UnregisterListener() {
  CAudioManager::mSoundLevelListener.Unregister(GetListenerId());
}

uint CSoundLevelMeterPhaseDriverGOC::GetListenerId() const {
  return GetEntityUniqueId().GetRaw();
}

void CSoundLevelMeterPhaseDriverGOC::UpdatePhaseResponders(CStateManager& mgr) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
  }
}

void CSoundLevelMeterPhaseDriverGOC::UpdateThinkHandle() {
  mThinkSlot.SetActive(IsReallyActive() &&
                       (mSource != kInvalidUniqueId || Properties< SLdrSoundLevelMeterPhaseDriver >().x5c_));
}

void CSoundLevelMeterPhaseDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mPhaseUtil.get() != nullptr) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhase, msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
    }
    if (Properties< SLdrSoundLevelMeterPhaseDriver >().x5c_) {
      RegisterListener();
    }
  } else {
    if (mPhaseUtil.get() != nullptr) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    }
    if (Properties< SLdrSoundLevelMeterPhaseDriver >().x5c_) {
      UnregisterListener();
    }
  }
  UpdateThinkHandle();
}

void CSoundLevelMeterPhaseDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (Properties< SLdrSoundLevelMeterPhaseDriver >().x5c_) {
    UnregisterListener();
  }
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil.reset();
  }
}

void CSoundLevelMeterPhaseDriverGOC::Think(CStateManager& mgr, float dt) {
  const SLdrSoundLevelMeterPhaseDriver& properties = Properties< SLdrSoundLevelMeterPhaseDriver >();
  float level;
  if (properties.x5c_) {
    level = CAudioManager::mSoundLevelListener.QueryLevel(GetListenerId());
  } else if (const CAudioPluginEffectGOC* const effect =
                 CAudioPluginEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSource))) {
    level = effect->GetSoundLevel();
  } else if (const CDSPGOC* const dsp = CDSPGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSource))) {
    level = dsp->GetSoundLevel();
  } else {
    level = 1.f / 65535.f;
  }
  const float volume = NAxal::ConvertScaleToDb(level);
  const float min = float(properties.x48_);
  float phase = 1.f;
  if (volume < min) {
    phase = 0.f;
  } else if (!(volume > properties.x4c_)) {
    const float range = properties.x4c_ - min;
    if (range > 0.f) {
      phase = (volume - min) * FastReciprocalF(range);
    }
  }
  if (phase > mPhase) {
    if (properties.x50_ > 0.f) {
      phase = CMath::FastMin(phase, mPhase + dt * FastReciprocalF(properties.x50_));
    }
    mPhase = phase;
    mHoldTime = properties.x54_;
  } else if (phase < mPhase) {
    mHoldTime -= dt;
    if (mHoldTime < 0.f) {
      mHoldTime = 0.f;
      if (properties.x58_ > 0.f) {
        phase = CMath::FastMax(phase, mPhase - dt * FastReciprocalF(properties.x58_));
      }
      mPhase = phase;
    }
  }
  UpdatePhaseResponders(mgr);
}

void CSoundLevelMeterPhaseDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CSoundLevelMeterPhaseDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

COMPONENT_CONSTRUCT(CSoundLevelMeterPhaseDriverGOC)
COMPONENT_SIZE(CSoundLevelMeterPhaseDriverGOC)
