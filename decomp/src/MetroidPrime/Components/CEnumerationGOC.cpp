#include "MetroidPrime/Components/CEnumerationGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnumeration.hpp"

// The names are guesses.
static NScriptMsg::EScriptEvent skSE_ValueIs = {0x8c3a1cc9};
static NScriptMsg::EScriptEvent skSE_NoneMatched = {0xae0ed171};
static const ETypedefInterfaceType skDataEnumValueCriteria = ETypedefInterfaceType(0xa62a133d);

// Only whoever expects a payload of its kind gets it.
static inline rstl::rc_ptr< const SLdrActionPayload >
PayloadFor(const SConnection& connection, const rstl::rc_ptr< const SLdrActionPayload >& payload) {
  if (connection.mPayload.get() != nullptr &&
      payload->GetTypedefInterfaceType() == connection.mPayload->GetTypedefInterfaceType()) {
    return payload;
  }
  return rstl::rc_ptr< const SLdrActionPayload >();
}

COMPONENT_CASTS_SOURCE(CEnumerationGOC, 0x528c1159)

COMPONENT_TYPE_SOURCE(CEnumerationGOC, 0x528c1159)

COMPONENT_INTERFACE_SOURCE(CEnumerationGOC, 0x528c1159)

void CEnumerationGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CEnumerationGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnumerationGOC::OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg) {}

CEnumerationGOC::CEnumerationGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mValue(Properties< SLdrEnumeration >().x8_)
, mSettingValue(false)
, mNotifyPending(Properties< SLdrEnumeration >().xc_) {}

CEnumerationGOC::~CEnumerationGOC() {}

void CEnumerationGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && mNotifyPending) {
    EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
        TFunctorR< void, CStateManager& >(this, &CEnumerationGOC::AreaLoadedCallback));
  }
}

void CEnumerationGOC::AreaLoadedCallback(CStateManager& mgr) {
  if (IsReallyActive() && mNotifyPending) {
    mNotifyPending = false;
    NotifyValue(mgr, OriginatorOf(*this));
  }
}

void CEnumerationGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mNotifyPending) {
    mNotifyPending = false;
    NotifyValue(mgr, OriginatorOf(*this));
  }
  mValueChanged.Send(mgr);
}

void CEnumerationGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4286c93a:
    OnAction_SetValue(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xc68c9036:
    OnAction_QueryValue(mgr, msg);
    break;
  }
}

void CEnumerationGOC::OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg,
                                        const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SetValue(mgr, msg.GetOriginator(), payload.mValue);
  }
}

void CEnumerationGOC::OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    NotifyValue(mgr, msg.GetOriginator());
  }
}

bool CEnumerationGOC::SetValue(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                               const CDataEnumValue& value) {
  if (mValue.GetId() == value.GetId() || mSettingValue) {
    return false;
  }
  mSettingValue = true;
  mValue = value;
  mValueChanged.Send(mgr);
  if (Properties< SLdrEnumeration >().xd_) {
    NotifyValue(mgr, originator);
  }
  mSettingValue = false;
  return true;
}

void CEnumerationGOC::NotifyValue(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  SLdrDataEnumValueActionPayload value;
  value.mValue = mValue;
  const rstl::rc_ptr< SLdrDataEnumValueActionPayload > payload = NewPayload(value);
  bool matched = false;
  const SConnectionRange connections = GetConnectionRange(skSE_ValueIs, skDataEnumValueCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId() == mValue.GetId()) {
      QueueScriptMessagesForConnection(mgr, *it, PayloadFor(*it, AsPayload(payload)), originator);
      matched = true;
    }
  }
  if (!matched) {
    QueueScriptMsgs(skSE_NoneMatched, mgr, originator, AsPayload(payload));
  }
}

rstl::single_ptr< ISlot > CEnumerationGOC::ConnectValueChangedEvent(TFunctorR< void, CStateManager& > callback) {
  return mValueChanged.Connect(callback);
}

COMPONENT_CONSTRUCT(CEnumerationGOC)
COMPONENT_SIZE(CEnumerationGOC)
