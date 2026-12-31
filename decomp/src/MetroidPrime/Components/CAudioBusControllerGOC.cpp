#include "MetroidPrime/Components/CAudioBusControllerGOC.hpp"

#include "Kyoto/Audio/CAudioBusInstance.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "MetroidPrime/AudioBusDriverUtils.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusController.hpp"
#include "rstl/vector.hpp"

static NScriptMsg::EScriptEvent skApplied = {0x719ce465};
static NScriptMsg::EScriptEvent skRemoved = {0x874d764};
static NScriptMsg::EScriptLink skVoiceEffect = {0x3c760e35};
static NScriptMsg::EScriptLink skAcousticEffect = {0xce85c7ee};

COMPONENT_CASTS_SOURCE(CAudioBusControllerGOC, 0x655c5175)

COMPONENT_TYPE_SOURCE(CAudioBusControllerGOC, 0x655c5175)

COMPONENT_INTERFACE_SOURCE(CAudioBusControllerGOC, 0x655c5175)

static inline NAxal::SAudioBusCommand CommandOf(const SLdrAudioBusController& properties) {
  CAudioManager::TBusses busses;
  for (const uchar bus : properties.x18_) {
    busses.set(bus);
  }
  NAxal::SAudioBusCommand command;
  command.mBusses = busses;
  command.mWithBussesBelow = int(properties.mAudioBusSettingsApplyMode) == 0;
  command.mAllOthers = properties.x94_;
  command.mMute = properties.x93_;
  command.mSeparateVolume = properties.x95_;
  command.mPriority = uint(properties.x7c_);
  command.mFadeInTime = properties.x74_;
  command.mFadeOutTime = properties.x78_;
  command.mVolume = properties.x80_;
  command.mFilter = NAxal::ConvertFilterString(properties.x40_);
  if (command.mFilter.mType == NAxal::kFT_None) {
    command.mFilter = LowPassAt(properties.x84_);
  }
  command.mSharedFilter = NAxal::ConvertFilterString(properties.x58_);
  command.mWet = AsReal(properties.x88_);
  command.mDry = 0.f;
  command.mPitch = NAxal::ConvertCentsToFrequencyMultiplier(float(properties.x8c_));
  command.mAcousticEffect = uint(-1);
  command.mVoiceEffect = uint(-1);
  return command;
}

CAudioBusControllerGOC::CAudioBusControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAudioBusControllerGOC::Think)
, mCommand(CommandOf(Properties< SLdrAudioBusController >()))
, mTime(0.f)
, mApplied(false)
, mWanted(Properties< SLdrAudioBusController >().x90_)
, mHasCommand(false) {}

CAudioBusControllerGOC::~CAudioBusControllerGOC() {}

void CAudioBusControllerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CAudioBusControllerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateCommandForLinks(mgr);
  if (mWanted && IsReallyActive()) {
    ApplySettings(mgr);
  }
}

void CAudioBusControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mWanted) {
      ApplySettings(mgr);
    }
  } else {
    UnapplySettings(mgr);
  }
}

void CAudioBusControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  UnapplySettings(mgr);
  mThinkSlot.Disconnect();
}

void CAudioBusControllerGOC::OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mWanted = true;
    ApplySettings(mgr);
  } else if (Properties< SLdrAudioBusController >().x91_) {
    mWanted = true;
  }
}

void CAudioBusControllerGOC::OnAction_RemoveSettings(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mWanted = false;
    UnapplySettings(mgr);
  } else if (Properties< SLdrAudioBusController >().x91_) {
    mWanted = false;
  }
}

void CAudioBusControllerGOC::OnAction_ForceStopSounds(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ForceStopSounds(NAudioManager::EReasonForStoppingSounds(0));
  }
}

void CAudioBusControllerGOC::OnAction_ForceStopSoundsForPlayerRespawn(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ForceStopSounds(NAudioManager::EReasonForStoppingSounds(1));
  }
}

void CAudioBusControllerGOC::ForceStopSounds(NAudioManager::EReasonForStoppingSounds reason) {
  CAudioManager::ForceStopAllSounds(CAudioManager::GetAllAffectedBusses(mCommand), reason);
}

void CAudioBusControllerGOC::ApplySolo() {
  if (Properties< SLdrAudioBusController >().x92_) {
    LazyInitBusesAffectedBySolo();
    CAudioManager::ApplySoloToBuses(mSoloBusses, Properties< SLdrAudioBusController >().x74_);
  }
}

void CAudioBusControllerGOC::UnapplySolo() {
  if (Properties< SLdrAudioBusController >().x92_) {
    CAudioManager::UnapplySoloToBuses(mSoloBusses, Properties< SLdrAudioBusController >().x78_);
  }
}

void CAudioBusControllerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CAudioBusControllerGOC::Think(CStateManager& mgr, float dt) {
  mTime += dt;
  if (mApplied) {
    if (mTime >= Properties< SLdrAudioBusController >().x74_) {
      QueueScriptMsgs(skApplied, mgr);
      mThinkSlot.SetActive(false);
    }
  } else if (mTime >= Properties< SLdrAudioBusController >().x78_) {
    QueueScriptMsgs(skRemoved, mgr);
    mThinkSlot.SetActive(false);
  }
}

void CAudioBusControllerGOC::UpdateCommandForLinks(CStateManager& mgr) {
  rstl::vector< TUniqueId > acoustic;
  FindLinkedComponents(mgr.GetObjectManager(), skAcousticEffect, EComponentInterfaceType(0xf7602744), acoustic);
  if (acoustic.size() == 1) {
    mCommand.mAcousticEffect = acoustic[0].Value();
  }
  rstl::vector< TUniqueId > voice;
  FindLinkedComponents(mgr.GetObjectManager(), skVoiceEffect, EComponentInterfaceType(0x24d9d323), voice);
  if (voice.size() == 1) {
    mCommand.mVoiceEffect = voice[0].Value();
  }
}

void CAudioBusControllerGOC::ApplySettings(const CStateManager& mgr) {
  if (mApplied) {
    return;
  }
  if (!mCommand.IsNothing()) {
    mHasCommand = CAudioManager::AddAudioBusCommand(uint(GetUniqueId().Value()) + 0xff, mCommand,
                                                    EntityGOC()->GetInstanceData().mEditorId, EntityGOC()->GetAreaAssetId());
  }
  ApplySolo();
  mApplied = true;
  StartThinking(mgr);
}

void CAudioBusControllerGOC::UnapplySettings(const CStateManager& mgr) {
  if (!mApplied) {
    return;
  }
  if (mHasCommand) {
    CAudioManager::RemoveAudioBusCommand(uint(GetUniqueId().Value()) + 0xff);
    mHasCommand = false;
  }
  UnapplySolo();
  mApplied = false;
  StartThinking(mgr);
}

void CAudioBusControllerGOC::StartThinking(const CStateManager& mgr) {
  mTime = 0.f;
  mThinkSlot.SetActive(true);
}

void CAudioBusControllerGOC::LazyInitBusesAffectedBySolo() {
  if (mSoloBusses.any()) {
    return;
  }
  switch (int(Properties< SLdrAudioBusController >().mAudioBusSettingsApplyMode)) {
  case 0:
    for (const uchar id : Properties< SLdrAudioBusController >().x18_) {
      if (const CAudioBusInstance* const bus = CAudioManager::GetAudioBusById(id)) {
        mSoloBusses |= bus->GetBusses();
      }
    }
    break;
  case 1:
    for (const uchar id : Properties< SLdrAudioBusController >().x18_) {
      mSoloBusses.set(id);
    }
    break;
  }
}

void CAudioBusControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x106f4c2a:
    OnAction_ApplySettings(mgr, msg);
    break;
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
  case 0x6cc14693:
    OnAction_RemoveSettings(mgr, msg);
    break;
  case 0xa32f4a03:
    OnAction_ForceStopSoundsForPlayerRespawn(mgr, msg);
    break;
  case 0xa5159f79:
    OnAction_ForceStopSounds(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CAudioBusControllerGOC)
COMPONENT_SIZE(CAudioBusControllerGOC)
