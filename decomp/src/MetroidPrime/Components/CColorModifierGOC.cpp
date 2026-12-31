#include "MetroidPrime/Components/CColorModifierGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorModifier.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skReset = {0xefea363b};
static const NScriptMsg::EScriptEvent skReachedBeginning = {0x6832bfc0};
static const NScriptMsg::EScriptEvent skReachedEnd = {0x84507813};
static const NScriptMsg::EScriptLink skTargets = {0x1edcba75};

// How far a color is from the first to the second, with what is nearly one of them made exactly that.
// The game inlines it; the name is a guess.
static inline float ColorPhase(const SLdrColorModifier& properties, float time) {
  float phase = properties.mSpline.EvaluateAt(time, nullptr);
  if (close_enough(phase, 0.f)) {
    phase = 0.f;
  }
  if (close_enough(phase, 1.f)) {
    phase = 1.f;
  }
  return phase;
}

COMPONENT_CASTS_SOURCE(CColorModifierGOC, 0xb85d6790)

COMPONENT_TYPE_SOURCE(CColorModifierGOC, 0xb85d6790)

COMPONENT_INTERFACE_SOURCE(CColorModifierGOC, 0xb85d6790)

void CColorModifierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1f651f7c:
    OnAction_SetDirectionForwards(mgr, msg);
    break;
  case 0x28585b3b:
    OnAction_SetTimeAndUpdate(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x33f000c2:
    OnAction_SetTimeAndStart(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x342d28aa:
    OnAction_SetToEndColor(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x46767619:
    OnAction_Stop(mgr, msg);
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
  case 0x8f393533:
    OnAction_SetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x9cf5f95b:
    OnAction_Start(mgr, msg);
    break;
  case 0xb612d3c1:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xd03fb6e2:
    OnAction_SetDirectionBackwards(mgr, msg);
    break;
  case 0xd677e62c:
    OnAction_ReverseDirection(mgr, msg);
    break;
  case 0xe8d4c0b3:
    OnAction_SetTimeAndStop(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xefea363b:
    OnAction_Reset(mgr, msg);
    break;
  case 0xfd95cba7:
    OnAction_SetToInitialColor(mgr, msg);
    break;
  }
}

void CColorModifierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CColorModifierGOC::CColorModifierGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CColorModifierGOC::Think)
, mStartColor(CColor4f::ScaleRGB(Properties< SLdrColorModifier >().x8_, Properties< SLdrColorModifier >().x160_))
, mEndColor(CColor4f::ScaleRGB(Properties< SLdrColorModifier >().x18_, Properties< SLdrColorModifier >().x164_))
, mPlaybackRate(1.f)
, mUseExternalTime(false) {
  ResetTimeMgr(Properties< SLdrColorModifier >());
}

CColorModifierGOC::~CColorModifierGOC() {}

void CColorModifierGOC::OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Forward);
  }
}

void CColorModifierGOC::OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Backward);
  }
}

void CColorModifierGOC::OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(mTime.GetDirection() == CTimePlaybackManager::kD_Forward ? CTimePlaybackManager::kD_Backward
                                                                                : CTimePlaybackManager::kD_Forward);
  }
}

void CColorModifierGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Stop();
  }
}

void CColorModifierGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start();
  }
}

void CColorModifierGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
  }
}

void CColorModifierGOC::OnAction_SetToInitialColor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndColor(mgr, 0.f);
    Stop();
  }
}

void CColorModifierGOC::OnAction_SetToEndColor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetNewTimeAndColor(mgr, Properties< SLdrColorModifier >().mSpline.GetMaxTime());
    Stop();
  }
}

void CColorModifierGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
    Start();
  }
}

void CColorModifierGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTime.SetTime(payload.mValue);
    SetNewTimeAndColor(mgr, mTime.GetTime());
  }
}

void CColorModifierGOC::OnAction_SetTimeAndUpdate(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    CheckToSendEvents(mgr, mTime.SetTime(payload.mValue));
    SetNewTimeAndColor(mgr, mTime.GetTime());
  }
}

void CColorModifierGOC::OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    OnAction_SetTimeAndUpdate(mgr, msg, payload);
    OnAction_Start(mgr, msg);
  }
}

void CColorModifierGOC::OnAction_SetTimeAndStop(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    OnAction_SetTimeAndUpdate(mgr, msg, payload);
    OnAction_Stop(mgr, msg);
  }
}

void CColorModifierGOC::Think(CStateManager& mgr, float dt) {
  const SLdrColorModifier& properties = Properties< SLdrColorModifier >();
  if (properties.mSpline.GetKnots().empty()) {
    return;
  }
  if (!Properties< SLdrColorModifier >().mColorModifierOptions.x10_) {
    dt = mgr.TimeDilation()->GetTimeStep();
  }
  CheckToSendEvents(mgr, mTime.Update(mPlaybackRate * dt));
  SetNewTimeAndColor(mgr, mTime.GetTime());
}

void CColorModifierGOC::ResetTimeMgr(const SLdrColorModifier& properties) {
  const SLdrColorModifierOptions& options = properties.mColorModifierOptions;
  mTime = CTimePlaybackManager(CTimePlaybackManager::EPlaying(options.x8_), CTimePlaybackManager::kD_Forward,
                               CTimePlaybackManager::ELoop(options.xe_), 0.f, properties.mSpline.GetMaxTime());
}

NScriptMsg::EScriptAction CColorModifierGOC::GetResetAction() { return skReset; }

void CColorModifierGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkStatus();
}

void CColorModifierGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(IsReallyActive() && mTime.IsPlaying() && !mUseExternalTime);
}

void CColorModifierGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (!IsReallyActiveButForLayer()) {
    return;
  }
  const SLdrColorModifierOptions& options = Properties< SLdrColorModifier >().mColorModifierOptions;
  if (options.xf_) {
    if (options.xc_) {
      HandleNewColor(mgr, Properties< SLdrColorModifier >().mColorGradient.EvaluateAt(1.f));
      return;
    }
  } else if (options.xb_) {
    HandleNewColor(mgr, mEndColor);
    return;
  }

  float time;
  if (options.xf_ ? options.xa_ : options.x9_) {
    // Anywhere from the beginning.
    time = CMath::FastMin(CMath::FastMax(0.f, options.x4_), mTime.GetMaxTime());
    if (time > 0.f) {
      time = EntityGOC()->GetArea()->Random().RangeF(0.f, time);
    }
  } else if (options.xd_) {
    // Anywhere from a given time.
    time = CMath::FastMin(CMath::FastMax(0.f, options.x4_), mTime.GetMaxTime() - options.x0_);
    if (time > 0.f) {
      time = EntityGOC()->GetArea()->Random().RangeF(0.f, time);
    }
    time = options.x0_ + time;
  } else {
    return;
  }
  mTime.SetTime(CMath::FastMin(CMath::FastMax(0.f, time), mTime.GetMaxTime()));
  HandleNewColorForTime(mgr, mTime.GetTime());
}

void CColorModifierGOC::HandleNewColor(CStateManager& mgr, const CColor4f& color) {
  NColorModifierUtils::ApplyNewColor(mgr, color, GetColorModifierMode(), *this, skTargets);
}

void CColorModifierGOC::HandleNewColorForTime(CStateManager& mgr, float time) {
  HandleNewColor(mgr, GetColorForTime(time));
}

void CColorModifierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkStatus(); }

void CColorModifierGOC::Stop() {
  mTime.SetPlaying(false);
  mThinkSlot.SetActive(false);
}

void CColorModifierGOC::Start() {
  mTime.SetPlaying(true);
  UpdateThinkStatus();
}

void CColorModifierGOC::Reset(CStateManager& mgr) {
  SetNewTimeAndColor(mgr, 0.f);
  mTime.SetDirection(CTimePlaybackManager::kD_Forward);
}

void CColorModifierGOC::SetNewTimeAndColor(CStateManager& mgr, float time) {
  mTime.SetTime(time);
  HandleNewColorForTime(mgr, mTime.GetTime());
  UpdateThinkStatus();
}

void CColorModifierGOC::CheckToSendEvents(CStateManager& mgr, CTimePlaybackManager::EResult result) {
  switch (result) {
  case CTimePlaybackManager::kR_ReachedBeginning:
    UpdateThinkStatus();
    QueueScriptMsgs(skReachedBeginning, mgr);
    break;
  case CTimePlaybackManager::kR_ReachedEnd:
    UpdateThinkStatus();
    QueueScriptMsgs(skReachedEnd, mgr);
    break;
  default:
    break;
  }
}

void CColorModifierGOC::HandleColorEffect(CStateManager& mgr, IRenderMethod::EColorEffect effect,
                                          const CColor4f& color) {
  NGOCIter::CLinkedObjectRange objects = LinkedObjectRange(mgr.ObjectManager(), skTargets, nullptr);
  NColorModifierUtils::ApplyColorEffect(mgr, objects, effect, color);
}

CColor4f CColorModifierGOC::GetColorForTime(float time) const {
  const float phase = ColorPhase(Properties< SLdrColorModifier >(), time);
  const SLdrColorModifier& properties = Properties< SLdrColorModifier >();
  return properties.mColorModifierOptions.xf_ ? properties.mColorGradient.EvaluateAt(phase)
                                              : CColor4f::Lerp(mStartColor, mEndColor, phase);
}

void CColorModifierGOC::SetUseExternalTime(bool use) {
  mUseExternalTime = use;
  UpdateThinkStatus();
}

void CColorModifierGOC::SetPhase(CStateManager& mgr, float phase) {
  CheckToSendEvents(mgr, mTime.SetPhase(phase));
  HandleNewColorForTime(mgr, mTime.GetTime());
}

float CColorModifierGOC::GetSplineValueAtCurrentTime() const {
  return Properties< SLdrColorModifier >().mSpline.EvaluateAt(mTime.GetTime(), nullptr);
}

CColor4f CColorModifierGOC::GetColorAtCurrentTime() const { return GetColorForTime(mTime.GetTime()); }

NColorModifierUtils::EMode CColorModifierGOC::GetColorModifierMode() const {
  return NColorModifierUtils::EMode(Properties< SLdrColorModifier >().mColorModifierMode);
}

COMPONENT_CONSTRUCT(CColorModifierGOC)
COMPONENT_SIZE(CColorModifierGOC)
