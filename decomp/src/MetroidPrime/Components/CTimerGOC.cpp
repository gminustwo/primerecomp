#include "MetroidPrime/Components/CTimerGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimer.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_TimeUp = {0x8b072938};
static const NScriptMsg::EScriptLink skPhaseLink = {0x59fdfea8};

COMPONENT_CASTS_SOURCE(CTimerGOC, 0x9e8a4940)

void CTimerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x126ce257:
    OnAction_SetTimeAndStart(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x28d66a04:
    OnAction_ResetTime(mgr, msg);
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
  case 0x69ad60b1:
    OnAction_Start(mgr, msg);
    break;
  case 0x877ed630:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0x9b69196d:
    OnAction_SetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xc8af8072:
    OnAction_Stop(mgr, msg);
    break;
  case 0xd40755d6:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xf064a088:
    OnAction_StopAndReset(mgr, msg);
    break;
  }
}

inline void CTimerGOC::UpdateThinkSlot() {
  mThinkSlot.SetActive(mRunning && IsReallyActive());
}

inline void CTimerGOC::Start(const NScriptMsg::SOriginator& originator) {
  mRunning = mTime >= 0.f;
  mOriginator = originator;
}

inline void CTimerGOC::SetTimeLeft(float time, CStateManager& mgr) {
  mTime = CMath::FastMax(0.f, time);
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), mOriginator, -1, CPhaseDriverUtil::TTags());
  }
}

void CTimerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil.reset();
  }
  mThinkSlot.Disconnect();
}

void CTimerGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start(msg.GetOriginator());
    UpdateThinkSlot();
  }
}

void CTimerGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRunning = false;
    UpdateThinkSlot();
  }
}

void CTimerGOC::OnAction_ResetTime(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(kS_Reset, mgr, msg.GetOriginator());
  }
}

void CTimerGOC::OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(kS_Reset | kS_Stop, mgr, msg.GetOriginator());
  }
}

void CTimerGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(kS_Reset | kS_Start, mgr, msg.GetOriginator());
  }
}

void CTimerGOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mRunning) {
    SetTimeLeft(0.f, mgr);
  }
}

void CTimerGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTimeLeft(payload.mValue, mgr);
  }
}

void CTimerGOC::OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTimeLeft(payload.mValue, mgr);
    Start(msg.GetOriginator());
    UpdateThinkSlot();
  }
}

CTimerGOC::CTimerGOC(SGOComponentInfo& info)
: ITimerGOC(info)
, mThinkSlot(*this, &CTimerGOC::Think)
, mTime(0.f)
, mRange(Properties< SLdrTimer >().x8_)
, mOriginator(info.mUniqueId)
, mRunning(false) {}

void CTimerGOC::Think(CStateManager& mgr, float dt) {
  if (!(mTime >= 0.f)) {
    return;
  }
  mTime -= Properties< SLdrTimer >().x12_ ? dt : mgr.TimeDilation()->GetTimeStep();
  if (!(mTime <= 0.f)) {
    return;
  }
  QueueScriptMsgs(skSE_TimeUp, mgr, mOriginator);
  if (Properties< SLdrTimer >().x11_) {
    const float over = mTime; // not above 0
    SetupTimer(kS_Reset, mgr, mOriginator);
    SetTimeLeft(over + mTime, mgr);
  } else {
    SetTimeLeft(0.f, mgr);
    mRunning = false;
    UpdateThinkSlot();
  }
}

CTimerGOC::~CTimerGOC() {}

void CTimerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
  SetupTimer(Properties< SLdrTimer >().x10_ ? kS_Reset | kS_Start : kS_Reset, mgr,
             NScriptMsg::SOriginator(GetUniqueId()));
}

void CTimerGOC::SetupTimer(uint flags, CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if ((flags & kS_Stop) != 0) {
    mRunning = false;
  }
  if ((flags & kS_Reset) != 0) {
    const SLdrTimer& properties = Properties< SLdrTimer >();
    mRange = properties.x8_ + EntityGOC()->GetArea()->Random().Float() * properties.xc_;
    mOriginator = originator;
    SetTimeLeft(mRange, mgr);
  }
  if ((flags & kS_Start) != 0) {
    Start(originator);
  }
  UpdateThinkSlot();
}

void CTimerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildPhaseUtil(mgr);
}

void CTimerGOC::RebuildPhaseUtil(CStateManager& mgr) {
  if (HasLinkedObject(mgr.GetObjectManager(), skPhaseLink)) {
    if (mPhaseUtil.get() == nullptr) {
      mPhaseUtil.reset(NEW CPhaseDriverUtil());
    }
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skPhaseLink);
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(
          mgr, *this, GetPhase(), NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform), -1,
          CPhaseDriverUtil::TTags());
    }
  } else if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CTimerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
    } else {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    }
  }
  UpdateThinkSlot();
}

void CTimerGOC::SetTime(float time, CStateManager& mgr) {
  SetTimeLeft(time, mgr);
}

float CTimerGOC::GetTime() const {
  return mTime;
}

float CTimerGOC::GetTimePercentage() const {
  return GetPhase();
}

float CTimerGOC::GetTimeRange() const {
  return mRange;
}

COMPONENT_TYPE_SOURCE(CTimerGOC, 0x9e8a4940)

COMPONENT_CONSTRUCT(CTimerGOC)
COMPONENT_SIZE(CTimerGOC)
