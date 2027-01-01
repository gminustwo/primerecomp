#include "MetroidPrime/Components/CBooleanGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolean.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_False = {0x2a88db57};
static const NScriptMsg::EScriptEvent skSE_True = {0xa12a38a8};

COMPONENT_CASTS_SOURCE(CBooleanGOC, 0x5dd288e)

COMPONENT_TYPE_SOURCE(CBooleanGOC, 0x5dd288e)

COMPONENT_INTERFACE_SOURCE(CBooleanGOC, 0x5dd288e)

void CBooleanGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CBooleanGOC::OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg) {}

void CBooleanGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x9c2a6bbe:
    OnAction_SetTrue(mgr, msg);
    break;
  case 0xa76343e5:
    OnAction_SetState(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 0xba7ce752:
    OnAction_QueryState(mgr, msg);
    break;
  case 0xcb67ebc0:
    OnAction_ToggleState(mgr, msg);
    break;
  case 0x48f65003:
    OnAction_SetFalse(mgr, msg);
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
  }
}

void CBooleanGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mStateChanged.Send(mgr);
  mStateChanged.DisconnectAll();
}

void CBooleanGOC::OnAction_SetState(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload) {
  if (IsReallyActive()) {
    SetState(mgr, payload.x8_);
  }
}

void CBooleanGOC::OnAction_SetTrue(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetState(mgr, true);
  }
}

void CBooleanGOC::OnAction_SetFalse(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetState(mgr, false);
  }
}

void CBooleanGOC::OnAction_QueryState(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueryState(mgr, msg.GetOriginator());
  }
}

void CBooleanGOC::OnAction_ToggleState(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetState(mgr, !mValue);
  }
}

CBooleanGOC::CBooleanGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mValue(Properties< SLdrBoolean >().x8_)
, mSettingState(false)
, mQueryPending(Properties< SLdrBoolean >().x9_) {}

CBooleanGOC::~CBooleanGOC() {}

void CBooleanGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && mQueryPending) {
    EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
        TFunctorR< void, CStateManager& >(this, &CBooleanGOC::AreaLoadedCallback));
  }
}

void CBooleanGOC::AreaLoadedCallback(CStateManager& mgr) {
  if (IsReallyActive() && mQueryPending) {
    mQueryPending = false;
    QueryState(mgr, OriginatorOf(*this));
  }
}

void CBooleanGOC::QueryState(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mValue) {
    QueueScriptMsgs(skSE_True, mgr, originator);
    if (Properties< SLdrBoolean >().xb_) {
      SetState(mgr, false);
    }
  } else {
    QueueScriptMsgs(skSE_False, mgr, originator);
    if (Properties< SLdrBoolean >().xc_) {
      SetState(mgr, true);
    }
  }
}

void CBooleanGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mQueryPending) {
    mQueryPending = false;
    QueryState(mgr, OriginatorOf(*this));
  }
  mStateChanged.Send(mgr);
}

bool CBooleanGOC::SetState(CStateManager& mgr, bool state) {
  if (mValue == state || mSettingState) {
    return false;
  }
  mSettingState = true;
  mValue = state;
  mStateChanged.Send(mgr);
  if (Properties< SLdrBoolean >().xa_) {
    QueryState(mgr, OriginatorOf(*this));
  }
  mSettingState = false;
  return true;
}

rstl::single_ptr< ISlot > CBooleanGOC::ConnectStateChangedEvent(TFunctorR< void, CStateManager& > callback) {
  return mStateChanged.Connect(callback);
}

COMPONENT_CONSTRUCT(CBooleanGOC)
COMPONENT_SIZE(CBooleanGOC)
