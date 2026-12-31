#include "MetroidPrime/Components/CSoundPitchModifierGOC.hpp"

#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioSamplerGOC.hpp"
#include "MetroidPrime/Components/CSimpleSoundGOC.hpp"
#include "MetroidPrime/Components/CSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundPitchModifier.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_Reset = {0xc4fefaa7};
static const NScriptMsg::EScriptEvent skSE_ReachedBeginning = {0x6db4167d};
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0x5a8480f1};
static const NScriptMsg::EScriptLink skTargetLink = {0xfd89f126};

COMPONENT_CASTS_SOURCE(CSoundPitchModifierGOC, 0xd3fd952c)

CSoundPitchModifierGOC::CSoundPitchModifierGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CSoundPitchModifierGOC::Think)
, mUseExternalTime(false) {
  ResetTimeMgr(Properties< SLdrSoundPitchModifier >());
}

COMPONENT_TYPE_SOURCE(CSoundPitchModifierGOC, 0xd3fd952c)

void CSoundPitchModifierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x5792664:
    OnAction_ReverseDirection(mgr, msg);
    break;
  case 0x117d1cd7:
    OnAction_SetToInitialPitch(mgr, msg);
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
  case 0x5641302e:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6cee608e:
    OnAction_Stop(mgr, msg);
    break;
  case 0x7d01fcd1:
    OnAction_SetDirectionBackwards(mgr, msg);
    break;
  case 0x99d9e4bc:
    OnAction_SetToFinalPitch(mgr, msg);
    break;
  case 0xbbd1228f:
    OnAction_Start(mgr, msg);
    break;
  case 0xc4fefaa7:
    OnAction_Reset(mgr, msg);
    break;
  case 0xe5284d10:
    OnAction_SetDirectionForwards(mgr, msg);
    break;
  }
}

void CSoundPitchModifierGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CSoundPitchModifierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CSoundPitchModifierGOC::~CSoundPitchModifierGOC() {}

void CSoundPitchModifierGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start();
  }
}

void CSoundPitchModifierGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Stop();
  }
}

void CSoundPitchModifierGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
  }
}

void CSoundPitchModifierGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
    Start();
  }
}

void CSoundPitchModifierGOC::OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Forward);
  }
}

void CSoundPitchModifierGOC::OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Backward);
  }
}

void CSoundPitchModifierGOC::OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(mTime.GetDirection() == CTimePlaybackManager::kD_Forward ? CTimePlaybackManager::kD_Backward
                                                                                : CTimePlaybackManager::kD_Forward);
  }
}

void CSoundPitchModifierGOC::OnAction_SetToInitialPitch(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndPitch(mgr, Properties< SLdrSoundPitchModifier >().mSpline.GetMinTime());
    Stop();
  }
}

void CSoundPitchModifierGOC::OnAction_SetToFinalPitch(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndPitch(mgr, Properties< SLdrSoundPitchModifier >().mSpline.GetMaxTime());
    Stop();
  }
}

NScriptMsg::EScriptAction CSoundPitchModifierGOC::GetResetAction() { return skSA_Reset; }

void CSoundPitchModifierGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrSoundPitchModifier >().mSpline.GetKnots().empty()) {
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
  SetNewTimeAndPitch(mgr, mTime.GetTime());
}

void CSoundPitchModifierGOC::ResetTimeMgr(const SLdrSoundPitchModifier& properties) {
  mTime = CTimePlaybackManager(CTimePlaybackManager::EPlaying(properties.x40_), CTimePlaybackManager::kD_Forward,
                               CTimePlaybackManager::ELoop(properties.x41_), properties.mSpline.GetMinTime(),
                               properties.mSpline.GetMaxTime());
}

void CSoundPitchModifierGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateModifyTargets(mgr);
  if (IsReallyActiveButForLayer()) {
    SetPitchForTime(mgr, Properties< SLdrSoundPitchModifier >().mSpline.GetMinTime());
  }
  UpdateThinkStatus();
}

void CSoundPitchModifierGOC::UpdateModifyTargets(CStateManager& mgr) {
  mTargets.clear();
  rstl::vector< EComponentInterfaceType > types;
  types.reserve(3);
  types.push_back(EComponentInterfaceType(0xfdd83489));
  types.push_back(EComponentInterfaceType(0xb6ec1a51));
  types.push_back(EComponentInterfaceType(0xdc777c06));
  FindLinkedComponentsPrioritized(mgr.GetObjectManager(), skTargetLink, types, mTargets);
}

void CSoundPitchModifierGOC::SetPitchForTime(CStateManager& mgr, float time) {
  float pitch = Properties< SLdrSoundPitchModifier >().mSpline.EvaluateAt(time, nullptr);
  if (close_enough(pitch, 0.f)) {
    pitch = 0.f;
  }
  if (close_enough(pitch, 1.f)) {
    pitch = 1.f;
  }
  HandleNewPitch(mgr, pitch);
}

float CSoundPitchModifierGOC::GetSplineValueAtCurrentTime() const {
  return Properties< SLdrSoundPitchModifier >().mSpline.EvaluateAt(mTime.GetTime(), nullptr);
}

void CSoundPitchModifierGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(IsReallyActive() && mTime.IsPlaying() && !mUseExternalTime);
}

void CSoundPitchModifierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkStatus(); }

void CSoundPitchModifierGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    switch (mTime.SetPhase(phase)) {
    case CTimePlaybackManager::kR_ReachedBeginning:
      UpdateThinkStatus();
      QueueScriptMsgs(skSE_ReachedBeginning, mgr, originator);
      break;
    case CTimePlaybackManager::kR_ReachedEnd:
      UpdateThinkStatus();
      QueueScriptMsgs(skSE_ReachedEnd, mgr, originator);
      break;
    default:
      break;
    }
    SetPitchForTime(mgr, mTime.GetTime());
  }
}

void CSoundPitchModifierGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    SetUseExternalTime(mgr, driven == kED_Yes);
  }
}

void CSoundPitchModifierGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    CSoundPitchModifierGOC::SetPhase(mgr, 0.f, OriginatorOf(*this), CDataEnumValue::Invalid(), -1, tags);
  }
}

void CSoundPitchModifierGOC::SetUseExternalTime(const CStateManager& mgr, bool use) {
  if (IsReallyActive()) {
    mUseExternalTime = use;
    UpdateThinkStatus();
  }
}

void CSoundPitchModifierGOC::Start() {
  mTime.SetPlaying(true);
  UpdateThinkStatus();
}

void CSoundPitchModifierGOC::Stop() {
  mTime.SetPlaying(false);
  mThinkSlot.SetActive(false);
}

void CSoundPitchModifierGOC::Reset(CStateManager& mgr) {
  SetNewTimeAndPitch(mgr, 0.f);
  mTime.SetDirection(CTimePlaybackManager::kD_Forward);
}

void CSoundPitchModifierGOC::SetNewTimeAndPitch(CStateManager& mgr, float time) {
  mTime.SetTime(time);
  SetPitchForTime(mgr, mTime.GetTime());
  UpdateThinkStatus();
}

void CSoundPitchModifierGOC::HandleNewPitch(CStateManager& mgr, float pitch) {
  for (const TUniqueId& id : mTargets) {
    if (CGameObjectComponent* target = mgr.ObjectManager().ComponentById(id)) {
      switch (uint(target->GetComponentType())) {
      case 0xb6ec1a51:
        static_cast< CSimpleSoundGOC* >(target)->SetPitchBend(pitch);
        break;
      case 0xdc777c06:
        static_cast< CAudioSamplerGOC* >(target)->SetPitchWheel(pitch);
        break;
      case 0xfdd83489:
        static_cast< CSoundGOC* >(target)->SetPitchBend(pitch);
        break;
      }
    }
  }
}

COMPONENT_CONSTRUCT(CSoundPitchModifierGOC)
COMPONENT_SIZE(CSoundPitchModifierGOC)
