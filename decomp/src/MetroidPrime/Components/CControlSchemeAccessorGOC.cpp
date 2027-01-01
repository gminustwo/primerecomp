#include "MetroidPrime/Components/CControlSchemeAccessorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlSchemeCommandIcon.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

static const NScriptMsg::EScriptEvent skCurrentScheme = {0x43b9d46d}; // the name is a guess

COMPONENT_CASTS_SOURCE(CControlSchemeAccessorGOC, 0x60e107e0)

CControlSchemeAccessorGOC::CControlSchemeAccessorGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CControlSchemeAccessorGOC::~CControlSchemeAccessorGOC() {}

COMPONENT_TYPE_SOURCE(CControlSchemeAccessorGOC, 0x60e107e0)

COMPONENT_INTERFACE_SOURCE(CControlSchemeAccessorGOC, 0x60e107e0)

void CControlSchemeAccessorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x31d5079e:
    OnAction_OverrideCommandIcon(mgr, msg, PayloadOf< SLdrControlSchemeCommandIcon >(msg));
    break;
  case 0x3e0bd1d5:
    OnAction_SetCurrentControlScheme(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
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
  case 0xdc263fed:
    OnAction_QueryCurrentControlScheme(mgr, msg);
    break;
  }
}

void CControlSchemeAccessorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlSchemeAccessorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CControlSchemeAccessorGOC::OnAction_SetCurrentControlScheme(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    CPlayerControls::SetCurrentControlScheme(0, payload.mValue);
  }
}

void CControlSchemeAccessorGOC::OnAction_QueryCurrentControlScheme(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const CDataEnumValue& scheme = CPlayerControls::GetCurrentControlScheme(0);
  const NScriptMsg::SOriginator originator(GetUniqueId(), EntityGOC()->Placement().mTransform);
  // Only the connections for that scheme.
  const SConnectionRange connections = GetConnectionRange(skCurrentScheme, ETypedefInterfaceType(0xa62a133d));
  for (const SConnection& connection : connections) {
    const SLdrDataEnumValueEventCriteria& criteria =
        static_cast< const SLdrDataEnumValueEventCriteria& >(*connection.mCriteria);
    if (criteria.x8_ == scheme) {
      QueueScriptMessagesForConnection(mgr, connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CControlSchemeAccessorGOC::OnAction_OverrideCommandIcon(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrControlSchemeCommandIcon& payload) {
  if (IsReallyActive()) {
    CPlayerControls::OverrideCommandImage(payload.x8_, payload.xc_, payload.x10_);
  }
}

COMPONENT_CONSTRUCT(CControlSchemeAccessorGOC)
COMPONENT_SIZE(CControlSchemeAccessorGOC)
