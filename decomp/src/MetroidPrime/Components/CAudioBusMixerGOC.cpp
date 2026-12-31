#include "MetroidPrime/Components/CAudioBusMixerGOC.hpp"

#include "Kyoto/Audio/CAudioBusInstance.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusMixer.hpp"

static NScriptMsg::EScriptEvent skApplied = {0x2355c53b};
static NScriptMsg::EScriptEvent skRemoved = {0x13c78e61};

COMPONENT_CASTS_SOURCE(CAudioBusMixerGOC, 0x62913993)

COMPONENT_TYPE_SOURCE(CAudioBusMixerGOC, 0x62913993)

COMPONENT_INTERFACE_SOURCE(CAudioBusMixerGOC, 0x62913993)

CAudioBusMixerGOC::CAudioBusMixerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(*this, &CAudioBusMixerGOC::Think), mTime(0.f), mApplied(false) {
  mCommands.reserve(ulong(long(Properties< SLdrAudioBusMixer >().x8_.size())));
}

CAudioBusMixerGOC::~CAudioBusMixerGOC() {}

void CAudioBusMixerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CAudioBusMixerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrAudioBusMixer >().x38_) {
    ApplySettings(mgr);
  }
}

void CAudioBusMixerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  UnapplySettings(mgr);
  mThinkSlot.Disconnect();
}

void CAudioBusMixerGOC::OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg) {
  ApplySettings(mgr);
}

void CAudioBusMixerGOC::OnAction_RemoveSettings(CStateManager& mgr, const CScriptMsg& msg) {
  UnapplySettings(mgr);
}

void CAudioBusMixerGOC::Think(CStateManager& mgr, float dt) {
  mTime += dt;
  if (mApplied) {
    if (!(mTime >= Properties< SLdrAudioBusMixer >().x30_)) {
      return;
    }
    QueueScriptMsgs(skApplied, mgr);
  } else {
    if (!(mTime >= Properties< SLdrAudioBusMixer >().x34_)) {
      return;
    }
    QueueScriptMsgs(skRemoved, mgr);
  }
  mThinkSlot.SetActive(false);
}

void CAudioBusMixerGOC::ApplySettings(const CStateManager& mgr) {
  if (mApplied) {
    return;
  }
  LazyInitCommandVector();
  for (const NAxal::SAudioBusCommand& command : mCommands) {
    CAudioManager::AddAudioBusCommand(uint(GetUniqueId().Value()) + 0xff, command, EntityGOC()->GetInstanceData().mEditorId,
                                      EntityGOC()->GetAreaAssetId());
  }
  if (mSoloBusses.any()) {
    CAudioManager::ApplySoloToBuses(mSoloBusses, Properties< SLdrAudioBusMixer >().x30_);
  }
  mApplied = true;
  StartThinking(mgr);
}

void CAudioBusMixerGOC::UnapplySettings(const CStateManager& mgr) {
  if (!mApplied) {
    return;
  }
  while (CAudioManager::RemoveAudioBusCommand(uint(GetUniqueId().Value()) + 0xff)) {
  }
  if (mSoloBusses.any()) {
    CAudioManager::UnapplySoloToBuses(mSoloBusses, Properties< SLdrAudioBusMixer >().x34_);
  }
  mApplied = false;
  StartThinking(mgr);
}

void CAudioBusMixerGOC::StartThinking(const CStateManager& mgr) {
  mTime = 0.f;
  mThinkSlot.SetActive(true);
}

static inline NAxal::SAudioBusCommand CommandOf(uchar bus, const SLdrAudioBusSettings& settings, float fadeIn,
                                                float fadeOut) {
  NAxal::SAudioBusCommand command;
  command.mBusses.set(bus);
  command.mWithBussesBelow = true;
  command.mAllOthers = false;
  command.mMute = settings.x41_;
  command.mSeparateVolume = settings.x42_;
  command.mPriority = uint(settings.x30_);
  command.mFadeInTime = fadeIn;
  command.mFadeOutTime = fadeOut;
  command.mVolume = settings.x34_;
  command.mFilter = NAxal::ConvertFilterString(settings.x0_);
  command.mSharedFilter = NAxal::ConvertFilterString(settings.x18_);
  command.mWet = settings.x38_;
  command.mDry = 0.f;
  command.mPitch = NAxal::ConvertCentsToFrequencyMultiplier(float(int(settings.x3c_)));
  command.mAcousticEffect = uint(-1);
  command.mVoiceEffect = uint(-1);
  return command;
}

void CAudioBusMixerGOC::LazyInitCommandVector() {
  if (!mCommands.empty()) {
    return;
  }
  for (const SLdrAudioBusIdSettingsPair& pair : Properties< SLdrAudioBusMixer >().x8_) {
    const SLdrAudioBusSettings& settings = pair.mAudioBusSettings;
    if (settings.x34_ != 0.f || !settings.x0_.empty() || !settings.x18_.empty() || settings.x38_ != 0.f ||
        settings.x3c_ != 0 || settings.x41_ || settings.x42_) {
      mCommands.push_back(CommandOf(pair.x10_, settings, Properties< SLdrAudioBusMixer >().x30_,
                                    Properties< SLdrAudioBusMixer >().x34_));
    }
    if (settings.x40_) {
      if (const CAudioBusInstance* const bus = CAudioManager::GetAudioBusById(pair.x10_)) {
        mSoloBusses |= bus->GetBusses();
      }
    }
  }
}

void CAudioBusMixerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x664b24b8:
    OnAction_RemoveSettings(mgr, msg);
    break;
  case 0xb0e30fd5:
    OnAction_ApplySettings(mgr, msg);
    break;
  }
}

void CAudioBusMixerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAudioBusMixerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

COMPONENT_CONSTRUCT(CAudioBusMixerGOC)
COMPONENT_SIZE(CAudioBusMixerGOC)
