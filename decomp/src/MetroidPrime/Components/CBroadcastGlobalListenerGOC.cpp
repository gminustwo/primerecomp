#include "MetroidPrime/Components/CBroadcastGlobalListenerGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBroadcastGlobalListener.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skReceived = {0xb0096c9e};
static const NScriptMsg::EScriptEvent skReceivedValue = {0x8976c2b5};

COMPONENT_CASTS_SOURCE(CBroadcastGlobalListenerGOC, 0x3e9f6170)

CBroadcastGlobalListenerGOC::CBroadcastGlobalListenerGOC(SGOComponentInfo& info)
: IBroadcastListenerGOC(info)
 {}

COMPONENT_TYPE_SOURCE(CBroadcastGlobalListenerGOC, 0x3e9f6170)

void CBroadcastGlobalListenerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBroadcastGlobalListenerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CBroadcastGlobalListenerGOC::~CBroadcastGlobalListenerGOC() {}

void CBroadcastGlobalListenerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mPingedSlot.reset(); }

void CBroadcastGlobalListenerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mPingedSlot = EntityGOC()->GetArea()->ConnectDataEnumPingedcallback(
      CGameArea::TDataEnumPingedCallback(this, &CBroadcastGlobalListenerGOC::DataEnumPingedCallback));
}

void CBroadcastGlobalListenerGOC::DataEnumPingedCallback(CStateManager& mgr, const CDataEnumValue& value,
                                                         const NScriptMsg::SOriginator& originator) {
  if (!IsReallyActive()) {
    return;
  }
  const CDataEnumValue& wanted = Properties< SLdrBroadcastGlobalListener >().x8_;
  if (wanted.IsValid()) {
    if (value == Properties< SLdrBroadcastGlobalListener >().x8_) {
      QueueScriptMsgs(skReceived, mgr, originator);
    }
  } else {
    const SConnectionRange connections = GetConnectionRange(skReceivedValue, ETypedefInterfaceType(0xa62a133d));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      const CDataEnumValue& criteria = static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_;
      if (criteria == value || !criteria.IsValid()) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CBroadcastGlobalListenerGOC)
COMPONENT_SIZE(CBroadcastGlobalListenerGOC)
