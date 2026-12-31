#include "MetroidPrime/Components/CGenericSplineControlGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergenceActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteria.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

static NScriptMsg::EScriptEvent skReachedTime = {0x76b9a40b};
static NScriptMsg::EScriptEvent skReachedBeginning = {0xea9f5b1a};
static NScriptMsg::EScriptEvent skReachedEnd = {0x6d13a268};
static NScriptMsg::EScriptLink skPhase = {0x59fe2848};
static const ETypedefInterfaceType skTimeCriteria = ETypedefInterfaceType(0xe8fc4979);

static inline CConvergence* MakeConvergence(const SLdrConvergence& data) {
  return data.mData.get() != nullptr ? LdrToConvergence(data) : nullptr;
}

static inline bool IsNear(float a, float b) {
  return __builtin_fabsf(a - b) < 1e-05f;
}

COMPONENT_CASTS_SOURCE(CGenericSplineControlGOC, 0xcc8f9ff2)

COMPONENT_TYPE_SOURCE(CGenericSplineControlGOC, 0xcc8f9ff2)

void CGenericSplineControlGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1412e5cd:
    OnAction_ResetToInitialTimeAndStop(mgr, msg);
    break;
  case 0x1bb7c110:
    OnAction_Start(mgr, msg);
    break;
  case 0x32c79ad4:
    OnAction_SetDeltaTimeScalarConvergence(mgr, msg, PayloadOf< SLdrConvergenceActionPayload >(msg));
    break;
  case 0x34690c59:
    OnAction_Reset(mgr, msg);
    break;
  case 0x3677d3c3:
    OnAction_ReverseDirection(mgr, msg);
    break;
  case 0x3931dad2:
    OnAction_ResetToInitialTimeAndStart(mgr, msg);
    break;
  case 0x402dc323:
    OnAction_SetDeltaTimeScalar(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x453abc2a:
    OnAction_SetDirectionForwards(mgr, msg);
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
  case 0x5f0c999c:
    OnAction_SetTimeAndUpdate(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x7ff1e774:
    OnAction_ResetToInitialTime(mgr, msg);
    break;
  case 0x8e364fc3:
    OnAction_SetDirectionBackwards(mgr, msg);
    break;
  case 0xad05e4fd:
    OnAction_Stop(mgr, msg);
    break;
  case 0xe1e545f3:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xe2e98eb4:
    OnAction_UpdatePhase(mgr, msg);
    break;
  case 0xf8d6f42c:
    OnAction_SetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

CGenericSplineControlGOC::CTimeManager::CTimeManager(const SLdrConvergence& convergence,
                                                     const CTimePlaybackManager& time)
: mConvergence(MakeConvergence(convergence))
, mTime(time)
, mExternallyDriven(false) {}

CTimePlaybackManager::EResult CGenericSplineControlGOC::CTimeManager::Update(float dt) {
  if (mConvergence.get() != nullptr) {
    mConvergence->Update(dt);
    mTime.SetTime(mConvergence->GetValue());
    dt = 0.f;
  }
  return mTime.Update(dt);
}

CTimePlaybackManager::EResult CGenericSplineControlGOC::CTimeManager::SetTime(float time) {
  const CTimePlaybackManager::EResult result = mTime.SetTime(time);
  if (mConvergence.get() != nullptr) {
    mConvergence->ResetToValue(mTime.GetTime());
  }
  return result;
}

CTimePlaybackManager::EResult CGenericSplineControlGOC::CTimeManager::SetPhase(float phase) {
  if (mConvergence.get() == nullptr) {
    return mTime.SetPhase(phase);
  }
  mConvergence->SetTarget(mTime.CalculateTimeForPhase(phase));
  return CTimePlaybackManager::kR_None;
}

void CGenericSplineControlGOC::CTimeManager::ResetTimeMgr(const SLdrGenericSplineControl& properties) {
  mTime = CTimePlaybackManager(CTimePlaybackManager::EPlaying(properties.xa8_), CTimePlaybackManager::kD_Forward,
                               CTimePlaybackManager::ELoop(properties.xa9_), 0.f, properties.mSpline.GetMaxTime());
  mConvergence.reset(MakeConvergence(properties.x40_));
  if (mConvergence.get() != nullptr) {
    mConvergence->ResetToValue(mTime.GetTime());
  }
}

void CGenericSplineControlGOC::CTimeManager::SetPlaying(bool playing) {
  mTime.SetPlaying(playing);
}

bool CGenericSplineControlGOC::CTimeManager::GetPlaying() const {
  return mTime.IsPlaying();
}

void CGenericSplineControlGOC::CTimeManager::SetPlaybackDirection(CTimePlaybackManager::EDirection direction) {
  mTime.SetDirection(direction);
}

void CGenericSplineControlGOC::CTimeManager::TogglePlaybackDirection() {
  mTime.SetDirection(mTime.GetDirection() == CTimePlaybackManager::kD_Forward ? CTimePlaybackManager::kD_Backward
                                                                              : CTimePlaybackManager::kD_Forward);
}

CTimePlaybackManager::EDirection CGenericSplineControlGOC::CTimeManager::GetPlaybackDirection() const {
  return mTime.GetDirection();
}

float CGenericSplineControlGOC::CTimeManager::GetTime() const {
  return mTime.GetTime();
}

float CGenericSplineControlGOC::CTimeManager::GetMinTime() const {
  return mTime.GetMinTime();
}

float CGenericSplineControlGOC::CTimeManager::GetMaxTime() const {
  return mTime.GetMaxTime();
}

inline bool CGenericSplineControlGOC::ShouldThink() const {
  return IsReallyActive() &&
         (mTimeManager.HasConvergence() || (mTimeManager.GetPlaying() && !mTimeManager.IsExternallyDriven()));
}

CGenericSplineControlGOC::CGenericSplineControlGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CGenericSplineControlGOC::Think)
, mTimeManager(Properties< SLdrGenericSplineControl >().x40_,
               CTimePlaybackManager(CTimePlaybackManager::EPlaying(Properties< SLdrGenericSplineControl >().xa8_),
                                    CTimePlaybackManager::kD_Forward,
                                    CTimePlaybackManager::ELoop(Properties< SLdrGenericSplineControl >().xa9_), 0.f,
                                    Properties< SLdrGenericSplineControl >().mSpline.GetMaxTime()))
, mDeltaTimeScalar(Properties< SLdrGenericSplineControl >().xa4_) {
  mTimeManager.SetTime(AsReal(Properties< SLdrGenericSplineControl >().xa0_));
  ResetDeltaTimeScalarConvergence();
}

CGenericSplineControlGOC::~CGenericSplineControlGOC() {}

void CGenericSplineControlGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mPhaseDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  mThinkSlot.Disconnect();
}

void CGenericSplineControlGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start();
  }
}

void CGenericSplineControlGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTimeManager.SetPlaying(false);
    UpdateThinkStatus();
  }
}

void CGenericSplineControlGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTimeManager.SetTime(0.f);
    mTimeManager.SetPlaybackDirection(CTimePlaybackManager::kD_Forward);
    mDeltaTimeScalar = Properties< SLdrGenericSplineControl >().xa4_;
    ResetDeltaTimeScalarConvergence();
  }
}

void CGenericSplineControlGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OnAction_Reset(mgr, msg);
    OnAction_Start(mgr, msg);
  }
}

void CGenericSplineControlGOC::OnAction_ResetToInitialTime(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTimeManager.SetTime(AsReal(Properties< SLdrGenericSplineControl >().xa0_));
    mDeltaTimeScalar = Properties< SLdrGenericSplineControl >().xa4_;
    ResetDeltaTimeScalarConvergence();
  }
}

void CGenericSplineControlGOC::OnAction_ResetToInitialTimeAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OnAction_ResetToInitialTime(mgr, msg);
    OnAction_Start(mgr, msg);
  }
}

void CGenericSplineControlGOC::OnAction_ResetToInitialTimeAndStop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OnAction_ResetToInitialTime(mgr, msg);
    OnAction_Stop(mgr, msg);
  }
}

void CGenericSplineControlGOC::OnAction_UpdatePhase(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mPhaseDriver.SetPhaseOnCachedEntries(mgr, *this, GetSplineValueAtCurrentTime(), msg.GetOriginator(), -1,
                                         CPhaseDriverUtil::TTags());
  }
}

void CGenericSplineControlGOC::OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTimeManager.SetPlaybackDirection(CTimePlaybackManager::kD_Forward);
  }
}

void CGenericSplineControlGOC::OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTimeManager.SetPlaybackDirection(CTimePlaybackManager::kD_Backward);
  }
}

void CGenericSplineControlGOC::OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTimeManager.TogglePlaybackDirection();
  }
}

void CGenericSplineControlGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTime(mgr, payload.mValue);
  }
}

void CGenericSplineControlGOC::OnAction_SetTimeAndUpdate(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTime(mgr, payload.mValue);
    UpdatePhaseResponders(mgr);
  }
}

void CGenericSplineControlGOC::OnAction_SetDeltaTimeScalar(CStateManager& mgr, const CScriptMsg& msg,
                                                           const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetDeltaTimeScalar(payload.mValue);
  }
}

void CGenericSplineControlGOC::OnAction_SetDeltaTimeScalarConvergence(CStateManager& mgr, const CScriptMsg& msg,
                                                                      const SLdrConvergenceActionPayload& payload) {
  if (IsReallyActive()) {
    SetDeltaTimeScalarConvergence(payload.mConvergence);
  }
}

void CGenericSplineControlGOC::Think(CStateManager& mgr, float dt) {
  const float from = mTimeManager.GetTime();
  if (Properties< SLdrGenericSplineControl >().mSpline.GetKnots().size() == 0) {
    return;
  }
  float scalar = mDeltaTimeScalar;
  if (mDeltaTimeScalarConvergence.get() != nullptr) {
    mDeltaTimeScalarConvergence->Update(dt);
    scalar = CMath::FastMax(0.f, mDeltaTimeScalarConvergence->GetValue());
  }
  const CTimePlaybackManager::EResult result = mTimeManager.Update(scalar * dt);
  switch (result) {
  case CTimePlaybackManager::kR_ReachedBeginning:
  case CTimePlaybackManager::kR_ReachedEnd:
    UpdateThinkStatus();
    CheckTimeRangeEvents(mgr, from, mTimeManager.GetTime(), result);
    break;
  case CTimePlaybackManager::kR_LoopedAtBeginning:
    UpdateThinkStatus();
    CheckTimeRangeEvents(mgr, from, 0.f, result);
    CheckTimeRangeEvents(mgr, mTimeManager.GetMaxTime(), mTimeManager.GetTime(), result);
    break;
  case CTimePlaybackManager::kR_LoopedAtEnd:
    UpdateThinkStatus();
    CheckTimeRangeEvents(mgr, from, mTimeManager.GetMaxTime(), result);
    CheckTimeRangeEvents(mgr, 0.f, mTimeManager.GetTime(), result);
    break;
  default:
    CheckTimeRangeEvents(mgr, from, mTimeManager.GetTime(), result);
    break;
  }
  UpdatePhaseRespondersIfNeeded(mgr);
}

void CGenericSplineControlGOC::ResetTimeMgr() {
  mTimeManager.ResetTimeMgr(Properties< SLdrGenericSplineControl >());
}

void CGenericSplineControlGOC::ResetDeltaTimeScalarConvergence() {
  SetDeltaTimeScalarConvergence(Properties< SLdrGenericSplineControl >().x70_);
}

void CGenericSplineControlGOC::SetDeltaTimeScalarConvergence(const SLdrConvergence& convergence) {
  mDeltaTimeScalarConvergence.reset(MakeConvergence(convergence));
  if (mDeltaTimeScalarConvergence.get() != nullptr) {
    mDeltaTimeScalarConvergence->SetInitialValue(Properties< SLdrGenericSplineControl >().xa4_);
    mDeltaTimeScalarConvergence->SetValue(mDeltaTimeScalar);
    mDeltaTimeScalarConvergence->SetTarget(mDeltaTimeScalar);
  }
}

void CGenericSplineControlGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkStatus();
}

void CGenericSplineControlGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(ShouldThink());
}

void CGenericSplineControlGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CachePhaseDrivenObjects(mgr);
}

void CGenericSplineControlGOC::CachePhaseDrivenObjects(CStateManager& mgr) {
  mPhaseDriver.ClearCachedEntries();
  mPhaseDriver.AddCacheEntriesByLink(mgr, *this, skPhase);
  if (IsReallyActive()) {
    mPhaseDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
    mPhaseDriver.ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
  }
}

void CGenericSplineControlGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mPhaseDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, IsReallyActive(), -1, CPhaseDriverUtil::TTags());
  if (IsReallyActive()) {
    mPhaseDriver.ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
  }
  UpdateThinkStatus();
}

void CGenericSplineControlGOC::Start() {
  mTimeManager.SetPlaying(true);
  UpdateThinkStatus();
}

void CGenericSplineControlGOC::SetDirection(CTimePlaybackManager::EDirection direction) {
  mTimeManager.SetPlaybackDirection(direction);
}

// Those between the two times, the first not included.
void CGenericSplineControlGOC::CheckTimeRangeEvents(CStateManager& mgr, float from, float to,
                                                    CTimePlaybackManager::EResult result) {
  const SConnectionRange connections = GetConnectionRange(skReachedTime, skTimeCriteria);
  const float first = to < from ? to : from;
  const float last = to < from ? from : to;
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrScriptedMotionReachedTimeEventCriteria& criteria =
        static_cast< const SLdrScriptedMotionReachedTimeEventCriteria& >(*it->mCriteria);
    const float time = AsReal(criteria.x8_);
    if (IsNear(from, time) || !(time >= first || IsNear(first, time)) || !(time <= last || IsNear(last, time))) {
      continue;
    }
    // Either way, or the one it goes.
    const int way = int(criteria.mScriptedMotionReachedTimeDirection);
    const CTimePlaybackManager::EDirection direction = mTimeManager.GetPlaybackDirection();
    if ((direction == CTimePlaybackManager::kD_Backward && (way == 0 || way == 2)) ||
        (direction == CTimePlaybackManager::kD_Forward && (way == 0 || way == 1))) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
    }
  }
  switch (result) {
  case CTimePlaybackManager::kR_ReachedBeginning:
    QueueScriptMsgs(skReachedBeginning, mgr);
    break;
  case CTimePlaybackManager::kR_ReachedEnd:
    QueueScriptMsgs(skReachedEnd, mgr);
    break;
  case CTimePlaybackManager::kR_LoopedAtEnd:
    QueueScriptMsgs(skReachedEnd, mgr);
    QueueScriptMsgs(skReachedBeginning, mgr);
    break;
  case CTimePlaybackManager::kR_LoopedAtBeginning:
    QueueScriptMsgs(skReachedBeginning, mgr);
    QueueScriptMsgs(skReachedEnd, mgr);
    break;
  default:
    break;
  }
}

// After a jump: only those for the very time.
void CGenericSplineControlGOC::CheckExactTimeEvents(CStateManager& mgr, EWasPlaying wasPlaying, float from,
                                                    CTimePlaybackManager::EResult result) {
  const SConnectionRange connections = GetConnectionRange(skReachedTime, skTimeCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrScriptedMotionReachedTimeEventCriteria& criteria =
        static_cast< const SLdrScriptedMotionReachedTimeEventCriteria& >(*it->mCriteria);
    const float time = AsReal(criteria.x8_);
    const int way = int(criteria.mScriptedMotionReachedTimeDirection);
    if (!IsNear(from, time) && IsNear(mTimeManager.GetTime(), time) && (way == 0 || way == 3)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
    }
  }
  if (wasPlaying == kWP_Yes) {
    if (result == CTimePlaybackManager::kR_ReachedBeginning) {
      QueueScriptMsgs(skReachedBeginning, mgr);
    } else if (result == CTimePlaybackManager::kR_ReachedEnd) {
      QueueScriptMsgs(skReachedEnd, mgr);
    }
  }
}

void CGenericSplineControlGOC::UpdatePhaseRespondersIfNeeded(CStateManager& mgr) {
  if (Properties< SLdrGenericSplineControl >().xaa_) {
    UpdatePhaseResponders(mgr);
  }
}

void CGenericSplineControlGOC::UpdatePhaseResponders(CStateManager& mgr) {
  const float phase = CMath::FastMin(CMath::FastMax(0.f, GetSplineValueAtCurrentTime()), 1.f);
  mPhaseDriver.SetPhaseOnCachedEntries(mgr, *this, phase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
}

void CGenericSplineControlGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                        const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    const float from = mTimeManager.GetTime();
    const EWasPlaying wasPlaying = EWasPlaying(mTimeManager.GetPlaying());
    const CTimePlaybackManager::EResult result = mTimeManager.SetPhase(phase);
    CheckExactTimeEvents(mgr, wasPlaying, from, result);
    mTimeManager.SetExternallyDriven();
    UpdateThinkStatus();
    UpdatePhaseRespondersIfNeeded(mgr);
  }
}

void CGenericSplineControlGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                   const CDataEnumValue& tag, int index, const TTags& tags) {}

void CGenericSplineControlGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  CGenericSplineControlGOC::SetPhase(mgr, 0.f, NScriptMsg::SOriginator(GetUniqueId()), tag, -1, tags);
}

float CGenericSplineControlGOC::GetSplineValueAtCurrentTime() const {
  return Properties< SLdrGenericSplineControl >().mSpline.EvaluateAt(mTimeManager.GetTime(), nullptr);
}

void CGenericSplineControlGOC::SetTime(CStateManager& mgr, float time) {
  const float from = mTimeManager.GetTime();
  const EWasPlaying wasPlaying = EWasPlaying(mTimeManager.GetPlaying());
  const CTimePlaybackManager::EResult result = mTimeManager.SetTime(time);
  UpdateThinkStatus();
  CheckExactTimeEvents(mgr, wasPlaying, from, result);
}

void CGenericSplineControlGOC::SetDeltaTimeScalar(float scalar) {
  if (scalar >= 0.f) {
    mDeltaTimeScalar = scalar;
    if (mDeltaTimeScalarConvergence.get() != nullptr) {
      mDeltaTimeScalarConvergence->SetTarget(scalar);
    }
  }
}

COMPONENT_CONSTRUCT(CGenericSplineControlGOC)
COMPONENT_SIZE(CGenericSplineControlGOC)
