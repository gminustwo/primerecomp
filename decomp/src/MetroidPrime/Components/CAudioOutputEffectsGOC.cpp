#include "MetroidPrime/Components/CAudioOutputEffectsGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioOutputDeviceManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NAudioEffectParameters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioOutputEffects.hpp"

// One for each kind of output device. The names are guesses.
constexpr NScriptMsg::EScriptEvent kDevice0 = {0x9bc39f11};
constexpr NScriptMsg::EScriptEvent kDevice1 = {0xb3d79fb7};
constexpr NScriptMsg::EScriptEvent kDevice2 = {0xf4fe2de0};
constexpr NScriptMsg::EScriptEvent kDevice3 = {0x73b7b562};

// The name is a guess.
static void SendEffectsToDevice(NAxal::EOutputDevice device,
                                const TSLdrVector< SLdrAudioPluginEffectSettings >& effects) {
  CAudioOutputDeviceManager& devices = CAudioManager::mOutputDeviceManager;
  devices.ConfigureEffectChainBegin(effects.size());
  for (TSLdrVector< SLdrAudioPluginEffectSettings >::const_iterator it = effects.begin(); it != effects.end(); ++it) {
    if (it->x63c_) {
      continue;
    }
    switch (int(it->mAcousticEffectType)) {
    case 2:
      devices.AddEffect(NAudioEffectParameters::ConvertDelay(it->mDelaySettings));
      break;
    case 3:
      devices.AddEffect(NAudioEffectParameters::ConvertFilter(it->mBiquadFilterSettings));
      break;
    case 4:
      devices.AddEffect(NAudioEffectParameters::ConvertCompressor(it->mCompressorSettings));
      break;
    case 6:
      devices.AddEffect(NAudioEffectParameters::ConvertMeter(it->mSoundLevelMeterSettings));
      break;
    case 7:
      devices.AddEffect(NAudioEffectParameters::ConvertLimiter(it->mLimiterSettings));
      break;
    case 8:
      devices.AddEffect(NAudioEffectParameters::ConvertInterAuralCrosstalk(it->mInterAuralCrosstalkSettings));
      break;
    }
  }
  devices.ConfigureEffectChainEnd(device);
}

COMPONENT_CASTS_SOURCE(CAudioOutputEffectsGOC, 0xf6559cea)

CAudioOutputEffectsGOC::CAudioOutputEffectsGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAudioOutputEffectsGOC::~CAudioOutputEffectsGOC() {}

COMPONENT_TYPE_SOURCE(CAudioOutputEffectsGOC, 0xf6559cea)

COMPONENT_INTERFACE_SOURCE(CAudioOutputEffectsGOC, 0xf6559cea)

void CAudioOutputEffectsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x493a76bd:
    OnAction_QueryCurrentDevice(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x7f064ebb:
    OnAction_ApplySettings(mgr, msg);
    break;
  }
}

void CAudioOutputEffectsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAudioOutputEffectsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CAudioOutputEffectsGOC::OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendEffects();
  }
}

void CAudioOutputEffectsGOC::OnAction_QueryCurrentDevice(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    switch (CAudioManager::GetOutputDevice()) {
    case NAxal::kOD_0:
      QueueScriptMsgs(kDevice0, mgr, msg.GetOriginator());
      break;
    case NAxal::kOD_1:
      QueueScriptMsgs(kDevice1, mgr, msg.GetOriginator());
      break;
    case NAxal::kOD_2:
      QueueScriptMsgs(kDevice2, mgr, msg.GetOriginator());
      break;
    case NAxal::kOD_3:
      QueueScriptMsgs(kDevice3, mgr, msg.GetOriginator());
      break;
    }
  }
}

void CAudioOutputEffectsGOC::SendEffects() {
  const SLdrAudioOutputEffects& properties = Properties< SLdrAudioOutputEffects >();
  SendEffectsToDevice(NAxal::kOD_0, properties.x8_);
  SendEffectsToDevice(NAxal::kOD_2, properties.x30_);
  SendEffectsToDevice(NAxal::kOD_1, properties.x58_);
  SendEffectsToDevice(NAxal::kOD_3, properties.x80_);
}

COMPONENT_CONSTRUCT(CAudioOutputEffectsGOC)
COMPONENT_SIZE(CAudioOutputEffectsGOC)
