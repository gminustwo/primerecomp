#include "MetroidPrime/Components/CSoundFilterModifierGOC.hpp"

#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSimpleSoundGOC.hpp"
#include "MetroidPrime/Components/CSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundFilterModifier.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_Reset = {0x343106bd};
static const NScriptMsg::EScriptEvent skSE_ReachedBeginning = {0xd18bd149};
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0x055efb83};
static const NScriptMsg::EScriptLink skTargetLink = {0x352104fe};

COMPONENT_CASTS_SOURCE(CSoundFilterModifierGOC, 0x512a3ee4)

CSoundFilterModifierGOC::CSoundFilterModifierGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CSoundFilterModifierGOC::Think)
, mUseExternalTime(false) {
  ResetTimeMgr(Properties< SLdrSoundFilterModifier >());
}

COMPONENT_TYPE_SOURCE(CSoundFilterModifierGOC, 0x512a3ee4)

void CSoundFilterModifierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x343106bd:
    OnAction_Reset(mgr, msg);
    break;
  case 0x3ba4c92d:
    OnAction_Stop(mgr, msg);
    break;
  case 0x40aadcca:
    OnAction_ReverseDirection(mgr, msg);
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
  case 0x81c98766:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xa78519a6:
    OnAction_SetDirectionBackwards(mgr, msg);
    break;
  case 0xacdbe29d:
    OnAction_SetDirectionForwards(mgr, msg);
    break;
  case 0xb73ff364:
    OnAction_SetToInitialCutoff(mgr, msg);
    break;
  case 0xcc30b3da:
    OnAction_SetToFinalCutoff(mgr, msg);
    break;
  case 0xda8bd7a0:
    OnAction_Start(mgr, msg);
    break;
  }
}

void CSoundFilterModifierGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CSoundFilterModifierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CSoundFilterModifierGOC::~CSoundFilterModifierGOC() {}

void CSoundFilterModifierGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start();
  }
}

void CSoundFilterModifierGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Stop();
  }
}

void CSoundFilterModifierGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
  }
}

void CSoundFilterModifierGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
    Start();
  }
}

void CSoundFilterModifierGOC::OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Forward);
  }
}

void CSoundFilterModifierGOC::OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Backward);
  }
}

void CSoundFilterModifierGOC::OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(mTime.GetDirection() == CTimePlaybackManager::kD_Forward ? CTimePlaybackManager::kD_Backward
                                                                                : CTimePlaybackManager::kD_Forward);
  }
}

void CSoundFilterModifierGOC::OnAction_SetToInitialCutoff(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndCutoff(mgr, GetSpline().GetMinTime());
    Stop();
  }
}

void CSoundFilterModifierGOC::OnAction_SetToFinalCutoff(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndCutoff(mgr, GetSpline().GetMaxTime());
    Stop();
  }
}

NScriptMsg::EScriptAction CSoundFilterModifierGOC::GetResetAction() { return skSA_Reset; }

void CSoundFilterModifierGOC::Think(CStateManager& mgr, float dt) {
  if (GetSpline().GetKnots().empty()) {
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
  SetNewTimeAndCutoff(mgr, mTime.GetTime());
}

void CSoundFilterModifierGOC::ResetTimeMgr(const SLdrSoundFilterModifier& properties) {
  mFilter = NAxal::ConvertFilterString(properties.x40_);
  mTime = CTimePlaybackManager(CTimePlaybackManager::EPlaying(properties.x90_), CTimePlaybackManager::kD_Forward,
                               CTimePlaybackManager::ELoop(properties.x91_), GetSpline().GetMinTime(),
                               GetSpline().GetMaxTime());
}

void CSoundFilterModifierGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateModifyTargets(mgr);
  if (IsReallyActiveButForLayer()) {
    SetCutoffForTime(mgr, GetSpline().GetMinTime());
  }
  UpdateThinkStatus();
}

void CSoundFilterModifierGOC::UpdateModifyTargets(CStateManager& mgr) {
  mTargets.clear();
  rstl::vector< EComponentInterfaceType > types;
  types.reserve(3);
  types.push_back(EComponentInterfaceType(0xfdd83489));
  types.push_back(EComponentInterfaceType(0xb6ec1a51));
  types.push_back(EComponentInterfaceType(0x079e2181));
  FindLinkedComponentsPrioritized(mgr.GetObjectManager(), skTargetLink, types, mTargets);
}

void CSoundFilterModifierGOC::SetCutoffForTime(CStateManager& mgr, float time) {
  float cutoff = GetSpline().EvaluateAt(time, nullptr);
  if (close_enough(cutoff, 0.f)) {
    cutoff = 0.f;
  }
  if (close_enough(cutoff, 1.f)) {
    cutoff = 1.f;
  }
  HandleNewCutoff(mgr, cutoff);
}

// The one with frequencies, or with a filter in the properties the one with how much of it.
const CMayaSpline& CSoundFilterModifierGOC::GetSpline() const {
  return mFilter.mType == NAxal::kFT_None ? Properties< SLdrSoundFilterModifier >().x8_ : Properties< SLdrSoundFilterModifier >().x58_;
}

void CSoundFilterModifierGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(IsReallyActive() && mTime.IsPlaying() && !mUseExternalTime);
}

void CSoundFilterModifierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkStatus(); }

void CSoundFilterModifierGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index, const TTags& tags) {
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
    SetCutoffForTime(mgr, mTime.GetTime());
  }
}

void CSoundFilterModifierGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    SetUseExternalTime(mgr, driven == kED_Yes);
  }
}

void CSoundFilterModifierGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    CSoundFilterModifierGOC::SetPhase(mgr, 0.f, OriginatorOf(*this), CDataEnumValue::Invalid(), -1, tags);
  }
}

void CSoundFilterModifierGOC::SetUseExternalTime(const CStateManager& mgr, bool use) {
  mUseExternalTime = use;
  UpdateThinkStatus();
}

void CSoundFilterModifierGOC::Start() {
  mTime.SetPlaying(true);
  UpdateThinkStatus();
}

void CSoundFilterModifierGOC::Stop() {
  mTime.SetPlaying(false);
  mThinkSlot.SetActive(false);
}

void CSoundFilterModifierGOC::Reset(CStateManager& mgr) {
  SetNewTimeAndCutoff(mgr, 0.f);
  mTime.SetDirection(CTimePlaybackManager::kD_Forward);
}

void CSoundFilterModifierGOC::SetNewTimeAndCutoff(CStateManager& mgr, float time) {
  mTime.SetTime(time);
  SetCutoffForTime(mgr, mTime.GetTime());
  UpdateThinkStatus();
}

void CSoundFilterModifierGOC::HandleNewCutoff(CStateManager& mgr, float cutoff) {
  NAxal::SFilterSettings filter;
  if (mFilter.mType == NAxal::kFT_None) {
    const int frequency = int(cutoff);
    filter = frequency != -1 ? NAxal::SFilterSettings(NAxal::kFT_LowPassOnePole, frequency, 0.f, 0.f)
                                   : NAxal::SFilterSettings();
  } else {
    filter = mFilter.ComputeFade(cutoff, NAxal::GetSampleRate());
  }
  for (const TUniqueId& id : mTargets) {
    if (CGameObjectComponent* target = mgr.ObjectManager().ComponentById(id)) {
      if (CSoundGOC* sound = CSoundGOC::CastToPtr(target)) {
        sound->SetVoiceFilter(filter);
      } else if (CSimpleSoundGOC* simple = CSimpleSoundGOC::CastToPtr(target)) {
        simple->SetVoiceFilter(filter);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CSoundFilterModifierGOC)
COMPONENT_SIZE(CSoundFilterModifierGOC)
