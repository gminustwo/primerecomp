#include "MetroidPrime/Components/CRealNumberGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealNumber.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_ValueChanged = {0xeb6bba23};
static const NScriptMsg::EScriptEvent skSE_Value = {0x99a2a3c4};

COMPONENT_CASTS_SOURCE(CRealNumberGOC, 0xd855b36e)

COMPONENT_TYPE_SOURCE(CRealNumberGOC, 0xd855b36e)

COMPONENT_INTERFACE_SOURCE(CRealNumberGOC, 0xd855b36e)

void CRealNumberGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x11ce720b:
    OnAction_QueryValue(mgr, msg);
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
  case 0x909dfdc5:
    OnAction_SetValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

void CRealNumberGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CRealNumberGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CRealNumberGOC::OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg) {}

CRealNumberGOC::CRealNumberGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mValue(Properties< SLdrRealNumber >().x8_)
, mIsSettingValue(false)
, mNotifyAtStart(Properties< SLdrRealNumber >().xc_) {}

CRealNumberGOC::~CRealNumberGOC() {}

void CRealNumberGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && mNotifyAtStart) {
    EntityGOC()->GetArea()->ConnectAreaLoadedCallback(TFunctorR< void, CStateManager& >(
        static_cast< CGameObjectComponent* >(this), &CGameObjectComponent::AreaLoadedCallback));
  }
}

void CRealNumberGOC::AreaLoadedCallback(CStateManager& mgr) {
  if (IsReallyActive() && mNotifyAtStart) {
    mNotifyAtStart = false;
    NotifyValue(mgr, OriginatorOf(*this));
  }
}

void CRealNumberGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mNotifyAtStart) {
    mNotifyAtStart = false;
    NotifyValue(mgr, OriginatorOf(*this));
  }
  mValueChanged.Send(mgr);
}

void CRealNumberGOC::NotifyValue(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  SLdrRealActionPayload payload;
  payload.mValue = mValue;
  QueueScriptMsgs(skSE_Value, mgr, originator,
                  AsPayload(rstl::make_ncrc_ptr< SLdrRealActionPayload >(rstl::move(payload))));
}

bool CRealNumberGOC::SetValue(CStateManager& mgr, float value) {
  if (mValue == value || mIsSettingValue) {
    return false;
  }
  mIsSettingValue = true;
  mValue = value;
  mValueChanged.Send(mgr);
  SLdrRealActionPayload payload;
  payload.mValue = mValue;
  QueueScriptMsgs(skSE_ValueChanged, mgr, OriginatorOf(*this),
                  AsPayload(rstl::make_ncrc_ptr< SLdrRealActionPayload >(rstl::move(payload))));
  mIsSettingValue = false;
  return true;
}

rstl::single_ptr< ISlot > CRealNumberGOC::ConnectValueChangedEvent(TFunctorR< void, CStateManager& > callback) {
  return mValueChanged.Connect(callback);
}

void CRealNumberGOC::OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg,
                                       const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetValue(mgr, payload.mValue);
  }
}

void CRealNumberGOC::OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    NotifyValue(mgr, msg.GetOriginator());
  }
}

COMPONENT_CONSTRUCT(CRealNumberGOC)
COMPONENT_SIZE(CRealNumberGOC)
