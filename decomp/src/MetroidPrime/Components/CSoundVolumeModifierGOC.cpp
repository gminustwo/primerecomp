#include "MetroidPrime/Components/CSoundVolumeModifierGOC.hpp"

#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioSamplerGOC.hpp"
#include "MetroidPrime/Components/CSampleBankHintGOC.hpp"
#include "MetroidPrime/Components/CSimpleSoundGOC.hpp"
#include "MetroidPrime/Components/CSoundGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundVolumeModifier.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_Reset = {0xe29557be};
static const NScriptMsg::EScriptEvent skSE_ReachedBeginning = {0x08718c3d};
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0xe94f1b9a};
static const NScriptMsg::EScriptLink skTargetLink = {0x48fcbcf5};

COMPONENT_CASTS_SOURCE(CSoundVolumeModifierGOC, 0xc03cd39d)

CSoundVolumeModifierGOC::CSoundVolumeModifierGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CSoundVolumeModifierGOC::Think)
, mUseExternalTime(false) {
  ResetTimeMgr(Properties< SLdrSoundVolumeModifier >());
}

COMPONENT_TYPE_SOURCE(CSoundVolumeModifierGOC, 0xc03cd39d)

COMPONENT_INTERFACE_SOURCE(CSoundVolumeModifierGOC, 0xc03cd39d)

void CSoundVolumeModifierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x14e7686e:
    OnAction_ResetAndStart(mgr, msg);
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
  case 0x8efddd2e:
    OnAction_Stop(mgr, msg);
    break;
  case 0x9e0c22b3:
    OnAction_Start(mgr, msg);
    break;
  case 0xade20d55:
    OnAction_SetDirectionBackwards(mgr, msg);
    break;
  case 0xb174be71:
    OnAction_SetToInitialVolume(mgr, msg);
    break;
  case 0xe29557be:
    OnAction_Reset(mgr, msg);
    break;
  case 0xe6ef6f43:
    OnAction_SetDirectionForwards(mgr, msg);
    break;
  case 0xe9b3c5eb:
    OnAction_ReverseDirection(mgr, msg);
    break;
  case 0xf16a0548:
    OnAction_SetToFinalVolume(mgr, msg);
    break;
  }
}

void CSoundVolumeModifierGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CSoundVolumeModifierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CSoundVolumeModifierGOC::~CSoundVolumeModifierGOC() {}

void CSoundVolumeModifierGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start();
  }
}

void CSoundVolumeModifierGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Stop();
  }
}

void CSoundVolumeModifierGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
  }
}

void CSoundVolumeModifierGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
    Start();
  }
}

void CSoundVolumeModifierGOC::OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Forward);
  }
}

void CSoundVolumeModifierGOC::OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Backward);
  }
}

void CSoundVolumeModifierGOC::OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(mTime.GetDirection() == CTimePlaybackManager::kD_Forward ? CTimePlaybackManager::kD_Backward
                                                                                : CTimePlaybackManager::kD_Forward);
  }
}

void CSoundVolumeModifierGOC::OnAction_SetToInitialVolume(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndVolume(mgr, Properties< SLdrSoundVolumeModifier >().mSpline.GetMinTime());
    Stop();
  }
}

void CSoundVolumeModifierGOC::OnAction_SetToFinalVolume(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndVolume(mgr, Properties< SLdrSoundVolumeModifier >().mSpline.GetMaxTime());
    Stop();
  }
}

NScriptMsg::EScriptAction CSoundVolumeModifierGOC::GetResetAction() { return skSA_Reset; }

void CSoundVolumeModifierGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrSoundVolumeModifier >().mSpline.GetKnots().empty()) {
    return;
  }
  switch (mTime.Update(dt)) {
  case CTimePlaybackManager::kR_ReachedBeginning:
    UpdateThinkStatus();
    QueueScriptMsgs(skSE_ReachedBeginning, mgr);
    break;
  case CTimePlaybackManager::kR_ReachedEnd:
    UpdateThinkStatus();
    QueueScriptMsgs(skSE_ReachedEnd, mgr);
    break;
  default:
    break;
  }
  SetNewTimeAndVolume(mgr, mTime.GetTime());
}

void CSoundVolumeModifierGOC::ResetTimeMgr(const SLdrSoundVolumeModifier& properties) {
  mTime = CTimePlaybackManager(CTimePlaybackManager::EPlaying(properties.x40_), CTimePlaybackManager::kD_Forward,
                               CTimePlaybackManager::ELoop(properties.x41_), properties.mSpline.GetMinTime(),
                               properties.mSpline.GetMaxTime());
}

void CSoundVolumeModifierGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateModifyTargets(mgr);
  if (IsReallyActiveButForLayer()) {
    SetVolumeForTime(mgr, Properties< SLdrSoundVolumeModifier >().mSpline.GetMinTime());
  }
  UpdateThinkStatus();
}

void CSoundVolumeModifierGOC::UpdateModifyTargets(CStateManager& mgr) {
  mTargets.clear();
  rstl::vector< EComponentInterfaceType > types;
  types.reserve(4);
  types.push_back(EComponentInterfaceType(0xfdd83489));
  types.push_back(EComponentInterfaceType(0xb6ec1a51));
  types.push_back(EComponentInterfaceType(0x079e2181));
  types.push_back(EComponentInterfaceType(0xdc777c06));
  FindLinkedComponentsPrioritized(mgr.GetObjectManager(), skTargetLink, types, mTargets);
}

void CSoundVolumeModifierGOC::SetVolumeForTime(CStateManager& mgr, float time) {
  float volume = Properties< SLdrSoundVolumeModifier >().mSpline.EvaluateAt(time, nullptr);
  if (close_enough(volume, 0.f)) {
    volume = 0.f;
  }
  if (close_enough(volume, 1.f)) {
    volume = 1.f;
  }
  HandleNewVolume(mgr, volume);
}

float CSoundVolumeModifierGOC::GetSplineValueAtCurrentTime() const {
  return Properties< SLdrSoundVolumeModifier >().mSpline.EvaluateAt(mTime.GetTime(), nullptr);
}

void CSoundVolumeModifierGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(IsReallyActive() && mTime.IsPlaying() && !mUseExternalTime);
}

void CSoundVolumeModifierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkStatus(); }

void CSoundVolumeModifierGOC::SetPhase(CStateManager& mgr, float phase) {
  if (IsReallyActive()) {
    switch (mTime.SetPhase(phase)) {
    case CTimePlaybackManager::kR_ReachedBeginning:
      UpdateThinkStatus();
      QueueScriptMsgs(skSE_ReachedBeginning, mgr);
      break;
    case CTimePlaybackManager::kR_ReachedEnd:
      UpdateThinkStatus();
      QueueScriptMsgs(skSE_ReachedEnd, mgr);
      break;
    default:
      break;
    }
    SetVolumeForTime(mgr, mTime.GetTime());
  }
}

void CSoundVolumeModifierGOC::SetUseExternalTime(const CStateManager& mgr, bool use) {
  mUseExternalTime = use;
  UpdateThinkStatus();
}

void CSoundVolumeModifierGOC::Start() {
  mTime.SetPlaying(true);
  UpdateThinkStatus();
}

void CSoundVolumeModifierGOC::Stop() {
  mTime.SetPlaying(false);
  mThinkSlot.SetActive(false);
}

void CSoundVolumeModifierGOC::Reset(CStateManager& mgr) {
  SetNewTimeAndVolume(mgr, 0.f);
  mTime.SetDirection(CTimePlaybackManager::kD_Forward);
}

void CSoundVolumeModifierGOC::SetNewTimeAndVolume(CStateManager& mgr, float time) {
  mTime.SetTime(time);
  SetVolumeForTime(mgr, mTime.GetTime());
  UpdateThinkStatus();
}

void CSoundVolumeModifierGOC::HandleNewVolume(CStateManager& mgr, float volume) {
  for (const TUniqueId& id : mTargets) {
    if (CGameObjectComponent* target = mgr.ObjectManager().ComponentById(id)) {
      switch (uint(target->GetComponentType())) {
      case 0xb6ec1a51:
        static_cast< CSimpleSoundGOC* >(target)->SetVolume(volume);
        break;
      case 0xcf9e2373:
        static_cast< CSampleBankHintGOC* >(target)->SetVolume(mgr, volume);
        break;
      case 0xdc777c06:
        static_cast< CAudioSamplerGOC* >(target)->SetVolume(volume);
        break;
      case 0xfdd83489:
        static_cast< CSoundGOC* >(target)->SetVolume(volume);
        break;
      }
    }
  }
}

COMPONENT_CONSTRUCT(CSoundVolumeModifierGOC)
COMPONENT_SIZE(CSoundVolumeModifierGOC)
