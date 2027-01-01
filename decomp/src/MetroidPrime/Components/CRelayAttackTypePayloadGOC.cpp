#include "MetroidPrime/Components/CRelayAttackTypePayloadGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAttackTypePayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayAttackTypePayload.hpp"

static const NScriptMsg::EScriptEvent skSE_Relay = {0xbf3d1060}; // the name is a guess

COMPONENT_CASTS_SOURCE(CRelayAttackTypePayloadGOC, 0xf20f2698)

CRelayAttackTypePayloadGOC::CRelayAttackTypePayloadGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRelayAttackTypePayloadGOC::~CRelayAttackTypePayloadGOC() {}

COMPONENT_TYPE_SOURCE(CRelayAttackTypePayloadGOC, 0xf20f2698)

COMPONENT_INTERFACE_SOURCE(CRelayAttackTypePayloadGOC, 0xf20f2698)

void CRelayAttackTypePayloadGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x37a840fd:
    OnAction_Action(mgr, msg, PayloadOf< SLdrAttackTypePayload >(msg));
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
  }
}

void CRelayAttackTypePayloadGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayAttackTypePayloadGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayAttackTypePayloadGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrAttackTypePayload& payload) {
  if (payload.x8_ == Properties< SLdrRelayAttackTypePayload >().x8_ && IsReallyActive()) {
    QueueScriptMsgs(skSE_Relay, mgr, msg.GetOriginator());
  }
}

COMPONENT_CONSTRUCT(CRelayAttackTypePayloadGOC)
COMPONENT_SIZE(CRelayAttackTypePayloadGOC)
