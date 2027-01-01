#include "MetroidPrime/Components/CRealNumberDriverGOC.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRealValueRelayGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealNumberDriver.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Relay = {0xff67c7d2};
static const EComponentInterfaceType skRealValueInterface = EComponentInterfaceType(0xd0a9b682);

COMPONENT_CASTS_SOURCE(CRealNumberDriverGOC, 0xd81ef16f)

CRealNumberDriverGOC::~CRealNumberDriverGOC() {}

COMPONENT_TYPE_SOURCE(CRealNumberDriverGOC, 0xd81ef16f)

COMPONENT_INTERFACE_SOURCE(CRealNumberDriverGOC, 0xd81ef16f)

void CRealNumberDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1cd210e:
    OnAction_SetTimeAndStart(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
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
  case 0xa436c654:
    OnAction_SetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xa77669a4:
    OnAction_Start(mgr, msg);
    break;
  case 0xafa7a9ba:
    OnAction_StopAndReset(mgr, msg);
    break;
  case 0xd1cd9262:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xd8055d7d:
    OnAction_Stop(mgr, msg);
    break;
  case 0xe3ec888a:
    OnAction_Reset(mgr, msg);
    break;
  }
}

void CRealNumberDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CRealNumberDriverGOC::CRealNumberDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CRealNumberDriverGOC::Think)
, mRelay(kInvalidUniqueId)
, mTime(Properties< SLdrRealNumberDriver >().mSpline.GetMinTime())
, mRunning(Properties< SLdrRealNumberDriver >().x40_) {}

void CRealNumberDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
  mRelay = FindLinkedComponent(mgr.GetObjectManager(), skSL_Relay, skRealValueInterface);
  if (CRealValueRelayGOC* const relay = const_cast< CRealValueRelayGOC* >(GetRealValueRelayGOC(mgr))) {
    relay->SetExternallyDriven(mgr, IRealValueResponderGOC::kED_No, -1, IRealValueResponderGOC::TTags());
  }
  SetupTimer(mgr, Properties< SLdrRealNumberDriver >().x40_ ? kTC_Reset | kTC_Start : kTC_Reset);
}

void CRealNumberDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(mRunning && IsReallyActive());
}

void CRealNumberDriverGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(mgr, kTC_Start);
  }
}

void CRealNumberDriverGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(mgr, kTC_Stop);
  }
}

void CRealNumberDriverGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(mgr, kTC_Reset);
  }
}

void CRealNumberDriverGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(mgr, kTC_Reset | kTC_Start);
  }
}

void CRealNumberDriverGOC::OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupTimer(mgr, kTC_Reset | kTC_Stop);
  }
}

void CRealNumberDriverGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTime(payload.mValue, mgr);
  }
}

void CRealNumberDriverGOC::OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg,
                                                    const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetupTimer(mgr, kTC_Start);
    SetTime(payload.mValue, mgr);
  }
}

void CRealNumberDriverGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrRealNumberDriver >().x42_) {
    SetTime(dt + mTime, mgr);
  } else {
    SetTime(mgr.TimeDilation()->GetTimeStep() + mTime, mgr);
  }
}

void CRealNumberDriverGOC::SetupTimer(CStateManager& mgr, uint change) {
  if (change & kTC_Stop) {
    mRunning = false;
  }
  if (change & kTC_Reset) {
    SetTime(GetMinTime(), mgr);
  }
  if (change & kTC_Start) {
    mRunning = true;
  }
  const bool active = mRunning && IsReallyActive();
  mThinkSlot.SetActive(active);
  if (CRealValueRelayGOC* const relay = const_cast< CRealValueRelayGOC* >(GetRealValueRelayGOC(mgr))) {
    relay->SetExternallyDriven(mgr, IRealValueResponderGOC::EExternallyDriven(active), -1,
                               IRealValueResponderGOC::TTags());
  }
}

void CRealNumberDriverGOC::SetTime(float time, CStateManager& mgr) {
  const SLdrRealNumberDriver& properties = Properties< SLdrRealNumberDriver >();
  mTime = CMath::Clamp(properties.mSpline.GetMinTime(), time, properties.mSpline.GetMaxTime());
  if (mTime == GetMaxTime()) {
    if (properties.x41_) {
      mTime = GetMinTime() + (time - GetMaxTime());
    } else {
      SetupTimer(mgr, kTC_Stop);
    }
  }
  if (CRealValueRelayGOC* const relay = const_cast< CRealValueRelayGOC* >(GetRealValueRelayGOC(mgr))) {
    relay->SetRealValue(mgr, properties.mSpline.EvaluateAt(mTime, nullptr), NScriptMsg::SOriginator(GetUniqueId()), -1,
                        IRealValueResponderGOC::TTags());
  }
}

float CRealNumberDriverGOC::GetMinTime() const {
  return Properties< SLdrRealNumberDriver >().mSpline.GetMinTime();
}

float CRealNumberDriverGOC::GetMaxTime() const {
  return Properties< SLdrRealNumberDriver >().mSpline.GetMaxTime();
}

float CRealNumberDriverGOC::GetTimeRange() const {
  return Properties< SLdrRealNumberDriver >().mSpline.GetMaxTime();
}

const CRealValueRelayGOC* CRealNumberDriverGOC::GetRealValueRelayGOC(const CStateManager& mgr) const {
  return CRealValueRelayGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mRelay));
}

COMPONENT_CONSTRUCT(CRealNumberDriverGOC)
COMPONENT_SIZE(CRealNumberDriverGOC)

float CRealNumberDriverGOC::GetTimePercentage() const {
  return mTime * ReciprocalEstimateF(Properties< SLdrRealNumberDriver >().mSpline.GetMaxTime());
}
