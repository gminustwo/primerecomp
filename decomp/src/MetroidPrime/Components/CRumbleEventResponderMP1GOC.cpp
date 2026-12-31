#include "MetroidPrime/Components/CRumbleEventResponderMP1GOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleEventResponderMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_RumbleStarted = {0xdb5b7d16};
static const NScriptMsg::EScriptEvent skSE_RumbleStopped = {0x2c26535d};
static const NScriptMsg::EScriptEvent skSE_RumbleChanged = {0x3a1afb82};

typedef TFunctorR< void, CStateManager&, const CRumbleManager::ERumbleEventType, const CDataEnumValue&, const float >
    TRumbleEventCallback;

COMPONENT_CASTS_SOURCE(CRumbleEventResponderMP1GOC, 0x333f83d4)

CRumbleEventResponderMP1GOC::CRumbleEventResponderMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mRumbleSlot(nullptr)
, mThinkSlot(*this, &CRumbleEventResponderMP1GOC::Think)
, mTimeToNextEvent(0.f) {}

COMPONENT_TYPE_SOURCE(CRumbleEventResponderMP1GOC, 0x333f83d4)

COMPONENT_INTERFACE_SOURCE(CRumbleEventResponderMP1GOC, 0x333f83d4)

void CRumbleEventResponderMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

CRumbleEventResponderMP1GOC::~CRumbleEventResponderMP1GOC() {}

void CRumbleEventResponderMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  if (IsReallyActive()) {
    mRumbleSlot = mgr.RumbleManagers()->ConnectRumbleEventCallback(
        TRumbleEventCallback(this, &CRumbleEventResponderMP1GOC::OnRumbleEvent));
  }
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CRumbleEventResponderMP1GOC::OnActivationStateChange(CStateManager& mgr,
                                                          const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRumbleSlot = mgr.RumbleManagers()->ConnectRumbleEventCallback(
        TRumbleEventCallback(this, &CRumbleEventResponderMP1GOC::OnRumbleEvent));
    mThinkSlot.SetActive(mTimeToNextEvent > 0.f);
  } else {
    mRumbleSlot.reset();
    mThinkSlot.SetActive(false);
  }
}

void CRumbleEventResponderMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mRumbleSlot.reset();
  mThinkSlot.Disconnect();
}

void CRumbleEventResponderMP1GOC::Think(CStateManager& mgr, float dt) {
  mTimeToNextEvent -= dt;
  if (mTimeToNextEvent <= 0.f) {
    mThinkSlot.SetActive(false);
  }
}

void CRumbleEventResponderMP1GOC::OnRumbleEvent(CStateManager& mgr, const CRumbleManager::ERumbleEventType type,
                                                const CDataEnumValue& effect, const float strength) {
  const SLdrRumbleEventResponderMP1& properties = Properties< SLdrRumbleEventResponderMP1 >();
  if (!(effect == properties.x8_)) {
    return;
  }
  switch (type) {
  case CRumbleManager::kRET_Default: {
    if (!(mTimeToNextEvent <= 0.f)) {
      break;
    }
    mTimeToNextEvent = properties.xc_;
    mThinkSlot.SetActive(mTimeToNextEvent > 0.f);
    const rstl::rc_ptr< SLdrRumbleActionPayload > payload = NewPayload< SLdrRumbleActionPayload >();
    payload->x8_ = effect;
    payload->xc_ = strength;
    QueueScriptMsgs(skSE_RumbleStarted, mgr, AsPayload(payload));
    break;
  }
  case CRumbleManager::kRET_Stopped:
    QueueScriptMsgs(skSE_RumbleStopped, mgr);
    break;
  case CRumbleManager::kRET_Changed: {
    const rstl::rc_ptr< SLdrRealActionPayload > payload = NewPayload< SLdrRealActionPayload >();
    payload->mValue = strength;
    QueueScriptMsgs(skSE_RumbleChanged, mgr, AsPayload(payload));
    break;
  }
  }
}

COMPONENT_CONSTRUCT(CRumbleEventResponderMP1GOC)
COMPONENT_SIZE(CRumbleEventResponderMP1GOC)
