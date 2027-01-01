#include "MetroidPrime/Components/CBoolToRealMapGOC.hpp"

#include "MetroidPrime/Components/Payload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolToRealMap.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

static const NScriptMsg::EScriptEvent skRealOutput = {0xca4e7ce0}; // the name is a guess

COMPONENT_CASTS_SOURCE(CBoolToRealMapGOC, 0xde3024e9)

CBoolToRealMapGOC::CBoolToRealMapGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CBoolToRealMapGOC::~CBoolToRealMapGOC() {}

COMPONENT_TYPE_SOURCE(CBoolToRealMapGOC, 0xde3024e9)

COMPONENT_INTERFACE_SOURCE(CBoolToRealMapGOC, 0xde3024e9)

void CBoolToRealMapGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7a19246c:
    OnAction_BoolInput(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  }
}

void CBoolToRealMapGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CBoolToRealMapGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CBoolToRealMapGOC::OnAction_BoolInput(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrBoolActionPayload& payload) {
  if (IsReallyActive()) {
    const rstl::ncrc_ptr< SLdrRealActionPayload > output = rstl::make_ncrc_ptr< SLdrRealActionPayload >();
    const SLdrBoolToRealMap& properties = Properties< SLdrBoolToRealMap >();
    output->mValue = payload.x8_ ? properties.xc_ : properties.x8_;
    QueueScriptMsgs(skRealOutput, mgr, msg.GetOriginator(), AsPayload(output));
  }
}

COMPONENT_CONSTRUCT(CBoolToRealMapGOC)
COMPONENT_SIZE(CBoolToRealMapGOC)
