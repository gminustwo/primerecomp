#include "MetroidPrime/Components/CUIProxyGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

COMPONENT_CASTS_SOURCE(CUIProxyGOC, 0xc80ddc)

CUIProxyGOC::CUIProxyGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CUIProxyGOC, 0xc80ddc)

COMPONENT_INTERFACE_SOURCE(CUIProxyGOC, 0xc80ddc)

void CUIProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CUIProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CUIProxyGOC::~CUIProxyGOC() {}

void CUIProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mEventSlot.reset(); }

void CUIProxyGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mEventSlot = mgr.Signals().mUIProxyEvent.Connect(
      TFunctorR< void, CStateManager&, const NUIRelayGOC::SUIProxyEventData& >(this, &CUIProxyGOC::UIProxyEventCallback));
}

void CUIProxyGOC::UIProxyEventCallback(CStateManager& mgr, const NUIRelayGOC::SUIProxyEventData& data) {
  // What each event sends; those without one are for other components.
  static const NScriptMsg::EScriptEvent skEvents[NUIRelayGOC::kUPE_Count] = {
      {0},          {0},          {0},          {0},          {0}, {0},         {0}, {0},
      {0x6965591e}, {0x164cbc61}, {0xae8975f9}, {0x9c8f0e4f}, {0}, {0x14ff879a},
  };
  if (IsReallyActive()) {
    if (data.mEvent == NUIRelayGOC::kUPE_FilteredEvent) {
      const SConnectionRange connections = GetConnectionRange(skEvents[uint(data.mEvent)], ETypedefInterfaceType(0xa62a133d));
      for (SConnectionRange::const_iterator it = connections.begin(); it != connections.end(); ++it) {
        if (static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_ == data.mFilter.mValue) {
          QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(*this));
        }
      }
    } else {
      const NScriptMsg::EScriptEvent event = skEvents[uint(data.mEvent)];
      if (!(event == NScriptMsg::skNoEvent)) {
        QueueScriptMsgs(event, mgr);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CUIProxyGOC)
COMPONENT_SIZE(CUIProxyGOC)
